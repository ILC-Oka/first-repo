// ============================================================================
// @(h) UTILS.cpp	00.10.12 s.nakamura 図形のフリッカはSBのON・OFFで制御せずに図形のプロパティの
//										フリッカ設定のみを参照して動く仕様変更に対応
// @(h) UTILS.cpp [SAKAUE_2000_10_05  実数データとしてOKかどうかの判定を追加する]
// @(h) UTILS.cpp

// ※このソースにはこれ以上ユーティリティ関数を記述しないこと。
// （ファイル名はUtil.cppだが、中身はNUM_NUM系操作I/Fのため）
// 関数仕様に合わせてIPSSUtil.cppもしくはファイルを新規作成すること。

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
//
//	ユーティリティファイル
//
#include "IPSSCommonInclude.h"
#include "comp_fread.h"		// 圧縮画面ﾌｧｲﾙ展開改良(Comp_Fread)用
#include "host.h"
#include "Apt_CommRun.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static int bLocalIndex;		// Local deviceのindex付きが有るか

///////////////////////////////////////////////////////////////////
/**
* PPANEL_RUN_GLOBALよりリソースインスタンスを取得し、LoadStringを
* 呼び出す。（LoadStringのラップ関数）
*
* @param	PPANEL_RUN_GLOBAL	pprgGlobal <BR>
*						I : RUN共通外部変数
* @param	DWORD	dwID <BR>
*						I : リソースID
* @param	_TCHAR*	pszStr <BR>
*						O : リソース文字列
*
* @return	int		取得した文字数
*
* @author	98-09-17    普家浩文
* @note		文字列長は、STRING_MAX で宣言してあること
*
* @todo 1. 2005.02.16 [WinRun] テストラン クラス化
* @todo 2. 2008.03.12 [NSV800] OMRONRなどからはインスタンスがNULLで取得できないため、
*							   CMDLL.cppで取得したPANEL_RUN_GLOBALを使用する。
*/
int WINAPI PNLLoadStringGlobal(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, _TCHAR *pszStr)
{
	ASSERT(pprgGlobal != NULL);
	return ( LoadString(pprgGlobal->getresourceinstance(), dwID, pszStr, STRING_MAX) );
}


// MODULE   : PNLLoadStringWindow
// ABSTRACT : 文字列のロード
// FUNCTION :
// NOTE     : 文字列長は、STRING_MAX で宣言してあること
// RETURN   :
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLLoadStringWindow(PPANEL_RUN_WINDOW pprwGlobal, DWORD dwID, _TCHAR *pszStr)
{
	ASSERT(pprwGlobal != NULL);
	return ( LoadString(pprwGlobal->getrunglobal()->getresourceinstance(), dwID, pszStr, STRING_MAX ) );
}



// MODULE   : PNLSplitProjectPath
// ABSTRACT : プロジェクトフルパスをパスとファイル名に分解
// FUNCTION :
// NOTE     :
// RETURN   :
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLSplitProjectPath( LPTSTR prjpath, LPTSTR prjname, LPCTSTR fpath )
{
	ASSERT(prjpath != NULL);
	ASSERT(prjname != NULL);
	ASSERT(fpath != NULL);
#ifdef	_LINUX
	// OS-9ではプロジェクトはF-ROM上なのでディレクトリ構造はなし
	*prjpath = '\0';
	lstrcpy( prjname, fpath );

#elif defined(_WIN32_WCE)
	int i;
	//	パスを切り離す
	for ( i = lstrlen(fpath) ; i >= 0 ; i-- )
	{
		if ( fpath[i] == '\\' )
		{
			lstrcpy(prjpath, fpath);
			prjpath[i] = '\0';
			lstrcpy(prjname, &fpath[i+1]);
			break;
		}
	}
	//	拡張子を切り離す
	for ( i = lstrlen(prjname) ; i >= 0 ; i-- )
	{
		if ( prjname[i] == '.' )
			prjname[i] = '\0';
	}
#else
	_TCHAR ext1[_MAX_EXT+1];
	_TCHAR fn1[_MAX_FNAME+1];
	_TCHAR dir1[_MAX_PATH+1];
	_TCHAR drive1[_MAX_DRIVE+1];
	_tsplitpath(fpath, drive1, dir1, fn1, ext1 );
	if( lstrlen( dir1 ) ) dir1[lstrlen( dir1 )-1] = 0;
	_stprintf( prjpath, TEXT("%s%s"), drive1, dir1 );
	_stprintf( prjname, TEXT("%s"),	fn1	);
#endif//_LINUX
}

/**
 * プロジェクトフルパスをパスとファイル名に分解する関数です。 \n
 *
 * @param LPSTR		prjpath \n
 *         O: プロジェクトパス
 * @param LPSTR		prjname \n
 *         O: ファイル名 \n
 * @param LPSTR		fpath \n
 *         I: ファイルフルパス \n
 *
 * @return short 0以上:データ型(0:未設定) / -1:無効
 *
 */
void WINAPI PNLSplitProjectPath( LPSTR prjpath, LPSTR prjname, LPSTR fpath )
{
	ASSERT(prjpath != NULL);
	ASSERT(prjname != NULL);
	ASSERT(fpath != NULL);
#ifdef	_LINUX
	// OS-9ではプロジェクトはF-ROM上なのでディレクトリ構造はなし
	*prjpath = '\0';
	strcpy( prjname, fpath );

#elif defined(_WIN32_WCE)
	int i;
	//	パスを切り離す
	for ( i = strlen(fpath) ; i >= 0 ; i-- )
	{
		if ( fpath[i] == '\\' )
		{
			lstrcpy(prjpath, fpath);
			prjpath[i] = '\0';
			lstrcpy(prjname, &fpath[i+1]);
			break;
		}
	}
	//	拡張子を切り離す
	for ( i = lstrlen(prjname) ; i >= 0 ; i-- )
	{
		if ( prjname[i] == '.' )
			prjname[i] = '\0';
	}
#else
	char ext1[_MAX_EXT+1];
	char fn1[_MAX_FNAME+1];
	char dir1[_MAX_PATH+1];
	char drive1[_MAX_DRIVE+1];
	_splitpath(fpath, drive1, dir1, fn1, ext1 );
	if( strlen( dir1 ) ) dir1[strlen( dir1 )-1] = 0;
	stprintf( prjpath, TEXT("%s%s"), drive1, dir1 );
	stprintf( prjname, TEXT("%s"),	fn1	);
#endif//_LINUX
}

// MODULE   : PNLIsNumValid
// ABSTRACT : NUM_NUM_RUNデータの有効／無効を確認
// FUNCTION :
// NOTE     :
// RETURN   : 0:無効
//			  1:有効(設定なし)
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLIsNumValid(PNUM_NUM_RUN pnumrV)
{
	ASSERT(pnumrV != NULL);
	if ( pnumrV->nType == TYPE_NON )
		return(1);								//	設定なし
	if ( pnumrV->nValid == 1 )
		return(1);								//	有効
	return(0);									//	無効
}

// MODULE   : PNLIsNumDisp
// ABSTRACT : NUM_NUM_RUNデータの有効／無効を確認
// FUNCTION :
// NOTE     :
// RETURN   : 0:非表示
//			  1:表示(設定なし)
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLIsNumDisp(PNUM_NUM_RUN pnumrV)
{
	ASSERT(pnumrV != NULL);
	char cData[10] = {0};
	if ( pnumrV->nType == TYPE_NON )
		return(0);								//	設定なし
	if ( pnumrV->nValid == 0 ){
		if(pnumrV->nType < TYPE_LOCAL)				// 定数の時はOK
			pnumrV->nValid = 1;
		else
			return(0);							//	無効
	}
	if ( PNLIsNumrData(pnumrV, cData) <= 0 )
		return(0);								//	無効

	if ( *((WORD *)cData) & 0x01 == 1 )
		return(1);								//	表示
	return(0);									//	非表示
}

/**
 * NUM_NUM_RUNデータの値を取得する関数です。 \n
 *
 * @param PNUM_NUM_RUN pnumrV \n
 *         I: 値を参照するNUM_NUM_RUNへのポインタ \n
 * @param void *pvData \n
 *         O: 値を格納するバッファ \n
 *
 * @return short 0以上:データ型(0:未設定) / -1:無効
 *
 * @see IPSSIsNumrData(),PNLIsNumDisp()
 *
 */
short WINAPI PNLIsNumrData(PNUM_NUM_RUN pnumrV, void *pvData)
{
	ASSERT(pnumrV != NULL);
	ASSERT(pvData != NULL);

	size_t sizeData;

	if ( pnumrV->nValid == 0 ){
		return(-1);					//	無効
	}

	switch(pnumrV->nType)
	{
		case TYPE_NON :             //  型未決定
			sizeData = 0;
			break;
		case TYPE_CHAR :            //  char型
			// 1バイト値だがCHANNEL型割付も可能なため、２バイト扱い
			sizeData = sizeof(SHORT);
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型
			// 1バイト値だがCHANNEL型割付も可能なため、２バイト扱い
			sizeData = sizeof(WORD);
			break;
		case TYPE_SHORT :           //  short型
			sizeData = sizeof(SHORT);
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			sizeData = sizeof(WORD);
			break;
		case TYPE_LONG :            //  long型
			sizeData = sizeof(long);
			break;
		case TYPE_ULONG :           //  unsigned long型
			sizeData = sizeof(ULONG);
			break;
		case TYPE_LINT :            //  long long型
			sizeData = sizeof(LONGLONG);
			break;
		case TYPE_ULINT :           //  unsigned long long型
			sizeData = sizeof(ULONGLONG);
			break;
		case TYPE_FLOAT :           //  float型
			sizeData = sizeof(float);
			break;
		case TYPE_DOUBLE :          //  double型
			sizeData = sizeof(double);
			break;
		case TYPE_LOCAL :           //  ローカルデバイス
			sizeData = sizeof(WORD);
			break;
		case TYPE_LOCALL :          //  ローカルデバイス
			sizeData = sizeof(LONG);
			break;
		case TYPE_LOCALLL :          //  ローカルデバイス
			sizeData = sizeof(double);
			break;
		case TYPE_TAGDEVICE:		//  タグデバイス
		case TYPE_TAGDEVICE_BOOL:
		case TYPE_TAGDEVICE_BYTE:
		case TYPE_TAGDEVICE_WORD:
		case TYPE_TAGDEVICE_LONG:
		case TYPE_TAGDEVICE_LONGLONG:
			TAG_DEBUG_PRINT("PNLIsNumrData Tag nType %d\n", pnumrV->nType);
			sizeData = GetAddressNumDataSize( pnumrV->nType );
			TAG_DEBUG_PRINT("PNLIsNumrData Tag Size %d\n", sizeData );
			break;
		default:
			break;
	}
	if ( sizeData != 0 ){
		memmove(pvData, &pnumrV->data.cData, sizeData);
	}

	return((short)pnumrV->nType);
}

