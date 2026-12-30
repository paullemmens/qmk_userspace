# QMK Userspace

My (external) QMK user space contains the standardized (over keyboards) keymap as below.

![Combined keymap](./docs/paullemmens-kyria-keymap.png)

# Keymap

## "Home" row mods

I use a personalized version/implementation of [timeless](https://www.reddit.com/r/ErgoMechKeyboards/s/JC2t2C65Nv) [home-row mods](https://precondition.github.io/home-row-mods) with a Shift modifier under the D and K and Control (Windows) and Command (macOS) under the V, B, N, and M. The latter choice relates to wanting the most important layer access keys under the strong(est) index finger.

The three layers are colored in blue, orange, and a brown tone in the above image and the key codes they enable are (typically) listed in the top line of each individual key in the respective color.

## Layers

The full list of layers is as follows. Note, however, that the layers 2 and 3 are note visualized in the above image.

0. **Mod QWERTY (macOS)**: standard qwerty layout with "home-row" mods. This layer has the CMD and CTRL keys "conveniently" (my personal pref.) for macOS use.
1. **Mod QWERTY (windows)**: same layout but with location of the CMD/GUI and CTRL (home-row) keys swapped for more convenient Windows use.
2. **Normal QWERTY**: a layer without the home-row mods to facilitate speedy typing.
3. **Colemak ModDH**: no home-row mods to prevent glitches considering different key locations.
4. **Lower**: contains function keys, some diacritics and arrow keys (Vim style) and home/end and pgup/pgdn.
5. **Raise**: braces (left hand) and numpad (right hand).
6. **Adjust**: keyboard config (left hand) and shifted number keycodes (so, exclamation, ampersand, at-sign, etc. on the right-hand side).

# Keyboards

The family of keyboards comprises a series of three [splitkb](https://www.splitkb.com/) Kyrias (a rev1, rev2, and Halcyon rev4) and a Redox from [Falbatech](https://falba.tech/). The user space defines a keymap (comprising a series of layers) that is based on the 50-key setup of the Kyria and simply adds additional keys for the surplus of keys on the Redox (mostly by duplicating existing key codes on existing keys).

## Kyrias

The main difference between the three kyrias is that the Halcyon kyria uses a Halcyon TFT display module and therefore requires dedicated code (located in a dedicated C-file) to drive the display compared to the basic black and white OLED of the rev1 and rev2 kyrias. The code for this display is listed in the userspace's namesake C-file.

## Redox

This was my first keyboard: a bambo encased Redox that I used for quite a while but was superseded the kyrias with their smaller and lighter form factor. 
