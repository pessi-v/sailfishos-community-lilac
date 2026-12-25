# Kernel source

**Git repository:** <https://github.com/pessi-v/android_kernel_sony_msm/tree/lilac-1.6> (tag `v1.6`): the complete kernel source of release 1.6,
a fork of mer-hybris/android_kernel_sony_msm with the lilac changes as one commit each. The Wi-Fi driver changes are in the `qcacld-3.0`
submodule, which points to <https://github.com/pessi-v/vendor-qcom-opensource-wlan-qcacld-3.0/tree/lilac-1.6> (tag `v1.6`):

```
git clone --recurse-submodules -b lilac-1.6 https://github.com/pessi-v/android_kernel_sony_msm
```

The shipped kernel was built from commit `7d5d2a407c45` (hence its version string) with the submodule at the fork's `lilac-1.6`; the branch's last
commit only records that submodule revision. The same source is also described below as an upstream commit plus a diff.

The kernel in `hybris-boot.img` (Linux 4.14.264, version string `4.14.264-g7d5d2a407c45`, build `#1 SMP PREEMPT Thu Dec 24 23:37:52 UTC 2026`) is
built from:

- upstream: <https://github.com/mer-hybris/android_kernel_sony_msm>, branch `hybris-sony-aosp/LA.UM.7.1.r1`, commit
  `8db245937d42dbfd0f61f3a14871a3215098d9f0`, with its submodules (for example `wireguard-linux-compat`, `drivers/staging/wlan-qc/*`) at the revisions that commit records
- plus [`lilac-kernel.diff`](lilac-kernel.diff): the changes made for this device, 32 files (30 modified, 2 new), five of them in the `drivers/staging/wlan-qc/qcacld-3.0` submodule
- kernel headers: `kernel-sony-msm-4.14-headers` at the revision in [`../android-hybris/manifest-pinned.xml`](../android-hybris/manifest-pinned.xml)

What the changes are, in short: UFS device-detection retry and reference-clock handling, a Bluetooth advertising-report fix, camera flash driving both LED
strings, no spurious 0 % battery capacity from the fuel gauge, modem (MSS) bring-up clock and reset ordering, a light-sensor time fix, ION legacy
interface for the Android HAL, device-tree changes for the lilac, support for phones with the second display variant (panel type 5: tearing-effect signal, and a power cycle of its S332U touch controller at the first power-on), the power domain of the video encoder and decoder (without it, recording a video could hang the camera application), and defconfig options (for example Bluetooth RFCOMM/BNEP/HIDP, and run-queue statistics, which the interrupt balancer of the vendor blobs needs), and the Wi-Fi changes that AirDrop uses: AWDL action frames are passed up to cfg80211, and the
`qcacld-3.0` driver gets three module parameters (`lilac_promisc`, `lilac_peer`, `lilac_nwifi`) that are off by default and are switched on only while AirDrop
is on. The exact changes are in the diff. The same changes, one commit each, are the kernel patches in
[`../android-hybris/20-lilac/kernel/sony/msm-4.14/common-kernel/`](../android-hybris/20-lilac/kernel/sony/msm-4.14/common-kernel/) (the `qcacld-3.0` ones in its
`drivers/staging/wlan-qc/qcacld-3.0/` subdirectory).

## Rebuild

```
git clone https://github.com/mer-hybris/android_kernel_sony_msm && cd android_kernel_sony_msm
git checkout 8db245937d42dbfd0f61f3a14871a3215098d9f0 && git submodule update --init
git apply /path/to/lilac-kernel.diff

# toolchain: the AOSP prebuilts used by the build (clang r383902b1 and the 4.9 gcc cross compilers for arm64 and arm32)
ARGS="O=$PWD/../kernel-out ARCH=arm64 CC=clang CLANG_TRIPLE=aarch64-linux-gnu- \
      CROSS_COMPILE=aarch64-linux-android- CROSS_COMPILE_ARM32=arm-linux-androideabi-"
make $ARGS aosp_yoshino_lilac_defconfig
make $ARGS -j4 Image.gz-dtb          # result: arch/arm64/boot/Image.gz-dtb
```

`CROSS_COMPILE_ARM32` is required (the compat vDSO does not build without it). The resulting `.config` equals [`lilac-shipped.config`](lilac-shipped.config) (compare
the sorted lines that do not start with `#`; no difference was found when this was checked).

The shipped kernel image is `Image.gz-dtb`, 13,862,518 bytes, md5 `1af8634e0ac6b43410393f8aec9be4fa`. A rebuild will not match byte for byte (timestamp and host
name are embedded), but the sources and configuration are the same.

The boot image that wraps this kernel is described in [`../boot-image/README.md`](../boot-image/README.md).
