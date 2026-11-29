# Generated R regtest → proposed pepereg feasibility table

**BLOCKED_PARAMETER_ONLY. pepereg has not been created. Source inventory, not runtime parity.**

| R field | R base / era10 / era20 (source expressions) | D21 parameter capability |
|---|---|---|
| `hashGenesisBlock` | genesis.GetHash() / consensus.hashGenesisBlock / consensus.hashGenesisBlock | same-name field available; behavior not qualified |
| `nSubsidyHalvingInterval` | 150 / 150 / 150 | same-name field available; behavior not qualified |
| `nMajorityEnforceBlockUpgrade` | 750 / 750 / 750 | no same-name field in D21 |
| `nMajorityRejectBlockOutdated` | 950 / 950 / 950 | no same-name field in D21 |
| `nMajorityWindow` | 1000 / 1000 / 1000 | no same-name field in D21 |
| `BIP34Height` | 100000000 / 100000000 / 100000000 | same-name field available; behavior not qualified |
| `BIP34Hash` | uint256() / uint256() / uint256() | same-name field available; behavior not qualified |
| `BIP65Height` | 1351 / 1351 / 1351 | same-name field available; behavior not qualified |
| `BIP66Height` | 1251 / 1251 / 1251 | same-name field available; behavior not qualified |
| `nRuleChangeActivationThreshold` | 540 / 540 / 540 | same-name field available; behavior not qualified |
| `nMinerConfirmationWindow` | 720 / 720 / 720 | same-name field available; behavior not qualified |
| `vDeployments[Consensus::DEPLOYMENT_CSV].bit` | 0 / 0 / 0 | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_CSV].nStartTime` | 0 / 0 / 0 | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_CSV].nTimeout` | 999999999999ULL / 999999999999ULL / 999999999999ULL | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_SEGWIT].bit` | 1 / 1 / 1 | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_SEGWIT].nStartTime` | 0 / 0 / 0 | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_SEGWIT].nTimeout` | 999999999999ULL / 999999999999ULL / 999999999999ULL | representation gap: deployment absent; D21 uses CSVHeight/SegwitHeight; reachability must be assessed |
| `vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].bit` | 28 / 28 / 28 | same-name field available; behavior not qualified |
| `vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nStartTime` | 0 / 0 / 0 | same-name field available; behavior not qualified |
| `vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nTimeout` | 999999999999ULL / 999999999999ULL / 999999999999ULL | same-name field available; behavior not qualified |
| `nCoinbaseMaturity` | 60 / 60 / 60 | BLOCKER: field exists but actual tx input checker ignores it; only 30/240 |
| `powLimit` | uint256S("0x7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff") / uint256S("0x7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff") / uint256S("0x7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff") | same-name field available; behavior not qualified |
| `fPowAllowMinDifficultyBlocks` | true / true / true | same-name field available; behavior not qualified |
| `fPowNoRetargeting` | true / true / true | same-name field available; behavior not qualified |
| `nPowTargetSpacing` | 1 / 1 / 1 | same-name field available; behavior not qualified |
| `nPowTargetTimespan` | 4 * 60 * 60 / 1 / 1 | same-name field available; behavior not qualified |
| `fDigishieldDifficultyCalculation` | false / true / true | same-name field available; behavior not qualified |
| `fPowAllowDigishieldMinDifficultyBlocks` | not explicitly assigned in this constructor / not explicitly assigned in this constructor / not explicitly assigned in this constructor | no same-name field in D21 |
| `fSimplifiedRewards` | true / true / true | same-name field available; behavior not qualified |
| `nMinimumChainWork` | uint256S("0x00") / uint256S("0x00") / uint256S("0x00") | same-name field available; behavior not qualified |
| `defaultAssumeValid` | uint256S("0x00") / uint256S("0x00") / uint256S("0x00") | same-name field available; behavior not qualified |
| `nAuxpowChainId` | 0x003f / 0x003f / 0x003f | same-name field available; behavior not qualified |
| `fStrictChainId` | true / true / true | same-name field available; behavior not qualified |
| `fAllowLegacyBlocks` | true / true / false | same-name field available; behavior not qualified |
| `nHeightEffective` | not explicitly assigned in this constructor / 10 / 20 | same-name field available; behavior not qualified |
| `pLeft` | not explicitly assigned in this constructor / &consensus / not explicitly assigned in this constructor | no same-name field in D21 |
| `pRight` | not explicitly assigned in this constructor / &auxpowConsensus / not explicitly assigned in this constructor | no same-name field in D21 |

## Network source expressions

```cpp
pchMessageStart[0] = 0xfa;
pchMessageStart[1] = 0xbf;
pchMessageStart[2] = 0xb5;
pchMessageStart[3] = 0xda;
nDefaultPort = 18444;
genesis = CreateGenesisBlock(1296688602, 0, 0x207fffff, 1, 88 * COIN);
assert(consensus.hashGenesisBlock == uint256S("0x770975b0f98319520694563de107ff94fd501c0d1c16f3a405868faf36b51c28"));
assert(genesis.hashMerkleRoot == uint256S("0xd22a1ba59a39cbd5904624933efb822c8baa121f97060c4cc9ea2f00a4bc6512"));
vFixedSeeds.clear();
vSeeds.clear();
fMiningRequiresPeers = false;
fRequireStandard = false;
fMineBlocksOnDemand = true;
base58Prefixes[PUBKEY_ADDRESS] = std::vector<unsigned char>(1,111);
base58Prefixes[SCRIPT_ADDRESS] = std::vector<unsigned char>(1,196);
base58Prefixes[SECRET_KEY] =     std::vector<unsigned char>(1,239);
base58Prefixes[EXT_PUBLIC_KEY] = boost::assign::list_of(0x04)(0x35)(0x87)(0xCF).convert_to_container<std::vector<unsigned char> >();
base58Prefixes[EXT_SECRET_KEY] = boost::assign::list_of(0x04)(0x35)(0x83)(0x94).convert_to_container<std::vector<unsigned char> >();
```

## Decisive blocker

R requires60. The actual D21 checker reads only fShortEarlyCoinbase and nCoinbaseMaturitySwitch and selects30 or240; it never reads params.nCoinbaseMaturity. No parameter assignment can produce60. This is a static branch-range proof, not a newly executed validator differential.
