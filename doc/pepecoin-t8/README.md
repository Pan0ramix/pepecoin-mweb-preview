# T8 blocked: regtest validation precondition

Review21 requires R as RPC contract and forbids consensus changes in T8.
The existing D21 laboratory only enables fValidateAuxpow in pepelab, not
regtest. An actual offline RPC experiment against unchanged native binaries
accepted a valid AuxPoW control in both R and D21. A second block had valid
child and parent scrypt work but an invalid merged-mining commitment:
R submitblock returned high-hash, height31 unchanged; D21 returned null,
height32. comparison.json fails, without normalising this difference away.

Source: consensus/params.h:112 defaultfalse; chainparams.cpp:191 enabled only
in CPepeLabParams; validation.cpp:3370 selects child PoW otherwise.
This does not invalidate the qualified pepelab historical replay, and does
not show a new Pepecoin mainnet issue. It prevents qualifying an R-equivalent
RPC through this regtest without an additional reviewed test-network seam.

No production source changed in this commit. Do not call T8 implemented.
An unbuilt RPC candidate was withdrawn from the working source and retained
as modernization/inputs/review-27-t8-unbuilt-candidate.patch in the workspace
repository, solely for review. It is not tested or approved for application.

Reproducer/tooling in the workspace: modernization/t8_regtest_guard.py,
t8_probe.py, t8_compare_precondition.py; guarded receipts review-27-regtest-guard-3
and review-27-regtest-precondition-2. First fixture failure is preserved too.
See modernization/reviews/astra-response-27.md for the R contract observations,
full provenance, limits, and requested next decision. No MWEB or item8 work.
