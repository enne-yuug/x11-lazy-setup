/* See LICENSE file for copyright and license details.
 *
 * x11-lazy-setup: dwm set up like the Mac (~/.config on the MacBook):
 *   keys + layout  dwmac/dwmac.toml (Cmd -> Super)
 *   bar            sketchybar/ (Monokai, workspaces left, status right)
 *   borders        borders/bordersrc (JankyBorders: 5px, focused green)
 * Needs the patches in patches/ (applied by install.sh in order).
 */

/* appearance */
static const unsigned int borderpx  = 5;        /* JankyBorders width=5.0 */
static const unsigned int gappx     = 15;       /* dwmac [gaps]: 15 everywhere */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* sketchybar position=top */
static const unsigned int barheight  = 32;      /* sketchybar height=32 */
static const unsigned int barpadding = 10;      /* sketchybar padding_right=10 (status side) */
/* sketchybar label.font="GoMono Nerd Font:Regular:13.0"; size=10pt = 13px at 96 dpi */
static const char *fonts[]          = { "GoMono Nerd Font:size=10", "monospace:size=10" };

/* Monokai, from sketchybar/colors.sh */
static const char col_black[]       = "#272822"; /* BLACK / BAR_COLOR (opaque: no compositor) */
static const char col_white[]       = "#F8F8F2"; /* WHITE */
static const char col_green[]       = "#28C840"; /* MACOS_GREEN: active workspace + focused border */
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_white, col_black, col_black }, /* inactive border: BG1, Monokai bg */
	[SchemeSel]  = { col_black, col_green, col_green }, /* selected tag: full-height highlight */
};

/* tagging: dwmac persistent-workspaces 1..10 */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title                 tags mask     isfloating   monitor */
	{ NULL,       NULL,       "Picture-in-Picture", 0,            1,           -1 },
};

/* layout(s): dwmac master-stack, master on the left */
static const float mfact     = 0.70; /* dwmac default-mfact = 0.7 */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 0: terminals fill their tile, like on the Mac */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
};

/* key definitions: Cmd on the Mac = Super here */
#define MODKEY Mod4Mask

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
/* fonts and colours come from dmenu's own config.h; -i: case-insensitive like Spotlight */
static const char *dmenucmd[] = { "dmenu_run", "-i", "-m", dmenumon, NULL };
static const char *termcmd[]  = { "st", NULL };
/* Super+B / Super+E (dwmac cmd-b / cmd-e): Firefox, and the file manager:
 * Dolphin on an installed system, Thunar in the live image (image/build.sh
 * installs it with --live, which leaves Dolphin out) */
static const char *browsercmd[] = { "firefox", NULL };
#define FILESCMD SHCMD("command -v dolphin >/dev/null && exec dolphin || exec thunar")

/* media keys: on the Mac the OS handles these, here we do; the bar picks up
 * volume changes on its own (pactl subscribe in dwm-status) */
static const char *volup[]    = { "wpctl", "set-volume", "-l", "1.0", "@DEFAULT_AUDIO_SINK@", "5%+", NULL };
static const char *voldown[]  = { "wpctl", "set-volume", "@DEFAULT_AUDIO_SINK@", "5%-", NULL };
static const char *volmute[]  = { "wpctl", "set-mute", "@DEFAULT_AUDIO_SINK@", "toggle", NULL };
static const char *micmute[]  = { "wpctl", "set-mute", "@DEFAULT_AUDIO_SOURCE@", "toggle", NULL };
static const char *lightup[]  = { "brightnessctl", "-q", "set", "5%+", NULL };
static const char *lightdown[]= { "brightnessctl", "-q", "set", "5%-", NULL };

