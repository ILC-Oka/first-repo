#!/bin/bash

# Yoctoクロスビルド環境が未設定の場合は自動で設定
if [ -z "$CROSS_COMPILE" ]; then
    if [ -f /opt/fsl-imx-xwayland/6.6-scarthgap/environment-setup-cortexa7t2hf-neon-poky-linux-gnueabi ]; then
        echo "Setting Yocto cross build environment..."
        source /opt/fsl-imx-xwayland/6.6-scarthgap/environment-setup-cortexa7t2hf-neon-poky-linux-gnueabi
    else
        echo "Yocto cross build environment setup file not found!" >&2
        exit 1
    fi
fi

set -e

STATIC_LIBS=(
        "AlarmRun"
        "commonLib"
        "DatMod"
        "EXTFONT_V7"
        "ipss2"
        "NexTSRun"
        "OpelogRun"
        "TrendRun"
        "VLA_msg"
        "winemu"
)

LINK_MODULES=(
        "backlight"
        "BatChk"
        "buzzer"
        "cproc_linux"
        "Finsapt"
        "makedatamod_linux"
        "NS_Launch"
        "nsv80_linux"
        "sdmd"
        "sendmode"
        "trendproc"
)

# BUILD_LOG="build.log"
# WARNING_FILE="return-type-warnings.txt"

if [ "$1" = "clean" ]; then
    for module in "${STATIC_LIBS[@]}"; do
        [ -d "$module/Debug_TI" ] && (cd "$module/Debug_TI" && make clean)
        [ -d "$module/Release" ] && (cd "$module/Release" && make clean)
    done
    for module in "${LINK_MODULES[@]}"; do
        [ -d "$module/Debug_TI" ] && (cd "$module/Debug_TI" && make clean)
        [ -d "$module/Release" ] && (cd "$module/Release" && make clean)
    done
    exit 0
fi

if [ "$1" = "release" ]; then
    build_dir="Release"
else
    build_dir="Debug_TI"
fi

# ビルド出力をまとめて build.log に保存
{
    for module in "${STATIC_LIBS[@]}"; do
        [ -d "$module/$build_dir" ] && (cd "$module/$build_dir" && make -j$(nproc) all)
    done
    for module in "${LINK_MODULES[@]}"; do
        [ -d "$module/$build_dir" ] && (cd "$module/$build_dir" && make -j$(nproc) all)
    done
# } &> "$BUILD_LOG"
}

# -Wreturn-type警告だけ抽出
# grep -- '-Wreturn-type' "$BUILD_LOG" > "$WARNING_FILE"

# echo "return-type warnings are saved to $WARNING_FILE"