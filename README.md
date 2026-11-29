# Pepecoin MWEB (preview)

MimbleWimble Extension Blocks (MWEB) for Pepecoin: confidential amounts and non-interactive private payments, as an extension block next to the normal chain. This repository is a public preview of work in progress. It is **not** a release and must not be run on Pepecoin mainnet.

Author: **Pan0ramix**. Commits and tags are signed with GPG key `C1B73B4D068333A8999A34181B2A47290B296587`.

## What is here

- **Base:** Dogecoin Core 1.21 (Bitcoin Core 0.21), with Pepecoin's chain rules: scrypt proof of work, AuxPoW merge mining (chain ID 63), DigiShield difficulty and Pepecoin's reward and maturity rules.
- **MWEB consensus and wallet:** ported from Litecoin Core 0.21.5.8 (MIT licence). This covers the extension block, peg-in, peg-out, the HogEx transaction, MWEB addresses, wallet scanning and spending, P2P relay and mining templates. Where the port departs from Litecoin, the code says so in a comment that starts with "Deviation from Litecoin".
- **Networks:**
  - `-chain=pepetest` is a public MWEB test network with its own genesis. MWEB activates at block 40.
  - `-pepereg` is a localhost-only regression test chain (MWEB at block 1600).
  - Mainnet has no MWEB activation height.

## Status

- Unit tests and wallet and functional MWEB tests pass on clean builds.
- Real pool software has been tested on local test chains: the YIIMP stratum (merge mining) and NOMP (direct mining). The tests passed MWEB activation with upgraded nodes and Pepecoin v1.1.0 nodes on the same chain.
- Merge mining needs no change to pool software: the node builds the whole block. A pool that builds blocks itself from `getblocktemplate` must append the template's `mweb` field.
- The first MWEB block needs at least one peg-in transaction.
- **Next:** testing on the public `pepetest` network with community miners and pools, then review by the Pepecoin community.

## pepetest

| Item | Value |
| --- | --- |
| Option | `-chain=pepetest` |
| Genesis | `1d32857b35bff1b4f3c515f613ef4de543486b8a6fb89ea8c9393c9fb5e3b240` |
| P2P / RPC port | 44884 / 44885 |
| MWEB activation | block 40 |
| MWEB address prefix | `tpepmweb1` |
| Block target, coinbase maturity | 60 s, 30 blocks |

While the chain is young, start the node with `-maxtipage=100000000`, or it reports "downloading blocks" and refuses `getauxblock`.

## Building

The build is the same as Dogecoin Core 1.21 (see `doc/build-*.md`), plus two MWEB steps. It needs fmt 7.1.3, and the MWEB library is built first:

```bash
./autogen.sh
./configure --without-gui --enable-wallet --with-incompatible-bdb CPPFLAGS=-I<fmt>/include LDFLAGS=-L<fmt>/lib
make -C src mweb-phase1 MWEB_PREFIX=<fmt prefix>
make -C src dogecoind dogecoin-cli MWEB_PREFIX=<fmt prefix>
```

## Credits and licence

MIT licence (see `COPYING`).
- The MWEB design and the `libmw` code come from the Litecoin Project (David Burkett and contributors).
- The base is Bitcoin Core and Dogecoin Core.
- The chain rules are Pepecoin's.
