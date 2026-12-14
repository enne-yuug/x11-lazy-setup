# x11-lazy-setup

My "lazy" X11 desktop for Arch Linux: **dwm**, **st**, **dmenu** and **Firefox**,
plus zsh and my nvim config, set up to feel like my Mac (dwmac, Ghostty,
sketchybar). One script installs it on a running machine or into an image root.
It's light enough for GM45 graphics with no compositor.

## Install

On an Arch machine, as the user who will use the desktop:

```sh
git clone <this repo> ~/proj/x11-lazy-setup
cd ~/proj/x11-lazy-setup
./install.sh            # shows what it will do, then asks; sudo for system steps
```

Then log in on tty1. X starts by itself (`~/.zprofile` → `startx` →
`~/.xinitrc` → dwm).

The script is safe to re-run. Every step checks first and skips what's done:

| Step | What it does |
|---|---|
| packages | `pacman -Syu --needed` from `packages.txt` + `build-packages.txt` |
| build | dwm, dmenu and st from the pinned upstream commit in `src/<name>/PIN`, with `src/<name>/patches/*.diff` (in order) and `src/<name>/config.h`, installed to `/usr/local`. It rebuilds only when PIN, patches or config.h change. powerlevel10k (AUR-only) is installed from a pinned commit to `/usr/local/share/zsh-theme-powerlevel10k`. |
| config | Symlinks `home/` into your home: each file at the top level, each entry of `.config/`, each file of `.local/bin/`. Anything already there is moved aside as `*.bak-<date>`. Then installs `system/` into `/`, makes zsh your login shell, and enables NetworkManager, unless something else (systemd-networkd, iwd, …) already runs the network. |
| user-tools | nvim plugins (at the `lazy-lock.json` commits), treesitter parsers, Mason LSPs/tools and blink.cmp's matcher, via `scripts/nvim-bootstrap.lua`; `jupytext` (uv tool); gitstatusd for the prompt. |

Because the configs are symlinked, editing `~/.config/nvim` or `~/.zshrc` edits
this repo.

### Options

```
-y, --yes          don't ask; pacman runs with --noconfirm
-n, --dry-run      print every command instead of running it
    --root DIR     install into a target root instead (see below); needs --user
    --user NAME    whose home to set up (default: you)
    --copy         copy configs instead of symlinking
    --live         for the live ISO: leave out disk-packages.txt (Dolphin)
    --no-packages / --no-build / --no-config / --no-user-tools
                   skip a step
```

### Into an image root (`--root`)

For building images (see Live ISO below). Run it as root on an Arch host that has
`arch-install-scripts`:

```sh
# an empty root needs a base system and the user first:
pacstrap -c -G -M /path/to/airootfs base
useradd -R /path/to/airootfs -m -u 1000 -G wheel -s /usr/bin/zsh live
./install.sh --root /path/to/airootfs --user live --yes
```

What changes in this mode:

- Packages go into the root with `pacstrap`. Build dependencies are installed on the host.
- dwm, st and dmenu are built on the host and installed with `DESTDIR`. st's terminfo goes into the root as well.
- Configs are **copied**, not linked, and owned by the user's uid and gid from the root's `/etc/passwd`.
- The login shell is set with `usermod -R`, and NetworkManager is enabled with `systemctl --root`.
- The user-tools step runs inside `arch-chroot` as that user, so the image's nvim works offline.

`image/build.sh` uses this mode to build the live ISO. Another image builder
could do the same, and pass `--no-packages` if it installs `packages.txt` itself.

## Live ISO

On an Arch x86_64 machine with `archiso` and `arch-install-scripts`:

```sh
sudo ./image/build.sh                              # ISO in out/
sudo ./image/build.sh -o /run/media/$USER/Ventoy   # or straight onto the stick
run_archiso -b -i out/x11-lazy-setup-*.iso         # try it in QEMU (BIOS; -u for UEFI)
```

