// @(h) CNTbase.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		ランからの要求(初期化要求、終了要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MEMFREE( mem ) if( mem ){ free( mem ); mem = NULL;}

/**
 * CNTPartsInitの説明 \n
 * 部品情報の初期化を行う \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	0 \n
 *
 */
long CNTPartsInit( void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;
	void* pMem = NULL;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)pMem;

//	int nLang = IPSSGetLanguageNum(pHandle);
//	for(int i = 0; i < nLang; i++ ){
//		partsData->pnFontIndex[i] = 0;
//	}

	// 表示／非表示間接指定時の動作
	if (partsData->addrCtrlDisp.nType < TYPE_LOCAL) {
		partsData->nIndirectDisp = 0;
	}

	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){	
		if(partsData->addrFlicker.nType==TYPE_WORD)
			IPSSPartsStartFlicker(pHandle, partsData->wFlickerIndex);
	}	
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,partsData->szLibName,0);

	partsData->nInit = 1;
	
	partsData->nFontIndex = 1;	// Default Font is "Standard"
	partsData->nInitCap = 1;

	return 0;
}

/**
 * CNTPartsQuitの説明 \n
 * 部品情報の終了処理を行う \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	0 \n
 *
 */
long CNTPartsQuit( void* pHandle )
{
	return 0;
}


/**
 * CNTLoadの説明 \n
 * @param void			*pHandle	I:部品ハンドル
 * @param FILE			*fp			I:ファイルポインタ
 * @param void			*pSrc		O:データ読込み先
 *
 * @return	0  : 正常 \n
 *			-1 : メモリ領域確保失敗\n
 *			-2 : その他ファイル読み出し異常
 *
 */
long CNTLoad( void* pHandle, FILE* fp )
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;

	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	if (partsData == NULL) {
		return -1;
	}

#ifdef _LINUX
	//マルチコンテンツ部品情報ロード
	if (get_PANEL_MULTICONTENTS_PARTS(partsData, fp) != 1) {
		return -2;
	}
	//マルチコンテンツ部品情報エンディアン変換処理
	chg_PANEL_MULTICONTENTS_PARTS(partsData);
#else
	if(IPSSfread(partsData, sizeof(PANEL_MULTICONTENTS_PARTS), 1, fp) != 1) {
		return -2;
	}
#endif
	
	partsData->ppnlRelation = NULL;
	partsData->ppnlCaption = NULL;
	partsData->ppnlBackColor = NULL;

	//コンテンツ関連情報ロード
	if (partsData->wRelationNum > 0) {
		//コンテンツ関連情報格納領域確保
		partsData->ppnlRelation = (PPANEL_CONTENTS_RELATION)malloc(partsData->wRelationNum * sizeof(PANEL_CONTENTS_RELATION));
		if (partsData->ppnlRelation == NULL) {
			return -1;
		}
		
		for (int i = 0; i < partsData->wRelationNum; i++) {
			//コンテンツ関連情報ロード
#ifdef _LINUX
			if(get_PANEL_CONTENTS_RELATION(&(partsData->ppnlRelation[i]), fp) != 1) {
				free(partsData->ppnlRelation);
				return -2;
			}
			//コンテンツ関連情報エンディアン変換処理
			chg_PANEL_CONTENTS_RELATION(&(partsData->ppnlRelation[i]));
#else			
			if (IPSSfread(&(partsData->ppnlRelation[i]), sizeof(PANEL_CONTENTS_RELATION), 1, fp) != 1) {
				free(partsData->ppnlRelation);
				return -2;
			}
#endif
		}	
	}

	//背景色情報ロード
	if (partsData->wBackColorNum > 0) {
		//背景色情報格納領域確保
		partsData->ppnlBackColor = (PPANEL_CONTENTS_COLOR)malloc(partsData->wBackColorNum * sizeof(PANEL_CONTENTS_COLOR));
		if (partsData->ppnlBackColor == NULL) {
			MEMFREE(partsData->ppnlRelation);
			return -1;
		}
		
		for (int i = 0; i < partsData->wBackColorNum; i++) {
			//背景色情報ロード
#ifdef _LINUX
			if(get_PANEL_CONTENTS_COLOR(&(partsData->ppnlBackColor[i]), fp) != 1) {
				free(partsData->ppnlBackColor);
				MEMFREE(partsData->ppnlRelation);
				return -2;
			}
			//背景色情報エンディアン変換処理
			chg_PANEL_CONTENTS_COLOR(&(partsData->ppnlBackColor[i]));
#else
			if (IPSSfread(&(partsData->ppnlBackColor[i]), sizeof(PANEL_CONTENTS_COLOR), 1, fp) != 1) {
				free(partsData->ppnlBackColor);
				MEMFREE(partsData->ppnlRelation);
				return -2;
			}
#endif
		}	
	}

	//フォント情報ロード
	if (partsData->wFontNum > 0) {
		//フォント情報格納領域確保
		partsData->ppnlCaption = (PPANEL_CONTENTS_CAPTION)malloc(partsData->wFontNum * sizeof(PANEL_CONTENTS_CAPTION));
		if (partsData->ppnlCaption == NULL) {
			MEMFREE(partsData->ppnlBackColor);
			MEMFREE(partsData->ppnlRelation);
			return -1;
		}

		for (int i = 0; i < partsData->wFontNum; i++) {
			//フォント情報ロード
#ifdef _LINUX
			if(get_PANEL_CONTENTS_CAPTION(&(partsData->ppnlCaption[i]), fp) != 1) {
				free(partsData->ppnlCaption);
				MEMFREE(partsData->ppnlBackColor);
				MEMFREE(partsData->ppnlRelation);
				return -2;
			}
			//フォント情報エンディアン変換処理
			chg_PANEL_CONTENTS_CAPTION(&(partsData->ppnlCaption[i]));
#else
			if (IPSSfread(&(partsData->ppnlCaption[i]), sizeof(PANEL_CONTENTS_CAPTION), 1, fp) != 1) {
				free(partsData->ppnlCaption);
				MEMFREE(partsData->ppnlBackColor);
				MEMFREE(partsData->ppnlRelation);
				return -2;
			}
#endif
		}	
	}

	return 0;
}
