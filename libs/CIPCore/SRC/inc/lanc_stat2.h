#include <sys/types.h>

struct LancStat2 {
	unsigned long	IF_speed;		/* 単位:Mbps */
	long			IF_flags;		/* Interface Flags */
	/*--------------------------------------------------------------------------------*/
	void*			raw;		/* PHY MIIレジスタの加工前データの格納先ポインタ */
};

/*
**	デバイスドライバから読み出したPHY MIIレジスタの生データが必要な場合、
**	struct exState_SP91C111の実領域を確保し、その領域へのポインタをrawに
**	設定すること。
**	生データが不要であれば、rawにNULLを設定してAPI関数をコールすること。
**	もし、不正なポインタを渡すと、その領域が8バイト書き換えられて破壊される。
*/

#ifdef __cplusplus
extern "C" {
#endif

	error_code	lanc_stat2( struct LancStat2* exs );

#ifdef __cplusplus
}
#endif
