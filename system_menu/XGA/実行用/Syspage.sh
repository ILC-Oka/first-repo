#!/bin/bash

#*-----------------------------*
# XGA
#*-----------------------------*
PATH=$PATH:/usr/bin

# 大文字小文字を区別しないグロブマッチングを有効化
shopt -s nocaseglob

rm -f ./*.ipw

cp -a ../XGAV800E/PnlpgF*.ipw .
cp -a ../XGAV800E/*.txt .

# 全ての.ipwファイル名を小文字に変換
for file in *.ipw; do
    lowercase=$(echo "$file" | tr '[:upper:]' '[:lower:]')
    [ "$file" != "$lowercase" ] && mv "$file" "$lowercase"
done
for file in *.IPW; do
    lowercase=$(echo "$file" | tr '[:upper:]' '[:lower:]')
    [ "$file" != "$lowercase" ] && mv "$file" "$lowercase"
done

mv pnlpgf3d.ipw PnlpgFA1.ipw
mv pnlpgf3e.ipw PnlpgFA2.ipw
mv pnlpgf3f.ipw PnlpgFA3.ipw
mv pnlpgf40.ipw PnlpgFA4.ipw
mv pnlpgf41.ipw PnlpgFA5.ipw
mv pnlpgf42.ipw PnlpgFA6.ipw
mv pnlpgf43.ipw PnlpgFA7.ipw
mv pnlpgf44.ipw PnlpgFA8.ipw
mv pnlpgf45.ipw PnlpgFA9.ipw
mv pnlpgf46.ipw PnlpgFAA.ipw
mv pnlpgf47.ipw PnlpgFAB.ipw
mv pnlpgf48.ipw PnlpgFAC.ipw
mv pnlpgf49.ipw PnlpgFAD.ipw
mv pnlpgf4a.ipw PnlpgFAE.ipw
mv pnlpgf4b.ipw PnlpgFAF.ipw
mv pnlpgf4c.ipw PnlpgFB0.ipw
mv pnlpgf4d.ipw PnlpgFB1.ipw
mv pnlpgf4e.ipw PnlpgFB2.ipw
mv pnlpgf4f.ipw PnlpgFB3.ipw
mv pnlpgf50.ipw PnlpgFB4.ipw
mv pnlpgf51.ipw PnlpgFB5.ipw
mv pnlpgf52.ipw PnlpgFB6.ipw
mv pnlpgf53.ipw PnlpgFB7.ipw
mv pnlpgf54.ipw PnlpgFB8.ipw
mv pnlpgf55.ipw PnlpgFB9.ipw
mv pnlpgf56.ipw PnlpgFBA.ipw
mv pnlpgf57.ipw PnlpgFBB.ipw
mv pnlpgf58.ipw PnlpgFBC.ipw
mv pnlpgf59.ipw PnlpgFBD.ipw
mv pnlpgf5a.ipw PnlpgFBE.ipw
mv pnlpgf5b.ipw PnlpgFBF.ipw
mv pnlpgf5c.ipw PnlpgFC0.ipw
mv pnlpgf5d.ipw PnlpgFC1.ipw
mv pnlpgf5e.ipw PnlpgFC2.ipw
mv pnlpgf5f.ipw PnlpgFC3.ipw
# mv pnlpgf61.ipw PnlpgFC5.ipw
rm pnlpgf61.ipw 2>/dev/null
mv pnlpgf64.ipw PnlpgFC8.ipw
mv pnlpgf66.ipw PnlpgFCA.ipw
mv pnlpgf6a.ipw PnlpgFCE.ipw
mv pnlpgf6b.ipw PnlpgFCF.ipw
mv pnlpgf6c.ipw PnlpgFD0.ipw
mv pnlpgf6d.ipw PnlpgFD1.ipw
mv pnlpgf6e.ipw PnlpgFD2.ipw
mv pnlpgf6f.ipw PnlpgFD3.ipw
mv pnlpgf70.ipw PnlpgFD4.ipw
mv pnlpgf71.ipw PnlpgFD5.ipw
mv pnlpgf72.ipw PnlpgFD6.ipw
mv pnlpgf73.ipw PnlpgFD7.ipw
mv pnlpgf74.ipw PnlpgFD8.ipw
mv pnlpgf75.ipw PnlpgFD9.ipw
mv pnlpgf76.ipw PnlpgFDA.ipw
mv pnlpgf77.ipw PnlpgFDB.ipw
mv pnlpgf78.ipw PnlpgFDC.ipw
mv pnlpgf79.ipw PnlpgFDD.ipw
mv pnlpgf7a.ipw PnlpgFDE.ipw
mv pnlpgf7b.ipw PnlpgFDF.ipw
mv pnlpgf7c.ipw PnlpgFE0.ipw
mv pnlpgf7d.ipw PnlpgFE1.ipw
mv pnlpgf7e.ipw PnlpgFE2.ipw
mv pnlpgf7f.ipw PnlpgFE3.ipw
mv pnlpgf80.ipw PnlpgFE4.ipw
mv pnlpgf81.ipw PnlpgFE5.ipw
mv pnlpgf82.ipw PnlpgFE6.ipw
mv pnlpgf83.ipw PnlpgFE7.ipw
mv pnlpgf84.ipw PnlpgFE8.ipw
mv pnlpgf85.ipw PnlpgFE9.ipw
mv pnlpgf86.ipw PnlpgFEA.ipw
mv pnlpgf87.ipw PnlpgFEB.ipw
mv pnlpgf88.ipw PnlpgFEC.ipw
mv pnlpgf89.ipw PnlpgFED.ipw
mv pnlpgf8a.ipw PnlpgFEE.ipw
mv pnlpgf8b.ipw PnlpgFEF.ipw
mv pnlpgf8c.ipw PnlpgFF0.ipw
mv pnlpgf8d.ipw PnlpgFF1.ipw
mv pnlpgf8e.ipw PnlpgFF2.ipw
mv pnlpgf8f.ipw PnlpgFF3.ipw
mv pnlpgf90.ipw PnlpgFF4.ipw

# REM Tag・・・・
mv pnlpgf39.ipw Pnlpg1197.ipw
mv pnlpgf3b.ipw Pnlpg1199.ipw
mv pnlpgf3c.ipw Pnlpg119A.ipw

