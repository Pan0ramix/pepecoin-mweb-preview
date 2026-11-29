// Deliberately invalid index metadata: never a claim about a reachable chain.
#include <test_framework/TestMWEB.h>
#include <test_framework/Miner.h>
#include <test_framework/models/Tx.h>
#include <mweb/mweb_node.h>
#include <consensus/validation.h>
#include <consensus/merkle.h>
#include <chainparams.h>
#include <chain.h>
#include <undo.h>
#include <limits>
BOOST_FIXTURE_TEST_SUITE(SupplyInt64, MWEBTestingSetup)
BOOST_AUTO_TEST_CASE(invalid_previous_index_rejects_without_undefined_addition)
{
 auto consensus=Params().GetConsensus();
#ifdef PEPE_SUPPLY
 consensus.mweb_activation_height=0;
#else
 consensus.vDeployments[Consensus::DEPLOYMENT_MWEB].nStartTime=Consensus::BIP9Deployment::ALWAYS_ACTIVE;
#endif
 consensus.mweb_pegout_feature_activation_height=0;consensus.mweb_extradata_feature_activation_height=0;
 test::Miner miner(GetDataDir());auto prior_tx=test::Tx::CreatePegIn(10000);auto prior=miner.MineBlock(1600,{prior_tx}).GetBlock();auto tx=test::Tx::CreatePegIn(1);auto body=miner.MineBlock(1601,{tx}).GetBlock();
 CBlockIndex ancestor;ancestor.nHeight=1599;CBlockIndex prev;prev.pprev=&ancestor;prev.nHeight=1600;prev.mweb_header=prior->GetHeader();prev.hogex_hash=uint256S("01");prev.mweb_amount=std::numeric_limits<CAmount>::max();
 CMutableTransaction cb;cb.vin.resize(1);cb.vout.emplace_back(0,CScript()<<OP_TRUE);
 CMutableTransaction deposit;deposit.vin.emplace_back(uint256S("02"),0);deposit.vout.emplace_back(1,CScript()<<OP_9<<tx.GetPegInCoin().GetKernelID().vec());
 CMutableTransaction hog;hog.m_hogEx=true;hog.vin.emplace_back(prev.hogex_hash,0);hog.vin.emplace_back(deposit.GetHash(),0);hog.vout.emplace_back(10001,CScript()<<OP_8<<body->GetHash().vec());
 CBlock block;block.vtx={MakeTransactionRef(cb),MakeTransactionRef(deposit),MakeTransactionRef(hog)};block.hashMerkleRoot=BlockMerkleRoot(block);block.mweb_block=MWEB::Block{body};
 auto db=mw::CoinsViewDB::Open(GetDataDir(),nullptr,GetDB());auto seed=std::make_shared<mw::CoinsViewCache>(db);seed->ApplyBlock(prior,false);mw::CoinsViewCache view(seed);CBlockUndo undo;BlockValidationState state;
 BOOST_TEST_MESSAGE("synthetic invalid previous_amount=9223372036854775807, pegin=1; mathematical sum=9223372036854775808; no wire CAmount for that sum");
 BOOST_CHECK(!MWEB::Node::ConnectBlock(block,consensus,&prev,undo,view,state));
 BOOST_CHECK(view.GetBestHeader()->GetHash()==prior->GetHash());
}
BOOST_AUTO_TEST_SUITE_END()
