<p align="center">
  <img src="media/readme/eblaGram_splash.png" alt="eblaGram" width="440">
</p>

# 💻 eblaGram for Desktop

**One familiar app. Any server you trust.**

eblaGram for Desktop is a multi-server messenger built on a fast, familiar
experience. Use the official network, your own private server, or any community
node — each account independent, all in one app. Private by design, comfortable
to use, and free from lock-in.
Additionally, eblaGram features [exDesktop](https://github.com/metawka/exDesktop) functions.

> 🪟🐧 **Available now for Windows** — grab a build from the
> [Releases](https://github.com/ruze-developer/owpengram-desktop-client/releases)
> tab. The web client is live at https://web.lozhka.fun https://web.telegram.org/k;
> macOS and Linux is planned.

> 🔗 Built on **MTProto API layer 233**, on top of Telegram Desktop `v7.4.1`.

<p align="center">
  <img src="media/readme/desktop_hero.png" alt="eblaGram Desktop — chats" width="880">
</p>

---

## 📥 Download

Builds live in the
[Releases](https://github.com/ruze-developer/owpenGram-desktop-client/releases) tab.

| Platform | File | What it is |
|---|---|---|
| 🪟 Windows | `eblaGram.exe` | **The client itself, no installer** — put it in a folder of its own and run it. Windows 10/11 x64, built against Qt 6 like the official Windows client. |

`tg://` and `owpg://` links work in both cases — the app registers itself as
their handler on first launch, no install step involved. What the `.deb` adds is
the desktop integration around that: an entry in the application menu with the
right name and icons, `eblaGram` on your `PATH`, D-Bus activation, and a fixed
install path, so the link handler doesn't break the day you move the binary
somewhere else.
## 🔄 Updates

The client updates itself from the project's GitHub releases: it compares the
release tag (`O10` → build 10; minor releases such as `O10.1` count as 10.1,
between `O10` and `O11`) with the number it was built with, downloads the
file for your platform, verifies its size and SHA-256, and offers the usual
"Restart and update" button in Advanced settings. Details and the reasoning
are in [docs/updates.md](docs/updates.md). A build made with release number
`0` is a local dev build and never updates itself.

## 🚀 Try it without setting up anything

We run a **public eblaGram server**, and it is already built into this client —
no address to type, no key to paste, no Docker. Install the app, and on the
server-selection screen at login pick **eblaGram** instead of Telegram, then
sign in as usual.

That account sits alongside your Telegram one, so you can try the project
without leaving anything behind. When you want your own server later, you add
it in the same app and keep both.

## ✨ Why you'll like it

- 🌐 **Multi-server** — add accounts on different servers and switch between them freely.
- 🏠 **Bring your own server** — connect to a server you host and fully control.
- 🔎 **Adding one takes an address** — type `host:port`, the client fetches the server's key, DC and identity itself.
- 🧠 **Familiar & comfortable** — the experience you already know, no learning curve.
- 🔒 **Private** — talk on infrastructure you trust, away from the cloud.
- 🛡️ **Censorship-resistant** — your own server stays reachable when others are blocked.
- 🆓 **Open source** — read it, audit it, build it yourself.

## 🌐 How multi-server works

Every account is tied to a server, and you choose that server when you sign in.
eblaGram comes with ready-to-use options:

- **Telegram** — the official network (use your normal Telegram account)
- **eblaGram** — our public server, live and ready to use, already in the list
- **Custom** — any server you or your community runs

Add several accounts on different servers and they stay cleanly separated —
different identities, different data, one app. Separation is real, not cosmetic:
each account's cached peers, files and ids are scoped to the server they came
from, so two servers that happen to hand out the same numeric id never bleed
into each other. Official Telegram accounts still count against Telegram's own
limit (3, or 6 with Premium); self-hosted ones aren't subject to that — the only
ceiling is the app's own **50 accounts in total**, across every server combined.

Remove a server and every account on it goes with it — no orphaned logins left
behind pointing at a host that no longer exists.

<p align="center">
  <img src="media/readme/desktop_multiserver.png" alt="Server selection and accounts grouped by server" width="880">
</p>

## 🔌 Connect your own server

On the **server selection screen** (shown when you log in or add a new account),
click **➕ Add server** and type the address — `chat.example.com:2398`, or
`48.102.206.129:2398`. That is the only field you have to fill in.

The client then asks the server who it is (`/eblaGram/server-info` on that same
port) and fills in the rest by itself: RSA public key, data-centre id, and the
name, description and icon the server's operator set. Rename it or swap the icon
if you like — those are yours to edit. Save, pick the server, log in as usual.

Everything it fetched is still editable under **Advanced** — server type, DC id,
RSA key — for a server that doesn't answer that endpoint, or when you want to
pin the key yourself.

> Only `host:port` is ever taken from a link or typed in. The identity a server
> claims is fetched from that address directly, so nobody can hand you a link
> that misrepresents whose server you're about to trust.

Operators can hand out a ready-made **`owpg://addserver?host=...&port=...`**
link: opening it pops the Add server box pre-filled with the address. By design
it carries nothing else — no key, name or DC.

Server name, description and icon refresh on their own whenever a server list is
shown, so a rebrand on the operator's side appears without you re-adding
anything. Only those cosmetics — host, port, key and DC id are never touched
after you've saved them.

Don't have a server yet? Spin one up in one command:
👉 [owpengram-server](https://github.com/OwpenGram/OwpenGram-server)

## 📦 Part of the eblaGram project

- 🚀 [Server](https://github.com/OwpenGram/OwpenGram-server)
- 🤖 [Android client] We don’t have one, but we’re planning on it.
- 🌐 [Web client](https://github.com/owpengram/owpengram-web-client)
- 🎁 [Gift packs](https://github.com/owpengram/owpengram-giftpacks)
- 🏢 [GitHub organization](https://github.com/owpengram)

## 💬 Community

- 📢 Channel: [@eblaGram](https://t.me/eblaGram)

## 📄 License

Based on [Telegram Desktop](https://github.com/telegramdesktop/tdesktop) and [exDesktop](https://github.com/metawka/exDesktop) —
**GPLv3 with the OpenSSL exception** ([LICENSE](LICENSE)).

### Third-party

* Qt 6 ([LGPL](http://doc.qt.io/qt-6/lgpl.html)) and Qt 5.15 ([LGPL](http://doc.qt.io/qt-5/lgpl.html)) slightly patched
* OpenSSL 3.2.1 ([Apache License 2.0](https://openssl-library.org/source/license/apache-license-2.0.txt))
* WebRTC ([New BSD License](https://github.com/desktop-app/tg_owt/blob/master/LICENSE))
* zlib ([zlib License](http://www.zlib.net/zlib_license.html))
* LZMA SDK 9.20 ([public domain](http://www.7-zip.org/sdk.html))
* liblzma ([public domain](http://tukaani.org/xz/))
* Google Breakpad ([License](https://chromium.googlesource.com/breakpad/breakpad/+/master/LICENSE))
* Google Crashpad ([Apache License 2.0](https://chromium.googlesource.com/crashpad/crashpad/+/master/LICENSE))
* GYP ([BSD License](https://github.com/bnoordhuis/gyp/blob/master/LICENSE))
* Ninja ([Apache License 2.0](https://github.com/ninja-build/ninja/blob/master/COPYING))
* OpenAL Soft ([LGPL](https://github.com/kcat/openal-soft/blob/master/COPYING))
* Opus codec ([BSD License](http://www.opus-codec.org/license/))
* FFmpeg ([LGPL](https://www.ffmpeg.org/legal.html))
* Guideline Support Library ([MIT License](https://github.com/Microsoft/GSL/blob/master/LICENSE))
* Range-v3 ([Boost License](https://github.com/ericniebler/range-v3/blob/master/LICENSE.txt))
* Open Sans font ([Apache License 2.0](http://www.apache.org/licenses/LICENSE-2.0.html))
* Vazirmatn font ([SIL Open Font License 1.1](https://github.com/rastikerdar/vazirmatn/blob/master/OFL.txt))
* Emoji alpha codes ([MIT License](https://github.com/emojione/emojione/blob/master/extras/alpha-codes/LICENSE.md))
* xxHash ([BSD License](https://github.com/Cyan4973/xxHash/blob/dev/LICENSE))
* QR Code generator ([MIT License](https://github.com/nayuki/QR-Code-generator#license))
* CMake ([New BSD License](https://github.com/Kitware/CMake/blob/master/Copyright.txt))
* Hunspell ([LGPL](https://github.com/hunspell/hunspell/blob/master/COPYING.LESSER))
* Ada ([Apache License 2.0](https://github.com/ada-url/ada/blob/main/LICENSE-APACHE))
* zxcvbn-c ([MIT License](https://github.com/tsyrogit/zxcvbn-c/blob/master/LICENSE.txt))
* twidget ([BSD 3-Clause License](https://github.com/TelegramMessenger/twidget/blob/main/LICENSE))
* litehtml ([BSD 3-Clause License](https://github.com/litehtml/litehtml/blob/master/LICENSE))
* Gumbo ([Apache License 2.0](https://github.com/google/gumbo-parser/blob/master/COPYING))
* QuickJS-ng ([MIT License](https://github.com/quickjs-ng/quickjs/blob/master/LICENSE))
* FrequencyWords by Hermit Dave ([Creative Commons Attribution-ShareAlike 4.0](https://creativecommons.org/licenses/by-sa/4.0/))
* [exDesktop](https://github.com/metawka/exDesktop)
* [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)

---

⭐ If eblaGram is useful to you, a star on GitHub helps a lot.
