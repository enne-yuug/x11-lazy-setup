/* See LICENSE file for copyright and license details. */
/* Default settings; can be overriden by command line. */
/*
 * x11-lazy-setup: dmenu dressed like the dwm bar (= the Mac's sketchybar),
 * so it opens exactly over it. Needs patches/01-lineheight.diff.
 */

static int topbar = 1;                      /* -b  option; if 0, dmenu appears at bottom     */
/* -fn option overrides fonts[0]; default X11 font or font set */
static const char *fonts[] = {
	"GoMono Nerd Font:size=10",             /* same as the dwm bar */
	"monospace:size=10"
};
static const char *prompt      = NULL;      /* -p  option; prompt to the left of input field */
static const char *colors[SchemeLast][2] = {
	/*     fg         bg       */
	[SchemeNorm] = { "#F8F8F2", "#272822" },  /* Monokai, like the bar */
	[SchemeSel] = { "#272822", "#28C840" },   /* the bar's active-workspace green */
	[SchemeOut] = { "#272822", "#66D9EF" },
};
/* -l option; if nonzero, dmenu uses vertical list with given number of lines */
static unsigned int lines      = 0;
/* -h option; minimum height of a menu line, e.g. the dwm bar height */
static unsigned int lineheight = 32;        /* dwm barheight / sketchybar height=32 */

/*
 * Characters not considered part of a word while deleting words
 * for example: " /?\"&[]"
 */
static const char worddelimiters[] = " ";