#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key        function        argument */

	/* ---- dwmac.toml [mode.main.binding], one for one ---- */
	/* cmd-enter: terminal */
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	/* cmd-b / cmd-e: Firefox / file manager, a new window here */
	{ MODKEY,                       XK_b,      spawn,          {.v = browsercmd } },
	{ MODKEY,                       XK_e,      spawn,          FILESCMD },
	/* cmd-q: close focused window */
	{ MODKEY,                       XK_q,      killclient,     {0} },
	/* cmd-j / cmd-k: focus next / prev (no wrap-around) */
	{ MODKEY,                       XK_j,      focusdir,       {.i = +1 } },
	{ MODKEY,                       XK_k,      focusdir,       {.i = -1 } },
	/* cmd-h / cmd-l: mfact -0.05 / +0.05 */
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	/* cmd-shift-enter: move-node-to-master */
	{ MODKEY|ShiftMask,             XK_Return, tomaster,       {0} },
	/* cmd-shift-j / cmd-shift-k: swap next / prev */
	{ MODKEY|ShiftMask,             XK_j,      swapstack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,      swapstack,      {.i = -1 } },
	/* cmd-shift-h / cmd-shift-l: move left / right (floating windows, 50px) */
	{ MODKEY|ShiftMask,             XK_h,      movefloat,      {.i = -50 } },
	{ MODKEY|ShiftMask,             XK_l,      movefloat,      {.i = +50 } },
	/* cmd-shift-minus / cmd-shift-equal: resize smart -50 / +50 (floating windows) */
	{ MODKEY|ShiftMask,             XK_minus,  resizefloat,    {.i = -50 } },
	{ MODKEY|ShiftMask,             XK_equal,  resizefloat,    {.i = +50 } },
	/* cmd-1..0: workspace 1..10; cmd-shift-1..0: move window there and follow */
	{ MODKEY,                       XK_1,      view,           {.ui = 1 << 0 } },
	{ MODKEY,                       XK_2,      view,           {.ui = 1 << 1 } },
	{ MODKEY,                       XK_3,      view,           {.ui = 1 << 2 } },
	{ MODKEY,                       XK_4,      view,           {.ui = 1 << 3 } },
	{ MODKEY,                       XK_5,      view,           {.ui = 1 << 4 } },
	{ MODKEY,                       XK_6,      view,           {.ui = 1 << 5 } },
	{ MODKEY,                       XK_7,      view,           {.ui = 1 << 6 } },
	{ MODKEY,                       XK_8,      view,           {.ui = 1 << 7 } },
	{ MODKEY,                       XK_9,      view,           {.ui = 1 << 8 } },
	{ MODKEY,                       XK_0,      view,           {.ui = 1 << 9 } },
	{ MODKEY|ShiftMask,             XK_1,      tagview,        {.ui = 1 << 0 } },
	{ MODKEY|ShiftMask,             XK_2,      tagview,        {.ui = 1 << 1 } },
	{ MODKEY|ShiftMask,             XK_3,      tagview,        {.ui = 1 << 2 } },
	{ MODKEY|ShiftMask,             XK_4,      tagview,        {.ui = 1 << 3 } },
	{ MODKEY|ShiftMask,             XK_5,      tagview,        {.ui = 1 << 4 } },
	{ MODKEY|ShiftMask,             XK_6,      tagview,        {.ui = 1 << 5 } },
	{ MODKEY|ShiftMask,             XK_7,      tagview,        {.ui = 1 << 6 } },
	{ MODKEY|ShiftMask,             XK_8,      tagview,        {.ui = 1 << 7 } },
	{ MODKEY|ShiftMask,             XK_9,      tagview,        {.ui = 1 << 8 } },
	{ MODKEY|ShiftMask,             XK_0,      tagview,        {.ui = 1 << 9 } },

	/* ---- not in dwmac: things macOS gives you for free ---- */
	/* launcher, where Spotlight is (Cmd+Space) */
	{ MODKEY,                       XK_space,  spawn,          {.v = dmenucmd } },
	/* other monitor: dwm keeps tags per monitor, dwmac pins workspaces to monitors */
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	/* log out of X */
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
	/* media keys */
	{ 0,                XF86XK_AudioRaiseVolume,  spawn,       {.v = volup } },
	{ 0,                XF86XK_AudioLowerVolume,  spawn,       {.v = voldown } },
	{ 0,                XF86XK_AudioMute,         spawn,       {.v = volmute } },
	{ 0,                XF86XK_AudioMicMute,      spawn,       {.v = micmute } },
	{ 0,                XF86XK_MonBrightnessUp,   spawn,       {.v = lightup } },
	{ 0,                XF86XK_MonBrightnessDown, spawn,       {.v = lightdown } },
	/* screenshots to ~/Pictures (Mac: Cmd+Shift+3 / Cmd+Shift+4) */
	{ 0,                            XK_Print,  spawn,          SHCMD("mkdir -p ~/Pictures && scrot -F ~/Pictures/%Y-%m-%d_%H%M%S.png") },
	{ ShiftMask,                    XK_Print,  spawn,          SHCMD("mkdir -p ~/Pictures && scrot -s -F ~/Pictures/%Y-%m-%d_%H%M%S.png") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkTagBar,            0,              Button1,        view,           {0} }, /* sketchybar click_script */
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
};
