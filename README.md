# Sailfish OS for the Sony Xperia XZ1 Compact (lilac, G8441): community image


A community port of Sailfish OS 5.2.0.23 for the **Sony Xperia XZ1 Compact, model G8441**, installed to internal storage in the
Sailfish X layout (LVM user data, factory reset, modular boot image). It is not affiliated with or endorsed by Jolla or Sony and comes
with no warranty. **Flashing erases everything on the phone.** Back up first.

This repository holds the flashing scripts and this guide. The images are attached to the
[release](https://github.com/pessi-v/sailfishos-community-lilac/releases) (they are too large for git). Sony's proprietary binaries are not included; you download them from Sony
and the included script prepares them (step 3).

## What you need

- A **Sony Xperia XZ1 Compact, model G8441**. The Docomo model SO-02K has been reported to work with the changes described in
  [The Docomo model SO-02K](#the-docomo-model-so-02k). No other model is supported.
  The G8441 was made with two different displays; both work from release 1.6 on (with earlier releases the screen of the second one does not work).
- A computer with `fastboot` (Linux: `android-tools-fastboot`; macOS: `brew install --cask android-platform-tools`), `python3`,
  `unzip`, `gunzip`, and `e2fsprogs` 1.43 or newer (Linux: usually installed; macOS: `brew install e2fsprogs`).
  Windows is untested (the scripts are bash).
- A USB cable that works with the phone (a bad cable is the most common reason the phone is not seen in fastboot mode).
- About 12 GB of free disk space while preparing.

You do **not** need `adb` or Android developer tools on the computer; everything is done with `fastboot`.

## Step 1: Unlock the bootloader (once)

`flash.sh` refuses to run on a locked phone, so this is required. Sony officially supports it for this model.
**Unlocking erases the phone and permanently deletes Sony's DRM keys** (stored in the TA partition; stock Android
features that depend on them stop working). It cannot be undone. Sony's page is authoritative and may
change; follow it: <https://developer.sony.com/develop/open-devices/get-started/unlock-bootloader/>. In short:

1. On the phone's dialer, enter `*#*#7378423#*#*` > _Service info_ > _Configuration_. It must say **Bootloader unlock allowed: Yes**.
   If it says No, this phone cannot be unlocked and this port cannot be installed on it.
2. Settings > About phone: tap _Build number_ seven times. Settings > Developer options: switch **OEM unlocking** on
   (this needs an internet connection).
3. Get the phone's IMEI (`*#06#`), request the unlock key on Sony's page, and receive it by e-mail.
4. Power the phone off, wait 15 seconds, plug in the USB cable, then hold **Volume Up** + Power button until the device vibrates and a blue LED turns on.
   The **blue LED** means the device is in fastboot mode.
   Then run the command Sony shows, which has the form `fastboot oem unlock 0x<your key>`.

If you already unlocked the phone, check with `fastboot getvar unlocked` (answer `yes`). `flash.sh` checks it again before it writes anything.

## Step 2: Put Sony's stock firmware 47.2.A.11.234 on the phone

The port uses the phone's own stock `vendor`, `bluetooth` and modem partitions at every boot, and this package does not
touch them. They must come from Sony stock Android 9, **build 47.2.A.11.234** (G8441, any region). Check in Settings > About phone > Build number.
If the phone already runs this build, go to step 3. Other builds are untested.

Otherwise the firmware is flashed with [newflasher](https://github.com/munjeni/newflasher):

1. Get the 47.2.A.11.234 firmware for G8441, either with XperiFirm (a folder of `.sin` files) or as an `.ftf` file.
   An `.ftf` is an ordinary zip archive: unzip it. newflasher cannot read the `.ftf` itself.
2. Make a new, empty folder and put the `newflasher` program in it, plus **only these 13 files** from the firmware:
   `system.sin`, `vendor.sin`, `oem.sin`, `kernel.sin`, `fotakernel.sin`, `modem.sin`, `adspso.sin`, `bluetooth.sin`,
   `amss_fs_1.sin`, `amss_fs_2.sin`, `amss_fsg.sin`, `cache.sin`, `userdata.sin`.
   (A file name may carry a suffix such as `system_X-FLASH-ALL-….sin`; that is the same image.)
   newflasher flashes every `.sin` and `.ta` file it finds in its folder, so leave everything else out:
   no `.ta` files (they overwrite the TA partition), no `persist` or `elabel`, no `boot` or `partition` folders, no `.xml` files.
3. Power the phone off, wait 15 seconds, hold **Volume Down** and plug in the USB cable. A **green LED** means flash mode.
4. Run `newflasher` in that folder (on Linux it may need `sudo`). These messages are normal and are not errors:
   - `cannot open /dev/bus/usb/… for writing` (Linux: other USB devices on the computer are skipped);
   - `update.xml not exist in current folder!` (no `update.xml` is needed; user data is erased).

   newflasher then asks for the reboot mode at the end (`p` powers off) and offers an optional trim area (TA) backup
   (`y` saves a copy to the computer, `n` skips it). Each image is erased and flashed; `system` takes a few minutes.
5. If newflasher stops with a timeout, unplug the cable, enter flash mode again (step 3 of this list) and rerun it:
   one flash-mode session cannot be used twice. Do not pipe its output into `head` or `less`, which can stop it mid-flash.
6. Insert the SIM card and power on. Stock Android's first boot takes several minutes. Complete the setup wizard
   and check that mobile data works. Android may say that the phone will be restarted to optimise its settings for the network:
   this restart should be allowed before the next step. Stock Android writes the modem's settings on this first
   boot, so it should not be skipped. Then power off and continue with step 3.

## Step 3: Build the Sony `oem` image

Download the two software-binary packages for Yoshino from
<https://developer.sony.com/develop/open-devices/downloads/software-binaries/> (accept Sony's licence):

- `SW_binaries_for_Xperia_Android_11_4.14_v9a_yoshino`
- `SW_binaries_for_Xperia_Android_11_4.14_v8a_yoshino`

Clone or download this repository, put both `.zip` files next to `merge-oem.sh`, and run:

```
./merge-oem.sh
```

It writes `SW_binaries_merged_yoshino.img` (v9a plus 58 files that v9a dropped but the modem stack still needs from v8a)
and checks the result. It never changes your downloads and needs no root.

## Step 4: Download the images

From the [release page](https://github.com/pessi-v/sailfishos-community-lilac/releases) download these three files into the same folder as `flash.sh`:

- `hybris-boot.img`
- `fimage.img001`
- `sailfish.img001.gz`, then unpack it: `gunzip sailfish.img001.gz`

`md5.lst` (in this repository, from the release tag) lists the expected checksums. `flash.sh` checks them before it writes anything.

## Step 5: Flash

1. Power the phone off, wait 15 seconds, plug in the USB cable, then hold **Volume Up** + Power button until the device vibrates and a blue LED turns on.
   The **blue LED** means the device is in fastboot mode.
2. Check that the computer sees it: `fastboot devices` must list the phone. If not, try another cable or port.
3. Run `./flash.sh`. It verifies every file against `md5.lst`, does a dry run, and only then writes
   `boot`, `userdata`, `system` and `oem`. It never writes `vendor`, `bluetooth`, the modem and DSP partitions, `persist`, `TA`
   or the bootloader chain.
4. When it says flashing is complete, unplug the cable and power the phone on with the power key.

The first boot takes several minutes: the storage is resized and Sailfish OS sets itself up. Then the setup wizard starts.

## The Docomo model SO-02K

The guide above is written for the G8441. Installing on the Japanese Docomo model, **SO-02K**, has been reported to work by a user with these
changes. It has not been tested by the maintainer.

1. **Bootloader:** Sony's unlock service (step 1) does not cover the SO-02K. Its bootloader is unlocked with the XDA guide
   _"[GUIDE] Sony Xperia XZ1 Compact SO-02K (Docomo) – Bootloader Unlock via Xperable | TWRP & Custom ROMs"_, followed up to and including its
   step 8. The remaining steps of that guide (TWRP and custom ROMs) are not needed.
2. **Firmware:** the 47.2.A.11.234 firmware of step 2 is for the global G8441. The SO-02K firmware **SO-02K_47.2.B.5.38** was used instead
   (found on the Internet Archive).
3. **Steps 3 to 5** are followed unchanged. `flash.sh` accepts the product name `SO-02K` (it is listed in `VALID_PRODUCTS` in
   `flash-config.sh`).

## If something goes wrong

- **No blue LED / `fastboot devices` is empty:** unplug, power off completely (hold the power key 10 s), wait 15 s, plug in, hold
  Volume Up + Power button. Try another USB port or cable.
- **`flash.sh` says the device is not unlocked:** do step 1.
- **The phone does not boot, or shows no display after flashing:** power off, wait 30 s, power on again once. The phone's UFS
  storage sometimes fails to initialise on a cold boot (a known hardware quirk); a second power cycle normally fixes it.
- **Go back to Android:** flash Sony's stock firmware again with newflasher (step 2). Unlocking stays in place.

## Known issues

Please report issues. Generally things should work, but needs testing.

- The screen may stay in the wrong orientation or not rotate after some starts, because the motion sensors report nothing. Another restart fixes it.
- A SIM card that is inserted while the phone is running is found only after a restart. SD cards can be changed at any time.
- Voice calls run without the phone's own voice processing, so the other side may hear an echo when the loudspeaker is used.
  A call that is started within about 3 seconds after the previous one may be silent. Mobile data pauses during a call.
- Incoming calls have not been tested.
- The home screen has crashed once when the camera was closed after a recording. It came back by itself after a few seconds.

## AirDrop

Since release 1.5, files can be exchanged with Apple devices over AirDrop (tested with an iPhone and a MacBook Air).

- **On and off:** the **AirDrop** switch in the top menu (it can be added there in Settings > Top menu). It switches itself off after
  10 minutes. While AirDrop is on, the phone is disconnected from Wi-Fi (the radio is needed for AirDrop); the Wi-Fi connection returns
  when AirDrop is switched off.
- **Receiving:** the phone appears as **Xperia lilac** on the Apple device, with AirDrop on the Apple device set to _Everyone_ (or
  _Everyone for 10 minutes_). Each incoming file is accepted or declined in a dialog on the phone; accepted files are saved in `Downloads`.
- **Sending:** _Share_ > **AirDrop** in the Gallery, Files and other apps (one file at a time), then the receiving device is chosen from the list.
- **Known limitations:** a send occasionally stalls and is given up after 30 seconds ("no progress"); sending again normally works. The device
  name cannot be changed yet, and there is no settings page. Transfers are slower than between Apple devices.

## What is in the images, and licences

- `hybris-boot.img`: Linux kernel 4.14 (GPL-2.0) and the Sailfish X initrd (GPL-2.0).
- `sailfish.img001`: the Sailfish OS 5.2.0.23 root and home file systems, with the Android hardware-adaptation layer built from AOSP-based sources.
  Almost all of it is unmodified software from Jolla's public package repositories (`releases.jolla.com`), including Jolla's closed-source
  packages (the user interface and its apps). Those packages are included as Jolla publishes them and remain under Jolla's terms (shown in
  Settings > About on the phone).
- `fimage.img001`: the factory-reset copy of the same file systems.
- AirDrop (`owly`, `owly-ask`, `owly-airdrop-share`): [owly](https://github.com/t4t5/owly), Copyright (c) 2026 T4T5, and the Sailfish OS
  packages built on it, under the MIT licence ([`LICENSE-owly`](LICENSE-owly)).
- **No Sony binaries are included.** You obtain them from Sony under Sony's licence (step 3).

### Source code

**Kernel source:** <https://github.com/pessi-v/android_kernel_sony_msm/tree/lilac-1.6> (complete tree of the release 1.6 kernel; clone with
`--recurse-submodules`, details in [`source/kernel/`](source/kernel/README.md)).

The source for the GPL and LGPL parts that were built or changed is in [`source/`](source/README.md): the kernel (upstream commit, the 32-file diff and the exact configuration),
the boot image, the device-specific packages, the AirDrop packages and the changes made to the Android and hybris source trees. The source
of unchanged packages from Jolla is available from Jolla (<https://github.com/sailfishos>, and the source code offer in Settings > About on the phone).

### Trademarks and licences of this repository

"Sailfish" and "Jolla" are trademarks of Jolla Mobile Ltd, and "Xperia" is a trademark of Sony. This is an unofficial community build; it is not made, supported or endorsed
by Jolla or Sony. The scripts in this repository are MIT-licensed (`LICENSE`), except `flash.sh`, which is Jolla's generic flashing script under the
BSD 3-clause licence (its header). Files under `source/` keep the licences of the projects they come from.
