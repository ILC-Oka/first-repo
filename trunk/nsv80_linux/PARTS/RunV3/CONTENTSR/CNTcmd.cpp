   // @(h) CNTcmd.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		ランからの要求(モニタ登録、モニタ要求)に対応する関数群を集めたものである。
//

// 作成     2007.02.08 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


BOOL CNTSetupContents( void* pHandle );
extern BOOL CNTDeleteAllListData( PPANEL_CONTENTS_SPLIT* pHead, PPANEL_CONTENTS_SPLIT* pTail );
/**
 * stwcstokの説明 \n
 * コンテンツに表示する文字列を１行列ごと分解する \n
 *  \n
 *
 * @param static WCHAR *	string	I:コンテンツに表示する文字列
							string	I:区切り文字\n
 *
 * @return	token 分解した文字列
 *			NULL				:\n
 * @todo 1.	2011.05.12 [APT11-002] 改行を一度見つけた場合、処理を抜けるように修正\n
 */
#ifdef _LINUX
static WCHAR * stwcstok (
        WCHAR * string,
        const WCHAR * control
        )
{
        WCHAR *token;
        const WCHAR *ctl;
        static WCHAR *nextoken;
		//todo 1 検索回数を確認する変数を追加
		int cunt = 0;
        /* If string==NULL, continue with previous string */
        if (!string)
                string = nextoken;

        /* Find beginning of token (skip over leading delimiters). Note that
         * there is no token iff this loop sets string to point to the terminal
         * null (*string == '\0') */
		/* 0x0A '\n' special deal */ 

        while (*string) {
                for (ctl=control; *ctl && *ctl != *string && *string != 0x0A; ctl++)
                        ;
                if (!*ctl) break;
			//todo 1 検索対象を1回見つけると抜けるように修正
			if( cunt!=0 ){
				break;
			}
			cunt++;
                string++;
        }

        token = string;

        /* Find the end of the token. If it is not the end of the string,
         * put a null there. */
        for ( ; *string ; string++ ) {
                for (ctl=control; *ctl && *ctl != *string && *string != 0x0A; ctl++)
                        ;
                if (*ctl) {
                        *string++ = '\0';
                        break;
                }
        }

        /* Update nextoken (or the corresponding field in the per-thread data
         * structure */
        nextoken = string;

        /* Determine if a token has been found. */
        if ( token == string )
                return NULL;
        else
                return token;
}
#endif

/**
 * CNTDeviceInitの説明 \n
 * 部品内で使用する全ての通信アドレスの初期化を行う \n
 * 通信アドレス構造体(ADDRESS_NUMM)からモニタ値格納構造体(NUM_NUM_RUN)へ変換する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE\n
 *
 */
BOOL CNTDeviceInit( void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;
	
	PANEL_CONTENTS_IF pnlContentsInfo = {0};
	
	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	
	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。

	// コンテンツ情報I/F構造体を取得する
	IPSSGetContentsInfo(pHandle, partsData->wPage, &pnlContentsInfo);
	// コンテンツ切換アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrContents,
									&pnlContentsInfo.addrContents);

	// 外部制御アドレス
	if (pnlContentsInfo.wContentsControl) {
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrControl,
										&pnlContentsInfo.addrControl);
	}

	// 周辺枠連動アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFrame,
									&partsData->addrFrame);

	// フリッカ開始アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker,
									&partsData->addrFlicker);

	// 表示／非表示間接指定アドレス
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp,
									&partsData->addrCtrlDisp);	

	return TRUE;
}

/**
 * CNTLocalInitの説明 \n
 * 部品内で使用する全ての通信アドレスの初期化を行う \n
 * 通信アドレス構造体(ADDRESS_NUMM)からモニタ値格納構造体(NUM_NUM_RUN)へ変換する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE \n
 *
 */
BOOL CNTLocalInit( void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;
	PANEL_CONTENTS_IF pnlContentsInfo = {0};
	
	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);

	// コンテンツ情報I/F構造体を取得する
	IPSSGetContentsInfo(pHandle, partsData->wPage, &pnlContentsInfo);
	
	// コンテンツ切換アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrContents, &pnlContentsInfo.addrContents, CHECK_CHANNEL );

	// 外部制御アドレス
	if (pnlContentsInfo.wContentsControl) {
		IPSSDeviceAdr2Local(pHandle, &partsData->numrControl,
										&pnlContentsInfo.addrControl, CHECK_BOOL );
	}

	// 周辺枠連動アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFrame,
									&partsData->addrFrame, CHECK_BOOL );

	// フリッカ開始アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker,
									&partsData->addrFlicker, CHECK_BOOL );

	// 表示／非表示間接指定アドレス
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp,
									&partsData->addrCtrlDisp, CHECK_BOOL );
	
	if( partsData->addrCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}