The ISO boots by BIOS or UEFI, from Ventoy too, and logs in on tty1 as `live`
straight into dwm. `live` has no password and passwordless sudo. Everything
`install.sh` sets up is there, including nvim's plugins and language servers,
so it works offline. NetworkManager runs the network (`nmtui`).

It's also the bench test stick for refurbished laptops: `image/test-packages.txt`
lists every tool the pre-sale checklist uses (hardware inventory, Memtest86+,
battery, GPU, key testers, audio, webcam, Bluetooth, fingerprint and smart card
readers, SMART and secure erase, sensors and CPU stress), grouped by checklist
section. They go into the image only, not onto machines set up with
`install.sh`. Bluetooth and the smart card daemon start on boot. To add a tool,
add a line there and rebuild; `build.sh` checks every name with `pacman -Si`
before it starts.

`presale-test` (in `/usr/local/bin` on the ISO only) runs the checks from the
Laptop Test Guide that a script can do, using the same numbers as the Laptop
Test Report:

```sh
presale-test              # everything, in order (about an hour with the 10 min load)
presale-test 5 7.3 B4     # just these sections / items
presale-test --quick      # skip the long waits (idle, 10 min load, glmark2)
presale-test summary      # print the results again
presale-test --list       # what can be run
presale-test pdf          # save the filled-in report on a second USB stick again
presale-test 5 --no-pdf   # a run that doesn't save the report at the end
```

It reads what it can on its own: dmidecode, the EDID, battery sysfs, SMART,
sensors, the key and pointer events (straight from evdev, so Fn keys the
desktop never sees still show up), the mic level, USB and video hot-plug, and
sleep counts. For the rest it sets things up, tells you what to do (plug this
in, look at that) and asks y/n. At the end it prints A1–A14, B1–B14 and every
numbered row with ✓, ✗ plus a short note, N/A or "by hand", in report order,
for you to copy onto the paper report. Lines marked INTERNAL (Lane A, wipe
commands) stay off it. Results are kept in `/tmp/presale-test` (RAM) only, so
re-running one section keeps the others, and the wipe in 10.4 is printed,
never run.

