/** @file
	@brief 通信プロセスメインクラス
*/
#include <stdio.h>

int makeRun_CprocDataMod(void);
int DMMakeDatMod(void);
int TagListDatMod(void);

int (*makeDataMod[])(void) = {
	makeRun_CprocDataMod,
	DMMakeDatMod,
	TagListDatMod,
	0
};
/** 
	@brief 通信プロセス メイン処理
*/
int main(void)
{
	int i = 0;
	int ret = 1;
	while(makeDataMod[i]){
		ret = makeDataMod[i]();
		if (0 > ret) {
			break;
		}
		i++;
	}
	return ret;
}