/**
 * CNTDataGetの説明 \n
 * モニタ値を取得し、前回値と比較して変化の有無を確認する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	1 : 変化有り\n
 *			0 : 変化無し\n
 * @todo 1. 2006.10.16 [NSV670]ONディレイ追加 \n
 * @todo 2. 2007.04.25 [NSV700]コンテンツ機能不具合No.005\n
 *								Screen Page00000（アドレス空白）を起動画面に設置する時に、
 *								テストランをすると、画面Screen Page00000が正常に表示されることができない
 * @todo 3. 2007.04.27 [NSV700]コンテンツ機能不具合No.014
 *								切換指示のアドレスは制御機能がないで、コンテンツ切り替えアドレスの値が変化される。\n
 * @todo 4. 2008.02.13 [NSV7003]APT07-064不具合修正に関して横展開（同種の不具合となるため修正）
 */
BOOL CNTDataGet( void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;
	PANEL_CONTENTS_IF pnlContentsInfo = {0};
	short nChanged = 0;  // 表示に関連するアドレスの値に変更があった場合「１」、変更がない場合「0」。
	short nDisp = 0;     // モニタ値取得前、後と共に部品を表示しない場合「0」、それ以外の場合「1」。
	short nContents = 0; // コンテンツ切換アドレスの確認	
	WORD wContents = 0;	 // コンテンツ切換アドレスの値	　
	WORD wData = 0; 
	int nCurLang = 0;
	int i = 0;

	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);

	// コンテンツ情報I/F構造体を取得する
	IPSSGetContentsInfo(pHandle, partsData->wPage, &pnlContentsInfo);
	
	// フリッカ開始タイミングの確認
	if (partsData->wFlickerIndex > 0) {
		// フリッカアドレス値取得
		if (IPSSSetNumrData(pHandle, &partsData->addrFlicker,
			&partsData->numrFlicker, TYPE_NON)) {
			IPSSIsNumrData(&partsData->numrFlicker, (void*)&wData);
			wData = wData & 1;
			// フリッカを開始する
			if (wData == 1) {
				IPSSPartsStartFlicker(pHandle, partsData->wFlickerIndex);
			} else {
				// フリッカを終了する
				IPSSPartsEndFlicker(pHandle);
				partsData->nBlink = 0;
				nChanged = 1;
			}
		}
	}

	// 周辺枠ON/OFF連動アドレスの確認
	if (partsData->nFrameOnOff == 1) {
		if (IPSSSetNumrData(pHandle, &partsData->addrFrame, 
								&partsData->numrFrame, TYPE_NON)) {
			nChanged = 1;
		}
	}

	// 表示／非表示間接指定アドレスの確認
	nDisp = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	// 表示制御用アドレス値取得
	if (IPSSSetNumrData(pHandle, &partsData->addrCtrlDisp, 
								&partsData->numrCtrlDisp, TYPE_NON)) {
		nChanged = 1;
	}
	nDisp |= IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);

	// 外部制御アドレスの確認
	if (pnlContentsInfo.wContentsControl) {
		/// 画面ヘッダ部のコンテンツ外部制御アドレス確認
		IPSSSetNumrData( pHandle, &pnlContentsInfo.addrControl,
				&partsData->numrControl, TYPE_NON );
		IPSSIsNumrData(&partsData->numrControl, (void*)&wData);
		wData = wData & 1;
		if (wData == 0) {
			nChanged = 0;
			return FALSE;
		}
	}

	// コンテンツ切換アドレスの確認
	if (pnlContentsInfo.addrContents.nType > TYPE_WORD) {	// コンテンツ切換アドレスあり
		/// 画面ヘッダ部のコンテンツ切換アドレス確認
		if (IPSSSetNumrData(pHandle, &pnlContentsInfo.addrContents,
			&partsData->numrContents, TYPE_NON )) {
			IPSSIsNumrData(&partsData->numrContents, (void*)&wContents);
			nContents = 1;
			partsData->nInitCap = 1;
		}
	} else {
		if (partsData->pContents) {
			// todo 4. 更新フラグ設定
			if (nChanged & nDisp) {
				partsData->nChanged = 1;
			}
			return TRUE;
		}
		partsData->nInitCap = 1;
		nContents = 1;
	}

	// 銘板番号確認
	nCurLang = IPSSGetCurrentLanguage(pHandle);

	// コンテンツ切換、または銘板番号に変更
	if (nContents == 1 || nCurLang != partsData->wContentsLang) {
		// 現在表示中のコンテンツを破棄する
		IPSSReleaseContents(pHandle, (void**)&partsData->pContents);
		// コンテンツ切換アドレスの値（コンテンツ番号）をBCD/BIN変換する。
		IPSSIsNumrData(&partsData->numrContents, (void*)&wContents);
		if( IPSSCnvIndirectBcdBin( pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wContents ) ){
			// コンテンツ関連付け情報を確認する		
			for (i=0; i<partsData->wRelationNum; i++) {
				// コンテンツを取得する
				if (partsData->ppnlRelation[i].wContents == wContents) {
					partsData->pContents = IPSSGetContents(pHandle, partsData->wDispType, PANEL_CONTENTS_SCREEN,
								partsData->ppnlRelation[i].wIndex, 0/*番号(未使用)*/, nCurLang, partsData->wPage);
					break;
				}
			}	

			// フォント情報を確認する
			partsData->nFontIndex = 1;
			for (i=0; i<partsData->wFontNum; i++ ) {
				if (partsData->ppnlCaption[i].wContents == wContents && 
					partsData->ppnlCaption[i].wLang == nCurLang) {
					partsData->nFontIndex = partsData->ppnlCaption[i].font.wIndex;
					break;
				}
			}
		}

		// コンテンツ番号をセットする
		partsData->wContents = wContents;

		// 銘板番号をセットする
		partsData->wContentsLang = nCurLang;

		// コンテンツ表示情報をセットアップする
		CNTSetupContents(pHandle);	

		// 更新フラグをセットする
		nChanged = 1;
	}

	// 更新フラグ設定
	if (nChanged & nDisp) {
		partsData->nChanged = 1;
	}
	
	partsData->nInit = 0;

	return TRUE;
}

