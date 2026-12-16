# eblaGram Desktop for Windows x64

This is an experimental combination of [exDesktop](https://github.com/metawka/exDesktop/tree/aa7e945e5b263b48f14f7ae4b71ee02c7c27a2cf) and [OwpenGram with GRAM](https://github.com/ruze-developer/owpengram-desktop-client/tree/9f8725ce70add58e8bce031347217e987ded87b2). Both derive from Telegram Desktop. Retain the GPLv3 license, attribution, upstream LEGAL files and third-party notices when redistributing. See the [integration sources](https://github.com/ruze-developer/owpengram-desktop-client/tree/feature/eblagram-ci/eblagram) and the [exDesktop component credits](https://github.com/metawka/exDesktop/blob/aa7e945e5b263b48f14f7ae4b71ee02c7c27a2cf/README.en.md).

Extract the whole ZIP to its own directory. Keep python/ beside eblaGram.exe. Use the server selector to choose a network and sign in separately. The test build uses Telegram Desktop's limited test API option. It is unsigned. Use your own API credentials for a distribution build. Do not copy another client's profile. Plugins execute code locally. Only use plugins you trust.

## Build inputs

The GitHub workflow builds the full pinned exDesktop tree including metawka/lib_ui and its original styles, resources, settings and extensions. The Telegram directory in the integration repository is the older OwpenGram reference. Use the following commands in an empty build directory to materialize the actual source tree.

```sh
git clone --branch feature/eblagram-ci https://github.com/ruze-developer/owpengram-desktop-client.git integration
git clone https://github.com/metawka/exDesktop.git desktop
git -C desktop checkout --detach aa7e945e5b263b48f14f7ae4b71ee02c7c27a2cf
git -C desktop apply ../integration/eblagram/eblagram.patch
git -C desktop submodule update --init --recursive
```

See .github/workflows/eblagram-windows.yml in integration for the build recipes and Python packaging. The previous OwpenGram workflow remains separate.

## Proxy routing

The built-in TgWsProxy applies only to Telegram accounts. A single-DC or multi-DC self-hosted account connects directly when that bridge is selected. Manual proxies keep their normal behavior. Changing the built-in bridge alone does not restart a direct self-hosted session.

## Integration checks

* Verify login on each network, server selection after restart, deep links, dialogs, forum topics and per-account switching. Layer 236 remains the Telegram schema. The layer 233 adapter supports legacy constructors and basic join and forum requests. Newer features require corresponding server support. compat_test.cpp exercises the generated dialog and draft readers.
* Open GORAM on a server returning an empty public key and gram:<own ID> or goram:<own ID>. Both prefixes and bare IDs work for transfers. The server protocol still uses GRAM/1. In a private chat, choose Send GORAM from the attachment menu, chat menu or profile. Confirm the locked recipient and amount. After a successful transfer, optionally send a regular chat message with the amount only. A message is not proof of payment. Check the wallet history. Check the address and balance. Receive opens the copy menu for receiving an internal transfer. No fiat or blockchain funding is provided. Comments are stored unencrypted. Review the recipient and amount before confirming. Retry an uncertain transfer in the same form to reuse the transfer ID.
* Verify the standard wallet on other networks, themes, custom icons, streamer mode, channel feed and the Python runtime. These are manual integration tests. Inclusion of upstream source does not establish feature parity.

[Матрица функций и границы проверок](FEATURES.ru.md). The internal wallet's Receive button opens the address menu. On Linux with GCC 14, Python 3, pkg-config and Qt 6 Core development files, run the offline checks from integration after applying the patch and initializing submodules:

```sh
bash eblagram/test-linux.sh ../desktop
```
