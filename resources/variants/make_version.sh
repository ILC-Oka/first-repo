#!/bin/bash

#==============================================================================
# スクリプト名: make_version.sh
# 概要: 各製品バリアントのversionファイルを一括更新する
# 説明: SettingVersion.txtから取得したReleaseDateとHashCodeを使用して、
#       各ターゲットディレクトリのversionファイル内の該当フィールドを更新する
#==============================================================================

# バージョン情報を含む設定ファイル名
SETTING_FILE="SettingVersion.txt"

# バージョンファイルを更新する対象ディレクトリのリスト
# 各ディレクトリは製品バリアント（画面サイズ別）を表す
TARGET_DIRS=(
    "NB5-TW01B-V1-S"   # QVGA (5インチ)
    "NB7-TW01B-V1-S"   # VGA (7インチ)
    "NB10-TW01B-V1-S"  # SVGA (10インチ)
    "NB15-TW01B-V1-S"  # XGA (15インチ)
)

#------------------------------------------------------------------------------
# 設定ファイルの存在確認
#------------------------------------------------------------------------------
if [ ! -f "$SETTING_FILE" ]; then
    echo "Error: $SETTING_FILE not found."
    exit 1
fi

#------------------------------------------------------------------------------
# 設定ファイルから必要な値を取得
#------------------------------------------------------------------------------
# リリース日付
Date=$(grep '^Date=' "$SETTING_FILE" | cut -d'=' -f2)
# 個別でリリース日付を指定する場合
#Date=$(grep '^Date=' "$SETTING_FILE" | cut -d'=' -f2)
#OSDate=$(grep '^OSDate=' "$SETTING_FILE" | cut -d'=' -f2)

# アプリハッシュ
AppHash=$(grep '^AppHash=' "$SETTING_FILE" | cut -d'=' -f2)
# 個別でアプリハッシュを指定する場合
#RUN=$(grep '^RUN=' "$SETTING_FILE" | cut -d'=' -f2)
#FGW=$(grep '^FGW=' "$SETTING_FILE" | cut -d'=' -f2)
#FileTrans=$(grep '^FileTrans=' "$SETTING_FILE" | cut -d'=' -f2)
#Font=$(grep '^Font=' "$SETTING_FILE" | cut -d'=' -f2)
#Startup=$(grep '^Startup=' "$SETTING_FILE" | cut -d'=' -f2)

# OSバージョンハッシュ
OSVersion=$(grep '^OSVersion=' "$SETTING_FILE" | cut -d'=' -f2)


#------------------------------------------------------------------------------
# 各ターゲットディレクトリのversionファイルを更新
#------------------------------------------------------------------------------
for dir in "${TARGET_DIRS[@]}"; do

    VERSION_FILE="$dir/version"

    # versionファイルの存在確認
    if [ ! -f "$VERSION_FILE" ]; then
        echo "Warning: $VERSION_FILE not found. Skipped."
        continue
    fi

    # awkを使用してversionファイルの特定行を更新
    # -v: awkに変数を渡す（rd=ReleaseDate, hc=HashCode, os=OSVersion）
    # 個別に指定する場合
    #awk -v run="$RUN" -v fgw="$FGW" -v FT="$FileTrans" -v F="$Font" -v SU="$Startup" -v Dt="$Date" -v OD="$OSDate" -v os="$OSVersion" '
    awk -v ah="$AppHash" -v Dt="$Date" -v os="$OSVersion" '
    BEGIN { 
        FS=OFS="="  # フィールド区切り文字を"="に設定（入力・出力共通）
    }

    # 各キーに対応する値を更新（個別に指定する場合$2の値の変更が必要）
    $1=="RUN"       { $2=ah }  # RUNモジュールのバージョン
    $1=="FGW"       { $2=ah }  # FGWモジュールのバージョン
    $1=="FileTrans" { $2=ah }  # ファイル転送モジュールのバージョン
    $1=="Font"      { $2=ah }  # フォントモジュールのバージョン
    $1=="Startup"   { $2=ah }  # スタートアップモジュールのバージョン
    $1=="Date"      { $2=Dt }  # リリース日付
    $1=="OSDate"    { $2=Dt }  # OSリリース日付
    $1=="OSVersion" { $2=os }  # OSバージョン

    { print }  # すべての行を出力（変更された行も未変更の行も）

    ' "$VERSION_FILE" > "${VERSION_FILE}.tmp"

    # 一時ファイルを元のファイルに上書き
    mv "${VERSION_FILE}.tmp" "$VERSION_FILE"

    echo "Updated: $VERSION_FILE"

done

echo "All processing completed."