/**
 * CNTSetupContentsの説明 \n
 * コンテンツ表示に必要な情報を作成する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE  : 正常 \n
 *			FALSE : 異常発生 \n
 *
 * @todo 1.	2007.05.10 [NSV700] きれいなフォント 文字の長さを1文字ずつ計算する。
 * @todo 2. 2011.05.16 [APT11-02] コンテンツ文字列に連続改行が有る場合、改行が表示されるように修正\n\n
 */
BOOL CNTSetupContents( void* pHandle )
{
	RECT rIn		= {0};
	long lContentsWidth = 0;
	long lContentsHeight = 0;
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;

	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);

	// コンテンツ表示領域
	IPSSGetMyRect(pHandle, &partsData->rContentsArea);

	// コンテンツサイズ
	memset(&partsData->rContentsSize, 0x00, sizeof(RECT));
	
	// 縦方向表示開始位置／行
	partsData->wVPos = 0;

	// 横方向表示開始位置
	partsData->wHPos = 0;

	// 文字列コンテンツの分解リスト先頭
	// 文字列コンテンツの分解リスト末尾
	CNTDeleteAllListData(&partsData->pStrSplitHead, &partsData->pStrSplitTail);

	// 文字列コンテンツの表示開始位置
	partsData->pStrPos = NULL;

	// 文字列コンテンツ表示可能行数
	partsData->wStrLine = 0;

	// 文字列コンテンツの総行数
	partsData->wStrLineMax = 0;

	if (partsData->pContents == NULL) {
		return FALSE;
	}

	// コンテンツを表示できる領域を計算する
	IPSSDrawBox(pHandle, 0, 0, &partsData->rContentsArea, &rIn, 0, -1, -1, partsData->nOutlineSize,
		-1, -1, (partsData->nOutline)? partsData->wOutlineCol[2]:-1);
	if (partsData->nHScroll) {
		rIn.bottom -= partsData->wHScrollHeight;
	}
	if (partsData->nVScroll) {
		rIn.right -= partsData->wVScrollWidth;
	}
	rIn.bottom--;
	rIn.right--;
	rIn.left++;
	rIn.top++;
	partsData->rContentsArea = rIn;

	lContentsWidth = partsData->rContentsArea.right - partsData->rContentsArea.left;
	lContentsHeight = partsData->rContentsArea.bottom - partsData->rContentsArea.top;
	partsData->rContentsSize.left = partsData->rContentsArea.left;
	partsData->rContentsSize.top = partsData->rContentsArea.top;
	
	// 表示するコンテンツのサイズを計算する
	if (partsData->wDispType == 1) {
		// 表示データ：画像
		TCHAR szFullPath [MAX_PATH+1] = {0};
#ifdef _LINUX
		char cFullPath[MAX_PATH*2+1] = {0};
		/* 間接指定用ファイル名が登録されている。ｻｲｽﾞが0以外でﾌｧｲﾙ名が入ってる場合のみ実施 */
		/* /fr1パスつきのファイル名を作成する。MULTIBYTEファイル名で作成 */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)partsData->pContents,
							-1, cFullPath, sizeof(cFullPath), NULL, NULL);
		_stprintf( szFullPath, ("%s"),MakeFromPath1(cFullPath, 0) );