// MODULE   : PNLIsNumData
// ABSTRACT : NUM_NUMデータの値取得
// FUNCTION :
// NOTE     :
// RETURN   :  0以上:データ型(0:未設定)
//			      -1:無効
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
short WINAPI PNLIsNumData(PNUM_NUM pnumV, void *pvData)
{
	ASSERT(pnumV != NULL);
	ASSERT(pvData != NULL);

	size_t sizeData;

	if ( pnumV->nValid == 0 ){
		return(-1);					//	無効
	}

	switch(pnumV->nType)
	{
		case TYPE_NON :             //  型未決定
			sizeData = 0;
			break;
		case TYPE_CHAR :            //  char型
			sizeData = sizeof(char);
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型
			sizeData = sizeof(BYTE);
			break;
		case TYPE_SHORT :           //  short型
			sizeData = sizeof(SHORT);
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			sizeData = sizeof(WORD);
			break;
		case TYPE_LONG :            //  long型
			sizeData = sizeof(long);
			break;
		case TYPE_ULONG :           //  unsigned long型
			sizeData = sizeof(ULONG);
			break;
		case TYPE_LINT :            //  long long型
			sizeData = sizeof(LONGLONG);
			break;
		case TYPE_ULINT :           //  unsigned long long型
			sizeData = sizeof(ULONGLONG);
			break;
		case TYPE_FLOAT :           //  float型
			sizeData = sizeof(float);
			break;
		case TYPE_DOUBLE :          //  double型
			sizeData = sizeof(double);
			break;
		case TYPE_LOCAL :           //  ローカルデバイス
			sizeData = sizeof(WORD);
			break;
		case TYPE_LOCALL :          //  ローカルデバイス
			sizeData = sizeof(LONG);
			break;
		case TYPE_LOCALLL :          //  ローカルデバイス
			sizeData = sizeof(double);
			break;
		case TYPE_TAGDEVICE:
		case TYPE_TAGDEVICE_BOOL:
		case TYPE_TAGDEVICE_BYTE:
		case TYPE_TAGDEVICE_WORD:
		case TYPE_TAGDEVICE_LONG:
		case TYPE_TAGDEVICE_LONGLONG:
			TAG_DEBUG_PRINT("PNLIsNumData Tag nType %d\n", pnumV->nType);
			sizeData = GetAddressNumDataSize( pnumV->nType );
			TAG_DEBUG_PRINT("PNLIsNumData Tag Size %d\n", sizeData );
			break;
		case TYPE_FILE :            //  ファイル
			sizeData = 0;
			break;
	}
	if ( sizeData != 0 ){
		TAG_DEBUG_PRINT("PNLIsNumData %x %d\n", pnumV->data.cData, sizeData );
		memmove(pvData, &pnumV->data.cData, sizeData);
	}

	return((short)pnumV->nType);
}

