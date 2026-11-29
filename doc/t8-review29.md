# T8 native qualification, review29

R 4fb5a0cd is the contract. The three AuxPoW RPCs use value-owned cached blocks,
legacy payouts and R's validation/error order. Submission copies the cached
block before proof parsing and validation; return value follows ProcessNewBlock
or BIP22 as appropriate. Wallet key retention follows acceptance separately.

Native differential receipt in private workspace main:
`modernization/evidence/review-29-t8-2/status.json`. It covers no-wallet, legacy
wallet, Namecoin target key, cache renewal after mempool+61 seconds, two payouts,
tip/reorg invalidation, malformed and invalid/valid proofs, duplicate submission,
and mixed concurrent create/invalid-proof submit at a stable tip. Wallet maturity
is checked at60/61 confirmations. This is not every possible race or wallet mode.

R and D21 differ in existing GBT metadata (coinbaseaux flags, CSV advertisement,
optional default witness commitment) and the project name in its -9 message.
These are explicit limitations, not changes to consensus or claims of full GBT
JSON equivalence. Real-pool compatibility is not qualified.

The final wallet-enabled native binary passed19 PoW/AuxPoW cases(224046
assertions),6 txvalidation cases(2821 assertions), and the offline pepelab replay
through43000 with restart and the same UTXO result as the prior43000 receipt.
The complete historical D replay qualified01a7dbe9d, not this binary.

Actual GBT templates from R and D21 were additionally materialized, scrypt-mined,
accepted by proposal/submit and cross-synchronized through height32. See
review-29-gbt-mining/status.json; metadata differences remain explicit.
