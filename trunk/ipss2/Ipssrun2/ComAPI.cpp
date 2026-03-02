// ============================================================================
// @(h) ComAPI.cpp
/*
	INTACORE for OS-9
*/

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "IPSSCommonInclude.h"
#include "comp_fread.h"	

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* XXX */

size_t IPSSfread_sh( void *buffer, size_t size, size_t count, FILE *fp)
{
	return( fread( buffer, size, count, fp ) );
}
