<p align="center">
  <img src="media/readme/eblaGram.png" width="124" height="124" alt="eblaGram">
</p>
<h1 align="center">eblaGram Desktop</h1>
<p align="center">Telegram, GoGram и собственные серверы OwpenGram в одном клиенте для Windows x64.</p>
<p align="center">
  <a href="https://github.com/ruze-developer/owpengram-desktop-client/actions/runs/50055366736/artifacts/17131959448"><strong>Скачать установщик</strong></a> ·
  <a href="https://github.com/ruze-developer/owpengram-desktop-client/actions/runs/50055366736/artifacts/17133177080">Портативная версия</a> ·
  <a href="https://gragment-gogram.tealhorse4096.chatgpt.site">Gragment</a>
</p>

## Первый запуск

1. Скачайте архив для Windows x64. Для загрузки из GitHub Actions войдите в GitHub.
2. Распакуйте архив. Запустите `eblaGram-Setup-x64.exe` или, для портативной версии, `eblaGram.exe`. Оставьте папку `python` рядом с клиентом.
3. Выберите сеть перед входом. Для своего сервера укажите адрес и порт, полученные у администратора. У каждой сети отдельная сессия.

Ссылки сверху ведут на [сборку №7](https://github.com/ruze-developer/owpengram-desktop-client/actions/runs/50055366736). GitHub хранит её файлы 14 дней. Позже проверьте [последние сборки](https://github.com/ruze-developer/owpengram-desktop-client/actions/workflows/eblagram-windows.yml) или [релизы](https://github.com/ruze-developer/owpengram-desktop-client/releases). Тестовые сборки не подписаны.

## Что умеет клиент

- **Несколько сетей.** Переключайтесь между аккаунтами Telegram и OwpenGram. Ссылки `owpg://` открывают объекты соответствующего сервера.
- **Настройки exDesktop.** Персонализируйте интерфейс и поведение клиента. Плагины выполняют код на компьютере, поэтому устанавливайте их только из доверенных источников.
- **GORAM.** На совместимых серверах откройте кошелёк или отправьте GORAM в личном чате. Проверьте получателя и сумму перед подтверждением. Результат перевода виден в истории кошелька. Комментарии хранятся на сервере открытым текстом.
- **Вход через GoGram.** Когда сайт запрашивает подтверждение, сверьте название сайта и выберите эмодзи с экрана входа.

## <img src="media/readme/Gragment.svg" width="26" alt=""> Gragment

[Открыть Gragment](https://gragment-gogram.tealhorse4096.chatgpt.site) · [GoGram Web](https://web.lozhka.fun)

Найдите профиль по `@username` и откройте его в eblaGram. Для размещения предложения нужен работающий сервер входа GoGram. Предложение о продаже само по себе не передаёт права на имя. Автоматические расчёты и обмен звёзд на GORAM пока не подключены.

## Сборка из исходников

Windows-сборка использует закреплённую версию [exDesktop](https://github.com/metawka/exDesktop/tree/aa7e945e5b263b48f14f7ae4b71ee02c7c27a2cf) и патч из ветки [feature/eblagram-ci](https://github.com/ruze-developer/owpengram-desktop-client/tree/feature/eblagram-ci). Чтобы получить дерево исходников, выполните в пустой папке

```sh
git clone --branch feature/eblagram-ci --single-branch https://github.com/ruze-developer/owpengram-desktop-client.git integration
git clone https://github.com/metawka/exDesktop.git desktop
git -C desktop checkout --detach aa7e945e5b263b48f14f7ae4b71ee02c7c27a2cf
git -C desktop apply --check ../integration/eblagram/eblagram.patch
git -C desktop apply ../integration/eblagram/eblagram.patch
git -C desktop submodule update --init --recursive
```

[Инструкция для разработчиков](https://github.com/ruze-developer/owpengram-desktop-client/blob/feature/eblagram-ci/eblagram/README.md) · [Этапы сборки Windows](https://github.com/ruze-developer/owpengram-desktop-client/blob/feature/eblagram-ci/.github/workflows/eblagram-windows.yml) · [Совместимость функций](https://github.com/ruze-developer/owpengram-desktop-client/blob/feature/eblagram-ci/eblagram/FEATURES.ru.md)

eblaGram объединяет разработки [OwpenGram](https://github.com/owpengram), exDesktop и Telegram Desktop. При распространении сохраняйте лицензию, файлы LEGAL и уведомления об авторах.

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