At the end of every run that finishes (not one stopped with Ctrl+C, and not
with `--no-pdf`), it fills the same results into the Laptop Test Report itself
and saves it; `presale-test pdf` does just that step.
`image/report-fillable.pdf` is the same file as `Laptop Test Report
(fillable).pdf` on the Desktop, and the script only sets its field values. That
is A1–A9, A12, A14 (the serial also goes in every page's footer), B1–B7,
B9–B14, and a ✓, ✗ or N/A with its note on every row the script marked; a note
too long for its cell goes in "Notes and any faults found" on page 4.
Everything by hand (A10, A11, A13, B8, C, sections 1, 2, 13, 14, the sign-off)
is left blank to finish on the Mac. It saves the copy as `Test
Reports/SERIAL.pdf` on a second USB stick (FAT32 or exFAT), never on the boot
stick or an internal drive, and unmounts it when done. A full run waits for the
stick if it isn't in; a re-run of some sections doesn't (then `presale-test
pdf` saves it later). The same boot's report is replaced without asking; one
from an earlier boot is asked about first (default yes after a full run, no
after a re-run, so a partial re-run can't overwrite a full report by accident).
`presale-test pdf DIR` saves it in DIR instead. This is the only thing the
script writes to a disk. If the report is changed, copy the new fillable PDF
over `image/report-fillable.pdf` and rebuild. The same file is in both
lazy-setup repos.

Super+E opens Thunar on the ISO (`image/live-packages.txt`). Installs on disk get
Dolphin instead (`disk-packages.txt`); `build.sh` passes `--live` so the ISO stays
small and has no KDE libraries.

How it's built:
- It starts from archiso's `releng` profile, for the boot loaders, firmware and live tools.
- It swaps releng's systemd-networkd/iwd for NetworkManager and the root autologin for `live`.
- It fills the root with `install.sh --root --live` and installs `image/presale-test`
  and `image/report-fillable.pdf`
  before `mkarchiso` packs it.
- It adds `image/test-packages.txt` and `image/live-packages.txt` to the profile's package list and enables
  `bluetooth.service` and `pcscd.socket`.

The build takes several GB of scratch space in `/var/tmp` and wipes it before
and after. ISOs are build output: `out/` and `*.iso` are git-ignored.

## What it looks like next to the Mac

| Mac | Here | Notes |
|---|---|---|
| dwmac (`~/.config/dwmac/dwmac.toml`) | dwm 6.8 + `src/dwm/patches` | Same keys with Super for Cmd. Same layout: master 70%, new windows at the bottom of the stack, 15px gaps, 5px border, the pointer follows focus. |
| sketchybar | the dwm bar + `~/.local/bin/dwm-status` | 32px, Monokai. Left: only occupied workspaces, the focused one highlighted green the full height of the bar (stock dwm style). Right: VOLUME, BATTERY, DATE, TIME with the same colours (red when muted or ≤20%, yellow "+" on AC power). Volume updates the moment it changes. |
| Ghostty | st 0.9.3 + `src/st/patches` | GoMono Nerd Font, the Monokai palette, orange cursor, 20/10px padding, 5000 lines of scrollback (Shift+PgUp/PgDn, mouse wheel), Ctrl+=/−/0 zoom, Shift+Enter sends `ESC CR` like your Ghostty keybind, `COLORTERM=truecolor`. |
| Firefox | Firefox | Super+B opens a new window on this workspace, like Cmd+B in dwmac. Links and "show in folder" go to Firefox and the file manager (`system/etc/xdg/mimeapps.list`). |
| Finder | Dolphin (installed) / Thunar (live ISO) | Super+E, like Cmd+E in dwmac. Tabs and split view (Dolphin F3, Thunar F3 too). Both follow the Monokai colours: `system/etc/xdg/kdeglobals` for Dolphin, `home/.config/gtk-3.0/gtk.css` for Thunar. |
| Spotlight | dmenu | Super+Space. The same colours, 32px tall. |
| zsh + zplug | zsh + pacman plugins | The same `.zshrc`: powerlevel10k with your `.p10k.zsh`, autosuggestions, syntax highlighting, vi mode with `jk`, cursor shapes. |
| `~/.config/nvim` | `home/.config/nvim` | Copied verbatim, plus two Linux-only tweaks (below). Plugins are pinned by `lazy-lock.json`; the Python REPL stack and LSPs are pre-installed. |
| Polish Pro + U.S. | `setxkbmap pl` | The US layout with Polish letters on AltGr. |
| desktop picture | `feh` in `~/.xinitrc` | The image is `system/usr/share/backgrounds/x11-lazy-setup/wallpaper.jpg`, scaled to fill each monitor. It shows on empty workspaces and in the gaps. To change it, replace that file and re-run `./install.sh`. |
| natural scrolling | `system/etc/X11/xorg.conf.d/30-lazy-input.conf` | Touchpads scroll naturally. Mice use a flat acceleration profile; TrackPoints keep the adaptive one. |

## Keys

Super is the Mac's Cmd.

| Keys | Action | From |
|---|---|---|
| Super+Return | terminal (st) | dwmac |
| Super+B | new Firefox window | dwmac (Cmd+B) |
| Super+E | file manager: Dolphin, or Thunar on the live ISO | dwmac (Cmd+E opens Finder) |
| Super+Q | close window | dwmac |
| Super+J / K | focus next / previous (no wrap) | dwmac |
| Super+H / L | master area −5% / +5% | dwmac |
| Super+Shift+Return | move to master | dwmac |
| Super+Shift+J / K | swap with next / previous (no wrap) | dwmac |
| Super+Shift+H / L | move a floating window left / right 50px | dwmac |
| Super+Shift+− / = | make a floating window narrower / wider by 50px | dwmac |
| Super+1…0 | workspace 1…10 | dwmac |
| Super+Shift+1…0 | send window to workspace 1…10 and follow it | dwmac |
| Super+Space | dmenu (type `firefox`) | added: Spotlight |
| Super+, / . | focus previous / next monitor | added |
| Super+Shift+, / . | send window to previous / next monitor | added |
| Super+Shift+Q | quit dwm (back to tty1) | added |
| Volume / mute / mic-mute / brightness keys | wpctl, brightnessctl | added |
| Print / Shift+Print | screenshot / screenshot of a selection to `~/Pictures` | added: Cmd+Shift+3/4 |
| Super+left / right drag | move / resize a window (it starts floating) | dwm default |

In st: Shift+PgUp/PgDn scroll, Ctrl+= / Ctrl+− / Ctrl+0 zoom, Ctrl+Shift+C/V copy/paste.

## Not carried over

- **Transparency, blur, rounded corners** (Ghostty's opacity and blur, JankyBorders): these need a compositor, and this setup must run on GM45 without one.
- **Ghostty tabs and splits**: dwm handles windows.
- **Ctrl+click on URLs in st**: st has no URL handling without more patches.
- **The bar on every monitor**: sketchybar shows only on the main display. dwm draws a bar per monitor, and the status text goes on the focused one.
- **Mac-only shell bits**: Homebrew, conda, nvm (node comes from pacman), pnpm, the Android SDK, Flutter's pub cache, pywal.
- **nvim**: the Dart/Flutter, Swift and Quarto parts of the config are kept but nothing for them is installed (no Flutter SDK or Swift toolchain). Two portability tweaks were made, both no-ops on the Mac:
  - `swift.lua` drops `xcrun` off macOS.
  - `flutter.lua` opens st instead of Ghostty off macOS.

## Keeping it in sync

- **nvim**: `home/.config/nvim` is a copy of the Mac's `~/.config/nvim` git repo. To pick up Mac changes, copy them over again, keeping the two tweaks above, or make the Mac config a submodule. After `:Lazy update` on the Mac, copy `lazy-lock.json` too. The next `./install.sh` restores the plugins on this machine to the new commits.
- **suckless programs**: to move to a new release, change `tag`/`commit` in `src/<name>/PIN`, check the patches still apply, and re-run. The installer refuses to build if the tag no longer points at the pinned commit.
- **HiDPI screens**: put `Xft.dpi: 144` (or similar) in `~/.Xresources`. `.xinitrc` merges it, and st, dmenu and dwm scale their fonts with it.

## Layout

```
install.sh                  the only entry point
packages.txt                pacman packages for the desktop
disk-packages.txt           Dolphin and its KDE styling (not on the live ISO)
build-packages.txt          what building dwm/st/dmenu needs
src/{dwm,st,dmenu}/         PIN (upstream url, tag, commit), patches/*.diff, config.h
src/powerlevel10k/PIN       prompt theme, pinned (AUR-only)
home/                       mirrors $HOME: .xinitrc, .zprofile, .zshrc, .p10k.zsh,
                            .config/nvim, .config/gtk-{3,4}.0 (Thunar's colours),
                            .local/bin/dwm-status
system/                     mirrors /: X input config, the wallpaper,
                            etc/xdg/kdeglobals (Dolphin's colours), mimeapps.list
scripts/nvim-bootstrap.lua  headless first run of nvim (used by install.sh)
image/build.sh              live ISO (archiso releng + install.sh --root)
image/test-packages.txt     laptop test tools, live ISO only
image/live-packages.txt     Thunar, live ISO only
image/presale-test          the laptop test script, live ISO only
image/report-fillable.pdf   the Laptop Test Report (fillable) it fills in, unchanged
out/                        built ISOs (git-ignored)
```
