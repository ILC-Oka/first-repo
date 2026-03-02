#!/bin/bash

#QVGA(5)
echo "QVGA start"
cd ../../system_menu/QVGA/実行用
./Syspage.sh
cd ../../../resources/variants
mkdir -p NB5-TW01B-V1-S/fr0/run
cp ../../system_menu/QVGA/実行用/*.ipw NB5-TW01B-V1-S/fr0/run
cp ../../system_menu/QVGA/実行用/*.txt NB5-TW01B-V1-S/fr0/run

#VGA(7)
echo "VGA start"
cd ../../system_menu/VGA/実行用
./Syspage.sh
cd ../../../resources/variants
mkdir -p NB7-TW01B-V1-S/fr0/run
cp ../../system_menu/VGA/実行用/*.ipw NB7-TW01B-V1-S/fr0/run
cp ../../system_menu/VGA/実行用/*.txt NB7-TW01B-V1-S/fr0/run

#SVGA(10)
echo "SVGA start"
cd ../../system_menu/SVGA/実行用
./Syspage.sh
cd ../../../resources/variants
mkdir -p NB10-TW01B-V1-S/fr0/run
cp ../../system_menu/SVGA/実行用/*.ipw NB10-TW01B-V1-S/fr0/run
cp ../../system_menu/SVGA/実行用/*.txt NB10-TW01B-V1-S/fr0/run

#XGA(15)
echo "XGA start"
cd ../../system_menu/XGA/実行用
./Syspage.sh
cd ../../../resources/variants
mkdir -p NB15-TW01B-V1-S/fr0/run
cp ../../system_menu/XGA/実行用/*.ipw NB15-TW01B-V1-S/fr0/run
cp ../../system_menu/XGA/実行用/*.txt NB15-TW01B-V1-S/fr0/run