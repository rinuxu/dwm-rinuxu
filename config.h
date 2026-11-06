#include <X11/X.h>
#include <X11/XF86keysym.h>

/* See LICENSE file for copyright and license details. */

#define HIDE_VACANT_TAGS

/* appearance */
static const unsigned int borderpx  = 4;        /* border pixel of windows */
// static const unsigned int gappx     = 10;        /* gaps between windows */
static const unsigned int gappx     = 0;        /* gaps between windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const unsigned int systraypinning = 0;   /* 0: sloppy systray follows selected monitor, >0: pin systray to monitor X */
static const unsigned int systrayspacing = 2;   /* systray spacing */
static const int systraypinningfailfirst = 1;   /* 1: if pinning fails, display systray on the first monitor, False: display systray on the last monitor*/
static const int showsystray             = 1;   /* 0 means no systray */
#define ICONSIZE 16   /* icon size */
#define ICONSPACING 5 /* space between icon and title */
static const char *fonts[] = {
    "Terminus (TTF):size=15:style=Bold:antialias=true:autohint:true",
    "GohuFont 11 Nerd Font:size=15:style=Bold:antialias=true:autohint:true",
    "mononoki Nerd Font:size=14:style=Bold:antialias=true:autohint:true",
    "JetBrainsMono Nerd Font:size=15:style=Bold:antialias=true:autohint:true",
    "UbuntuMono Nerd Font:size=14:style=Bold:antialias=false:autohint:true",
    "LessPerfectDOSVGA Nerd Font:style:bold:size=19:antialias=true",
    "Hack Nerd Font:size=15:style=Normal:antialias=true:autohint:true",
    "Fira Code Nerd Font:size=13:style=Normal:antialias=true:autohint:true",
    "Iosevka Nerd Font:size=14:style=Bold:antialias=true:autohint:true",
    "monospace:size=17:style=Bold",
    "Ubuntu Nerd Font:size=9:antialias=true:autohint:true"};
static const char dmenufont[]       = "monospace:size=10";

/* default colors used if xrdb is not loaded */
static char normbgcolor[]           = "#222222";
static char normbordercolor[]       = "#444444";
static char normfgcolor[]           = "#bbbbbb";
static char selfgcolor[]            = "#eeeeee";
static char selbordercolor[]        = "#005577";
static char selbgcolor[]            = "#005577";

static const unsigned int baralpha = 0xa0;
// static const unsigned int baralpha = OPAQUE;
static const unsigned int borderalpha = OPAQUE;

static const char *colors[][3] = {
       /*               fg           bg           border   */
       [SchemeNorm] = { normfgcolor, normbgcolor, normbordercolor },
       [SchemeSel]  = { selfgcolor,  selbgcolor,  normfgcolor  },
       [SchemeStatus]  = { normfgcolor, normbgcolor,  normbgcolor  }, // Statusbar right {text,background,not used but cannot be empty}
       [SchemeTagsSel]  = { normfgcolor, normbgcolor,  selbordercolor  }, // Tagbar left selected {text,background,not used but cannot be empty}
       [SchemeTagsNorm]  = { selbordercolor, normbgcolor,  normbgcolor  }, // Tagbar left unselected {text,background,not used but cannot be empty}
       [SchemeInfoSel]  = { normfgcolor, normbgcolor,  normbgcolor  }, // infobar middle  selected {text,background,not used but cannot be empty}
       [SchemeInfoNorm]  = { normfgcolor, normbgcolor,  normbgcolor  }, // infobar middle  unselected {text,background,not used but cannot be empty}
};

static const unsigned int alphas[][3]      = {
    /*               fg      bg        border*/
    [SchemeNorm] = { OPAQUE, baralpha, borderalpha },
	[SchemeSel]  = { OPAQUE, baralpha, borderalpha },
    [SchemeStatus]  = { OPAQUE, baralpha, borderalpha },
    [SchemeTagsSel]  = { OPAQUE, baralpha, borderalpha },
    [SchemeTagsNorm]  = { OPAQUE, baralpha, borderalpha },
    [SchemeInfoSel]  = { OPAQUE, baralpha, borderalpha },
    [SchemeInfoNorm]  = { OPAQUE, baralpha, borderalpha },
};

