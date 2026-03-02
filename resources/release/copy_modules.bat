cd /d %~dp0
copy ..\develop\libs\FgwLinux\Release\binARM\Sway fr0\fgw

copy ..\develop\libs\CIPCore\ARM\lib\libCIPcoreApiLib.so fr0\run
copy ..\develop\libs\CIPCore\ARM\bin\CIPCore fr0\fgw
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessCS1Inner.so fr0\run\libEmAccessCS1Inner.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessFile.so fr0\run\libEmAccessFile.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessFINS.so fr0\run\libEmAccessFINS.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessFRAM.so fr0\run\libEmAccessFRAM.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessFRAMSwap.so fr0\run\libEmAccessFRAMSwap.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessNoEvent.so fr0\run\libEmAccessNoEvent.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessShmem.so fr0\run\libEmAccessShmem.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessShSwap.so fr0\run\libEmAccessShSwap.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessSRAM.so fr0\run\libEmAccessSRAM.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libEmAccessWOESwap.so fr0\run\libEmAccessWOESwap.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libFgwApp.so fr0\run\libFgwApp.so.2.8
copy ..\develop\libs\FgwLinux\Release\libARM\libFgwScm.so fr0\run
copy ..\develop\libs\FgwLinux\Release\binARM\FgwEtn fr0\fgw
copy ..\develop\libs\FgwLinux\Release\binARM\FgwUSB fr0\fgw

copy ..\develop\trunk\backlight\Release\backlight fr0\run
copy ..\develop\trunk\BatChk\Release\BatChk fr0\run
copy ..\develop\trunk\buzzer\Release\buzzer fr0\run
copy ..\develop\trunk\cproc_linux\Release\cproc_linux fr0\run
copy ..\develop\trunk\FINSAPT\Release\Finsapt fr0\run
copy ..\develop\trunk\makedatamod_linux\Release\makedatamod_linux fr0\run
copy ..\develop\trunk\NS_Launch\Release\NS_Launch fr0\run
copy ..\develop\trunk\nsv80_linux\Release\nsv80_linux fr0\run
copy ..\develop\trunk\sdmd\Release\sdmd fr0\run
copy ..\develop\trunk\sendmode\Release\sendmode fr0\run
copy ..\develop\trunk\trendproc\Release\trendproc fr0\run
rem copy ..\develop\libs\TS_20\ts_20 usr\bin
rem copy ..\develop\libs\TS_20\getnsmodel usr\bin

