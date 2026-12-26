#!/bin/sh
# Build Zeichensatz Tabelle for the Ensemble 1.2 profile.
# Usage: SDK=/path/to/pcgeos-1-sdk-v2 ./build.sh
# Bei jedem Fehler sofort abbrechen und ungesetzte Variablen als Fehler
# werten, damit kein halb gebautes GEO als fertig durchgeht.
set -eu
cd "$(dirname "$0")"
HERE=$(pwd)
SDK=${SDK:-"$HERE/../pcgeos-1-sdk-v2"}
if [ ! -f "$SDK/sdk.pl" ]; then
    echo "SDK not found: $SDK" >&2
    echo "Set SDK to the pcgeos-1-sdk-v2 checkout." >&2
    exit 2
fi
cd "$SDK"
# Erst das Projekt gegen das SDK pruefen, dann bauen; so fallen falsche
# Pfade und Masse vor dem eigentlichen Bau auf.
perl sdk.pl check --project "$HERE/app"
perl sdk.pl build --project "$HERE/app"
mkdir -p "$HERE/out"
# Help text and formatting runs for the real help window (chunks 0x8a/0x8e).
# Hilfetext und Symbol erzeugen und mit postbuild.pl in die GEO-Datei
# einsetzen: Menues, Info-Dialog, Hilfe und Fenstergroesse entstehen dort,
# nicht im Assembler-Code. Die Masse 544x332 muessen zu APP_W/APP_H passen.
python3 "$HERE/tools/gen_helptext.py" 8a 8e "$HERE/out"
python3 "$HERE/tools/build_icon.py" "$HERE/icon/icon_zst.pcx" "$HERE/out/icon"
SDK="$SDK" perl "$HERE/tools/postbuild.pl" \
    "$SDK/build/zgtab/zgtab.geo" "$HERE/out/ZGTAB.GEO" "$HERE/out/icon" 544 332  # = APP_W/APP_H in app/zgtab.nasm
echo "Built: $HERE/out/ZGTAB.GEO"

