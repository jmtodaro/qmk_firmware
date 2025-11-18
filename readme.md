# Customized QMK firmware for my Keychron K4 Version 3 keyboard
*Relevent files located in [keyboards/keychron/k4_version_3/ansi/rgb/keymaps/default](keyboards/keychron/k4_version_3/ansi/rgb/keymaps/default)*

![my setup](jmt/mysetup.jpg)  
*My custom keycap arrangement (Nov 2025)*

Living in the future, baby!

## Details

* Model: Keychron K4 Version 3 ANSI RGB
* Gateron x Jupiter Switches (Banana) x 100
* Stock Keychron PBT Keycaps (Cherry) x 6
* Womier Jelly Keycaps (Cherry) x 15
* Womier Grey2 PBT Keycaps (Cherry) x 43
* HK Gaming Rubber Keycaps (Skydiver) (OEM) x 22
* Function keys from an ancient Pictek gaming keyboard (Cherry) x 12
* "Evil Eye" Artisan Keycap (SA) x 1
* 3d Printed Keycap x 1 ([Minimalist cherry mx keycap by Amplivibe](https://www.thingiverse.com/thing:2766779))

## My Custom Backlight Layouts

*Located in [keyboards/keychron/k4_version_3/ansi/rgb/keymaps/default/effects](keyboards/keychron/k4_version_3/ansi/rgb/keymaps/default/effects)*

![haxor](jmt/haxor.gif)  
haxor

![miami_sunset](jmt/miami_sunset.gif)  
miami_sunset

![miami_sunset_full](jmt/miami_sunset_full.gif)  
miami_sunset_full

![miami](jmt/miami.gif)  
miami

![miami_gamer](jmt/miami_gamer.gif)  
miami_gamer

![lcars_style](jmt/lcars_style.gif)  
lcars_style

![leet_hax](jmt/leet_hax.gif)  
leet_hax

![plain_jane](jmt/plain_jane.gif)  
plain_jane

![plain_jane_gamer](jmt/plain_jane_gamer.gif)  
plain_jane_gamer

## QMK Installation and Usage Refresher Notes  
*These are just reminder notes for my future self. You might find them useful too, who knows?*

### Bootloader:

wb32-dfu

### Install uv version of QMK, then:

```
qmk clone jmtodaro/qmk_firmware
cd qmk_firmware/
git checkout jmt_wls_2025q1
qmk setup
```

### Install Homebrew:
```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
echo >> /home/user/.bashrc
echo 'eval "$(/home/linuxbrew/.linuxbrew/bin/brew shellenv)"' >> /home/user/.bashrc
eval "$(/home/linuxbrew/.linuxbrew/bin/brew shellenv)"                    
brew install wb32-dfu-updater_cli
```

### Fix USB Permissions:
```
qmk doctor
sudo cp /home/user/bin/qmk_firmware/util/udev/50-qmk.rules /etc/udev/rules.d/
sudo udevadm control --reload
sudo udevadm trigger
```

### Test:
```
qmk compile -c -kb keychron/k4_version_3/ansi/rgb -km default 
```

### Flash:
```
qmk flash -c -kb keychron/k4_version_3/ansi/rgb -km default 
```

### Restore Original FW:
```
qmk flash k4_version3_ansi_rgb_v1.0.0_2407301654.bin
```

### Original readme text preserved for posterity:

---

# Quantum Mechanical Keyboard Firmware

[![Current Version](https://img.shields.io/github/tag/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/tags)
[![Discord](https://img.shields.io/discord/440868230475677696.svg)](https://discord.gg/qmk)
[![Docs Status](https://img.shields.io/badge/docs-ready-orange.svg)](https://docs.qmk.fm)
[![GitHub contributors](https://img.shields.io/github/contributors/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/pulse/monthly)
[![GitHub forks](https://img.shields.io/github/forks/qmk/qmk_firmware.svg?style=social&label=Fork)](https://github.com/qmk/qmk_firmware/)

This is a keyboard firmware based on the [tmk\_keyboard firmware](https://github.com/tmk/tmk_keyboard) with some useful features for Atmel AVR and ARM controllers, and more specifically, the [OLKB product line](https://olkb.com), the [ErgoDox EZ](https://ergodox-ez.com) keyboard, and the Clueboard product line.

## Documentation

* [See the official documentation on docs.qmk.fm](https://docs.qmk.fm)

The docs are powered by [VitePress](https://vitepress.dev/). They are also viewable offline; see [Previewing the Documentation](https://docs.qmk.fm/#/contributing?id=previewing-the-documentation) for more details.

You can request changes by making a fork and opening a [pull request](https://github.com/qmk/qmk_firmware/pulls).

## Supported Keyboards

* [Planck](/keyboards/planck/)
* [Preonic](/keyboards/preonic/)
* [ErgoDox EZ](/keyboards/ergodox_ez/)
* [Clueboard](/keyboards/clueboard/)
* [Cluepad](/keyboards/clueboard/17/)
* [Atreus](/keyboards/atreus/)

The project also includes community support for [lots of other keyboards](/keyboards/).

## Maintainers

QMK is developed and maintained by Jack Humbert of OLKB with contributions from the community, and of course, [Hasu](https://github.com/tmk). The OLKB product firmwares are maintained by [Jack Humbert](https://github.com/jackhumbert), the Ergodox EZ by [ZSA Technology Labs](https://github.com/zsa), the Clueboard by [Zach White](https://github.com/skullydazed), and the Atreus by [Phil Hagelberg](https://github.com/technomancy).

## Official Website

[qmk.fm](https://qmk.fm) is the official website of QMK, where you can find links to this page, the documentation, and the keyboards supported by QMK.
