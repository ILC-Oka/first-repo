@echo off
setlocal

REM 対象ディレクトリ
set TARGET_DIR=fr0\run

REM 対象ファイル一覧
set FILES=^
libFgwApp.so ^
libEmAccessShmem.so ^
libEmAccessCS1Inner.so ^
libEmAccessFile.so ^
libEmAccessFINS.so ^
libEmAccessFRAM.so ^
libEmAccessFRAMSwap.so ^
libEmAccessNoEvent.so ^
libEmAccessShSwap.so ^
libEmAccessSRAM.so ^
libEmAccessWOESwap.so

REM リネーム処理
echo === %TARGET_DIR% 内の .so → .so.2.8 リネーム開始 ===

for %%F in (%FILES%) do (
    if exist "%TARGET_DIR%\%%F" (
        ren "%TARGET_DIR%\%%F" "%%~nF.so.2.8"
        echo [INFO] %%F → %%~nF.so.2.8 にリネームしました
    ) else (
        echo [警告] ファイルが見つかりません: %TARGET_DIR%\%%F
    )
)

echo === リネーム完了 ===
endlocal
pause