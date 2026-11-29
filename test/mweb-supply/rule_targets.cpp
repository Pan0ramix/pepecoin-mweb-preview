// Rule tests the block suite cannot reach: each body is well signed, so only the named rule refuses it.
#include <test_framework/TestMWEB.h>
#include <test_framework/Miner.h>
#include <test_framework/TxBuilder.h>
#include <mw/crypto/Schnorr.h>
#include <mw/crypto/Hasher.h>
#include <mw/models/wallet/StealthAddress.h>
#include <mw/node/CoinsView.h>
#include <mw/models/tx/TxBody.h>
#include <mweb/mweb_node.h>
#include <consensus/validation.h>
#include <primitives/transaction.h>
#include <mw/models/block/BlockUndo.h>
#include <mw/consensus/KernelSumValidator.h>
#include <mw/crypto/Pedersen.h>
#include <limits>

static void ExpectRule(const std::function<void()>& fn, const std::string& rule)
{
    try {
        fn();
        BOOST_ERROR("no rule fired, expected " + rule);
    } catch (const std::exception& e) {
        BOOST_CHECK_MESSAGE(std::string(e.what()).find(rule) != std::string::npos, std::string(e.what()) + " expected " + rule);
    }
}

// The UTXO rules fire before the root check, so the header roots do not matter here.
// Offsets must carry on from the previous block, or the sum check fires first.
static mw::Block::CPtr Unmined(const test::Tx& tx, const mw::Block::CPtr& previous)
{
    const auto offset = Pedersen::AddBlindingFactors({ tx.GetKernelOffset(), previous->GetKernelOffset() });
    auto header = std::make_shared<mw::Header>(101, mw::Hash{}, mw::Hash{}, mw::Hash{}, offset, tx.GetStealthOffset(), 0, 0);
    return std::make_shared<mw::Block>(header, tx.GetTransaction()->GetBody());
}

BOOST_FIXTURE_TEST_SUITE(RuleTargets, MWEBTestingSetup)

BOOST_AUTO_TEST_CASE(valid_signature_bad_rangeproof)
{
    const SecretKey sender = SecretKey::Random();
    BlindingFactor blind;
    const Output good = Output::Create(&blind, sender, StealthAddress::Random(), 1000);
    std::vector<uint8_t> proof = good.GetRangeProof()->vec();
    proof[100] ^= 1;
    auto bad_proof = std::make_shared<const RangeProof>(std::move(proof));
    const mw::Hash message = Hasher()
        .Append(good.GetCommitment())
        .Append(good.GetSenderPubKey())
        .Append(good.GetReceiverPubKey())
        .Append(good.GetOutputMessage().GetHash())
        .Append(bad_proof->GetHash())
        .hash();
    const Signature signature = Schnorr::Sign(sender.data(), message);
    const Output bad(good.GetCommitment(), good.GetSenderPubKey(), good.GetReceiverPubKey(), good.GetOutputMessage(), bad_proof, signature);
    const auto tx = test::Tx::CreatePegIn(1000);
    ExpectRule([&]() { TxBody({}, {bad}, tx.GetKernels()).Validate(); }, "BULLETPROOF");
}

BOOST_AUTO_TEST_CASE(duplicate_entries)
{
    const auto input = test::TxBuilder().AddInput(1000).AddOutput(900).AddPlainKernel(100, true).Build();
    const auto& in = input.GetTransaction()->GetInputs().front();
    const auto& out = input.GetTransaction()->GetOutputs().front();
    const auto& kernel = input.GetKernels().front();
    ExpectRule([&]() { TxBody({in, in}, {out}, {kernel}).Validate(); }, "DUPLICATES");
    ExpectRule([&]() { TxBody({in}, {out, out}, {kernel}).Validate(); }, "DUPLICATES");
    ExpectRule([&]() { TxBody({in}, {out}, {kernel, kernel}).Validate(); }, "DUPLICATES");
}

