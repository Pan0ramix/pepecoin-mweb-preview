#include <chainparams.h>
#include <test/util/setup_common.h>
#include <boost/test/unit_test.hpp>
#include <limits>

BOOST_FIXTURE_TEST_SUITE(PeperegMWEBContract, BasicTestingSetup)
BOOST_AUTO_TEST_CASE(FeatureActivationHeights_Test)
{
    for (const auto& network : {CBaseChainParams::MAIN, CBaseChainParams::TESTNET,
                                CBaseChainParams::REGTEST, CBaseChainParams::PEPEREG}) {
        const auto params = CreateChainParams(*m_node.args, network);
        const auto& consensus = params->GetConsensus();
        BOOST_CHECK_EQUAL(consensus.mweb_activation_height,
            network == CBaseChainParams::PEPEREG ? 1600 : std::numeric_limits<int>::max());
        BOOST_CHECK_EQUAL(consensus.mweb_pegout_feature_activation_height, 0);
        BOOST_CHECK_EQUAL(consensus.mweb_extradata_feature_activation_height, 0);
    }
}
BOOST_AUTO_TEST_SUITE_END()
