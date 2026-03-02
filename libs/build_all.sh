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



if [ "$1" = "clean" ]; then
	(cd FgwLinux/Source/lib && make clean)
	(cd FgwLinux/Source/libMgr && make clean)
	(cd CIPCore && make clean)
	(cd FgwLinux/Source/NSP && make clean)
	(cd FgwLinux/Source/SupportApp && make clean)
	(cd TS_20 && make clean)
	# nsv3apiはDebug_TIとRelease両方でclean
	(cd nsv3api/Debug_TI && make clean)
	(cd nsv3api/Release && make clean)
	exit 0
fi


# BUILD_LOG=build.log
# WARNING_FILE=return-type-warnings.txt

# 全ビルド実行（全makeコマンドの標準出力・エラーをログファイルに残す）
{
if [ "$1" = "release" ]; then
	(cd nsv3api/Release && make -j$(nproc) all)
else
	(cd nsv3api/Debug_TI && make -j$(nproc) all)
fi
(cd FgwLinux/Source/lib && make -j$(nproc) all)
(cd FgwLinux/Source/libMgr && make -j$(nproc))
(cd CIPCore && make -j$(nproc))
(cd FgwLinux/Source/NSP && make -j$(nproc) all)
(cd FgwLinux/Source/SupportApp && make -j$(nproc) all)
(cd TS_20 && make -j$(nproc) all)
# } &> $BUILD_LOG
}

# -Wreturn-type警告だけを抽出して１つのテキストにまとめる
# grep -- '-Wreturn-type' $BUILD_LOG > $WARNING_FILE

# echo "return-type warnings are saved to $WARNING_FILE"