BOOST_AUTO_TEST_CASE(weight_limit)
{
    const auto tx = test::Tx::CreatePegIn(1000);
    std::vector<Kernel> many(120000, tx.GetKernels().front());
    ExpectRule([&]() { TxBody({}, {}, many).Validate(); }, "BLOCK_WEIGHT");
}

BOOST_AUTO_TEST_CASE(transaction_sum)
{
    const auto tx = test::Tx::CreatePegIn(1000);
    const auto bad = mw::Transaction::Create(BlindingFactor::Random(), tx.GetStealthOffset(), tx.GetTransaction()->GetInputs(), tx.GetTransaction()->GetOutputs(), tx.GetKernels());
    ExpectRule([&]() { bad->Validate(); }, "BLOCK_SUMS");
}

BOOST_AUTO_TEST_CASE(utxo_rules)
{
    auto db = mw::CoinsViewDB::Open(GetDataDir(), nullptr, GetDB());
    test::Miner miner(GetDataDir());
    const auto pegin = test::Tx::CreatePegIn(10000);
    const auto first = miner.MineBlock(100, {pegin}).GetBlock();
    auto view = std::make_shared<mw::CoinsViewCache>(db);
    view->ApplyBlock(first, false);

    // Unknown output.
    {
        const auto unknown = test::TxBuilder().AddInput(1000).AddOutput(900).AddPlainKernel(100, true).Build();
        const auto block = Unmined(unknown, first);
        auto child = std::make_shared<mw::CoinsViewCache>(view);
        ExpectRule([&]() { child->ApplyBlock(block, false); }, "UTXO_MISSING");
    }
    // Known output id, wrong commitment.
    {
        const auto& out = pegin.GetOutputs().front();
        const auto wrong = test::TxBuilder()
            .AddInput(9000, SecretKey::Random(), BlindingFactor::Random(), out.GetOutputID())
            .AddOutput(8900).AddPlainKernel(100, true).Build();
        const auto block = Unmined(wrong, first);
        auto child = std::make_shared<mw::CoinsViewCache>(view);
        ExpectRule([&]() { child->ApplyBlock(block, false); }, "UTXO_MISMATCH");
    }
    // Same output added twice.
    {
        const auto block = Unmined(pegin, first);
        auto child = std::make_shared<mw::CoinsViewCache>(view);
        ExpectRule([&]() { child->ApplyBlock(block, false); }, "DUPLICATES");
    }
}

static CScript PeginScript(const mw::Hash& kernel)
{
    return CScript() << OP_9 << kernel.vec();
}

static std::string TxReason(const CMutableTransaction& tx)
{
    TxValidationState state;
    MWEB::Node::CheckTransaction(CTransaction(tx), state);
    return state.GetRejectReason();
}

BOOST_AUTO_TEST_CASE(transaction_pegin_rules)
{
    const auto pegin = test::Tx::CreatePegIn(1000);
    const auto kernel = pegin.GetPegInCoin().GetKernelID();

    CMutableTransaction good;
    good.vout.emplace_back(1000, PeginScript(kernel));
    good.mweb_tx = MWEB::Tx(pegin.GetTransaction());
    BOOST_CHECK_EQUAL(TxReason(good), "");

    CMutableTransaction twice(good);
    twice.vout.emplace_back(1000, PeginScript(kernel));
    BOOST_CHECK_EQUAL(TxReason(twice), "duplicate-tx-pegins");

    CMutableTransaction missing(good);
    missing.vout.clear();
    BOOST_CHECK_EQUAL(TxReason(missing), "pegin-count-mismatch");

    CMutableTransaction amount(good);
    amount.vout[0].nValue = 999;
    BOOST_CHECK_EQUAL(TxReason(amount), "pegin-mismatch");

    CMutableTransaction broken(good);
    broken.mweb_tx = MWEB::Tx(mw::Transaction::Create(BlindingFactor::Random(), pegin.GetStealthOffset(), pegin.GetTransaction()->GetInputs(), pegin.GetTransaction()->GetOutputs(), pegin.GetKernels()));
    BOOST_CHECK_EQUAL(TxReason(broken), "bad-mweb-txn");
}