short SetNumNumRunWORD( int iRet, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, WORD wTemp )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	short nRet = 0;

	if ( iRet == 1 ){
		if ( pnumrV->nValid == 0 || wTemp != pnumrV->data.wData ){
			TAG_DEBUG_PRINT("SetNumNumRunWORD#1 %d\n", wTemp );
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.wData = wTemp;
	}else if( pprgGlobal->getmessagevalid() && !pprgGlobal->getframeset() && !pprwGlobal->getframechange() ){
		if ( pnumrV->nValid == 0 || pnumrV->data.wData != 0){
			TAG_DEBUG_PRINT("SetNumNumRunWORD#2\n");
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.wData = 0;
	}
#ifdef _LINUX
	else if(pprgGlobal->gettestmode() && iRet == -1){
		TAG_DEBUG_PRINT("SetNumNumRunWORD#3\n");
		nRet = 1;
		pnumrV->nValid = 1;
		pnumrV->data.wData = 0;
	}
#endif

	return nRet;
}

short SetNumNumRunLONG( int iRet, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, LONG lTemp )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	short nRet = 0;

	if ( iRet == 1 ){
		if ( pnumrV->nValid == 0 || lTemp != pnumrV->data.lData ){
			TAG_DEBUG_PRINT("SetNumNumRunLONG#1 %ld\n", lTemp );
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.lData = lTemp;
	}else if( pprgGlobal->getmessagevalid() && !pprgGlobal->getframeset() && !pprwGlobal->getframechange() ){
		if ( pnumrV->nValid == 0 || pnumrV->data.lData != 0){
			TAG_DEBUG_PRINT("SetNumNumRunLONG#2\n");
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.lData = 0;
	}
#ifdef _LINUX
	else if(pprgGlobal->gettestmode() && iRet == -1){
		TAG_DEBUG_PRINT("SetNumNumRunLONG#3\n");
		nRet = 1;
		pnumrV->nValid = 1;
		pnumrV->data.lData = 0;
	}
#endif

	return nRet;
}

short SetNumNumRunDouble( int iRet, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, double *pdTemp )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	short nRet = 0;

	if ( iRet == 1 ){
		if ( pnumrV->nValid == 0 || memcmp( pdTemp, &pnumrV->data.dData, sizeof(double) ) ){
//			TAG_DEBUG_PRINT("SetNumNumRunDouble#1 %x\n", *pdTemp );
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		memcpy( &pnumrV->data.dData ,pdTemp, sizeof(double) );
	}else if( pprgGlobal->getmessagevalid()  ){
		if ( pnumrV->nValid == 0 || pnumrV->data.dData != 0){
//			TAG_DEBUG_PRINT("SetNumNumRunDouble#2\n");
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		memset( &pnumrV->data.dData , 0x0, sizeof(double) );
	}
#ifdef _LINUX
	else if(pprgGlobal->gettestmode() && iRet == -1){
		TAG_DEBUG_PRINT("SetNumNumRunDouble#3\n");
		nRet = 1;
		pnumrV->nValid = 1;
		memset( &pnumrV->data.dData , 0x0, sizeof(double) );
	}
#endif

	return nRet;
}

///////////////////////////////////////////////////////////////////
/**
 * PNLSetNumData関数の説明 \n
 * 対象アドレスの値を取得する。
 * NUM_NUM_RUNデータに共有メモリ・ローカルデバイス値をセットする
 *
 * @param	PADDRESS_NUM	paddressV \n
 *						I : アドレス情報 \n
 * @param	PNUM_NUM_RUN	pnumrV \n
 *						O : アドレス値格納用 \n
 * @param	PPANEL_RUN_WINDOW	pprwGlobal \n
 *						I : ウインドウ情報 \n
 * @param	WORD	wType \n
 *						I : データの型 \n
 *
 * @return	short	1:変化あり \n
 *					0:変化なし \n
 * @author	98-09-17    普家浩文
 *
 * @todo 1.	2008.01.21 2ワードデータの取り扱いをHOST情報から取得して処理する
 */

short WINAPI PNLSetNumData(PADDRESS_NUM paddressV, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, WORD wType)
{
	ASSERT(paddressV != NULL);
	ASSERT(pnumrV != NULL);
	ASSERT(pprwGlobal != NULL);

	int nPC = 0;					//	PCは0固定
	int nCM = 0;					//	CMは0固定
	int iRet;
	short nRet = 0;
	union {
		WORD wTemp;
		long lTemp;
		double dTemp;
	} u;

	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	switch(paddressV->nType)
	{
		case TYPE_NON :             //  型未決定
		case TYPE_CHAR :            //  定数　char型
		case TYPE_BYTE :            //  定数　byte(unsigned char)型
		case TYPE_SHORT :           //  定数　short型
		case TYPE_WORD :            //  定数　WORD(unsigned short)型
		case TYPE_LONG :            //  定数　long型
		case TYPE_ULONG :           //  定数　unsigned long型
			//==============================================================
			//  [NSV3 Porting] : LINT error changes
			//==============================================================
//		case TYPE_LINT :            //  定数　long long型				//[NSV3 Porting]: to resolve duplicate case value
		case TYPE_ULINT :           //  定数　unsigned long long型
		case TYPE_FLOAT :           //  定数　float型
		case TYPE_DOUBLE :          //  定数　double型
			if ( pnumrV->nValid == 0 ){
				nRet = 1;			//	変化あり
			}
			pnumrV->nValid = 1;
			break;

		case TYPE_CB :              //  共有メモリCB
			u.wTemp = PNLGetCB(pprwGlobal->getrunglobal(),
											paddressV->data.lCB, nPC);

			/* 00.10.12 s.nakamura	図形フリッカ対策	*/
			if ((paddressV->data.lCB == pprgGlobal->getprojectdata()->pnlSystem.lCB+PANEL_SYSCB_SHAPE_FLICKER0) ||
				(paddressV->data.lCB == pprgGlobal->getprojectdata()->pnlSystem.lCB+PANEL_SYSCB_SHAPE_FLICKER1) ||
				(paddressV->data.lCB == pprgGlobal->getprojectdata()->pnlSystem.lCB+PANEL_SYSCB_SHAPE_FLICKER2)) {
				u.wTemp = 1;
			}

			if ( pnumrV->nValid == 0 || u.wTemp != pnumrV->data.wData )
				nRet = 1;			//	変化あり
			pnumrV->nType = TYPE_WORD;
			pnumrV->nValid = 1;
			pnumrV->data.wData = u.wTemp;
			break;

		case TYPE_LOCAL :           //  ローカルデバイス：16bitワード
			iRet = PNLGetLocalWord(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.wTemp);
			nRet = SetNumNumRunWORD( iRet, pnumrV, pprwGlobal, u.wTemp );
			if ( wType == TYPE_NON ){
				pnumrV->nType = TYPE_WORD;
			}else{
				pnumrV->nType = wType;
			}
			break;

		case TYPE_LOCALL :          //  ローカルデバイス：32bitワード
			iRet = PNLGetLocalLong(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.lTemp);

			#ifdef CPU_BIGEND /* リトルエンディアンPLC 対応 */
			if ( wType==TYPE_FLOAT || wType==TYPE_LONG || wType==TYPE_ULONG || wType == TYPE_NON){
				HOST_RUN hostData = {0};

				if( paddressV ){
					POMRON_DEVICE 	pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
					PNLLDGetHostRunData( pOmDev->wHostID, &hostData );
				}

				if( hostData.wDwordEndian != DWORD_END_INDEX_HL ){
					// リトルエンディアンPLCの場合(EIPなど)
					WORD	wl = LOWORD( u.lTemp );
					WORD	wh = HIWORD( u.lTemp );
					u.lTemp = ( wl << 16 | wh );
				}
			}
			#endif /*CPU_BIGEND*/

			nRet = SetNumNumRunLONG( iRet, pnumrV, pprwGlobal, u.lTemp );
			if ( wType == TYPE_NON ){
				pnumrV->nType = TYPE_LONG;
			}else{
				pnumrV->nType = wType;
			}
			break;

		case TYPE_LOCALLL :          //  ローカルデバイス：64bitワード
			iRet = PNLGetLocalDouble(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.dTemp);

			#ifdef CPU_BIGEND
			//TYPE_LOCALLLはホスト設定の確認せずともEIPホストのみなのでエンディアン変換(ワード順の変更)が必要
			if(pnumrV->nType != TYPE_DOUBLE){
				// LINT/ULINT
				WORD*		w1;
				WORD		w2[4];

				w1 = (WORD*)&u.dTemp;
				w2[0] = w1[0];
				w2[1] = w1[1];
				w2[2] = w1[2];
				w2[3] = w1[3];
				u.dTemp = *(double*)&w2;
			}else{
				// DOUBLE
				WORD*		w1;
				WORD		w2[4];

				w1 = (WORD*)&u.dTemp;
				w2[0] = w1[3];
				w2[1] = w1[2];
				w2[2] = w1[1];
				w2[3] = w1[0];
				u.dTemp = *(double*)&w2;
			}
			#endif

			nRet = SetNumNumRunDouble( iRet, pnumrV, pprwGlobal, &u.dTemp );
			if ( wType == TYPE_NON ){
				pnumrV->nType = TYPE_LINT;
			}else{
				pnumrV->nType = wType;
			}
			break;
		case TYPE_TAGDEVICE:
		case TYPE_TAGDEVICE_BOOL:
		case TYPE_TAGDEVICE_BYTE:
		case TYPE_TAGDEVICE_WORD:
		case TYPE_TAGDEVICE_LONG:
		case TYPE_TAGDEVICE_LONGLONG:
	//		TAG_DEBUG_PRINT("PNLSetNumData %x\n", paddressV->nType );
			switch( GetAddressNumDataType( paddressV->nType ) ){
			case TYPE_LINT:
				// 64bitワードタイプ
				iRet = PNLGetLocalDouble(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.dTemp);

				#ifdef CPU_BIGEND
				//EIPはリトルエンディアンなので、ここでエンディアン変換(ワード順の変更)する
				if( wType == TYPE_DOUBLE) {
					WORD*		w1;
					WORD		w2[4];

					w1 = (WORD*)&u.dTemp;
					w2[0] = w1[3];
					w2[1] = w1[2];
					w2[2] = w1[1];
					w2[3] = w1[0];
					u.dTemp = *(double*)&w2;
				}
				#endif

				nRet = SetNumNumRunDouble( iRet, pnumrV, pprwGlobal, &u.dTemp );
				if ( wType == TYPE_NON ){
					pnumrV->nType = TYPE_LINT;
				}else{
					pnumrV->nType = wType;
				}
				break;

			case TYPE_LONG:
				// 32bitワードタイプ
				iRet = PNLGetLocalLong(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.lTemp);

				#ifdef CPU_BIGEND
				//EIPはリトルエンディアンなので、ここでエンディアン変換(ワード順の変更)する
				{
					WORD	wl = LOWORD( u.lTemp );
					WORD	wh = HIWORD( u.lTemp );
					u.lTemp = ( wl << 16 | wh );
				}
				#endif

				nRet = SetNumNumRunLONG( iRet, pnumrV, pprwGlobal, u.lTemp );
				if ( wType == TYPE_NON ){
					pnumrV->nType = TYPE_LONG;
				}else{
					pnumrV->nType = wType;
				}
				break;

			default:
				// 16bitワードタイプ
				iRet = PNLGetLocalWord(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &u.wTemp);
				nRet = SetNumNumRunWORD( iRet, pnumrV, pprwGlobal, u.wTemp );
				if ( wType == TYPE_NON ){
					pnumrV->nType = TYPE_WORD;
				}else{
					pnumrV->nType = wType;
				}
			}
			break;
		default:
			nRet = -1;
			break;
	}
	return(nRet);
}


#ifdef _LINUX
double WINAPI PNL_LINT2double( LONGLONG ll ){
	return	(double)ll.h_sl * MAX_U32_F_1 + (double)ll.l_ul;
}

double WINAPI PNL_ULINT2double( ULONGLONG ull ){
	return	(double)ull.h_ul * MAX_U32_F_1 + (double)ull.l_ul;
}
#endif



// MODULE   : PNLIsNumrDouble
// ABSTRACT : NUM_NUM_RUNデータの値をdoubleとして取得
// FUNCTION :
// NOTE     :
// RETURN   : データ値
// CREATE   : 98-10-13    普家浩文
// UPDATE   : none
double WINAPI PNLIsNumrDouble(PNUM_NUM_RUN pnumrV)
{
	ASSERT(pnumrV != NULL);

	double d = 0.0;
	if ( pnumrV->nValid == 0 ){		//	無効
		return	d;
	}

	switch(pnumrV->nType)
	{
		case TYPE_NON :             //  型未決定
			break;
		case TYPE_CHAR :            //  char型
			d = (double)pnumrV->data.cData;
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型
			d = (double)pnumrV->data.bData;
			break;
		case TYPE_SHORT :           //  short型
			d = (double)pnumrV->data.sData;
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			d = (double)pnumrV->data.wData;
			break;
		case TYPE_LONG :            //  long型
			d = (double)pnumrV->data.lData;
			break;
		case TYPE_ULONG :           //  unsigned long型
			d = (double)pnumrV->data.ulData;
			break;
		case TYPE_LINT :           //  long long型
			// 精度の仕様としては15桁とするためここではLONGLONG型をdoubleで受け取る
#ifdef _LINUX
			d = PNL_LINT2double( pnumrV->data.llData );
#else
			d = (double)pnumrV->data.llData;
#endif
			break;
		case TYPE_ULINT :          //  unsigned long long型
			// 精度の仕様としては15桁とするためここではLONGLONG型をdoubleで受け取る
#ifdef _LINUX
			d = PNL_ULINT2double( pnumrV->data.ullData );
#else
			d = (double)pnumrV->data.ullData;
#endif
			break;
		case TYPE_FLOAT :           //  float型
			{
				TCHAR szStr[257];
#ifdef _LINUX
				// [実数データとして不正なら値0となる]
				float f;
				memmove(&f, &pnumrV->data.fData, sizeof(float));
				_isnan_os9( &f );
			_stprintf(szStr,("%lf"),f);
				CHAR	szMulti[128+1];
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%lf",&d);
#else /* LINUX */
				_stprintf(szStr,TEXT("%lf"),pnumrV->data.fData);
				_stscanf(szStr,TEXT("%lf"),&d);
#endif /* LINUX */
			}
			break;
		case TYPE_DOUBLE :          //  double型
			d = pnumrV->data.dData;
			break;
	}

	return	d;
}


// MODULE   : PNLIsNumDouble
// ABSTRACT : NUM_NUMデータの値をdoubleとして取得
// FUNCTION :
// NOTE     :
// RETURN   : データ値
// CREATE   : 98-10-13    普家浩文
// UPDATE   : none
double WINAPI PNLIsNumDouble(PNUM_NUM pnumV)
{
	ASSERT(pnumV != NULL);

	double d = 0.0;
	if ( pnumV->nValid == 0 )		//	無効
		return(0.0);
	switch(pnumV->nType)
	{
		case TYPE_NON :             //  型未決定
			d = 0.0;
			break;
		case TYPE_CHAR :            //  char型
			d = (double)pnumV->data.cData;
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型
			d = (double)pnumV->data.bData;
			break;
		case TYPE_SHORT :           //  short型
			d = (double)pnumV->data.sData;
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			d = (double)pnumV->data.wData;
			break;
		case TYPE_LONG :            //  long型
			d = (double)pnumV->data.lData;
			break;
		case TYPE_ULONG :           //  unsigned long型
			d = (double)pnumV->data.ulData;
			break;
		case TYPE_LINT :           //  long long型
			// 精度の仕様としては15桁とするためここではLONGLONG型をdoubleで受け取る
#ifdef _LINUX
			d = PNL_LINT2double( pnumV->data.llData );
#else
			d = (double)pnumrV->data.llData;
#endif
			break;
		case TYPE_ULINT :          //  unsigned long long型
			// 精度の仕様としては15桁とするためここではULONGLONG型をdoubleで受け取る
#ifdef _LINUX
			d = PNL_ULINT2double( pnumV->data.ullData );
#else
			d = (double)pnumrV->data.ullData;
#endif
			break;
		case TYPE_FLOAT :           //  float型
			d = (double)pnumV->data.fData;
			break;
		case TYPE_DOUBLE :          //  double型
			d = (double)pnumV->data.dData;
			break;
	}

	return(d);
}



// MODULE   : PNLIsNumrSet
// ABSTRACT : NUM_NU_RUNMデータがセットされているか
// FUNCTION :
// NOTE     :
// RETURN   : 0:セットなし  1:セットあり
// CREATE   : 98-10-13    普家浩文
// UPDATE   : none
int WINAPI PNLIsNumrSet(PNUM_NUM_RUN pnumrV)
{
	ASSERT(pnumrV != NULL);
	if ( pnumrV->nValid == 0 )		//	無効
		return(0);
	if ( pnumrV->nType == TYPE_NON )
		return(0);
	return(1);
}


//////////////////////////////////////////////////////////////////////////////
/**
* １部品のデータセットを行う。
* データの値を格納するための箱の数をカウントする。
* ※モニタ登録時の数とここでカウントする数は一致していないとメモリを破壊します。
*
* @param PNUM_NUM_RUN	pnumrV \n
*         I: 値を参照するNUM_NUM_RUNへのポインタ \n
* @param PADDRESS_NUM	paddressV \n
*         I: 対応するアドレス情報
* @param WORD*			pwNum \n
*         O: データのセット数
* @param short			nDataValid \n
*         I: データ有効・無効
*
* @return	none
*
* @see		IPSSDeviceAdrCopy2NumDefault(),PNLSetDataAllPageDefault()など
*
* @note		2005.03.30 [WinRun] ソース統合 \n
*				NSV603W 定数かそれ以外かを示すフラグの設定を本体ランから移植 \n
* @todo 1.	2006.02.15 [NSV660] マルチベンダ対応(CM番号は0固定)
* @todo 2.	2008.03.05 [NSV800] CJ2/EIP対応 TYPE_TAG追加
*/
void WINAPI PNLAdrCopy2NumDefault(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid)
{
	ASSERT(pnumrV != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(pwNum != NULL);

	if( IsTagDevice( paddressV->nType) ){
		PNLAdrCopy2NumDefaultTagDevice( pnumrV, paddressV, pwNum, nDataValid );
	}else{
		PNLAdrCopy2NumDefaultLocal( pnumrV, paddressV, pwNum, nDataValid );
	}
}
//////////////////////////////////////////////////////////////////////////////
/**
* ローカルデバイスにおける１部品のデータセットを行う。
* データの値を格納するための箱の数をカウントする。
* ※モニタ登録時の数とここでカウントする数は一致していないとメモリを破壊します。
*
* @param PNUM_NUM_RUN	pnumrV \n
*         I: 値を参照するNUM_NUM_RUNへのポインタ \n
* @param PADDRESS_NUM	paddressV \n
*         I: 対応するアドレス情報
* @param WORD*			pwNum \n
*         O: データのセット数
* @param short			nDataValid \n
*         I: データ有効・無効
*
* @return	none
*
* @see		IPSSDeviceAdrCopy2NumDefault(),PNLSetDataAllPageDefault()など
*
* @note		2005.03.30 [WinRun] ソース統合 \n
*				NSV603W 定数かそれ以外かを示すフラグの設定を本体ランから移植 \n
* @todo 1.	2006.02.15 [NSV660] マルチベンダ対応(CM番号は0固定)
* @todo 2.	2008.03.05 [NSV800] CJ2/EIP対応 TYPE_TAG追加
*/
void WINAPI PNLAdrCopy2NumDefaultLocal(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid)
{

	// 再計算時はローカルデバイスの個数を数えるのみ
	if( nDataValid ){
		//	ローカルデバイス個数カウント
		if ( IPSSIsLocalAddress( paddressV->nType ) ){
			(pwNum[0])++;
			if(paddressV->data.localdevDev.bIndex) bLocalIndex = 1;
		}
		return;
	}
	if(	pnumrV->nInit != 1 ){						//	初期化済み
		if ( paddressV->nType == TYPE_NON )
		{
			//	型なしのときはデータをリセットしておく
			memset(pnumrV, 0, sizeof(NUM_NUM_RUN));
			pnumrV->nType = TYPE_NON;
			pnumrV->nValid = 0;						//	このデータはまだ無効
			pnumrV->nInit = 1;						//	初期化済み
		}
		else
		{
			//	その他はアドレスデータをコピー
			memcpy(pnumrV, paddressV, sizeof(NUM_NUM_RUN));
			pnumrV->nValid = 0;						//	このデータはまだ無効
			pnumrV->nInit = 1;						//	初期化済み
		}
		/* NSV603W 定数かそれ以外かを示すフラグの設定を追加 */
		if ( paddressV->nType < TYPE_LOCAL ){
			pnumrV->nNum = 1;						//	定数
			pnumrV->nValid = 1;						//	このデータを有効にする。[NSV820]
		}else{
			pnumrV->nNum = 0;						//	定数以外
			pnumrV->data.lData = 0;					//  0で初期化する。[NSV820]
		}
	}

	//	ローカルデバイス個数カウント
	if ( IPSSIsLocalAddress( paddressV->nType ) ){
		(pwNum[0])++;

		if(paddressV->data.localdevDev.bIndex) bLocalIndex = 1;
	}
}


//////////////////////////////////////////////////////////////////////////////
/**
* タグデバイスにおける１部品のデータセットを行う。
* データの値を格納するための箱の数をカウントする。
* ※モニタ登録時の数とここでカウントする数は一致していないとメモリを破壊します。
*
* @param PNUM_NUM_RUN	pnumrV \n
*         I: 値を参照するNUM_NUM_RUNへのポインタ \n
* @param PADDRESS_NUM	paddressV \n
*         I: 対応するアドレス情報
* @param WORD*			pwNum \n
*         O: データのセット数
* @param short			nDataValid \n
*         I: データ有効・無効
*
* @return	none
*
* @see		IPSSDeviceAdrCopy2NumDefault(),PNLSetDataAllPageDefault()など
*/
void WINAPI PNLAdrCopy2NumDefaultTagDevice(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid)
{
	if(nDataValid){		// 再計算時はローカルデバイスの個数を数えるのみ
		//	ローカルデバイス個数カウント
		(pwNum[0])++;
		return;
	}

	if(	pnumrV->nInit != 1 ){						//	初期化済み
		//	その他はアドレスデータをコピー
		memcpy(pnumrV, paddressV, sizeof(NUM_NUM_RUN));
		pnumrV->nValid = 0;						//	このデータはまだ無効
		pnumrV->nInit = 1;						//	初期化済み
		pnumrV->nNum = 0;						//	定数以外
		pnumrV->data.lData = 0;					//  0で初期化する。[NSV820]
	}

	//	ローカルデバイス個数カウント
	(pwNum[0])++;
}


// MODULE   : PNLSetDlgPos
// ABSTRACT : ダイアログを隠れない位置に移動
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 98-09-29    普家浩文
// UPDATE   : none
void WINAPI PNLSetDlgPos(HWND hwnd, RECT *prTg)
{
	ASSERT(prTg != NULL);

	RECT rScreen;
	int iScreenX, iScreenY;
	int x, y;
	int ye;
	RECT rTarget;
	RECT rDialog;

	//	隠したくない位置が指定されているか？
	if ( prTg->left == prTg->right &&
			prTg->top == prTg->bottom )
		return;

	//	画面の大きさ
	rScreen.left = 0;
	rScreen.top = 0;
	rScreen.right = GetSystemMetrics(SM_CXSCREEN);
	rScreen.bottom = GetSystemMetrics(SM_CYSCREEN);

	//	ダイアログの大きさ
	GetWindowRect(hwnd, &rDialog);
	x = rDialog.right - rDialog.left;
	y = rDialog.bottom - rDialog.top;
	iScreenX = rScreen.right;
	iScreenY = rScreen.bottom;

	rTarget = *prTg;

	//	まず下に表示可能か？
	if ( rTarget.bottom + y < iScreenY )
	{
		//	OK
		rDialog.top    = rTarget.bottom;
		rDialog.bottom = rDialog.top + y;
		//	ターゲットの左にそろえられるか？
		if ( rTarget.left + x < iScreenX )
		{
			//	OK
			rDialog.left  = rTarget.left;
			rDialog.right = rDialog.left + x;
			goto move;
		}
		else
		{
			//	右端をウィンドウの右端にそろえる
			rDialog.right = iScreenX;
			rDialog.left  = rDialog.right - x;
			goto move;
		}
	}

	//	下に入らないので上を確認
	if ( rTarget.top - y >= 0 )
	{
		//	OK
		rDialog.bottom = rTarget.top;
		rDialog.top    = rDialog.bottom - y;
		//	ターゲットの左にそろえられるか？
		if ( rTarget.left + x < iScreenX )
		{
			//	OK
			rDialog.left  = rTarget.left;
			rDialog.right = rDialog.left + x;
			goto move;
		}
		else
		{
			//	右端をウィンドウの右端にそろえる
			rDialog.right = iScreenX;
			rDialog.left  = rDialog.right - x;
			goto move;
		}
	}

	//	上に入らないので右を確認
	if ( rTarget.right + x < iScreenX )
	{
		//	OK
		rDialog.left  = rTarget.right;
		rDialog.right = rDialog.left + x;

		//	ターゲットの右に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	右に入らないので左を確認
	if ( rTarget.left - x >= 0 )
	{
		//	OK
		rDialog.right = rTarget.left;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	どこにも入らないので、一番隠れるのが少ないところとする
	ye = iScreenX / 2;
	if ( rDialog.left >= ye )
	{
		//	ターゲットは画面右にあるので左に表示
		rDialog.right = x;
		rDialog.left  = 0;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	if ( rDialog.right <= ye )
	{
		//	ターゲットは画面左にあるので右に表示
		rDialog.right = iScreenX;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	ターゲットは画面中央を挟んでいる
	if ( ye - rDialog.left < rDialog.right - ye )
	{
		//	左にはみ出す方が短い
		rDialog.right = x;
		rDialog.left  = 0;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}
	else
	{
		//	右にはみ出す方が短い
		rDialog.right = iScreenX;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

move:;

	//	ダイアログの移動
	MoveWindow(hwnd, rDialog.left, rDialog.top, x, y, FALSE);
}

// MODULE   : PNLReadAndDraw
// ABSTRACT : 書き込み後の読み出しと表示
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 98-11-27    普家浩文
// UPDATE   : none
void WINAPI PNLReadAndDraw(PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	int nPC = 0;
	int rc;
	int nWcnt;

	//	通信エラー中は処理しない
	if ( pprgGlobal->getonerror() == 1 )
		return;

	if ( (rc=PNLReadVlinks(pprgGlobal, nPC)) < 0 )
		return;								//	通信エラー
	if(rc == 2){
		PNLCommEnd(pprgGlobal->getrunwindow());			// stop message comm.
		/// todo. 2005.01.12 APT03-079不具合修正(ﾎﾟｯﾌﾟｱｯﾌﾟも再登録する)
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){		// 00.10.19 K.Konomi popupも含めて全部一旦初期化する
			if(pprgGlobal->getchildrunwindow(nWcnt)){
				PNLRecalcLocalDev(pprgGlobal->getframewindow(),pprgGlobal,pprgGlobal->getchildrunwindow(nWcnt));	// recalc local device
			}
		}
		PNLFrameStart(pprgGlobal->getrunwindow());			// start new message comm.
		return;		// local device index changed
	}
	//	データをセット
	if(PNLSetDataAllProj(pprgGlobal->getframewindow(), pprgGlobal)==2)
//	2000.4.17
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
		return;		// frame changed
#endif

	//	画面再描画
	PNLDispAllProj(pprgGlobal->getframewindow(), pprgGlobal, DRAW_CHANGED);
}

void WINAPI PNLResetLocalIndexFlag()
{
	bLocalIndex = 0;
}
int WINAPI PNLGetLocalIndexFlag()
{
	return bLocalIndex;
}
// 機能		:	Group部品の移動
//
// 返り値	:	none
//
static void OffsetGroupParts(PPANEL_DATA *pppdPage,WORD wID,short x,short y)
{
	ASSERT(pppdPage != NULL);
	short i;
	for(i=0;pppdPage[i] != NULL;i++){
		if(pppdPage[i]->wID == wID) break;
		if(pppdPage[i]->wTableID == wID){
			offset_rect( &pppdPage[i]->rBounds, x, y );
			if(pppdPage[i]->wType == ACT_GROUP){
				OffsetGroupParts(pppdPage,pppdPage[i]->wID,x,y);
			}
		}
	}
}
// 機能		:	Group部品のSize変更
//
// 返り値	:	none
//
static void ResizeGroupParts(PPANEL_DATA *pppdPage,WORD wID,rect *rOrg,rect *rNew)
{
	ASSERT(pppdPage != NULL);
	int i;
	rect rOrg1;

	for( i=0; pppdPage[i] != NULL; i++ ){
		if(pppdPage[i]->wID == wID) break;
		if(pppdPage[i]->wTableID == wID){
			rOrg1 = pppdPage[i]->rBounds;
			map_rect(&pppdPage[i]->rBounds,rOrg,rNew);
			if( pppdPage[i]->wType == ACT_POLY || pppdPage[i]->wType == ACT_LINES ){
				rect rNew1=pppdPage[i]->rBounds;
				PPANEL_SHAPE pPnl = pppdPage[i]->pnlContents.ppnlShape;
				// 頂点は周辺矩形からの相対位置になっているので矩形も原点を０にあわせて変換する
				rect r1,r2;
				shift_rect(&rOrg1,-rOrg1.Xmin,-rOrg1.Ymin,&r1,&r2);
				shift_rect(&rNew1,-rNew1.Xmin,-rNew1.Ymin,&r1,&r2);
				map_poly(&pPnl->shape_data.data.is_poly,&rOrg1,&rNew1);
			} else if(pppdPage[i]->wType == ACT_GROUP){
				ResizeGroupParts(pppdPage,pppdPage[i]->wID,&rOrg1,&pppdPage[i]->rBounds);
			}
		}
	}
}
#define RECT_EXPAND_SIZE 10	// 太線のため拡張するサイズ
// 機能		:	指定のID no.の機能部品に対して各種処理を行う
//
// 返り値	:	-1:Error
//				 0:OK
//
// 機能説明	:	nType : 0  SetFocus
//						1  GetParts(外周矩形)
//						2  MoveParts,ResizeParts
//						3  PolyPoints
//
/**
* 指定した部品ID番号に該当する各種処理を行う関数です。
* @param PPANEL_DATA		*pppdPage	I:部品ヘッダの先頭ポインタ
* @param PPANEL_DATA		ppdOrg		I:部品ヘッダのポインタ
* @param int				nType		I:処理タイプ\n
*										  0)SetFocus\n
*										  1)GetParts(外周矩形)\n
*										  2)MoveParts,ResizeParts\n
*										  3)PolyPoints
* @param short nID						I:部品ID番号
* @param rect *prectFrame				I:フレーム矩形サイズ(ﾌﾚｰﾑ以外NULL)
* @param PPANEL_RUN_WINDOW pprwGlobal	I:RUN共通ウィンドウ別情報
* @param void *pPara1					I:パラメータ１のポインタ
* @param void *pPara2					I:パラメータ２のポインタ
* @param int *nRet						I:処理結果(SetFocusのみ使用 -2:入力部品でない)
* @return long 0:正常終了/-1:処理なし
* @see PNLDoPartsOperation()
* @todo 1. 2003.11.19 NSV6:ON残り対策 (MovePartsの場合、部品選択中ﾌﾗｸﾞorﾀｯﾁｶｳﾝﾄを初期化する)
* @todo 2. 2008.08.01 [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応 ﾀｯﾁON中部品情報保持領域をｸﾘｱする処理追加
* @todo 3. 2011.04.01 [APT10-062] NS15でフォーカスを伴うとON残りする件を修正
* @todo 4. 2011.04.06 [APT10-049] NS15でファンクションキーがON残りする件を修正
* @note
*/
static long DoPartsOperation(PPANEL_DATA *pppdPage,PPANEL_DATA ppdOrg,short nType,short nID,rect *prectFrame,PPANEL_RUN_WINDOW pprwGlobal,void *pPara1,void *pPara2,int *nRet)
{
	ASSERT(ppdOrg != NULL);
	ASSERT(pprwGlobal != NULL);
	ASSERT(nRet != NULL);

    PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
    PPANEL_TABLE_RUN ppnlActT;      	    		//  表動画データ
    PPANEL_FRAME_RUN ppnlActF;      	    		//  フレーム動画データ
	int iMax,i,wPage;
	static rect rectR;
	*nRet = 0;
#ifdef _LINUX		// 00.10.12 K.Konomi Popup Window内の部品は座標変換が必要
	PROJECT_FILE *pprjfileData = pprwGlobal->getrunglobal()->getprojectdata();
	int bPopup = FALSE;
	int nPage = pprwGlobal->getcrntpage();
	if( (PNLIsSystemMenu(pprwGlobal->getrunglobal(),nPage)==0) ){
		if( (PNLIsPopupPage(pprjfileData,nPage)>0) && !pprwGlobal->getpfgpage()->nNoTitleBar ){
			bPopup = TRUE;
		}
	}
#endif
    pnlContents = ppdOrg->pnlContents;
	switch(ppdOrg->wType){
		case ACT_TABLE:				//  表動画
		case ACT_TABLE_USER:		//  表動画
			if(nType == 3) return -1;		// poly,polylineでない
			if(ppdOrg->wID == nID) break;
			if(nType == 2) return -1;		// 表の中は動かせない
			ppnlActT = pnlContents.ppnlTableRun;
			iMax = (int)ppnlActT->nXCell * (int)ppnlActT->nYCell;
			pppdTemp = ppnlActT->pppnldataCell;
			if ( pppdTemp == NULL ) return -1;
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for(i=0;i<iMax;i++){
				if(!DoPartsOperation(pppdPage,pppdTemp[i],nType,nID,&rectR,pprwGlobal,pPara1,pPara2,nRet))
					return 0;
			}
			return -1;
			break;
		case ACT_FRAME:				//  フレーム動画
			if(nType == 3) return -1;		// poly,polylineでない
			if(ppdOrg->wID == nID) break;
			ppnlActF = pnlContents.ppnlFrameRun;
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlActF->wPageMax ) return -1;
			//	フレーム内部の部品
			iMax = (int)ppnlActF->pwActNumInPage[wPage];
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ) return -1;
			for(i=0;i<iMax;i++){
				/* APT03-078:自分がﾌﾚｰﾑなのでﾊﾟﾗﾒｰﾀのﾌﾚｰﾑは自部品のﾎﾟｲﾝﾀにする */
				if(!DoPartsOperation(pppdPage,pppdTemp[i],nType,nID,&ppdOrg->rBounds,pprwGlobal,pPara1,pPara2,nRet)){
					return 0;
				}
			}
			return -1;
			break;
		default:
			if(ppdOrg->wID != nID) return -1;
			if(nType == 3){
				if(ppdOrg->wType != ACT_POLY && ppdOrg->wType != ACT_LINES)
					return -1;		// poly,polylineでない
			}
			break;
	}
	if(nType == 0){		/* SetFocus */
		point ptMouse;
		ptMouse.X = ppdOrg->rBounds.Xmin+1;
		ptMouse.Y = ppdOrg->rBounds.Ymin+1;
		if(prectFrame){
/* V110_3-26 フレーム内のID指定キーコード送信ができない件対応 2001.06.16 T.Shimizu↓ */
			pprwGlobal->setcursorframe(prectFrame);
/* V110_3-26 フレーム内のID指定キーコード送信ができない件対応 2001.06.16 T.Shimizu↑ */
			ptMouse.X += prectFrame->Xmin;
			ptMouse.Y += prectFrame->Ymin;
		}
/* V110_3-26 フレーム内のID指定キーコード送信ができない件対応 2001.06.16 T.Shimizu↓ */
		else{
			pprwGlobal->setcursorframe(NULL);
		}
/* V110_3-26 フレーム内のID指定キーコード送信ができない件対応 2001.06.16 T.Shimizu↑ */
		if(PNLEvent(pprwGlobal->getwnd(), ppdOrg, pprwGlobal,PRECHECK_EVENT,
				&ptMouse, 0, prectFrame,NULL, 0, 0,0) == 3){
			ptMouse.X -= pprwGlobal->getviewHscrollpos();	// 2000.2.12
			ptMouse.Y -= pprwGlobal->getviewVscrollpos();	// 2000.2.12
			PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
#ifdef _LINUX /* DOWN-UPのペアで処理する必要あり 2000.05.13 */
			PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
#endif /*LINUX*/

			// todo 3. フォーカスセット時のPostMessage発行をフラグとして保持
			if( IPSSIsAnalogTouchPanel() ){
				pprwGlobal->getrunglobal()->setFocusFlg( 1 );
			}

			// todo 4. 入力時はファンクションキーをクリアしておく
			PNLFunctionKeyClearEvent( pprwGlobal->getrunglobal() );

		} else {
			// [Ver5.0ﾌｫｰｶｽ改善]SetFocusﾏｸﾛ対応
			*nRet = -2;				// 入力部品でないｴﾗｰｺｰﾄﾞとして返す
		}
	}
	if(nType == 1){		/* GetParts */
		rect *rBounds;
		rBounds = (rect *)pPara1;
		memcpy(rBounds,&ppdOrg->rBounds,sizeof(rect));
		PNLOffsetRect(rBounds,rBounds,prectFrame);
#ifdef _LINUX	// 00.10.12 K.Konomi Popup Window内の部品は座標変換が必要
		if(bPopup){
			rBounds->Xmin -= GetSystemMetrics(SM_CXFRAME);
			rBounds->Xmax -= GetSystemMetrics(SM_CXFRAME);
			rBounds->Ymin -= GetSystemMetrics(SM_CYMINIMIZED);
			rBounds->Ymax -= GetSystemMetrics(SM_CYMINIMIZED);
		}
#endif
	}
	if(nType == 2){		/* MoveParts,ResizeParts */
		rect rOrg;
		RECT rArea;
		rect *rBounds;
		short nXlen[2],nYlen[2],nXoff,nYoff;
		rBounds = (rect *)pPara1;
#ifdef _LINUX	// 00.10.12 K.Konomi Popup Window内の部品は座標変換が必要
		if(bPopup){
			ASSERT(pPara1 != NULL);
			rBounds->Xmin += GetSystemMetrics(SM_CXFRAME);
			rBounds->Xmax += GetSystemMetrics(SM_CXFRAME);
			rBounds->Ymin += GetSystemMetrics(SM_CYMINIMIZED);
			rBounds->Ymax += GetSystemMetrics(SM_CYMINIMIZED);
		}
#endif
		memcpy(&rOrg,&ppdOrg->rBounds,sizeof(rect));
		memcpy(&ppdOrg->rBounds,rBounds,sizeof(rect));
		PNLOffsetRect(&rOrg,&rOrg,prectFrame);
		if(prectFrame){
			ppdOrg->rBounds.Xmin -= prectFrame->Xmin;
			ppdOrg->rBounds.Xmax -= prectFrame->Xmin;
			ppdOrg->rBounds.Ymin -= prectFrame->Ymin;
			ppdOrg->rBounds.Ymax -= prectFrame->Ymin;
		}
		nXoff = rBounds->Xmin - rOrg.Xmin;
		nYoff = rBounds->Ymin - rOrg.Ymin;
		nXlen[0] = rOrg.Xmax-rOrg.Xmin;
		nXlen[1] = rBounds->Xmax-rBounds->Xmin;
		nYlen[0] = rOrg.Ymax-rOrg.Ymin;
		nYlen[1] = rBounds->Ymax-rBounds->Ymin;
		if(ppdOrg->wType == ACT_GROUP){
			if(nXlen[0] == nXlen[1] && nYlen[0]==nYlen[1]){
				if(nXoff!=0 || nYoff!=0){	/* position changed */
					OffsetGroupParts(pppdPage,ppdOrg->wID,nXoff,nYoff);
				}
			} else {	/* size changed */
				ResizeGroupParts(pppdPage,ppdOrg->wID,&rOrg,rBounds);
			}
		} else if(ppdOrg->wType == ACT_POLY || ppdOrg->wType == ACT_LINES){
			if(nXlen[0] != nXlen[1] || nYlen[0] != nYlen[1]){	/* size changed */
				PPANEL_SHAPE pPnl = ppdOrg->pnlContents.ppnlShape;
				// 頂点は周辺矩形からの相対位置になっているので矩形も原点を０にあわせて変換する
				rect rOrgw,rNew,r1,r2;
				memcpy(&rOrgw,&rOrg,sizeof(rect));
				memcpy(&rNew,rBounds,sizeof(rect));
				shift_rect(&rOrgw,-rOrgw.Xmin,-rOrgw.Ymin,&r1,&r2);
				shift_rect(&rNew,-rNew.Xmin,-rNew.Ymin,&r1,&r2);
				map_poly(&pPnl->shape_data.data.is_poly,&rOrgw,&rNew);
			}
		}
		PNLGenRect2Rect(&rOrg,&rArea);
		rArea.left -= RECT_EXPAND_SIZE;
		rArea.top -= RECT_EXPAND_SIZE;
		rArea.right += RECT_EXPAND_SIZE;
		rArea.bottom += RECT_EXPAND_SIZE;
#ifdef _LINUX	// 00.10.12 K.Konomi Popup Window内の部品は座標変換が必要
		if(bPopup){
			rArea.left -= GetSystemMetrics(SM_CXFRAME);
			rArea.right += GetSystemMetrics(SM_CXFRAME);
			rArea.top -= GetSystemMetrics(SM_CYMINIMIZED);
			rArea.bottom += GetSystemMetrics(SM_CYFRAME);
		}
#endif
		InvalidateRect(pprwGlobal->getwnd(),&rArea,FALSE);
		PNLGenRect2Rect(rBounds,&rArea);
		rArea.left -= RECT_EXPAND_SIZE;
		rArea.top -= RECT_EXPAND_SIZE;
		rArea.right += RECT_EXPAND_SIZE;
		rArea.bottom += RECT_EXPAND_SIZE;
#ifdef _LINUX	// 00.10.12 K.Konomi Popup Window内の部品は座標変換が必要
		if(bPopup){
			rArea.left -= GetSystemMetrics(SM_CXFRAME);
			rArea.right += GetSystemMetrics(SM_CXFRAME);
			rArea.top -= GetSystemMetrics(SM_CYMINIMIZED);
			rArea.bottom += GetSystemMetrics(SM_CYFRAME);
		}
		/// todo 2. [NSV810]NS15 ﾌｧﾝｸｼｮﾝｷｰのON残り対策
		if( IPSSIsAnalogTouchPanel() ) {
			/// ファンクションキーがON中ならOFF通信しステータスを０にする
			PNLFunctionKeyClearEvent( pprwGlobal->getrunglobal() );
		}

		/// todo 1. NSV6:ON残り対策 その部品に対して強制OFFする
		PNLChangePageEvent( pprwGlobal->getrunglobal(), pprwGlobal, ppdOrg,
										IPPI_EVENT_COMPULSIVEOFF,NULL, NULL, 0, 0 );
#endif

		InvalidateRect(pprwGlobal->getwnd(),&rArea,FALSE);
	}
	if(nType == 3){		/* PolyPoints */
		ASSERT(pPara1 != NULL);
		if(ppdOrg->wType != ACT_POLY && ppdOrg->wType != ACT_LINES) return -1;
		short nPoints,i,x,y;
		short *nPts;
		rect rOrg,rBounds;
		RECT rArea;
		nPoints = *(short*)pPara1;
		nPts = (short *)pPara2;
		if(nPoints <=0 || nPts==NULL) return -1;
		PPANEL_SHAPE pPnl = ppdOrg->pnlContents.ppnlShape;
		rBounds.Xmin = rBounds.Xmax = nPts[0];
		rBounds.Ymin = rBounds.Ymax = nPts[1];
		for(i=1;i<nPoints;i++){
			x = nPts[i*2];
			y = nPts[i*2+1];
			if(x < rBounds.Xmin) rBounds.Xmin = x;
			else if(x > rBounds.Xmax) rBounds.Xmax = x;
			if(y < rBounds.Ymin) rBounds.Ymin = y;
			else if(y > rBounds.Ymax) rBounds.Ymax = y;
		}
		x = rBounds.Xmin;
		y = rBounds.Ymin;
		for(i=0;i<nPoints;i++){		/* 矩形の左上を原点にする */
			nPts[i*2] -= x;
			nPts[i*2+1] -= y;
		}
		short *sp;
		sp = (short *)malloc(nPoints*2*sizeof(short));
		if(sp == NULL) return -1;
		pPnl->shape_data.data.is_poly.num_pts = nPoints;
		if(pPnl->shape_data.data.is_poly.pts) free(pPnl->shape_data.data.is_poly.pts);
		memcpy(sp,nPts,nPoints*2*sizeof(short));
		pPnl->shape_data.data.is_poly.pts = (point *)sp;
		memcpy(&rOrg,&ppdOrg->rBounds,sizeof(rect));
		memcpy(&ppdOrg->rBounds,&rBounds,sizeof(rect));
		PNLOffsetRect(&rOrg,&rOrg,prectFrame);
		if(prectFrame){
			ppdOrg->rBounds.Xmin -= prectFrame->Xmin;
			ppdOrg->rBounds.Xmax -= prectFrame->Xmin;
			ppdOrg->rBounds.Ymin -= prectFrame->Ymin;
			ppdOrg->rBounds.Ymax -= prectFrame->Ymin;
		}
		PNLGenRect2Rect(&rOrg,&rArea);
		InvalidateRect(pprwGlobal->getwnd(),&rArea,FALSE);
		PNLGenRect2Rect(&rBounds,&rArea);
		InvalidateRect(pprwGlobal->getwnd(),&rArea,FALSE);
	}
	return 0;
}
/**
 * 指定した部品IDに該当する部品に対してに各種処理を行う関数です。 \n
 * @param PPANEL_DATA *pppdPage \n
 *         I: 画面データのポインタ\n
 * @param short nType \n
 *         I: 処理タイプ(0  SetFocus / 1  GetParts(外周矩形)/2  MoveParts,ResizeParts/3  PolyPoints)\n
 * @param short nID \n
 *         I: 部品ID(０～３２７６７)\n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *         I: ウィンドウGlobal構造体のポインタ\n
 * @param void *pPara1 \n
 *         I: パラメータ１のポインタ\n
 * @param void *pPara2 \n
 *         I: パラメータ２のポインタ\n
 * @return int 0:成功／－1:失敗 \n
 * @see ExecSETFOCUS()
 * @note Ver5.0 SetFocusﾏｸﾛ作成時追加。 \n
 */
long PNLDoPartsOperation(PPANEL_DATA *pppdPage,short nType,short nID,PPANEL_RUN_WINDOW pprwGlobal,void *pPara1,void *pPara2)
{
	ASSERT(pppdPage != NULL);

	int i,nRet;
	nRet = 0;
	for(i=0;pppdPage[i] != NULL;i++){
		// [Ver5.00ﾌｫｰｶｽ改善]SetFocus対応：ｼｰﾄ以外にﾌｫｰｶｽｾｯﾄする
		if ( (nType == 0)  && pppdPage[i]->nMaster ) {continue;}
		if(!DoPartsOperation(pppdPage,pppdPage[i],nType,nID,NULL,pprwGlobal,pPara1,pPara2,&nRet)) {
			return nRet;
		}
	}
	return -1;
}

//long DeCompress( long lSize, FILE *fpRead, FILE *fpWrite )			//[NSV3 Porting]: to resolve multiple definition with PAGE.cpp
//{
//	ASSERT(lSize >= 0 || lSize == -1);
//	ASSERT(fpRead != NULL);
//	ASSERT(fpWrite != NULL);
//
//	short nFlag, nDataSize, j, nDataTemp;
//	BYTE bTemp, bData, bDataSize, i;
//	long l;
//
//	nFlag = -1;
//
//
//	if( lSize == -1 ) lSize = 0x7FFFFFFF;
//	for( l = 0; l < lSize; l++ ){
//		if( fread( &bTemp, sizeof(BYTE), 1, fpRead ) == 0 ) break;
//		if( nFlag == -1 ){
//			bData = bTemp;
//			nFlag = 0;
//			fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
//		}else if( nFlag == 0 ){
//			if( bData == bTemp ){
//				fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
//				bDataSize = 0;
//				nDataSize = 0;
//				if( fread( &bDataSize, sizeof(BYTE), 1, fpRead ) != 0 ){
//					l++;
//					if( bDataSize < 128 ){
//						for( i = 0; i < bDataSize; i++ ){
//							fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
//						}
//					}else{
//						fseek( fpRead, -1, SEEK_CUR );
//						if( fread( &nDataSize, sizeof(short), 1, fpRead ) != 0 ){
//							l++;
//							nDataTemp = (nDataSize << 8) & 0xFF00 ;
//							nDataSize = (nDataSize >> 8) & 0x00FF;
//							nDataSize |= nDataTemp;
//							nDataSize *= -1;
//							for( j = 0; j < nDataSize; j++ ){
//								fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
//							}
//						}
//					}
//				}else
//					break;
//			}else{
//				bData = bTemp;
//				nFlag = 0;
//				fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
//			}
//		}
//	}
//
//	return 0;
//}

#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
//drive ドライブ文字 (省略可)。後ろにコロン (:) を付けます。
//dir ディレクトリ パス (省略可)。後ろにスラッシュ (/) または円記号 (\) を付けます (混在可)。
//fname ファイル名 (拡張子なし)。
//ext 拡張子 (省略可)。後ろにピリオド (.) を付けます。

void _tsplitpath( WCHAR wcString[_MAX_PATH], WCHAR wcDrive[_MAX_DRIVE], WCHAR wcDir[_MAX_DIR], WCHAR wcFname[_MAX_FNAME], WCHAR wcExt[_MAX_EXT] ){
	int i;
	long lLength;
	WCHAR szTemp[_MAX_PATH];
	_tcscpy(szTemp,wcString);

	if( wcDrive != NULL ){
		wcDrive[0] = NULL;
	}
	if( wcDir != NULL ){
		wcDir[0] = NULL;
	}
	if( wcFname != NULL ){
		wcFname[0] = NULL;
	}
	if( wcExt != NULL ){
		wcExt[0] = NULL;
	}

	if( wcString == NULL )
		return;
	/* XXX */
	lLength = _tcslen( szTemp );
	if( lLength == 0 ) return;
	if( szTemp[lLength-1] == TEXT('\n'))
		szTemp[lLength-1] = NULL;
	lLength = _tcslen( szTemp );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( szTemp[i] == TEXT('.') ){
			if( wcExt != NULL );
				_tcscpy(wcExt,&szTemp[i]);
			szTemp[i] = NULL;
			break;
		}else if( i == 0 ){
			if( wcExt != NULL );
				_tcscpy(wcFname,&szTemp[i]);
			szTemp[i] = NULL;
		}
	}
	lLength = _tcslen( szTemp );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( szTemp[i] == TEXT('\\') ){
			if( wcFname != NULL );
				_tcscpy(wcFname,&szTemp[i+1]);
			szTemp[i+1] = NULL;
			break;
		}else if( i == 0 ){
			if( wcFname != NULL );
				_tcscpy(wcFname,&szTemp[i]);
			szTemp[i] = NULL;
		}
	}
	lLength = _tcslen( szTemp );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( szTemp[i] == TEXT(':') ){
			if( wcDir != NULL );
				_tcscpy(wcDir,&szTemp[i]);
			szTemp[i] = NULL;
			break;
		}else if( i == 0 ){
			if( wcDir != NULL );
				_tcscpy(wcDir,&szTemp[i]);
			szTemp[i] = NULL;
		}
	}
}

#endif /* _WIN32_WCE */

/**
 * IPSSGetresourceInstance関数の説明
 * デフォルト言語のリソースのインスタンスを取得する関数 \n
 * @param	void *pHandle \n
 * 			I:部品ハンドル \n
 *
 * @return	BOOL \n
 *			TRUE :MELSEC-FXである \n
 *			FALSE:MELSEC-FXではない \n
 * @see		NONE \n
 * @note	2006.05.15	[NSV660]FX対応用に追加 \n
 */
HINSTANCE IPSSGetDefaultResourceInstance( void* pHandle )
{
	if( pHandle == NULL ){
		return NULL;
	}

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	return pprgGlobal->getresourceinstance();
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 指定のホストＩＤからホスト名称を取得する関数である。 \n
 * @param	void *pHandle \n
 * 			I:部品ハンドル \n
 * @param	WORD wHostID \n
 * 			I:ホスト情報を取得したいID \n
 * @return	BOOL \n
 *			TRUE :有
 *			FALSE:無
 * @see		NONE \n
 * @note 2007.03.17 [NSV700] SAP改善(SAP通信設定情報表示で追加)
 */
BOOL IPSSGetHostName(void *pHandle, WORD wHostID, TCHAR *pszHostName)
{
	BOOL bRet = FALSE;
	HOST hostData	= {0};
	if( pszHostName == NULL ) {
		return bRet;
	}
#ifdef _LINUX
	if(ExtGetHostName(wHostID, &hostData)){
		_tcscpy(pszHostName,hostData.szHostName);
		bRet = TRUE;
	}
	return bRet;
#else
	int nRet = 0;
	PNLLDGETHOSTNAMEFROMHOSTID procGetHostNameFromHostID	= NULL;
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;

	if(( !ppudData )){
		return FALSE;
	} else {
		pprgGlobal = ( PPANEL_RUN_GLOBAL )ppudData->getprgGlobal();
	}

	if( ( procGetHostNameFromHostID = pprgGlobal->getGetHostNameFromHostID( 0 ) ) != NULL ){
		if( ( nRet = procGetHostNameFromHostID( ppudData, wHostID, &hostData )) == 1 ){
			_tcscpy(pszHostName,hostData.szHostName);
			bRet = TRUE;
		}
	}
#endif
	return bRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ChgTagDeviceTypeの説明\n
 *   タグリストのデータ型からTYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG/TYPE_TAGDEVICE_LONGLONGか判断する関数です。\n
 *
 * @param PTAG_DEVICE pTagDev \n
 *         I: アドレス情報 \n
 * @return	short 0:存在しない。 TYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG/TYPE_TAGDEVICE_LONGLONG
 */

unsigned short PNLChgTagDeviceType( PTAG_DEVICE pTagDev )
{
	int nTagDataType = 0;
	int nType = 0;
	DWORD dwTagArrayNum = 0;

	g_TagListUse.FindTag( pTagDev->wHostID, pTagDev->dwKey, nTagDataType, dwTagArrayNum, nType );
	if( nType == KEY_NOTHING ){
		TAG_DEBUG_PRINT("PNLCheckDataType : KEY_NOTHING\n");
		return 0;
	}

	return GetTagDeviceType( nTagDataType );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsByteDeviceの説明\n
 *   BYTEデバイス(TYPE_LOCAL,TYPE_TAGDVICE_BYTE)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)
 *   を判定します。
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
static bool PNLIsByteDevice( PLOCAL_DEVICE pLocal, unsigned short nType )
{
	if( nType == TYPE_LOCAL
     || nType == TYPE_TAGDEVICE_BYTE ){

		return true;	//BYTEデバイス
	}

	//TYPE_TAGDEVICEのためタグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)に変換する。
	if( nType != TYPE_TAGDEVICE ){
		return false;	//タグデバイスでない。
	}

	unsigned short nDeviceType = PNLChgTagDeviceType( ( PTAG_DEVICE )pLocal );
	if( nDeviceType == 0 ){
		//タグリストに指定したタグが存在しない。
		return false;
	}

	if( nDeviceType == TYPE_TAGDEVICE_BYTE ){
		//BYTEデバイス
		return true;
	}

	return false;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsWordDeviceの説明\n
 *   WORDデバイス(TYPE_LOCAL,TYPE_TAGDVICE_WORD)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)
 *   を判定します。
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
static bool PNLIsWordDevice( PLOCAL_DEVICE pLocal, unsigned short nType )
{
	if( nType == TYPE_LOCAL
     || nType == TYPE_TAGDEVICE_BOOL
     || nType == TYPE_TAGDEVICE_BYTE
	 || nType == TYPE_TAGDEVICE_WORD ){

		return true;	//WORDデバイス
	}

	//TYPE_TAGDEVICEのためタグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)に変換する。
	if( nType != TYPE_TAGDEVICE ){
		return false;	//タグデバイスでない。
	}

	unsigned short nDeviceType = PNLChgTagDeviceType( ( PTAG_DEVICE )pLocal );
	if( nDeviceType == 0 ){
		//タグリストに指定したタグが存在しない。
		return false;
	}

	if( nDeviceType == TYPE_TAGDEVICE_BOOL
	 || nDeviceType == TYPE_TAGDEVICE_BYTE
	 || nDeviceType == TYPE_TAGDEVICE_WORD ){
		//WORDデバイス
		return true;
	}

	return false;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsLongDeviceの説明\n
 *   LONGデバイス(TYPE_LOCALL,TYPE_TAGDEVICE_LONG)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)
 *   を判定します。
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
static bool PNLIsLongDevice( PLOCAL_DEVICE pLocal, unsigned short nType )
{
	if( nType == TYPE_LOCALL
     || nType == TYPE_TAGDEVICE_LONG ){
		return true;	//LONGデバイス
	}

	if( nType != TYPE_TAGDEVICE){
		return false;	//タグデバイスでない。
	}

	//TYPE_TAGDEVICEのためタグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)に変換する。
	unsigned short nDeviceType = PNLChgTagDeviceType( ( PTAG_DEVICE )pLocal );
	if( nDeviceType == 0 ){
		//タグリストに指定したタグが存在しない。
		return false;
	}

	if( nDeviceType == TYPE_TAGDEVICE_LONG ){
		//LONGデバイス
		return true;
	}

	return false;
}


//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsLongLongDeviceの説明\n
 *   LONGLONGデバイス(TYPE_LOCALL,TYPE_TAGDEVICE_LONGLONG)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)
 *   を判定します。
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
static bool PNLIsLongLongDevice( PLOCAL_DEVICE pLocal, unsigned short nType )
{
	if( nType == TYPE_LOCALLL
     || nType == TYPE_TAGDEVICE_LONGLONG ){
		return true;	//LONGデバイス
	}

	if( nType != TYPE_TAGDEVICE){
		return false;	//タグデバイスでない。
	}

	//TYPE_TAGDEVICEのためタグリストからTYPE_TAGDEVICE_*(*=BYTE/WORD/LONG/LONGLONG)に変換する。
	unsigned short nDeviceType = PNLChgTagDeviceType( ( PTAG_DEVICE )pLocal );
	if( nDeviceType == 0 ){
		//タグリストに指定したタグが存在しない。
		return false;
	}

	if( nDeviceType == TYPE_TAGDEVICE_LONGLONG ){
		//LONGデバイス
		return true;
	}

	return false;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsByteAddressNumの説明\n
 *   BYTEデバイス(TYPE_LOCAL,TYPE_TAGDVICE_BYTE)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG
 *   を判定します。
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool PNLIsByteAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsByteDevice( &(paddressV->data.localdevDev), paddressV->nType );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsWordAddressNumの説明\n
 *   WORDデバイス(TYPE_LOCAL,TYPE_TAGDVICE_WORD)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG
 *   を判定します。
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool PNLIsWordAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsWordDevice( &(paddressV->data.localdevDev), paddressV->nType );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsLongAddressNumの説明\n
 *   LONGデバイス(TYPE_LOCALL,TYPE_TAGDEVICE_LONG)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG
 *   を判定します。
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool PNLIsLongAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsLongDevice( &(paddressV->data.localdevDev), paddressV->nType );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsLongLongAddressNumの説明\n
 *   LONGLONGデバイス(TYPE_LOCALLL,TYPE_TAGDEVICE_LONGLONG)か判断する関数です。\n
 *   TYPE_TAGDEVICEのときは、タグリストからTYPE_TAGDEVICE_LONGLONG
 *   を判定します。
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool PNLIsLongLongAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsLongLongDevice( &(paddressV->data.localdevDev), paddressV->nType );
}


//////////////////////////////////////////////////////////////////////////////
/**
 * PNLCheckDataTypeの説明\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @param long lPoints \n
 *         I: モニタ点数 \n
 * @param int nDataType \n
 *         I: 部品のデータ型 \n
 * @return	bool 判定 true:OK false:NG
 */
short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, int nDataType )
{
	return PNLCheckDataType( paddressV, lPoints,  0, nDataType, true );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLCheckDataTypeの説明\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @param long lPoints \n
 *         I: モニタ点数 \n
 * @param long lOffset \n
 *         I: アドレス情報 \n
 * @param int nDataType \n
 *         I: 部品のデータ型 \n
 * @param bool nForcedCheck \n
 *         I: TYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONG/TYPE_TAGDEVICE_LONGLONGの場合（すでに型チェックが完了した場合
 *            再度データ型チェックを行う。 \n
 * @return	bool 判定 true:OK false:NG
 *
 * (注意)TrendProc側にも同じものが存在するの注意:修正した場合もTrendProc側も同様に行う
 */
short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType, bool nForcedCheck )
{
	if( paddressV == NULL ){
		return TRUE;
	}

	TAG_DEBUG_PRINT("PNLCheckDataType nDataType lPoints(%d) lOffset(%d) nDataType(%d)\n", lPoints, lOffset, nDataType );
	if( nDataType == INVALID_CHECK || nDataType == INVALID_CHECK_PTMEM ){
		//確認しない
		return TRUE;
	}

	//TYPE_TAGDEVICEの場合は、型を特定するため下記以降の処理を行う。
	if( nForcedCheck == false
		&& ( paddressV->nType == TYPE_TAGDEVICE_BOOL
		  || paddressV->nType == TYPE_TAGDEVICE_BYTE
		  || paddressV->nType == TYPE_TAGDEVICE_WORD
		  || paddressV->nType == TYPE_TAGDEVICE_LONG
		  || paddressV->nType == TYPE_TAGDEVICE_LONGLONG ) ){
		//確認済み
		return TRUE;
	}

	//------------------------------------------------------------------
	//型を特定するための処理およびエラーチェック

	PTAG_DEVICE pTagDev;
	pTagDev = ( PTAG_DEVICE )&(paddressV->data.localdevDev);
	TAG_DEBUG_PRINT("pTagDev:wHostID[%d] dwKey[%d] lListNo1[%d]\n", pTagDev->wHostID, pTagDev->dwKey, pTagDev->lListNo1 );

	//強制的にエラー処理を行う
	if( nDataType == ERROR_DATATYPE ){
		//エラー処理
		TAG_DEBUG_PRINT("PNLCheckDataType : Error#1 \n");
		pTagDev->lListNo1 = SetDataTypeCheckError( pTagDev->lListNo1 );
		return FALSE;
	}

	//配列要素の計算
	DWORD dwListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );

	//すでにエラーになっているかを確認する。
	if( IsDataTypeCheckError( (WORD)pTagDev->lListNo1 ) ){
		TAG_DEBUG_PRINT("PNLCheckDataType : Error#2 \n");
		return FALSE;
	}

	int nTagDataType = 0;
	int nType = 0;
	DWORD dwTagArrayNum = 0;

	g_TagListUse.FindTag( pTagDev->wHostID, pTagDev->dwKey, nTagDataType, dwTagArrayNum, nType );
	if( nType == KEY_NOTHING ){
		TAG_DEBUG_PRINT("PNLCheckDataType : KEY_NOTHING\n");
		return FALSE;
	}

	if( nDataType == CHECK_MACROSIZE ){//マクロ用
		//配列要素のオフセット計算を行う。
		dwListNo += lOffset;
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Type Parts(%02x) Tag(%02x)\n", nDataType, nTagDataType );
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Size Parts(%d) Tag(%d)\n", dwListNo, dwTagArrayNum );
		if( IsMacroDataSize( lPoints, dwListNo, nTagDataType, dwTagArrayNum ) ){
			paddressV->nType = GetTagDeviceType( nTagDataType );
			TAG_DEBUG_PRINT("IsMacroDataSize Comp    OK (%x) %x\n", nDataType, paddressV->nType );
			return TRUE;
		}
	}else{
		//配列要素のオフセット計算を行う。
		dwListNo += ( lOffset + ( lPoints - 1 ));	//lPointの最小は、1のため1を引く。
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Type Parts(%02x) Tag(%02x)\n", nDataType, nTagDataType );
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Size Parts(%d) Tag(%d)\n", dwListNo, dwTagArrayNum );
		if( IsDataTypeSize( nDataType, nTagDataType ) && CheckArraySize( dwListNo, nTagDataType, dwTagArrayNum ) ){
			paddressV->nType = GetTagDeviceType( nTagDataType );
			TAG_DEBUG_PRINT("IsDataTypeSize Comp    OK (%x) %x\n", nDataType, paddressV->nType );
			return TRUE;
		}
	}

	//エラー処理
	TAG_DEBUG_PRINT("PNLCheckDataType : Error#3 \n");

	pTagDev->lListNo1 = SetDataTypeCheckError( pTagDev->lListNo1 );

	return FALSE;
}


//////////////////////////////////////////////////////////////////////////////
/**
 * PNLgetTagArrayIndexの説明\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
* @return	WORD タグ変数が配列型かどうかを返す(配列型では配列要素数を返す、配列型でない場合は0を返す)
 *
 * (注意)配列型かどうかのチェックは行わないので、事前に配列型かどうかは調べておくこと
 */
DWORD PNLgetTagArraySize( PADDRESS_NUM paddressV )
{
	if( paddressV == NULL ){
		return 0;
	}

	PTAG_DEVICE		pTagDev = ( PTAG_DEVICE )&paddressV->data.localdevDev;
	DWORD	dwTagArrayNum = 0;
	int		nType = 0;
	int		nTagDataType = 0;

	g_TagListUse.FindTag( pTagDev->wHostID, pTagDev->dwKey, nTagDataType, dwTagArrayNum, nType );

	return	dwTagArrayNum;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLgetTagArrayIndexの説明\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	WORD タグ変数で配列型の配列番号指定
 *
 * (注意)配列型かどうかのチェックは行わないので、事前に配列型かどうかは調べておくこと
 */
WORD PNLgetTagArrayIndex( PADDRESS_NUM paddressV )
{
	if( paddressV == NULL ){
		return 0;
	}

	PTAG_DEVICE		pTagDev = ( PTAG_DEVICE )&paddressV->data.localdevDev;

	return	(WORD)GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );
}

// ※このソースにはユーティリティ関数を記述しないこと。
// 関数仕様に合わせてIPSSUtil.cppもしくはファイルを新規作成すること。

/*==========================================================================================
 * [NSV3 Porting]: to remove extra '\r' from buffer getting from GetPrivateProfileString()
 =========================================================================================*/
void RemoveExtraR(char *sBuf)
{
	for(int i=0; sBuf[i] != '\0'; i++)
	{
		if(sBuf[i] == '\r')
		{
			sBuf[i] = '\0';
		}
	}
}
//NSV3 Porting : For display of operation log 
void replaceRwithN(char *sBuf)
{
	for(int i=0; sBuf[i] != '\0'; i++)
	{
		if(sBuf[i] == '\r')
		{
			sBuf[i] = '\n';
			break;
		}
	}
}
