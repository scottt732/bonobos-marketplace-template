# My BonobOS marketplace

Apps for devices with [BonobOS](https://github.com/scottt732/bonobos).

| App | |
|---|---|
| Hello | Counts turns of the dial |

## Make it yours

1. Press **Use this template** on GitHub. The new repository can be public or private.
2. Pick a name people see on their device, in [`store.json`](store.json).
3. Install [uv](https://docs.astral.sh/uv/getting-started/installation) and make your signing key:

       ./store key

   It stays out of Git. **Keep a copy somewhere safe**: devices refuse updates signed with another key. Whoever has it can
   make apps that your devices run. The command also shows the code of the key, which devices show before they allow your
   store. Put it here in the README, so that people can compare.
4. Give the key to the workflow that publishes:

       gh secret set APP_SIGNING_KEY < app_signing_key.pem

5. In the repository's settings, under Actions > General, turn on **Allow GitHub Actions to create and approve pull
   requests**.

## Write an app

Copy `apps/hello` to `apps/<id>`, and change `app.json`, `icon.png` (112 x 112 pixels) and the code. An id is lowercase
letters, digits and hyphens, and never changes. Add the app to `release-please-config.json` and
`.release-please-manifest.json`.

The comments in `bonobos.h` of the SDK say what apps can use, besides [LVGL 9](https://docs.lvgl.io). See
[how apps work](https://github.com/scottt732/bonobos/blob/main/docs/apps.md).

    ./store check               look for mistakes in the files around the code
    ./store test                run the tests of the apps
    ./store build               build and sign
    ./store install hello       build, and send to your device

The first build downloads a compiler of about 400 MB. You don't need ESP-IDF. On macOS or Linux only.

To install from a computer, allow it on the device once: open Settings > Update there, and run
`./store pair <address of the device>`. The device also asks before it accepts apps of a new store.

## Publish

Start commits with `fix:`, `feat:` or `feat!:`. A pull request then appears that raises the versions of the apps that
changed. Merging it builds and signs the apps, makes releases, and puts what devices download on the branch `store`. For the
first time, start the workflow **Publish** by hand.

## License

Add one for your apps. This template is in the public domain ([CC0](https://creativecommons.org/publicdomain/zero/1.0/)).