/* tagging */
#ifdef HIDE_VACANT_TAGS
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };
#else
static const char *tags[] = {"www", "term", "dev", "media", "etc"};
#endif // HIDE_VACANT_TAGS

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class                instance    title                       tags mask     isfloating    monitor */
	{ "Gimp",               NULL,       NULL,                       0,            0,            -1 },
	{ "Firefox",            NULL,       NULL,                       1 << 8,       0,            -1 },
    { "Lxappearance",       NULL,       NULL,                       0,            1,            -1 },
    { "Nitrogen",           NULL,       NULL,                       0,            1,            -1 },
    { "pavucontrol",        NULL,       NULL,                       0,            1,            -1 },
    { "Qalculate-gtk",      NULL,       NULL,                       0,            1,            -1 },
    { "Qemu-system-x86_64", NULL,       NULL,                       0,            1,            -1 },
    { "mpv",                NULL,       NULL,                       0,            1,            -1 },
    { "Tk",                 NULL,       NULL,                       0,            1,            -1 },
    { "LibreWolf",          NULL,       "About LibreWolf",          0,            1,            -1 },
    { "vlc",                NULL,       "Current Media Information",0,            1,            -1 },
    { "Localsend",          NULL,       NULL,                       0,            1,            -1 },
    {"Blueman-manager",     NULL,       NULL,                       0,            1,            -1 },  
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

#define TERMINAL    "kitty"
#define BROWSER     "librewolf"
#define FILEBROWSER "thunar"
#define EDITOR      "nvim"

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-fn", dmenufont, "-nb", normbgcolor, "-nf", normfgcolor, "-sb", selbordercolor, "-sf", selfgcolor, NULL };
static const char *termcmd[]  = { TERMINAL, NULL };

static const char *upvol[]   = { "/home/rafa/.local/bin/changevolume.sh", "up", NULL };
static const char *downvol[]   = { "/home/rafa/.local/bin/changevolume.sh", "down", NULL };
static const char *mutevol[]   = { "/home/rafa/.local/bin/changevolume.sh", "mute", NULL };
static const char *light_up[] = {"/home/rafa/.local/bin/backlight.sh", "up", NULL};
static const char *light_down[] = {"/home/rafa/.local/bin/backlight.sh", "down", NULL};

