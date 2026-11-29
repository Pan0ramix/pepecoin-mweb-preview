# Declared integration-test adaptation (review 36)

Only the test target consumes this directory. Production parameters and all
vendor files remain unchanged. Apply block-validator.patch with fuzz=0 to a
copy of L's Test_BlockValidator.cpp. pegin_helper.h has the literal L function
body; params_contract.cpp replaces Litecoin's table test for this laboratory.
Run the eight unchanged Kernel/Output cases by explicit case selection, the
nine generated BlockValidator cases and the new contract. Never report them
as 18 literal cases. Assertion counts must match L for each adapted case.

This patch only changes the two local activation assignments, initializes the
first case's local feature schedule, and includes the test-only helper. It
changes no assertion. Test-generation hashes are in provenance.json.

Review37 also authorizes local ancestors and the explicit disk serialization
flag. Every patch line is categorized in patch-line-categories.json. Assertions,
expected results and test values remain unchanged.