#else
		_stprintf(szFullPath, _T("%s\\%s"), IPSSGetProjectPath(pHandle), partsData->pContents);
#endif
		if (IPSSGetContentsImageSize(pHandle, szFullPath, &rIn)) {
			partsData->rContentsSize.right = partsData->rContentsSize.left + rIn.right;
			partsData->rContentsSize.bottom = partsData->rContentsSize.top + rIn.bottom;
		}
	} else {
		// 文字列
		size_t nXPoint = 0;	// 横ピクセル数
		size_t nYPoint = 0;	// 縦ピクセル数
		TCHAR* pPara = NULL;
		WORD wStrLineMax = 0;// 文字列コンテンツの総行数
		size_t lMaxLineWidth		= 0;	
		IPSS_CAPTION ipssCaption = {0};
		int i = 0;

		PANEL_CONTENTS_SPLIT* pSplitData = NULL;
		PANEL_CONTENTS_CAPTION	 Caption;

		//フォントの初期値をセットする。
		memset(&Caption, 0, sizeof(PANEL_CONTENTS_CAPTION));
		Caption.nCaptionAttrH	= 1;			// 横位置 左
		Caption.nCaptionOfstH	= 0;			// 横オフセット無し
		Caption.nCaptionAttrV	= 0;			// 縦位置 中央
		Caption.nCaptionOfstV	= 0;			// 縦オフセット無し
		Caption.font.wIndex		= 1;			// Standard
		Caption.font.nFontPoint = (short)0x8101;// １×１
		Caption.font.wFontStyle = 0;			// 太字、斜体無し
		Caption.font.bFontColor = 0;			// フォント色 黒
		
		for (i=0; i < partsData->wFontNum; i++) {
		   if (partsData->ppnlCaption[i].wLang == partsData->wContentsLang && 
			   partsData->ppnlCaption[i].wContents == partsData->wContents) {
			   Caption = partsData->ppnlCaption[i];
			  break;
		   }
		} 

		ipssCaption.font.bFontColor = Caption.font.bFontColor;
		ipssCaption.font.nFontPoint = Caption.font.nFontPoint;
		ipssCaption.font.wFontStyle = Caption.font.wFontStyle;
		if(i >= partsData->wFontNum || 
			partsData->ppnlCaption[i].font.wIndex >= sizeof( font_index ) / sizeof( font_index[0] ) ) {
			_stprintf(ipssCaption.font.szFontName, ("Standard"));
		} else {
			_stprintf( ipssCaption.font.szFontName, font_index[partsData->ppnlCaption[i].font.wIndex].szFontName );
		}
		ipssCaption.nCaptionAttrH = Caption.nCaptionAttrH;
		ipssCaption.nCaptionAttrV = Caption.nCaptionAttrV;
		ipssCaption.nCaptionOfstH = Caption.nCaptionOfstH;
		ipssCaption.nCaptionOfstV = Caption.nCaptionOfstV;
		
		// 文字列コンテンツ分解
	    TCHAR szSymbol[10] = {0};
		TCHAR* pString = NULL;
#ifdef _UNICODE
		pString = ( TCHAR* )calloc( ( _tcslen( partsData->pContents ) + 1 ), sizeof( TCHAR ) );
#else
		pString = ( TCHAR* )calloc( ( _tcslen(partsData->pContents ) * 2 + 1 ), sizeof( TCHAR ) );
#endif
		if (pString != NULL) {
			_tcscpy(pString, partsData->pContents);
		} else {
			return FALSE;
		}
	    _stprintf(szSymbol, ("\r\n"));
#ifdef _LINUX
		pPara = stwcstok(partsData->pContents, szSymbol);
#else
		pPara = _tcstok(partsData->pContents, szSymbol);
#endif
		if (pPara == NULL) {	// Only one line
			pPara = partsData->pContents;
		}
				// todo 1. 取得位置の変更
				nXPoint = IPSSGetFontWidth(pHandle, &ipssCaption, pPara );
				nYPoint = IPSSGetFontHeight(pHandle, &ipssCaption, pPara );

		while (pPara != NULL) {
			if (partsData->nTurn) {	// 折り返し表示有
				TCHAR szSFont[2] = {0};
				int nWidth = 0;
				TCHAR* pStr = pPara;
				TCHAR* pStart = pStr;
				int k = 0;
				int count= 0;
				//todo2 改行の場合 折り返し表示有りでも折り返し無と同じ処理を行うように修正
				if(*pStr == '\0'){
					pSplitData = ( PANEL_CONTENTS_SPLIT* )calloc( 1, sizeof( PANEL_CONTENTS_SPLIT ) );
					if (pSplitData == NULL) {
						return FALSE;
					}
					pSplitData->pStart = pPara;
					pSplitData->pPos = pPara;
					pSplitData->pEnd = pPara + _tcslen(pPara) - 1;
					
					CNTAddListData( &partsData->pStrSplitHead, &partsData->pStrSplitTail, pSplitData );
					wStrLineMax++;
					
					// 2007.07.03 文字列の幅はライブラリに渡して求める
					lMaxLineWidth = max( IPSSGetStringWidth( pHandle, &ipssCaption, pPara ), lMaxLineWidth );
					
				}
				while (*pStr != '\0') {
					// todo 1. 取得位置を変更
					nXPoint = IPSSGetFontWidth(pHandle, &ipssCaption, pStr );
					nYPoint = IPSSGetFontHeight(pHandle, &ipssCaption, pStr );
					
					nWidth += (int)nXPoint;
					if (nWidth >= lContentsWidth || *(pStr+1)=='\0') {
						wStrLineMax++;
						nWidth = (int)nXPoint;
						pSplitData = (PANEL_CONTENTS_SPLIT*)malloc(sizeof(PANEL_CONTENTS_SPLIT));
						if (pSplitData == NULL) {
							return FALSE;
						}
						memset(pSplitData, 0, sizeof(PANEL_CONTENTS_SPLIT));
						pSplitData->pStart = pStart; // 矩形の幅より小さいである。
						pSplitData->pPos = pSplitData->pStart;
						if (*(pStr+1)=='\0') {
							pSplitData->pEnd = pStr;
						} else {
							pSplitData->pEnd = pStr - 1;
						}
						CNTAddListData(&partsData->pStrSplitHead, &partsData->pStrSplitTail, pSplitData);
						pStart = pStr;
					}
					
					pStr++;
				}
			} else {
				pSplitData = ( PANEL_CONTENTS_SPLIT* )calloc( 1, sizeof( PANEL_CONTENTS_SPLIT ) );
				if (pSplitData == NULL) {
					return FALSE;
				}

				pSplitData->pStart = pPara;
				pSplitData->pPos = pPara;
				pSplitData->pEnd = pPara + _tcslen(pPara) - 1;

				CNTAddListData(&partsData->pStrSplitHead, &partsData->pStrSplitTail, pSplitData);
				wStrLineMax++;
				
				// 2007.07.03 文字列の幅はライブラリに渡して求める
				lMaxLineWidth = max( IPSSGetStringWidth( pHandle, &ipssCaption, pPara ), lMaxLineWidth );
				
			}
#ifdef _LINUX
			pPara = stwcstok(NULL, szSymbol);
#else
			pPara = _tcstok(NULL, szSymbol);
#endif
		}
	
		partsData->wStrLine = (WORD)((lContentsHeight/nYPoint)==0 ? 1 : (lContentsHeight/nYPoint));

		// 文字列コンテンツの総行数
		partsData->wStrLineMax = wStrLineMax;

		// 文字列を全て含んだ領域をコンテンツのサイズとする
		if (partsData->nTurn) {	// 折り返し表示有
			partsData->rContentsSize.right = partsData->rContentsArea.right;
		} else {
			partsData->rContentsSize.right = (long)(partsData->rContentsSize.left + lMaxLineWidth);
		}
		partsData->rContentsSize.bottom = (long)(partsData->rContentsSize.top + partsData->wStrLineMax * nYPoint);

		_tcscpy(partsData->pContents, pString);
		free(pString);
		pString = NULL;
	}

	partsData->pStrPos = partsData->pStrSplitHead;
	
	return TRUE;
}

