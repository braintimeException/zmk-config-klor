<picture>
  <source media="(prefers-color-scheme: dark)" srcset="/docs/images/klor-font-logo-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="/docs/images/klor-font-logo-bright.svg">
  <img alt="KLOR logo font" src="/docs/images/klor-font-logo-bright.svg">
</picture>

# ZMK CONFIG FOR THE KLOR SPLIT KEYBOARD

[Here](https://github.com/GEIGEIGEIST/qmk-config-klor) you can find the QMK config for the KLOR.\
[Here](https://github.com/GEIGEIGEIST/klor) you can find the hardware files and build guide.

KLOR is a 36-42 key column-staggered split keyboard. It supports a per key RGB matrix, encoders, OLED displays, a Pixart Paw3204 trackball and four different layouts, through break-off parts.

![KLOR layouts](/docs/images/klor-layouts.svg)

---

## 🏕️ Current Project State: The "Yubitsume" Travel Build

This repository is currently optimized for a **minimalist, ultra-reliable travel build** using nice!nano controllers. To maximize battery life and minimize failure points on the road, power-hungry features like OLED screens, encoders, and RGB underglow are currently disabled in the configuration. 

### The Yubitsume Optimization (38-Key Matrix)

Instead of the standard Polydactyl or Saegewerk layouts, this build utilizes a custom 38-key matrix transform called **Yubitsume**. 

By applying the `yubitsume.overlay` at build time, the firmware overrides the `default_transform` node. It surgically drops the outermost columns of the matrix, resulting in a tight, travel-friendly layout without requiring any physical changes to the core keyboard PCB routing.

---

## 🏗️ Repository Structure (ZMK Module)

This repository is structured as a **Zephyr Extra Module** to support custom boards, shields, and C-based display widgets (when enabled) without triggering `west` recursion errors.


```text
.
├── boards/
│   └── shields/
│       └── klor/
│           ├── boards/                  <-- Base board overlays (e.g., nice_nano.overlay)
│           ├── yubitsume.overlay        <-- The 38-key matrix transform override
│           ├── klor_left.overlay / klor_right.overlay
│           ├── klor.conf                <-- Shield-specific configuration
│           └── (Custom C-status screen files & icons)
├── build.yaml                           <-- GitHub Actions build matrix
├── config/
│   ├── klor.conf                        <-- Global user configuration
│   ├── klor.keymap                      <-- Your keymap bindings
│   └── west.yml                         <-- Defines external module dependencies
└── zephyr/
    └── module.yml                       <-- Required for Zephyr 4.1 auto-discovery

```

---

## ⚠️ Zephyr 4.1 & ZMK v0.3.0 Compatibility Notes

This repository has been fully migrated to support **Zephyr 4.1.0** and **ZMK Hardware Model v2 (HWMv2)**. If you are modifying this config, keep the following strict requirements in mind:

* **Board Naming (HWMv2):** The `nice_nano_v2` target has been deprecated upstream. You must target `nice_nano//zmk` in your `build.yaml`.
* **Board Overlays:** Shield-specific board overlays must use the base name (e.g., `boards/shields/klor/boards/nice_nano.overlay`). Zephyr will automatically apply this to the v2 revision. Do not use `_v2` in the filename.
* **Kconfig Strictness:** Zephyr 4.1 elevates Kconfig warnings to fatal errors. **Bluetooth Privacy (`CONFIG_BT_PRIVACY=y`) is strictly incompatible with split keyboards** because the halves rely on static MAC addresses to pair. It is explicitly forced to `n` in `config/klor.conf` to prevent build failures.
* **BLE Passkey:** High-security Bluetooth pairing (`CONFIG_ZMK_BLE_PASSKEY_ENTRY=y`) is enabled to allow secure connection to host devices without breaking the split communication.

---

## 🚀 HOW TO USE

1. **Fork this repo.**
2. **Clone your fork** to create a local copy on your PC (using the [command line](https://www.atlassian.com/git/tutorials) or [GitHub Desktop](https://desktop.github.com/)).
3. **Adjust your keymap** in `config/klor.keymap` (find all keycodes in [the ZMK docs](https://zmk.dev/docs/codes/)).
4. **Push your changes** to your fork.
5. On the GitHub page of your fork, navigate to the **Actions** tab.
6. Once the build finishes, scroll down to the Artifacts section and download the generated `.zip` archive.
7. Unzip the archive to find your firmware files (e.g., `klor_left_yubitsume.uf2` and `klor_right_yubitsume.uf2`).
8. Connect the left half of the KLOR to your PC via USB and press the reset button twice quickly.
9. The keyboard will mount as a mass storage device. Drag and drop the **left** `.uf2` file onto it.
10. Repeat the process for the right half with the **right** `.uf2` file.

---

## 🐛 KNOWN ISSUES & FUTURE PLANS

* The encoder on the secondary side doesn't work yet. This is a current limitation of ZMK's split architecture.
* Code for the Pixart Paw3204 trackball still needs to be fully integrated.
* **Future Mod:** Planning to integrate an I2C/PS2 Trackpoint module (salvaged from an HP tc4400) into the right half using the `infused-kim` ZMK PS/2 trackpoint driver.

