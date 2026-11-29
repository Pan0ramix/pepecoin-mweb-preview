# Phase 1 boundary (review26)

Explicit archive target, isolated from the daemon and its consensus secp256k1.
The 341 imported libmw/secp256k1-zkp files stay byte-identical to L
(ec1b6489a900d09cf5991e220dce089c77a232a2). No wallet stub or private serializer.
The additive serialize.h seam preserves the original deserialize/stream
constructor for all preexisting shared_ptr types, including CTransaction;
only RangeProof and mw::Header opt into the L object-read path.

Use the guarded native executor, nice15, jobs<=4. Configure D21 first, then
`make -C src mweb-phase1 MWEB_PREFIX=<native prefix> MWEB_JOBS=<guard jobs>`.
The archive includes all 37 authorized .cpp files; wallet/Keychain.cpp remains
literal but is deferred to T7. No other libmw/src .cpp calls Keychain.
C++14 matches L. Generated zkp config is preincluded so the stale vendored
root config cannot shadow it. Zkp symbols use pepemw_secp256k1_*; the daemon's
original secp library is not replaced, and the daemon never links this archive.

Optional executable: `make -C src test/test_libmw_phase1`. It includes the
59 unchanged L cases in 30 files and two additional serialization-seam cases.
Test_Kernel (7), Test_Output (2), Test_BlockValidator (9) are deferred as whole
files to Phase3; Test_Keychain (1) to T7. All 78 remain the final gate. Any
additional test dependency must stop qualification, not cause more exclusions.
The five vector families must link the full 37-source archive, not the old
16-source diagnostic subset. Deterministic RNG stubs exist only in vectors.cpp.

Exact case list, results, provenance and blockers live on main in
modernization/evidence/review-32 and modernization/reviews/astra-response-32.md.
This boundary and a successful archive build alone do not claim qualification.
No Phase2, activation, wallet port or public-network connection is authorized.

Review27 supersedes the previous dependency stop. Only the optional test target
preincludes the literal BlindingFactor and PublicKey headers. Clean pin
b8bdb260093cfcfb115517925b093becff0d66ee passed all59 literal cases (9133 checks)
and the two additional serialization cases on D21 and L. L's separate harness
omits only D21-specific trait/legacy-probe assertions. No imported tests edited.
Five fixed vectors now pass against the full37-source archive, byte-identical
to L and repeatable. Clean PoW/AuxPoW, crossfeed1506,22 block vectors and43000
replay/restart passed. See main's astra-response-33.md and evidence/review-33.
Phase1 is ready for acceptance; Phase2 is not started. All78 remain the final
gate (18 Phase3 and1 T7 pending). This is not node MWEB activation approval.
