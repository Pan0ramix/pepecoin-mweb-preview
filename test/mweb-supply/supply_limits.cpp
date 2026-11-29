// Local accounting fixtures. Not a funded canonical chain or a supply policy.
#include <test_framework/TestMWEB.h>
#include <test_framework/Miner.h>
#include <test_framework/TxBuilder.h>
#include <mweb/mweb_node.h>
#include <consensus/tx_check.h>
#include <consensus/tx_verify.h>
#include <consensus/merkle.h>
#include <consensus/validation.h>
#include <chain.h>
#include <chainparams.h>
#include <mw/consensus/KernelSumValidator.h>
#include <undo.h>
#include <univalue.h>
#include <fstream>
#include <cstdlib>
#include <limits>

BOOST_FIXTURE_TEST_SUITE(SupplyLimits, MWEBTestingSetup)
BOOST_AUTO_TEST_CASE(normalized_boundaries)
{
    UniValue rows(UniValue::VARR);
    auto consensus = Params().GetConsensus();
#ifdef PEPE_SUPPLY
    consensus.mweb_activation_height=0;
#else
    consensus.vDeployments[Consensus::DEPLOYMENT_MWEB].nStartTime=Consensus::BIP9Deployment::ALWAYS_ACTIVE;
#endif
    consensus.mweb_pegout_feature_activation_height=0;
    consensus.mweb_extradata_feature_activation_height=0;
    const int height=1601;
    for (int scenario=0;scenario<5;++scenario) {
        const CAmount previous_amount = scenario==4 ? 10000 : scenario==2 ? MAX_MONEY : MAX_MONEY-1;
        const CAmount deposit_amount = scenario==4 ? 1000 : scenario==2 ? 0 : scenario==0 ? 1 : 2;
        const bool net_case=scenario==3;
        const bool broken_hogex=scenario==4;
        test::Miner miner(GetDataDir());
        const auto a=test::Tx::CreatePegIn(previous_amount/2);
        const auto b=test::Tx::CreatePegIn(previous_amount-previous_amount/2);
        const auto prior=miner.MineBlock(height-1,{a,b}).GetBlock();
        std::vector<test::Tx> additions;
        if(deposit_amount) additions.push_back(test::Tx::CreatePegIn(deposit_amount));
        if(net_case) additions.push_back(test::TxBuilder().AddInput(a.GetOutputs().front()).AddOutput(a.GetOutputs().front().GetAmount()-2).AddPegoutKernel(1,1,true).Build());
        const auto body=miner.MineBlock(height,additions).GetBlock();
        const CAmount reserve=previous_amount+deposit_amount-(net_case?2:0)+(broken_hogex?1:0);
        CBlockIndex ancestor;ancestor.nHeight=height-2;
        CBlockIndex previous;previous.pprev=&ancestor;previous.nHeight=height-1;previous.mweb_amount=previous_amount;previous.hogex_hash=uint256S("01");previous.mweb_header=prior->GetHeader();
        CMutableTransaction cb;cb.vin.resize(1);cb.vout.emplace_back(0,CScript()<<OP_TRUE);
        CMutableTransaction dep;dep.vin.emplace_back(uint256S("02"),0);
        if(deposit_amount)dep.vout.emplace_back(deposit_amount,CScript()<<OP_9<<additions.front().GetPegInCoin().GetKernelID().vec());
        CMutableTransaction hog;hog.m_hogEx=true;hog.vin.emplace_back(previous.hogex_hash,0);
        if(deposit_amount)hog.vin.emplace_back(dep.GetHash(),0);
        hog.vout.emplace_back(reserve,CScript()<<OP_8<<body->GetHash().vec());
        for(const auto& out:body->GetPegOuts())hog.vout.emplace_back(out.GetAmount(),CScript(out.GetScriptPubKey().begin(),out.GetScriptPubKey().end()));
        CBlock block;block.vtx.push_back(MakeTransactionRef(cb));if(deposit_amount)block.vtx.push_back(MakeTransactionRef(dep));block.vtx.push_back(MakeTransactionRef(hog));block.mweb_block=MWEB::Block{body};block.hashMerkleRoot=BlockMerkleRoot(block);
        CMutableTransaction canonical(*block.vtx.back());
#ifdef PEPE_SUPPLY
        // Same declared active path as validation.cpp CheckBlock; not a rule change.
        canonical.m_hogEx=false;
#endif
        TxValidationState txstate;const bool tx_valid=CheckTransaction(CTransaction(canonical),txstate);
        CCoinsView dummy;CCoinsViewCache coins(&dummy);
        coins.AddCoin(COutPoint(previous.hogex_hash,0),Coin(CTxOut(previous_amount,CScript()<<OP_TRUE),1,false,false),false);
        if(deposit_amount)coins.AddCoin(COutPoint(dep.GetHash(),0),Coin(CTxOut(deposit_amount,dep.vout[0].scriptPubKey),1,false,false),false);
        TxValidationState inputstate;CAmount fee=0;
#ifdef PEPE_SUPPLY
        const bool inputs_valid=Consensus::CheckTxInputs(*block.vtx.back(),inputstate,coins,height,fee,consensus);
#else
        const bool inputs_valid=Consensus::CheckTxInputs(*block.vtx.back(),inputstate,coins,height,fee);
#endif
        auto db=mw::CoinsViewDB::Open(GetDataDir(),nullptr,GetDB());auto seed=std::make_shared<mw::CoinsViewCache>(db);seed->ApplyBlock(prior,false);mw::CoinsViewCache view(seed);
        const auto before=view.GetBestHeader()->GetHash();CBlockUndo undo;BlockValidationState node_state;
        const bool connected=MWEB::Node::ConnectBlock(block,consensus,&previous,undo,view,node_state);
        if(!connected){BOOST_CHECK(view.GetBestHeader()->GetHash()==before);for(const auto& output:prior->GetOutputs())BOOST_CHECK(view.HasCoin(output.GetOutputID()));}
        std::vector<Kernel> kernels=prior->GetKernels();kernels.insert(kernels.end(),body->GetKernels().begin(),body->GetKernels().end());std::vector<Commitment> commits;
        for(const auto& output:prior->GetOutputs())if(!net_case||output.GetOutputID()!=a.GetOutputs().front().GetOutput().GetOutputID())commits.push_back(output.GetCommitment());
        for(const auto& output:body->GetOutputs())commits.push_back(output.GetCommitment());
        bool state_valid=true;std::string state_error;
        try{KernelSumValidator::ValidateState(commits,kernels,body->GetHeader()->GetKernelOffset());}catch(const std::exception& e){state_valid=false;state_error=e.what();}
        UniValue row(UniValue::VOBJ);row.pushKV("scenario",scenario);row.pushKV("M",MAX_MONEY);row.pushKV("previous",previous_amount);row.pushKV("pegin",deposit_amount);row.pushKV("reserve",reserve);row.pushKV("pegout",net_case?1:0);row.pushKV("fee",net_case?1:0);row.pushKV("CheckTransaction",tx_valid);row.pushKV("tx_reason",txstate.GetRejectReason());row.pushKV("CheckTxInputs",inputs_valid);row.pushKV("inputs_reason",inputstate.GetRejectReason());row.pushKV("Node",connected);row.pushKV("node_reason",node_state.GetRejectReason());row.pushKV("ValidateState",state_valid);row.pushKV("state_error",state_error);row.pushKV("before_header",before.ToHex());row.pushKV("after_header",view.GetBestHeader()->GetHash().ToHex());rows.push_back(row);
        BOOST_CHECK_EQUAL(connected,scenario==0||scenario==2);
        BOOST_CHECK_EQUAL(tx_valid,scenario!=1);
        BOOST_CHECK_EQUAL(inputs_valid,scenario==0||scenario==2);
        BOOST_CHECK_EQUAL(state_valid,scenario==0||scenario==2||scenario==4);
    }
    const char* path=std::getenv("SUPPLY_REPORT");BOOST_REQUIRE(path);std::ofstream f(path);f<<rows.write()<<"\n";
}
BOOST_AUTO_TEST_CASE(checked_int64)
{
 const CAmount top=std::numeric_limits<CAmount>::max();
 BOOST_REQUIRE(AmountUtil::TrySafeAdd(top-1,1));BOOST_CHECK_EQUAL(*AmountUtil::TrySafeAdd(top-1,1),top);
 BOOST_CHECK(!AmountUtil::TrySafeAdd(top,1));BOOST_CHECK(!AmountUtil::TrySafeAdd(std::numeric_limits<CAmount>::min(),-1));
 BOOST_CHECK_THROW(AmountUtil::SafeAdd(top,1),std::exception);
}
BOOST_AUTO_TEST_SUITE_END()
