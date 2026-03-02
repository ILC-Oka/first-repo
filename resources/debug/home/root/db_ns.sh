#!/bin/sh

pushd . > /dev/null
cd /fr0/run

# 引数チェック
if [ $# -lt 1 ]; then
    echo "Usage: $0 <DEBUG_TARGET> [PORT]"
    exit 1
fi

DEBUG_TARGET="$1"
PORT="${2:-2345}"   # デフォルトは 2345、2つ目の引数で変更可能

# wait for the debug target to start
while true; do
    sleep 1
    DEBUG_PIDS=$(pidof "$DEBUG_TARGET")
    if [ -n "$DEBUG_PIDS" ]; then
        break
    fi
done

# attach gdbserver to the debug target
gdbserver --attach ":$PORT" "$DEBUG_PIDS" &

popd > /dev/null
