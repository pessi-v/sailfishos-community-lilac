# AirDrop source (`owly`, `owly-ask`, `owly-airdrop-share`)

AirDrop in this image is provided by three packages, all under the MIT licence ([`LICENSE`](LICENSE), from the upstream project):

- `owly`: [owly](https://github.com/t4t5/owly), an implementation of Apple Wireless Direct Link (AWDL) and AirDrop, at upstream commit
  `21171d8`, plus [`owly-lilac-backend.patch`](owly-lilac-backend.patch): a radio backend for the lilac's Wi-Fi chip (it uses the
  `qcacld-3.0` module parameters described in [`../kernel/README.md`](../kernel/README.md)), a session agent that accepts and sends files, and
  the Sailfish OS service files. It installs the system service `owlyd`, the command-line tool and user agent `owly`, and the AirDrop switch
  in the top menu.
- `owly-ask` ([`sailfish/owly-ask/`](sailfish/owly-ask/)): the system dialog that asks whether an incoming file is accepted.
- `owly-airdrop-share` ([`sailfish/airdrop-share/`](sailfish/airdrop-share/)): the "AirDrop" entry in the Share menu (a
  `nemo-transferengine` sharing and transfer plugin).

[`sailfish/owly-rpm/`](sailfish/owly-rpm/) and [`sailfish/ui/`](sailfish/ui/) hold the packaging of `owly`: the RPM spec, the user agent
unit, its D-Bus activation file and the top-menu switch.

## Rebuild

```
git clone https://github.com/t4t5/owly && cd owly
git checkout 21171d8 && git apply /path/to/owly-lilac-backend.patch

# aarch64, glibc 2.28 or newer (Rust 1.91.0 and cargo-zigbuild were used)
cargo zigbuild --release --target aarch64-unknown-linux-gnu.2.28 -p owlyd -p owly-cli
```

The two binaries (`target/aarch64-unknown-linux-gnu/release/owlyd` and `owly`) and the service files named in
[`sailfish/owly-rpm/rpm/owly.spec`](sailfish/owly-rpm/rpm/owly.spec) are placed in `sailfish/owly-rpm/payload/`, and the three packages are
built with `mb2 build` in a Sailfish SDK target for the device (`owly-ask` and `owly-airdrop-share` are built from source by their specs).
