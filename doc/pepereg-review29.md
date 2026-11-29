# pepereg, review29

Additive explicit loopback-only network. R regtest genesis, prefixes, magic,
chain ID63 and eras10/20. Coinbase maturity60 via the separately committed
helper. Existing network constructors and protected consensus sources unchanged.

Native qualification: review-29-crossfeed-3, height1506; equal tip and logical
UTXO; depth59 rejected/depth60 accepted; reorg removal and resubmission; CSV NOP
spend accepted; unexpected witness and incorrect AuxPoW commitment rejected;
real localhost peer and blocks synchronized in both directions. Full receipts
and generated runtime table live in the private workspace main branch.

This does not qualify all consensus inputs, wallet integration or T8 RPCs.
The historical full replay D qualified 01a7dbe9d, not this binary. Existing
mempool small-transaction and RPC maximum-feerate policies differ from R;
fixtures use a common admissible size/fee without changing those policies.
