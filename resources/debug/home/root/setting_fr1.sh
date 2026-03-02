#!/bin/bash

cd /fr1

# --- 1. pnlalarm.alm があれば削除 ---
if [ -f "pnlalarm.alm" ]; then
    rm -f "pnlalarm.alm"
fi
