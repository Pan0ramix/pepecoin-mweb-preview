# Supply accounting fixtures (Phase 4 in progress)

`SupplyLimits` uses five normalized cases with M=the linked MAX_MONEY:
M-1+1, M-1+2, M+0, M-1+2-pegout1-fee1, and a small HogEx reserve
creation (10000+1000 ->11001). Each layer is invoked independently so the
canonical checker cannot mask a missing internal rule. D21 uses the same
HogEx marker projection as its active CheckBlock caller, leaving the canonical
CheckTransaction implementation unchanged. Local test-only activation differs
by profile; no network parameters or assertions are relaxed.

These are internal accounting fixtures, not backed UTXO issuance or real-chain
proofs. The full functional funding/boundary test remains pending. Integers are
CAmount within range and wide Python integers for issuance accounting; no
float is used for satoshi amounts.

`SupplyInt64` deliberately supplies invalid previous index metadata at
INT64_MAX. It is not reachable through the existing valid MAX_MONEY-limited
chain. Instrumenting the actual mweb_node.cpp with UBSan found an unchecked
addition in both L and D21. D21 now calls existing TrySafeAdd before the same
MoneyRange check, retaining the same rejection reason and valid-state rules.
This is a defensive prototype-node deviation, not a libmw deviation or a new
supply-cap decision. The reference L is unchanged.

Runners in modernization/: review44_internal.py, review44_ubsan_node.py,
review44_ubsan_fixed.py, review44_supply_mutants.py. All use native guard and
single heavy-worker lock; each run has a fresh evidence/data namespace.
Mutants stay in temporary copies: remove accumulated range, remove checked-add,
or disable both Node equations implementing HogEx conservation. A compiled
control and exact failed cases are retained. The first malformed HogEx mutant
failed compilation, not validation, and was preserved before fixing its generator.
