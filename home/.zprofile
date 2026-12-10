# ~/.zprofile: login shell. On the Mac this file only runs `brew shellenv`.

# User binaries first (dwm-status, uv tools like jupytext). Set here as well
# as in .zshrc because X, and so dwm, inherits this environment.
typeset -U path PATH
path=("$HOME/.local/bin" $path)
export PATH

# Qt apps (Dolphin, Super+E) take their colours, icons and fonts from
# kdeglobals (/etc/xdg/kdeglobals, from system/; ~/.config/kdeglobals on
# top) through the KDE platform theme, as on Plasma. The live image has no
# Qt apps, so there it does nothing.
export QT_QPA_PLATFORMTHEME=kde

# No display manager: logging in on tty1 starts X (dwm, via ~/.xinitrc).
# The live image's tty1 autologin lands here too. No `exec`, so if X can't
# start on a machine you're left at a shell on tty1 to see why.
if [[ -z $DISPLAY && $XDG_VTNR == 1 ]]; then
	startx
fi
