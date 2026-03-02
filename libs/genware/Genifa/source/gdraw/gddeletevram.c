#include <stdlib.h>
#include <string.h>
#include <genifa.h>

/*
*
*   <histroy>:  0.00          インタフェース作成
*				1.00			関数作成			
*
*	<summary>:	仮想VRAMの開放
*
*	<parameter>:	(i) HGVRAM hVram;	:VRAM構造体
*
*	<return>:	VRAMハンドル
*
*	<description>:	VRAM構造体で設定した
*
*	<in/out>:		in:
*						pVram:
*							VRAMハンドル
*					out:
*/
void	GDDeleteVram( HGVRAM hVram )
{
	GVram *pgvVram;

	/* GVram構造体を取得し初期化を実施 */
	pgvVram = ( GVram* )hVram;
	
	if( pgvVram == NULL ){
#ifdef CHECK_PARAMETER
		GABORTERROR (1, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return;
	}

	if( pgvVram->nType != MEMORY_SCREEN ){
#ifdef CHECK_PARAMETER
		GABORTERROR (1, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return;
	}

/* 	if( pgvVram->pPalette ){ */
/* 		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram->pPalette ); */
/* 	} */
	if( pgvVram->pcFrameBuffer ){
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram->pcFrameBuffer );
	}
	GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram );
}
