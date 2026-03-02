#!/bin/sh
export DISPLAY=:0

mkdir /var/volatile/log

# Xorgが起動中か確認（プロセス名が 'Xorg' のものを探す）
if pidof Xorg >/dev/null 2>&1; then
    echo "Xorg is already running."
else
    echo "Xorg is not running. Starting Xorg..."
    /usr/bin/Xorg &
fi
