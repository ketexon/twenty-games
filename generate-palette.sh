#!/bin/bash

PALETTE="https://raw.githubusercontent.com/catppuccin/palette/refs/heads/main/palette.json"
if [ -n "$1" ]; then
	THEME="$1"
else
	THEME="mocha"
fi

JSON=$(curl -s "$PALETTE")
echo "#pragma once"
echo $JSON | jq -cr '.'"$THEME"'.colors | to_entries[] | "#define THEME_COLOR_\(.key | ascii_upcase) Color { \(.value.rgb.r), \(.value.rgb.g), \(.value.rgb.b), 255 }"'
