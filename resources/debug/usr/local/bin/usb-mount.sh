#!/bin/bash
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin

LOG="/var/log/usb-mount.log"

DEVICE=$(basename $DEVNAME)
MOUNT_POINT="/run/media/$DEVICE"

echo "$(date): MOUNT - DEVNAME=$DEVNAME, DEVICE=$DEVICE" >> $LOG

# デバイス名から番号を取得 (sda1→0, sdb1→1, sdc1→2...)
DEVICE_LETTER=${DEVICE//[0-9]/}     # 数字を削除: sdd1 → sdd
LAST_CHAR=${DEVICE_LETTER: -1}     # 最後の1文字: sdd → d
INDEX=$(($(printf '%d' "'$LAST_CHAR") - 97))  # d=100, 100-97=3

echo "$(date): DEVICE_LETTER=$DEVICE_LETTER, LAST_CHAR=$LAST_CHAR, INDEX=$INDEX" >> $LOG

# 元のマウント
mkdir -p "$MOUNT_POINT" 2>&1 >> $LOG
mount -t vfat "/dev/$DEVICE" "$MOUNT_POINT" 2>&1 >> $LOG

# マウント成功時のみバインドマウント
if [ $? -eq 0 ]; then
    echo "$(date): Mount successful, creating bind mounts" >> $LOG
    
    # /h0, /h1, /h2... にバインドマウント
    mkdir -p /h$INDEX 2>&1 >> $LOG
    mount --bind "$MOUNT_POINT" /h$INDEX 2>&1 >> $LOG
    chmod 0770 /h$INDEX 2>&1 >> $LOG
    echo "$(date): Bind mounted to /h$INDEX" >> $LOG
    
    # /at0, /at1, /at2... にバインドマウント
    mkdir -p /at$INDEX 2>&1 >> $LOG
    mount --bind "$MOUNT_POINT" /at$INDEX 2>&1 >> $LOG
    chmod 0770 /at$INDEX 2>&1 >> $LOG
    echo "$(date): Bind mounted to /at$INDEX" >> $LOG
    
    echo "$(date): Mount completed for $DEVICE" >> $LOG
else
    echo "$(date): Mount failed for $DEVICE" >> $LOG
fi