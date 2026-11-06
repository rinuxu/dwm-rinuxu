# dwm - rinuxu

My custom and patched build of [dwm](https://dwm.suckless.org/).

![dwm-rice](./dwm_rice.png)

## Table of contents

- [About dwm](#about-dwm)
- [Patches](#patches)
- [Dependencies](#dependencies)
- [Status bar](#status-bar)
- [My Keybindings](#my-keybindings)
  - [Window Management](#window-management)
  - [Applications](#applications)
  - [Workspaces](#workspaces)
- [Installation](#installation)
- [Colors](#colors)

## About dwm

dwm is a tiled window manager that differs from other window managers because its configuration is done directly on its source code rather than editing a different configuration file. It's a nifty little piece of software, and I like the philosophy of the suckless team.

## Patches

suckless software is known for being very minimalistic. This results in dwm lacking many of the features you might expect from other window managers by default, hence the need for patches. You might argue some of these patches are unnecessary and that I'm just adding 'bloat', but these are what make using dwm comfortable for me.

- [alpha-systray](https://github.com/bakkeby/patches/blob/master/dwm/dwm-alpha-systray-6.3_full.diff): Adds the systray and alpha patch together.
- [attachaside](https://dwm.suckless.org/patches/attachaside/): New windows get attached to the stack instead of becoming the new master.
- [autostart](https://dwm.suckless.org/patches/autostart/): For running `autostart.sh`
- [colorbar](https://dwm.suckless.org/patches/colorbar/): Fine control over statusbar colors
- [alwayscenter](https://dwm.suckless.org/patches/alwayscenter/): Makes every floating window centered.
- [preserveonrestart](https://dwm.suckless.org/patches/preserveonrestart/): Don't clump all open windows to the first workspace when restarting.
- [fullgaps](https://dwm.suckless.org/patches/fullgaps/): For having gaps between windows.
- [hide vacant tags](https://dwm.suckless.org/patches/hide_vacant_tags/): Don't show tags with no windows.
- [pertag](https://dwm.suckless.org/patches/pertag/): Keep different layouts for each tag.
- [restartsig](https://dwm.suckless.org/patches/restartsig/): Adds a keybinding for restarting dwm.
- [stacker](https://dwm.suckless.org/patches/stacker/): Adds some functions for moving windows around the stack.
- [warp](https://dwm.suckless.org/patches/warp/): Move the mouse when changing focus to different monitors.
- [windowmap](https://dwm.suckless.org/patches/windowmap/): Allows for picom animations to be applied.
- [statusallmons](https://dwm.suckless.org/patches/statusallmons/): For showing the status bar on all monitors.
- [xrdb](https://dwm.suckless.org/patches/xrdb/): Load colors from XRDB data base.

Patching may seem difficult at first. That's why I recommend [this awesome video](https://www.youtube.com/watch?v=80FISSjYYrk&t=909s) made by Mental Outlaw on the matter.

## Dependencies

- Build dependencies: a C compiler, `make`, and the development packages for Xlib, `libxft`, `libxinerama` and `freetype`. Package names vary by distro (on Arch: `libx11`, `libxft`, `libxinerama`, `freetype2`).
- Nerd fonts: There are several fonts I've used in my config. Make sure you have installed whichever one is first on the `fonts` array in `config.h`.
- pacman-contrib: The `dwmupdates` script for the bar uses `checkupdates`, which is provided by `pacman-contrib`. This only exists on Arch-based distros, so if you use something else, remove that script from the bar.
- [picom](https://github.com/yshui/picom): compositor, needed for transparency and animations (see the windowmap patch).
- [xdotool](https://github.com/jordansissel/xdotool): used to refresh Xresources after a wal run (see [Colors](#colors)).

Also, I have keybindings set to some scripts I made. You can find them [here](https://gitlab.com/rinuxu/scripts). If you are not interested, **make sure to remove their respective keybindings!**.

The rest of the dependencies are the specific applications I use. I will list them here but make sure to change the keybindings to the applications you use.

- [librewolf](https://librewolf.net/): browser.
- [kitty](https://github.com/kovidgoyal/kitty): terminal emulator.
- [lf](https://github.com/gokcehan/lf): terminal file manager.
- [rofi](https://github.com/davatorium/rofi): application launcher.
  - [powermenu](https://gitlab.com/rinuxu/dotfiles/-/blob/main/.local/bin/powermenu): I use this script as a shutdown utility. It uses rofi for displaying the options.
- [thunar](https://wiki.archlinux.org/title/Thunar): file explorer
- [maim](https://github.com/naelstrof/maim): for taking screenshots.
- [xclip](https://github.com/astrand/xclip): for copying screenshots to the clipboard.
- [qalculate-gtk](https://github.com/Qalculate/qalculate-gtk): GTK calculator.

## Status bar

Because of the way I handle the status bar, you need to take into account some things:

Many dwm users opt for [dwmblocks](https://github.com/torrinfail/dwmblocks) to customize their status bar. However, I went with the default behavior of dwm.
That is, dwm displays whatever is stored in the `WM_NAME` property of the root window, which can be set with `xsetroot -name`.
For doing this, `autostart.sh` calls the `dwmbar` script. This script sets this `WM_NAME` property with the contents of the other scripts located in `scripts`. Each of these little scripts gets a piece of information you can see in the bar by running in a loop every certain number of seconds.

If you are going to use them, **make sure that `dwmbar` and every script in `scripts` is executable by doing `chmod +x`!**

## My Keybindings

`Mod` is the Super (Windows) key.

### Window Management

| Keybinding            | Action                                 |
| --------------------- | -------------------------------------- |
| `Mod + Shift + B`     | Toggle status bar                      |
| `Mod + J / K`         | Focus next / previous window           |
| `Mod + Shift + J / K` | Move window down / up in stack         |
| `Mod + I`             | Increase master window count           |
| `Mod + Shift + I`     | Decrease master window count           |
| `Mod + Shift + H / L` | Decrease / increase master area size   |
| `Mod + W`             | Kill focused window                    |
| `Mod + T`             | Set tiling layout                      |
| `Mod + F`             | Set floating layout                    |
| `Mod + M`             | Set monocle layout                     |
| `Mod + G`             | Set next layout                        |
| `Mod + Space`         | Cycle through layouts                  |
| `Mod + Shift + F`     | Toggle floating mode for window        |
| `Mod + , / .`         | Focus previous / next monitor          |
| `Mod + Shift + , / .` | Send window to previous / next monitor |
| `Mod + U`             | Decrease gaps                          |
| `Mod + Shift + U`     | Increase gaps                          |
| `Mod + O`             | Toggle terminal transparency           |
| `Mod + Shift + O`     | Reduce transparency                    |
| `Mod + Shift + W`     | Open wallpaper menu                    |

### Applications

| Keybinding        | Action                                        |
| ----------------- | --------------------------------------------- |
| `Mod + Return`    | Launch terminal (`kitty`)                     |
| `Mod + B`         | Launch browser (`librewolf`)                  |
| `Mod + E`         | Launch terminal file manager (`lf`)           |
| `Mod + Shift + E` | Launch graphical file manager (`thunar`)      |
| `Mod + Shift + M` | Launch Rofi app menu                          |
| `Mod + Shift + N` | Open notes (rofi_notes)                       |
| `Mod + P`         | Launch Rofi power menu                        |
| `Mod + C`         | Launch calculator (`qalculate-gtk`)           |
| `Mod + S`         | Screenshot full screen                        |
| `Mod + Shift + S` | Screenshot selection                          |
| `Mod + Ctrl + S`  | Screenshot selection to clipboard             |
| `Mod + Ctrl + U`  | Open my useful-commands.md in terminal editor |
| `Mod + Ctrl + R`  | Restart DWM                                   |
| `Mod + Ctrl + Q`  | Quit DWM                                      |
| `Mod + F5`        | Reload Xresources                             |

### Workspaces

| Keybinding                   | Action                     |
| ---------------------------- | -------------------------- |
| `Mod + [1–9]`                | View workspace             |
| `Mod + Ctrl + [1–9]`         | Toggle view of workspace   |
| `Mod + Shift + [1–9]`        | Move window to workspace   |
| `Mod + Ctrl + Shift + [1–9]` | Toggle window on workspace |

## Installation

**Make sure to read the [dependencies](#dependencies) section before you continue!**

```sh
cd ~/.config
git clone https://gitlab.com/rinuxu/dwm-rinuxu.git dwm
chmod +x ~/.config/dwm/scripts/autostart.sh
mkdir -p ~/.local/share/dwm
ln -s ~/.config/dwm/scripts/autostart.sh ~/.local/share/dwm
```

Now you can build dwm:

```sh
cd ~/.config/dwm
sudo make clean install
```

In case you are using a display manager (like lightdm) you need to create a desktop entry so your display manager can launch dwm:

```sh
cat > dwm.desktop << EOF
[Desktop Entry]
Encoding=UTF-8
Name=Dwm
Comment=Dynamic window manager
Exec=dwm
Icon=dwm
Type=XSession
EOF
sudo mv dwm.desktop /usr/share/xsessions/
```

Otherwise, add the following line to your .xinitrc to start dwm using startx:

```
exec dwm
```

## Colors

My dwm's theming is all taken from [BreadOnPenguins](https://github.com/BreadOnPenguins) so full credits to her. This is all from her dwm's README:

If you aren't using `~/.Xresources` with or without [pywal16](https://github.com/eylles/pywal16), default color palette is the default dwm colorscheme.

I have wal generate a template containing [dwm Xresource strings](https://dwm.suckless.org/patches/xrdb/). Then, I merge it with wal's auto-generated Xresources file, using `xrdb -merge`.

Create `~/.config/wal/templates/xrdb_extra`:

```
dwm.normbordercolor: {color0}
dwm.normbgcolor: {color0}
dwm.normfgcolor: {color4}
dwm.selbordercolor: {color8}
dwm.selbgcolor: {color4}
dwm.selfgcolor:  {color0}
```

After creating the template, add these to your wal post-script for automatic xrdb merge and refresh.

```
ln -sf ~/.cache/wal/colors.Xresources ~/.Xresources
cat ~/.Xresources ~/.cache/wal/xrdb_extra | xrdb -merge
xdotool key super+F5 # xrdb refresh keybind (Mod + F5)
```
