#!/bin/sh

TARGET_PROCESSES="cproc_linux nsv80_linux NS_Launch getnsmodel Finsapt CPU_UNIT FgwUSB TR_chk fisend trendproc BatChk sdmd buzzer backlight Sway AreaCheck Ntlk MVEN MEMLINK Barcode Plcmon Spydidmn PDT_VGA FgwEtn"

for PROC in $TARGET_PROCESSES; do
    if [ "$PROC" = "TR_chk" ]; then
        # BusyBox対応でpsオプション無しに
        PIDS=$(ps | grep '[b]ash /fr0/fgw/TR_chk' | awk '{print $1}')
    else
        PIDS=$(pidof "$PROC")
    fi

    if [ -n "$PIDS" ]; then
        echo "Killing process: $PROC (PIDs: $PIDS)"
        kill -9 $PIDS
    else
        echo "Process $PROC not running"
    fi
done

for PORT in 2345 2346; do
    GDB_PIDS=$(ps | grep "[g]dbserver :$PORT" | awk '{print $1}')
    if [ -n "$GDB_PIDS" ]; then
        echo "Killing gdbserver on port $PORT: $GDB_PIDS"
        kill $GDB_PIDS
        sleep 1
        GDB_PIDS=$(ps | grep "[g]dbserver :$PORT" | awk '{print $1}')
        if [ -n "$GDB_PIDS" ]; then
            echo "Force killing remaining gdbserver on port $PORT: $GDB_PIDS"
            kill -9 $GDB_PIDS
        fi
    else
        echo "No gdbserver on port $PORT found"
    fi
done

rm -f /var/fgw/shm/Fgw*
