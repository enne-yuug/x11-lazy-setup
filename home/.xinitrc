#!/bin/sh
# ~/.xinitrc: the X session. startx runs it from tty1 (see ~/.zprofile).

# System snippets: hands DISPLAY etc. to systemd --user and D-Bus.
if [ -d /etc/X11/xinit/xinitrc.d ]; then
	for f in /etc/X11/xinit/xinitrc.d/?*.sh; do
		# shellcheck source=/dev/null
		[ -x "$f" ] && . "$f"
	done
	unset f
fi

# Per-machine X resources, e.g. "Xft.dpi: 144" on a HiDPI panel.
[ -f "$HOME/.Xresources" ] && xrdb -merge "$HOME/.Xresources"

# The Mac has "Polish Pro" + "U.S."; Linux "pl" is both in one: the US
# layout with Polish letters on AltGr.
setxkbmap pl

# Wallpaper: on empty workspaces and behind the 15px gaps, like the Mac's.
# feh scales it to fill each monitor, cropping the edges. If the image is
# missing, the solid colour shows instead: the same dark tone as the nvim
# panels (colorscheme.lua panel_bg).
xsetroot -solid '#1f201b'
wallpaper=/usr/share/backgrounds/x11-lazy-setup/wallpaper.jpg
[ -r "$wallpaper" ] && feh --no-fehbg --bg-fill "$wallpaper"

# Bar items (volume, battery, date, time); sketchybar's job on the Mac.
"$HOME/.local/bin/dwm-status" &

exec dwm