BOOST_AUTO_TEST_CASE(header_kernel_count)
{
    const auto tx = test::Tx::CreatePegIn(1000);
    test::Miner miner(GetDataDir());
    const auto good = miner.MineBlock(100, {tx}).GetBlock();
    const auto h = good->GetHeader();
    auto wrong = std::make_shared<mw::Header>(h->GetHeight(), h->GetOutputRoot(), h->GetKernelRoot(), h->GetLeafsetRoot(), h->GetKernelOffset(), h->GetStealthOffset(), h->GetNumTXOs(), h->GetNumKernels() + 1);
    const auto block = std::make_shared<mw::Block>(wrong, good->GetTxBody());
    ExpectRule([&]() { block->Validate(); }, "MMR_MISMATCH");
}

BOOST_AUTO_TEST_CASE(undo_sanity)
{
    auto db = mw::CoinsViewDB::Open(GetDataDir(), nullptr, GetDB());
    test::Miner miner(GetDataDir());
    const auto first = miner.MineBlock(100, {test::Tx::CreatePegIn(10000)}).GetBlock();
    const auto second = miner.MineBlock(101, {test::Tx::CreatePegIn(5000)}).GetBlock();
    auto view = std::make_shared<mw::CoinsViewCache>(db);
    view->ApplyBlock(first, false);
    auto undo = view->ApplyBlock(second, false);
    std::vector<UTXO> spent(undo->GetCoinsSpent());
    std::vector<mw::Hash> added(undo->GetCoinsAdded());
    // A previous header with the wrong output root must not pass the rewind check.
    const auto f = first->GetHeader();
    auto wrong = std::make_shared<mw::Header>(f->GetHeight(), mw::Hash{}, f->GetKernelRoot(), f->GetLeafsetRoot(), f->GetKernelOffset(), f->GetStealthOffset(), f->GetNumTXOs(), f->GetNumKernels());
    const auto bad = std::make_shared<mw::BlockUndo>(wrong, std::move(spent), std::move(added));
    ExpectRule([&]() { view->UndoBlock(bad); }, "MMR_MISMATCH");
}

// The state check must refuse a negative total supply even when the commitment sum balances.
BOOST_AUTO_TEST_CASE(negative_supply_with_balanced_sum)
{
    const auto out = test::TxBuilder().AddInput(1000).AddPegoutKernel(1000, 0, true).Build();
    const auto& kernels = out.GetKernels();
    const BlindingFactor offset = out.GetKernelOffset();
    const Commitment balanced = Pedersen::AddCommitments({ Commitments::From(kernels).front(), Commitment::Blinded(offset, 0) }, { Commitment::Transparent(1000) });
    ExpectRule([&]() { KernelSumValidator::ValidateState({ balanced }, kernels, offset); }, "BLOCK_SUMS");
}

// A kernel whose fee is out of range has no supply change; each validator must refuse it by name.
BOOST_AUTO_TEST_CASE(out_of_range_kernel_amount)
{
    const auto bad = Kernel::Create(BlindingFactor::Random(), boost::none, std::numeric_limits<CAmount>::max(), boost::none, {}, boost::none);
    BOOST_REQUIRE(!bad.GetSupplyChange());
    ExpectRule([&]() { KernelSumValidator::ValidateState({}, { bad }, BlindingFactor{}); }, "AMOUNT_OUT_OF_RANGE");
    ExpectRule([&]() { KernelSumValidator::ValidateForBlock(TxBody({}, {}, { bad }), BlindingFactor{}, BlindingFactor{}); }, "AMOUNT_OUT_OF_RANGE");
    const auto tx = mw::Transaction::Create(BlindingFactor{}, BlindingFactor{}, {}, {}, { bad });
    ExpectRule([&]() { KernelSumValidator::ValidateForTx(*tx); }, "AMOUNT_OUT_OF_RANGE");
}

BOOST_AUTO_TEST_SUITE_END()
