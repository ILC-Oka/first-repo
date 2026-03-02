#!/bin/bash
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin

LOG="/var/log/usb-unmount.log"

DEVICE=$1
MOUNT_POINT="/run/media/$DEVICE"

echo "$(date): UNMOUNT - DEVICE=$DEVICE" >> $LOG

DEVICE_LETTER=${DEVICE//[0-9]/}
LAST_CHAR=${DEVICE_LETTER: -1}
INDEX=$(($(printf '%d' "'$LAST_CHAR") - 97))

echo "$(date): INDEX=$INDEX" >> $LOG

# マウント状態を確認
mountpoint -q /h$INDEX && echo "$(date): /h$INDEX is still mounted" >> $LOG
mountpoint -q /at$INDEX && echo "$(date): /at$INDEX is still mounted" >> $LOG

# アンマウント
umount /h$INDEX 2>&1 | tee -a $LOG
umount /at$INDEX 2>&1 | tee -a $LOG

# 再度確認
mountpoint -q /h$INDEX || echo "$(date): /h$INDEX unmounted successfully" >> $LOG

# ディレクトリ削除を試行
if rmdir /h$INDEX 2>&1 | tee -a $LOG; then
    echo "$(date): /h$INDEX removed" >> $LOG
else
    echo "$(date): Failed to remove /h$INDEX, forcing..." >> $LOG
    rm -rf /h$INDEX 2>&1 | tee -a $LOG
fi

if rmdir /at$INDEX 2>&1 | tee -a $LOG; then
    echo "$(date): /at$INDEX removed" >> $LOG
else
    echo "$(date): Failed to remove /at$INDEX, forcing..." >> $LOG
    rm -rf /at$INDEX 2>&1 | tee -a $LOG
fi

# 元のマウントをアンマウント
umount -l "$MOUNT_POINT" 2>&1 | tee -a $LOG
rm -rf "$MOUNT_POINT" 2>&1 | tee -a $LOG

echo "$(date): Unmount completed for $DEVICE" >> $LOG