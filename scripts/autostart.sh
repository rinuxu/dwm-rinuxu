#!/bin/sh

BAR="$HOME/.config/dwm/scripts/dwmbar"

pkill -f "$BAR" 2>/dev/null

# restart
"$BAR" &