static const Key keys[] = {

	/* modifier                     key        function        argument */

    // ---------------Brightness and audio---

    {0,             XF86XK_AudioLowerVolume,    spawn, {.v = downvol}},
	{0,             XF86XK_AudioMute, spawn,    {.v = mutevol }},
	{0,             XF86XK_AudioRaiseVolume,    spawn, {.v = upvol}},
	{0,				XF86XK_MonBrightnessUp,     spawn,	{.v = light_up}},
	{0,				XF86XK_MonBrightnessDown,   spawn,	{.v = light_down}},

    // ---------------Windows---------------

    // Toggle the bar
    {MODKEY | ShiftMask,            XK_b,     togglebar,      {0}},


    // Move between windows in the current stack
    { MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },

    // Rotate windows through the stack
	{ MODKEY|ShiftMask,             XK_j,      rotatestack,    {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,      rotatestack,    {.i = -1 } },

    // Change windows sizes
    {MODKEY,                        XK_i,     incnmaster,     {.i = +1}},
    {MODKEY | ShiftMask,            XK_i,     incnmaster,     {.i = -1}},
    {MODKEY | ShiftMask,            XK_h,     setmfact,       {.f = -0.05}},
    {MODKEY | ShiftMask,            XK_l,     setmfact,       {.f = +0.05}},

    // Kill window
    {MODKEY,                        XK_w,     killclient,     {0}},

    // Layouts
    {MODKEY,                        XK_t,     setlayout,      {.v = &layouts[0]}},
    {MODKEY,                        XK_f,     setlayout,      {.v = &layouts[1]}},
    {MODKEY,                        XK_m,     setlayout,      {.v = &layouts[2]}},
    {MODKEY,                        XK_g,     setlayout,      {.v = &layouts[3]}},
    {MODKEY,                        XK_space, setlayout,      {0}},

    // Toggle floating
    {MODKEY | ShiftMask,            XK_f,     togglefloating, {0}},

    // Switch between monitors
    {MODKEY,                        XK_comma, focusmon,       {.i = -1}},
    {MODKEY,                        XK_period,focusmon,       {.i = +1}},

    // Send window to other monitor
    {MODKEY | ShiftMask,            XK_comma, tagmon,         {.i = -1}},
    {MODKEY | ShiftMask,            XK_period,tagmon,         {.i = +1}},

    // Change gaps size
    {MODKEY,               XK_u,     setgaps,        {.i = -5}},
    {MODKEY | ShiftMask,   XK_u,     setgaps,        {.i = +5}},

    // Toggle alacritty transparency
    {MODKEY,                        XK_o,     spawn,          SHCMD("toggle_transparency")},
    {MODKEY | ShiftMask,            XK_o,     spawn,          SHCMD("toggle_transparency reduce")},

    // Toggle picom blur
    {MODKEY,                        XK_u,     spawn,          SHCMD("toggle_blur")},

    // Wallpaper menu
	{MODKEY|ShiftMask,              XK_w,     spawn,          SHCMD("wallpapermenu")},

    {MODKEY|ShiftMask,		        XK_n,     spawn,          SHCMD("rofi_notes")},

    // ---------------Apps---------------

    // Launch terminal
    {MODKEY,                        XK_Return,spawn,          {.v = termcmd}},

    // Launch browser
    {MODKEY,                        XK_b,     spawn,          SHCMD(BROWSER)},

    // Launch file explorer
    {MODKEY,                        XK_e,     spawn,          {.v = (const char*[]){ TERMINAL, "lf"} } },
    {MODKEY | ShiftMask,            XK_e,     spawn,          SHCMD(FILEBROWSER)},

    // Launch rofi
    {MODKEY | ShiftMask,            XK_m,     spawn,          SHCMD("rofi -show drun")},

    // Launch rofi powermenu
    {MODKEY,                        XK_p,     spawn,          SHCMD("powermenu")},

    // Launch rofi projects
    {MODKEY | ShiftMask,            XK_p,     spawn,          SHCMD("rofi-projects.sh")},

    // Launch calculator
    {MODKEY,                        XK_c,     spawn,          SHCMD("qalculate-gtk")},

    // Screenshot
    {MODKEY,                        XK_s,     spawn,          SHCMD("screenshot.sh")},
    {MODKEY | ShiftMask,            XK_s,     spawn,          SHCMD("screenshot.sh select")},
    {MODKEY | ControlMask,          XK_s,     spawn,          SHCMD("screenshot.sh clip")},

    // Useful commands
    {MODKEY | ControlMask,          XK_u,     spawn,          {.v = (const char*[]){ TERMINAL, "-e", EDITOR, "$HOME/Documents/notes/useful-commands.md" } } },

    // Restart dwm
    {MODKEY | ControlMask,          XK_r,     quit,           {1}},

    // Quit dwm
    {MODKEY | ControlMask,          XK_q,     quit,           {0}},

	{ MODKEY,                       XK_F5,    xrdb,           {.v = NULL } },

    // ---------------Workspaces---------------

    TAGKEYS(                        XK_1,                     0) 
    TAGKEYS(                        XK_2,                     1) 
    TAGKEYS(                        XK_3,                     2) 
    TAGKEYS(                        XK_4,                     3)
    TAGKEYS(                        XK_5,                     4) 
    TAGKEYS(                        XK_6,                     5) 
    TAGKEYS(                        XK_7,                     6) 
    TAGKEYS(                        XK_8,                     7)
    TAGKEYS(                        XK_9,                     8)
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
