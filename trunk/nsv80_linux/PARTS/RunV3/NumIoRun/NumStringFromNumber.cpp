//	@(h) NumStringFromNumber.CPP
//	@(s)
//		数値表示＆入力部品における数値 → 文字列変換関数
//
#include "partscommoninclude.h"
#include "_NumIo.h"
#include "NumIoRun.h"
#include <float.h>
#include <cmath>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

// double値vvが、非数(NaN)または無限の場合に真を返し、有限(-INF<vv<INF)なら偽を返す
#ifdef _LINUX
	#define		isINFINITE(vv)		(0==_finite_os9( &vv ))
#else /*OS9000*/
	#define		isINFINITE(vv)		0
#endif /*OS9000*/


// double値vvが、非数(NaN)の場合に真を返し、有限・無限なら偽を返す
// NS本体では、非数(NaN)または無限の場合に真を返し、有限なら偽を返す
// 非数はエラーにするが、無限はスケール変換を通す
#ifndef _LINUX
	#define		isNaN(vv)				isINFINITE(vv)
#else /*OS9000*/
	#define		isNaN(vv)				std::isnan(vv)				//[NSV3 Porting]: for REAL NumIO
#endif
// dDataに対しスケール変換(倍率dProp、オフセットdOfst)を行う。
// スケール変換により無限値になった場合はtrueを返し、正常ならfalseを返す
inline bool DO_SCALING( double& dData, double dProp, double dOfst )
{
	dData *= dProp;
	// 倍率乗算時に無限/非数になった場合
	if( isINFINITE(dData) ){
		return true;
	}
	dData += dOfst;

	// オフセット加算時に無限/非数になった場合
	if( isINFINITE(dData) ){
		return true;
	}

	return	false;
}


#ifdef _LINUX


extern bool isRUNS_NS5();

short str_width_TMPINP(PPANEL_NUM_RUN ppNR, short nSelect){
	extern short	IPSSgetnumnewinput();

	if ( false ){
		// ＮＳ５

		return	IPSSgetnumnewinput()
						? 20		// テンポラリ入力欄あり
						: 16;		// テンポラリ入力欄なし

	}else{

		// ＮＳ５以外

		const BYTE	tblTMPINPsz[8][2] = {
			// { MAX/MIN値表示桁、テンポラリ欄表示桁 }
			// NS5以外
				// 入力前数値・入力中テンポラリ入力欄あり
				{19,24}		// 10進・小
			,	{24,20}		// 16進・小
			,	{25,30}		// 10進・大
			,	{30,25}		// 16進・大
				// 入力前数値・入力中テンポラリ入力欄なし
			,	{19,19}		// 10進・小
			,	{24,24}		// 16進・小
			,	{25,25}		// 10進・大
			,	{28,28}		// 16進・大
		};

		short	idx;

		idx  = (ppNR->nCardinal & 2) ? 1 : 0;	// 10進/16進
		idx += (ppNR->nLargePad)     ? 2 : 0;	// 大/小
		idx += IPSSgetnumnewinput()  ? 0 : 4;	// テンポラリ入力欄有無
		nSelect = nSelect ? 0 : 1;

		TRACE12(("str_width_TMPINP[%d][%d]==%d\n", idx, nSelect, tblTMPINPsz[idx][nSelect] ));
		return	tblTMPINPsz[idx][nSelect];

	}
}
#endif


//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

// 数値のカンマ区切りを行うと何桁分追加することになるかを返す
static short PNLComma( double dData, short nComma)
{
	short nPlace;
	if( nComma == -1 )
		return nComma;

	for( nPlace = 0; (dData = dData / 1000) >= 1 || dData <= -1; nPlace++);

	if( nComma < nPlace )
		return nPlace;
	return nComma;
}


// 数値を10進数で何桁分かを返す
static short PNLInt( double dData, short nInt)
{
	short nPlace;

	for( nPlace = 1; (dData = dData / 10) >= 1 || dData <= -1; nPlace++);

	if( nInt < nPlace )
		return nPlace;
	return nInt;
}

// MODULE   : IsNumrSIZE_BYTE
// ABSTRACT : NUM_NUM_RUNデータの値をSIZE_BYTEと扱いdoubleとして取得
// FUNCTION :
// NOTE     :
// RETURN   : データ値
double WINAPI IsNumrSIZE_BYTE(PNUM_NUM_RUN pnumrV, unsigned short nSign)
{
	if ( pnumrV->nValid == 0 ){		//	無効
		return	0.0;
	}

	if (pnumrV->nType == TYPE_DOUBLE){
		// 直値指定値はdoubleで格納されている
		return	pnumrV->data.dData;
	}

	// 間接指定時
	return	( nSign == 0)
		?	(double)ifcBYTEonCHANNEL(pnumrV->data)
		:	(double)ifcCHARonCHANNEL(pnumrV->data);
}

// MODULE   : PNLAddComma
// ABSTRACT : 数値文字列に桁区切り追加
// FUNCTION :
// NOTE     :
// RETURN   : none
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
void PNLAddComma( _TCHAR *pszStringDisp, short nInt, short nDec, short nComma, double dData )
{
	short nLength = 0;

	if( nComma == -1){
		return;
	}

	for(nComma = 0; (dData = dData/1000) >= 1 || dData <= -1; nComma++);

	ASSERT((nComma != 0) || (pszStringDisp != NULL));
	if( nComma == 0 && pszStringDisp[1]==' ')	// 2000.2.8 Bugfix
		return;

	ASSERT(pszStringDisp != NULL);
	{
		_TCHAR *pszChar;
		pszChar = pszStringDisp;
		while( *pszChar++ != NULL ){
			nLength++;
		}
	}

	if( nDec > 0 )
		nLength -= (nDec + 2);
	else
		nLength--;

	if(pszStringDisp[1]!=' ' && nLength/4 > nComma) nComma = nLength/4;
	if( nComma == 0){
		return;
	}

	// 負数の場合、先頭に符号を追加するための空白を追加
	if( dData < 0 ){
		_TCHAR szBuffer[1025]={0};
		szBuffer[0] = ' ';
		_tcscpy( &szBuffer[1],pszStringDisp );
		_tcscpy( pszStringDisp,szBuffer );
		nLength++;
	}

	// カンマ区切り文字を3桁毎に追加
	short nAdd, nPos;
	_TCHAR szComma[2] = { ',', 0 };;
	for( nAdd = nComma; nAdd > 0; nAdd-- ){
		nLength -= 3;
		if( nLength < 0 ) break;
		for( nPos = 0; nPos < nLength; nPos++ ){
			_tcsncpy(&pszStringDisp[nPos], &pszStringDisp[nPos+1],1);
		}

		_tcsncpy(&pszStringDisp[nLength], szComma, 1);
		nLength--;
	}
}


// 指定桁以上を無視するための補正
//
// ※数値桁が大きくなると誤差のため、期待する動作とならない場合があります
//
inline double	dKetaMask( double dBase, unsigned short nInt, double dData )
{
	double	dDispUpper = pow( dBase, nInt );

	// nInt桁以上の値かどうかチェックします。
	if( fabs(dData) >= dDispUpper ){
		double	dDataDummy = dData;
		// 無視する桁以上の値を取り出します。123456の値で4桁以上無視の場合、120000の値を取り出して、オリジナルの値から引きます。
		dDataDummy /= dDispUpper;
		dDataDummy = ( dDataDummy >= 0 ) ? floor( dDataDummy ) : ceil( dDataDummy );
		dDataDummy *= dDispUpper;
		dDataDummy = dData - dDataDummy;

		// 演算誤差により桁あふれが発生した場合の補正
		if ( fabs(dDataDummy) >= dDispUpper ){
			dDataDummy = fmod( dData, dDispUpper );
		}
		dData =	dDataDummy;
	}

	return	dData;
}


// 桁あふれ/BCD書式異常時の####表示文字列を生成
static void Num_setStr_float_ovf(TCHAR *pszStringDisp, unsigned short nInt, unsigned short nDec )
{
#ifdef _LINUX
	TCHAR szTemp[2] = { '\0', '\0' };
	_tcscpy(pszStringDisp,szTemp);
	szTemp[0] = '#';
	int	i;
	for( i = 0; i < nInt; i++ ){
		_tcscat( pszStringDisp,szTemp);
	}
	if(nDec > 0){
		szTemp[0] = '.';
		_tcscat(pszStringDisp,szTemp);
		szTemp[0] = '#';
		for( i = 0; i < nDec; i++ ){
			_tcscat( pszStringDisp,szTemp);
		}
	}
#else
	_tcscpy(pszStringDisp,_T(""));
	int	i;
	for( i = 0; i < nInt; i++ ){
		_tcscat( pszStringDisp,TEXT("#"));
	}
	if(nDec > 0){
		_tcscat(pszStringDisp,TEXT("."));
		for( i = 0; i < nDec; i++ ){
			_tcscat( pszStringDisp,TEXT("#"));
		}
	}
#endif
}



#ifndef _LINUX

/**
	ULONGLONG型の数値文字列にカンマをつける（18446744073709551615 → 18,446,744,073,709,551,615）

	@param pszStringDisp <BR>
		I/O: 表示文字列	<BR>
	@param nInt <BR>
		I: 表示桁数設定	<BR>
	@param nDec <BR>
		I: 小数点設定	<BR>
	@param nComma <BR>
		I: カンマ表示設定	<BR>
	@param dData <BR>
		I: 入力データ	<BR>

	@return void
*/
static void PNLAddCommaULLONG( _TCHAR *pszStringDisp, short nInt, short nDec, short nComma, ULONGLONG dData )
{
	short nLength = 0;
	short nAdd = 0, nPos = 0;
	_TCHAR *pszChar = NULL;
	_TCHAR szComma[2] = TEXT(",");
	_TCHAR szBuffer[1025]={0};
	_TCHAR szSpace[256] = {0};

	if( nComma == -1){
		return;
	}
	
	//カンマ数の計算
//	for( nComma = 0; ( dData > 1000ULL ); nComma++ )
//	{
//		dData = dData/1000;
//	}

	if( nComma == 0 && pszStringDisp[1]==' ')
		return;

	// カンマ分の空白文字列を追加し、元の文字列に追加する。
	if( nComma != -1 ){
		for( int i = 0; i < nComma; i++ ){
			szSpace[i] = ' ';
		}
		_tcscat( szSpace, pszStringDisp );
		_tcscpy( pszStringDisp, szSpace );
	}
	
	pszChar = pszStringDisp;
	while( *pszChar++ != NULL )
		nLength++;
	
	if( nDec > 0 )
		nLength -= (nDec + 2);
	else
		nLength--;
	
	if(pszStringDisp[1]!=' ' && nLength/4 > nComma) nComma = nLength/4;
	if( nComma == 0){
		return;
	}

	for( nAdd = nComma; nAdd > 0; nAdd-- ){
		nLength -= 3;
		if( nLength < 0 ) break;
		for( nPos = 0; nPos < nLength; nPos++ ){
			_tcsncpy(&pszStringDisp[nPos],&pszStringDisp[nPos+1],1);
		}
		_tcsncpy(&pszStringDisp[nLength],szComma,1);
		nLength--;
	}
}

/**
	LONGLONG型以上の場合の整数文字列を作成する。<BR>
	倍率、オフセットの無い場合に再度値を取得して文字列を作成する。<BR>
	
	LONGLONG型以上の値はdouble型では扱えないため、ここで処理する。

	@param ppNR <BR>
		I: 数値入力部品情報	<BR>
	@param pnnrSelNum <BR>
		I: 入力値	<BR>
	@param double <BR>
		I: 入力値	<BR>
	@param dProp <BR>
		I: 倍率	<BR>
	@param dOfst <BR>
		I: オフセット	<BR>
	@param nDec <BR>
		I: 小数部桁数	<BR>
	@param nInt <BR>
		I: 整数部桁数	<BR>
	@param nComma <BR>
		I: カンマ情報	<BR>
	@param nSelect <BR>
		I: 変換データ選択(=0:表示データnumrDataを使用する/≠0：パラメータのpnnrThisの値を使用する)<BR>
	@param szUnit <BR>
		I: 単位文字列	<BR>
	@param pszStringDisp <BR>
		O: nSelect=0の場合は、数値変換する文字列データ	<BR>
	@param dRawVal <BR>
		O: 変換する元の値を格納する数値データのポインタ	<BR>
	@param szFormat <BR>
		I: 一時受け文字列バッファ <BR>
	
	@return int TRUE：ULONGLONG文字列作成完了
	@return int FALSE：LONGLONG文字列フォーマット作成
	
	@see NumStringFromLONGLONGNumber()
		
	@note 1.	2009.11.18 [NSV840] NEX対応 SINT型およびLINT型の対応 新規作成
	@note 2.	どこからも呼ばれていないため、APT11-031対応は保留する
	
*/
static int MakeULLONGFormatString( PPANEL_NUM_RUN ppNR, PNUM_NUM_RUN pnnrSelNum, double dData, double dProp, double dOfst, int nDec, int nInt, int nComma, int nSelect, TCHAR* szUnit, TCHAR *pszStringDisp, double *dRawVal, TCHAR* szFormat )
{
	// 倍率、オフセット、桁指定のない場合
	if( ( dProp == ( double )1.0 && dOfst == ( double )0.0 )
		&& !( ppNR->nKetaMask && nSelect == 0 ) ){	
		_stprintf(szFormat,TEXT("%%%dI64d"), nInt + nComma );
		ULONGLONG ullData = 0;
		IPSSIsNumrData( pnnrSelNum, (void*)&ullData );
		
		// LONGLONGのMAXを超えた最大値はここで設定する。（%I64dフォーマットで処理できないため）
		if( ullData > LLONG_MAX ){
			_ui64tot( ullData, pszStringDisp, 10 );
			PNLAddCommaULLONG( pszStringDisp, nInt, nDec, nComma, ullData );
			_tcscat( pszStringDisp, szUnit );
			*dRawVal = ( double )( LONGLONG )ullData;
			memcpy( dRawVal, &ullData, sizeof( ULONGLONG ) );
			return TRUE;
		}
	}

	if( nComma != -1 ){
		_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
	}else{
		if( ppNR->nZeroSuppress != 0 ){
			_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
		}else{
			_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
		}
	}

	return FALSE;
}
#endif



/**
	指定されたLONGLONG数値を文字列に変換する関数です。<BR>
	指定された数値格納形式で数値を文字列に変換する。<BR>
	また、単位No.が指定されていれば、倍率・OFFSETも考慮する。

	@param ppNR <BR>
		I: 数値入力部品情報	<BR>
	@param pnnrSelNum <BR>
		I: 入力値	<BR>
	@param nCardinal <BR>
		I: 設定されている進数	<BR>
	@param nSign <BR>
		I: 0：符号なし/1：符号付き	<BR>
	@param dProp <BR>
		I: 倍率	<BR>
	@param dOfst <BR>
		I: オフセット	<BR>
	@param nSelect <BR>
		I: 変換データ選択(=0:表示データnumrDataを使用する/≠0：パラメータのpnnrThisの値を使用する)<BR>
	@param nDec <BR>
		I: 小数部桁数	<BR>
	@param nInt <BR>
		I: 整数部桁数	<BR>
	@param nComma <BR>
		I: カンマ情報	<BR>
	@param pszStringDisp <BR>
		O: nSelect=0の場合は、数値変換する文字列データ	<BR>
	@param dRawVal <BR>
		O: 変換する元の値を格納する数値データのポインタ	<BR>
	@param szFormat <BR>
		I: 一時受け文字列バッファ <BR>

	@return void

	@see NumStringFromNumber()

	@todo 1.	2009.11.18 [NSV840]		NEX対応 SINT型およびLINT型の対応 新規作成

*/
int NumStringFromLONGLONGNumber( PPANEL_NUM_RUN ppNR, PNUM_NUM_RUN pnnrSelNum, int nCardinal, int nSign,
							double dProp, double dOfst, int nSelect, int nDec, int nInt, int nComma,
							TCHAR *pszStringDisp, double *dRawVal, TCHAR* szFormat )
{
	if( !ppNR || !pnnrSelNum || !pszStringDisp || !szFormat ){
		return FALSE;
	}

#ifdef _LINUX
	CHAR	czFormat[(STRING_MAX_CHAR+1)*2];
	double	dData = 0.0;

	if( nCardinal == CARDINAL_10 ){
		// １０進数

		if( pnnrSelNum->nType == TYPE_DOUBLE ){
			// 数値表示&入力部品の直接指定定数は全てdouble型で格納
			IPSSIsNumrData( pnnrSelNum, (void*)&dData );
		}else{
			// 間接LINT/ULINT or 固定定数
//=======================================
// [NSV3 Porting] SWAP required for LINT
//=======================================
#ifdef _LINUX
			if(nSelect == 0){			//swap only if value is entered
				NUM_NUM_RUN temp_pnnrSelNum;
				memcpy(&temp_pnnrSelNum,pnnrSelNum,sizeof(NUM_NUM_RUN));
				WORD* p_cData = (WORD*)&temp_pnnrSelNum.data.ullData;
				for(int i =0;i<4;i+=2){
					WORD temp = p_cData[i];
					p_cData[i] = p_cData[i+1];
					p_cData[i+1] = temp;
				}
				dData = IPSSIsNumrDoubleINT64( &temp_pnnrSelNum, nSign );
			}
			else
			dData = IPSSIsNumrDoubleINT64( pnnrSelNum, nSign );	//don't swap for range
#else
			dData = IPSSIsNumrDoubleINT64( pnnrSelNum, nSign );
#endif
		}

		if( isINFINITE(dData) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			*dRawVal = 0.0;
			return FALSE;
		}

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			*dRawVal = 0.0;
			return FALSE;
		}

		if(nSign == 0){
			// 符号なし

			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 10.0, ppNR->nInt, dData );
			}else if(nDec == 0){
				if ( nSelect == 3){
					dData = floor(dData);
				}else if(nSelect == 13){
					dData = ceil(dData);
				}
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt);

			if( (nComma != -1) && (nDec > 0) ){
				nInt++;
			}

			if( nComma != -1 ){
				// 桁区切り文字<,>付き
				if( (nDec == 0) && (ppNR->nZeroSuppress != 0) ){
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
				}else{
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
				}
			} else {
				if(nDec>0){
					// 小数点付き
					nInt++;
				}
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
				}else{
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
				}
			}
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFormat, -1, (LPSTR)czFormat, STRING_MAX_CHAR + 2, NULL, NULL);

		} else {
			// 符号あり

			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 10.0, ppNR->nInt, dData );
			}else if (nDec == 0){
				if( (nSelect ==  3)
				 || (nSelect == 13)
				 || (nSelect ==  4 && dProp < 1.0)
				 || (nSelect == 14 && dProp < 1.0)
				){
					dData = (dData >= 0.0) ? floor(dData) : ceil(dData);
				}
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt);

			if( (nComma != -1) && (nDec > 0) ){
				nInt++;
			}

			if(dData < 0.0){
				// 符号桁
				nInt++;
			}

			if( nComma != -1 ){
				// 桁区切り文字<,>付き
				if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
				}else{
					_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
				}
			} else {
				if(nDec>0){
					// 小数点付き
					nInt++;
				}
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
				}else{
					_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
				}
			}
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (dData < 0.0) ? &szFormat[1] : szFormat, -1, (LPSTR)czFormat, STRING_MAX_CHAR + 2, NULL, NULL);
		}

		//表示する桁にあわせて繰り上げを行う。
		dData = PARTSCMN_AdvanceNumber(dData,nDec);

//====================================================
// [NSV3 Porting] <LINT issue resolved>
//====================================================
#ifdef _LINUX
		if(dData==9223372036854769664)
		{
			_stprintf(pszStringDisp, ("%Ld"),9223372036854770000 );
		}
#endif/*_LINUX*/
		else
			_stprintf(pszStringDisp, czFormat, dData);
		IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
		PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);

	}

#else

	double dData = 0, dDispUpper = 0,dDataDummy = 0;
	LONGLONG ulData = 0;		// 本来はULONGLONGで計算すべきだが、double型にキャストできないため
	LONGLONG lData = 0;
	ULONGLONG ullUnsignedData = 0;
	double dUnsignedData = 0.0;
	double dDataOrg = 0.0;

	// todo 3. 整数部と小数部を分割し、小数部が0以外の場合 数値の繰り上げを行う。
	double nDecNum = 0,nIntNum = 0;

	if( nCardinal == CARDINAL_10 ){
		// 符号無し
		if(nSign == 0){
			// 値の取得とオフセット、倍率の計算
			if( pnnrSelNum->nType != TYPE_DOUBLE ){
				IPSSIsNumrData( pnnrSelNum, (void*)&ulData );

				if( ulData < 0 ){
					// 値がLONGLONGの範囲を超えていた場合、2つに分けてキャストする。
					memcpy( &ullUnsignedData, &ulData, sizeof(LONGLONG) );
					LONGLONG ulHalf = (LONGLONG)(ullUnsignedData / 2);
					dData = (double)ulHalf;
					dData *= 2.0;
					if( (ullUnsignedData & 1) == 1 ){
						dData += 1.0;
					}
					dUnsignedData = dData;
				}
				else{
					dData = (double)ulData;
				}
				dData = ((dData * dProp) + dOfst);
			}else{
				IPSSIsNumrData( pnnrSelNum, (void*)&dData );
			}

			//  切捨て、切り上げ、累乗計算
			if( nSelect == 0 ){
				dDispUpper = pow( 10, ppNR->nInt );
			}
			if(nSelect == 3 && nDec==0){
				dData = floor(dData);
			}
			if(nSelect == 13 && nDec==0){
				dData = ceil(dData);
			}
			
			// 指定桁以上無視の場合
			if( dData < 0.0 ){
				// LONGLONGの最大値を超えている場合
				// 入力最大桁数は15桁なので、LONGLONG型で計算できる
				ULONGLONG ullData = 0;
				ULONGLONG ullUpper = ( ULONGLONG )dDispUpper;
				ULONGLONG Dummy = 0;
				IPSSIsNumrData( pnnrSelNum, (void*)&ullData );

				// 小数点を抜き出し
				double intPtr = 0;
				double Dec = modf( dData, &intPtr );
				
				if( ppNR->nKetaMask && nSelect == 0 && ullData >= ullUpper ){
					Dummy = ullData;
					Dummy = Dummy / ullUpper;
					Dummy = ullData - Dummy * ullUpper;
					LONGLONG llDummy = ( LONGLONG )Dummy;
					dData = ( double )( llDummy + Dec );
				}
			}else{
				if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper ){
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ){
						dDataDummy = floor( dDataDummy );
					}else{
						dDataDummy = ceil( dDataDummy );
					}
					dDataDummy = dData - dDataDummy * dDispUpper;
					dData = dDataDummy;
				}
			}
			
			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt);
			if( nComma != -1 && nDec > 0 ){
				nInt++;
			}
			if( nComma != -1 ){		// ,付き
				if( nDec == 0 && ppNR->nZeroSuppress != 0 )	// 2000.2.8 Bugfix
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
				else
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
			} else {
				if(nDec>0){
					// 小数点付き
					nInt++;	
					if( ppNR->nZeroSuppress != 0 ){
						_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
					}else{
						_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
					}

					// todo 3. 整数部と小数部を分割し、小数部が0以外の場合 数値の繰り上げを行う。
					nDecNum = modf(dData,&nIntNum);
					if(nDecNum != 0.0){
						dData = IPSSAdvanceNumber(nDecNum,nIntNum,nDec);
					}
					
				}else if( ppNR->nZeroSuppress != 0 )
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
				else
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
			}
			_stprintf(pszStringDisp,szFormat,dData);

			// todo 2. 表示桁数が15桁以上の場合、16数値を0に置き換える関数を追加
			NumDeleteCheck(pszStringDisp,ppNR->nZeroSuppress);

			PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
			if( ulData < 0 ){
				*dRawVal = dUnsignedData;
			}
			else{
				*dRawVal = (long double)ulData;
			}

		// 符号付き
		} else {
			if( pnnrSelNum->nType != TYPE_DOUBLE ){
				// 間接LINT/ULINT or 固定定数
				IPSSIsNumrData( pnnrSelNum, (void*)&lData );
				// 2003.07.25 [NSV5]機能改善ｽｹｰﾙ精度向上
				dData = (long double)lData;
			}else{
				// 数値表示&入力部品の直接指定定数は全てdouble型で格納
				IPSSIsNumrData( pnnrSelNum, (void*)&dData );
			}
			// todo 4. 2013.05.08 [APT13-003] 変換元の値を保持する場所を移動
			*dRawVal = dData;

			dData = dData * dProp + dOfst;		// 倍率＆オフセット

			if( (nSelect == 3 && nDec==0) || (nSelect == 4 && nDec==0 && dProp < 1.0)){
				if(dData >= 0.0){
					dData = floor(dData);
				}else{
					dData = ceil(dData);
				}
			}
			if( (nSelect == 13 && nDec==0) || (nSelect == 14 && nDec==0 && dProp < 1.0)){
				if(dData >= 0.0){
					dData = floor(dData);
				}else{
					dData = ceil(dData);
				}
			}
			if( nSelect == 0 && ppNR->nKetaMask ){
				dDispUpper = pow( 10,ppNR->nInt );
				if(  fabs(dData) >= dDispUpper ){
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
					dData = dDataDummy;
				}
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt);
			if( nComma != -1 && nDec > 0 )
				nInt++;
			if(dData < 0.0){
				nInt++;
			}

			// 15桁以上の値はdouble変換の段階で誤差が出る可能性がある為、
			// 読み出してきた値(lData)から変化が無い場合は、LONGLONGのまま表示させる
			if( (pnnrSelNum->nType != TYPE_DOUBLE) &&	// LONGLONG値
				(dProp == 1.0) &&						// 倍率1倍
				(dOfst == 0.0) &&						// オフセット無し
				(nDec == 0) &&							// 小数点表示無し
				(nInt > 15) ){							// 15桁以上

				int nLen = nInt;
				// ,付き
				if( nComma != -1 ){
					nInt += nComma;
				}

				// ゼロサプレス
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT(" %%0%dI64d"),nInt );
				}else{
					_stprintf(szFormat,TEXT(" %%%dI64d"),nInt );
				}

				// todo 4. 2013.05.08 [APT13-003] 変換した値は丸められて、0.0になる場合があり、元の値で符号で決める
				_stprintf(pszStringDisp,(lData < 0.0)? &szFormat[1]:szFormat,lData);			
			}
			else{
				// todo 4. 2013.05.08 [APT13-003] 変換した値は丸められて、0.0になる場合があり、数値分割した整数部の符号で決める
				dDataOrg = dData;
				// ,付き
				if( nComma != -1 ){		
					if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
						_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
					}else{
						_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
					}
				} else {
					if(nDec>0){
						nInt++;	// 小数点付き
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
						}

						// todo 3. 整数部と小数部を分割し、小数部が0以外の場合 数値の繰り上げを行う。
						nDecNum = modf(dData,&nIntNum);
						if(nDecNum != 0.0){
							dData = IPSSAdvanceNumber(nDecNum,nIntNum,nDec);
						}

					}else if( ppNR->nZeroSuppress != 0 ){
						_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
					}else{
						_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
					}
				}
				// todo 4. 2013.05.08 [APT13-003] 変換した値は丸められて、0.0になる場合があり、数値分割した整数部の符号で決める
				_stprintf(pszStringDisp,(dDataOrg < 0.0)? &szFormat[1]:szFormat,dData);
			}

			// todo 2. 表示桁数が15桁以上の場合、16番目以降の数値を0に置き換える関数を追加
			NumDeleteCheck(pszStringDisp,ppNR->nZeroSuppress);

			PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
		}
	}else if( nCardinal == CARDINAL_16 ){
		IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
		*dRawVal = (long double)ulData;
		// 2003.07.25 [NSV5]機能改善ｽｹｰﾙ精度向上

		dData = *dRawVal;
		dData = dData * dProp + dOfst;		// 倍率＆オフセット

		if( nDec == 0){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}

		dDataDummy = dData;
		if( nSelect == 0 && ppNR->nKetaMask ){
			dDataDummy = dKetaMask( 16.0, ppNR->nInt, dData );
			dDispUpper = pow( 16,ppNR->nInt );
			if( fabs(dData) >= dDispUpper ){
				dDataDummy = dData;
				dDataDummy = dDataDummy / dDispUpper;
				if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
				else dDataDummy = ceil( dDataDummy );
				dDataDummy = dData - dDataDummy * dDispUpper;
			}
		}

		if( ppNR->nZeroSuppress ){
			_stprintf(szFormat,TEXT("%%0%dX"),nInt);
		}else{
			_stprintf(szFormat,TEXT("%%%dX"),nInt);
		}

		_stprintf(pszStringDisp,szFormat,(unsigned long)dDataDummy);
	}
#endif/* _OS9000*/

	return TRUE;
}


// _stprintf()のフォーマット書式文字列について、NS本体ではUncodeではなくマルチバイトで指定しなければならないため、
//	その変換を隠蔽するためのラッパーマクロ関数
#ifdef _LINUX
	inline CHAR* getFORMAT_A(TCHAR* szF, CHAR* czF ){
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szF, -1, (LPSTR)czF, STRING_MAX_CHAR + 2, NULL, NULL);
		return	czF;
	}

	#define	getFORMAT(szF)		getFORMAT_A(szF, czFormat)
#else /* _OS9000 */
	#define	getFORMAT(szF)		(szF)
#endif


/**
 *  数値を文字列に変換する関数です。\n
 * 指定された数値格納形式で数値を文字列に変換する。また、単位No.が指定されていれば、倍率・OFFSETも考慮する。
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ  \n
 * @param int nSelect \n
 *         I: 変換データ選択
 *      =0:		表示データnumrDataの値を使用\n
 *      =1:		入力上限値numrInpUpperの値を使用\n
 *      =2:		入力下限値numrInpUnderの値を使用\n
 *      =3,4,13,14：パラメータpnnrThisの値を使用(キーパッド表示/書込時エラー表示用)\n
 *      	=3:		上限値
 *      	=4:		上限値(スケール変換後の値で比較する場合)
 *      	=13:	下限値
 *      	=14:	下限値(スケール変換後の値で比較する場合)
 * @param TCHAR *pszStringDisp \n
 *         O: 変換後の文字列データを格納するポインタ \n
 * @param PNUM_NUM_RUN pnnrThis \n
 *         I: nSelect=0,1,2の場合は参照しない, 3,4,13,14の場合は数値変換するNUM_NUM_RUNデータのポインタ  \n
 * @param double *dRawVal \n
 *         O: スケール変換前の値を格納する数値データのポインタ  \n
 * @param double *dResultVal \n
 *         O: スケール変換後の値を格納する数値データのポインタ（無効データの場合０．０）  \n
 *
 * @return int 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/-3:パラメータ異常 \n
 *
 * @see EventParts(),DrawParts()
 * @note 2003.07.17 Ver5ｽｹｰﾙ精度向上のため,倍率・OFFSETの格納形式変更
 * @todo 1. 2011.06.13  [APT11-008]四捨五入の繰上げ精度を上げる処理を追加
 * @todo 2. 2012.05.15  [APT12-007]数値部品の「指定桁数以上を無視する」が機能しない
 * @todo 3. 2013.05.08  [APT13-003]NSにて小数表示時にセンタリングの位置がずれる件修正
 * @todo 4. 2014.10.22 [WinRun] 入力上下限の改善対応
 */
int NUM_NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis, double *dRawVal, double *dResultVal)
{
	PNUM_NUM_RUN	pnnrSelNum;
	PPANEL_NUM_RUN	ppNR = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	unsigned short	nType = NUM_nType( pHandle, ppNR );			// 数値のタイプ
	short			nSelect2 = 0;

	// テンポラリ入力欄の入力前表示用
	if (nSelect == 8){
		nSelect = 0;	// 表示データ値
		nSelect2 = 1;	// 桁数制限
		TRACE12(("nSelect==8\n"));
	}

	switch(nSelect){ // 変換データ選択
		case 0: pnnrSelNum = &ppNR->numrData; break;		// 表示データ
		case 1: pnnrSelNum = &ppNR->numrInpUpper; break;	// 入力上限値：間接指定
		case 2: pnnrSelNum = &ppNR->numrInpUnder; break;	// 入力下限値：間接指定
		case 3:		// 入力上限値：定数直接指定 or 固定上限値
		case 4:		// 入力上限値：定数直接指定 or 固定上限値	(スケール変換後の値で比較)
		case 13:	// 入力下限値：定数直接指定 or 固定下限値
		case 14:	// 入力下限値：定数直接指定 or 固定下限値	(スケール変換後の値で比較)
				pnnrSelNum = pnnrThis;						// 引数指定したNUM_NUM_RUN
				if( pnnrSelNum->nType == TYPE_DOUBLE ){
					nType = NUM_SIZE_DOUBLE;	// 2003.07.30 DOUBLE型で処理するように変更
				}
				break;
	}

	if(pnnrSelNum->nType == TYPE_NON){	// 設定無し
		pszStringDisp[0]=0;
		return 0;
	}

	TCHAR	szUnit[10*2];
	TCHAR	szFormat[(STRING_MAX_CHAR+1)*2];
#ifdef _LINUX
	// szFormatのマルチバイト変換先
	CHAR	czFormat[(STRING_MAX_CHAR+1)*2];
#endif/* _OS9000*/

	double			dProp,dOfst;
	unsigned short	nInt		= ppNR->nInt;							// 整数部桁数
	unsigned short	nDec		= ppNR->nDec;							// 小数部桁数
	unsigned short	nSign		= ppNR->nSign;							// 符号
	unsigned short	nCardinal	= ppNR->nCardinal;						//  基数(0:10進 1:16進)
	short			nComma		= ( ppNR->nComma == 1 ) ? ((nInt - 1) / 3) : -1;		// カンマ付き

	// 単位・スケールの処理
	if(ppNR->wUnitNo > 0 || ppNR->nUnit == 1 ){
		WORD			wUnitNo = ppNR->wUnitNo;
		NUM_NUM_RUN 	nnrUnit = ppNR->numrUnit;
	
		// 2003.07.22 [NSV5]ｽｹｰﾙ精度向上により、以下の処理改装
		if( ppNR->nUnit == 1 ){
			// 単位Ｎｏ間接指定
			IPSSIsNumrData( &nnrUnit, (void*)&wUnitNo );
			if(wUnitNo < 1 || wUnitNo > UNIT_NUM_FIXED) {	/* NSV5:最大値に固定倍率を考慮 */
				goto NO_UNIT;
			}
		}
		// 格納タイプにより倍率／OFFSET値取得
		if( IPSSGetScaleFactor(	pHandle,wUnitNo, &dProp, &dOfst, szUnit ) == 0 ) {
			goto NO_UNIT;
		}
		if(nSelect > 0 && nSelect != 4 && nSelect != 14 && ppNR->nUnitCheck){
			// 上下限値の時、スケール変換後でのﾁｪｯｸ指定時はそのままの値を文字列にsetする
			// 但し上下限値が無いときはその数値ﾀｲﾌﾟの範囲にスケール変換する(4の時)
			dProp = 1.0;
			dOfst = 0.0;
		}
		if(nSelect > 0){
			szUnit[0]=0;	// 上下限値の時単位名称はつけない
		}
	} else {
NO_UNIT:
		// 単位・スケールを適用しない
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}

	double dData,dDispUpper;
	//todo 3. 2013.05.08  [APT13-003]NSにて小数表示時にセンタリングの位置がずれる件修正
	double dDataOrg = 0.0;

	switch(nType){
	case NUM_SIZE_BYTE:		// 7:byte
		{
			// 上下限値も、表示データの格納形式に準じて取得する
			ppNR->numrData.nType = (nSign) ? TYPE_CHAR  : TYPE_BYTE;
			dData = IsNumrSIZE_BYTE( pnnrSelNum, nSign );

			*dRawVal = dData;

			if ( DO_SCALING( dData, dProp, dOfst ) ){
				Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
				return FALSE;
			}

			if( nCardinal == CARDINAL_10 ){ // 10進
				if( nSelect == 0 && ppNR->nKetaMask ){
					dData = dKetaMask( 10.0, ppNR->nInt, dData );
				}else if ( nDec == 0 ){
					// 小数点以下の桁表示なしの場合
					if(nSelect == 3){
						// 上限値は切り捨て
						dData = floor(dData);
					}else if(nSelect == 13){
						// 下限値は切り上げ
						dData = ceil(dData);
					}
				}

				nComma = PNLComma( dData, nComma );
				nInt = PNLInt( dData, nInt );
				if( nComma != -1 && nDec > 0 ){
					nInt++;
				}

				if(nSign == 0){	// 符号なし
					if( nComma != -1 ){
						// 桁区切り付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							// 小数点付き
							nInt++;
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
						}
					}
					
					//表示する桁にあわせて繰り上げを行う。
					dData = PARTSCMN_AdvanceNumber(dData,nDec);

					_stprintf(pszStringDisp,getFORMAT(szFormat),dData);
				} else{ // 符号あり
					if(dData < 0.0){
						nInt++;
					}

					if( nComma != -1 ){
						// 桁区切り付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							// 小数点付き
							nInt++;
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
						}
					}

					//表示する桁にあわせて繰り上げを行う。
					dDataOrg = dData;
					dData = PARTSCMN_AdvanceNumber(dData,nDec);
					// todo 3. 2013.05.08 [APT13-003] 丸められて、0.0になる場合があり、元の値で先頭に空白入れるかどうか判断する
					_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0) ? &szFormat[1]:szFormat),dData);
				}
#ifdef _LINUX
				IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#endif /* _OS9000 */
				PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
			}else if( nCardinal == CARDINAL_16 ){ // 16進

				if( nSelect == 0 && ppNR->nKetaMask ){
					dData = dKetaMask( 16.0, ppNR->nInt, dData );
				}

				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT("%%0%dX"),nInt);
				}else{
					_stprintf(szFormat,TEXT("%%%dX"),nInt);
				}

				_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
			}
		}
		break;

	case NUM_SIZE_SHORT:	// 0:short
		{
			if( nCardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){	// 符号なし
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						WORD wData = 0;
						IPSSIsNumrData( pnnrSelNum, (void*)&wData );
						dData = (double)wData;
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
					}

					*dRawVal = dData;

					if ( DO_SCALING( dData, dProp, dOfst ) ){
						Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
						return FALSE;
					}

					if( nSelect == 0  && ppNR->nKetaMask ){
						dData = dKetaMask( 10.0, ppNR->nInt, dData );
					}else if(nDec == 0){
						if(nSelect == 3){
							dData = floor(dData);
						}else if(nSelect == 13){
							dData = ceil(dData);
						}
					}

					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 ){
						nInt++;
					}

					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
						}
					}

					//表示する桁にあわせて繰り上げを行う。
					dData = PARTSCMN_AdvanceNumber(dData,nDec);
					
					_stprintf(pszStringDisp, getFORMAT(szFormat), dData);
				} else { // 符号あり
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						short sData = 0;
						IPSSIsNumrData( pnnrSelNum, (void*)&sData );
						dData = (double)sData;
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
					}

					*dRawVal = dData;

					if ( DO_SCALING( dData, dProp, dOfst ) ){                 //here
						Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
						return FALSE;
					}

					if( nSelect == 0 && ppNR->nKetaMask ){
						dData = dKetaMask( 10.0, ppNR->nInt, dData );
					}else if(nDec == 0){
						if(nSelect == 3){
							dData = floor(dData);
						}else if(nSelect == 13){
							dData = ceil(dData);
						}
					}

					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 ){
						nInt++;
					}

					if(dData < 0.0){
						nInt++;
					}

					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
						}
					}

					//表示する桁にあわせて繰り上げを行う。
					dDataOrg = dData;
					dData = PARTSCMN_AdvanceNumber(dData,nDec);
						
					// todo 3. 2013.05.08 [APT13-003] 丸められて、0.0になる場合があり、元の値で先頭に空白入れるかどうか判断する
					//when dData == -0 it shows -0 on NumIO, to ignore this added condition : dData?dData:0
					_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0) ? &szFormat[1]:szFormat),dData?dData:0);
				}
#ifdef _LINUX
				IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031  桁・符号表示を補正する
#endif /* _OS9000 */
				PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
			}else if( nCardinal == CARDINAL_16 ){ // 16進
				{
					WORD	wData = 0;
					IPSSIsNumrData( pnnrSelNum, (void*)&wData );
					dData = (double)wData;
				}

				*dRawVal = dData;

				if ( DO_SCALING( dData, dProp, dOfst ) ){
					Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
					return FALSE;
				}
				
				if( nSelect == 0 && ppNR->nKetaMask){
					dData = dKetaMask( 16.0, ppNR->nInt, dData );
				}else if(nDec==0){
					if(nSelect == 3){
						dData = floor(dData);
					}else if(nSelect == 13){
						dData = ceil(dData);
					}
				}
//				else

				if( ppNR->nZeroSuppress ){
					_stprintf(szFormat,TEXT("%%0%dX"),nInt);
				}else{
					_stprintf(szFormat,TEXT("%%%dX"),nInt);
				}
				_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
			}
		}
		break;

	case NUM_SIZE_LONG: // 1:long
		{
			unsigned long ulData;
			long lData;

			ulData = 0; lData = 0;
			if( nCardinal == CARDINAL_10 ){
				if(nSign == 0){
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
						dData = (double)ulData;
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
					}

					*dRawVal = dData;

					if ( DO_SCALING( dData, dProp, dOfst ) ){
						Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
						return FALSE;
					}

					if( nSelect == 0 && ppNR->nKetaMask ){
						dData = dKetaMask( 10.0, ppNR->nInt, dData );
					}else if(nDec==0){
						if(nSelect == 3){
							dData = floor(dData);
						}else if(nSelect == 13){
							dData = ceil(dData);
						}
					}
					

					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 ){
						nInt++;
					}
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
						}
					}
					
					//表示する桁にあわせて繰り上げを行う。
					dData = PARTSCMN_AdvanceNumber(dData,nDec);
						
					_stprintf(pszStringDisp,getFORMAT(szFormat),dData);
					
					PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
				} else {
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&lData );
						dData = (double)lData;
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
					}

					*dRawVal = dData;

					if ( DO_SCALING( dData, dProp, dOfst ) ){
						Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
						return FALSE;
					}

					
					if( nSelect == 0 && ppNR->nKetaMask ){
						dData = dKetaMask( 10.0, ppNR->nInt, dData );
					}else if(nDec==0){
						if(nSelect == 3){
							dData = floor(dData);
						}else if(nSelect == 13){
							dData = ceil(dData);
						}
					}

					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 ){
						nInt++;
					}

					if(dData < 0.0){
						nInt++;
					}

					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
						}
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
						}
						if( ppNR->nZeroSuppress != 0 ){
							_stprintf(szFormat,TEXT(" %%0%d.%df"),(nInt+nDec),nDec);
						}else{
							_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nDec),nDec);
						}
					}

					//表示する桁にあわせて繰り上げを行う。
					dDataOrg = dData;
					dData = PARTSCMN_AdvanceNumber(dData,nDec);
						
					// todo 3. 2013.05.08 [APT13-003] 丸められて、0.0になる場合があり、元の値で先頭に空白入れるかどうか判断する
					_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0) ? &szFormat[1]:szFormat),dData);
					
#ifdef _LINUX
					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#endif /* _OS9000 */
					PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
				}
			}else if( nCardinal == CARDINAL_16 ){
				IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
				dData = (double)ulData;

				*dRawVal = dData;

				if ( DO_SCALING( dData, dProp, dOfst ) ){
					Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
					return FALSE;
				}

				if( nSelect == 0 && ppNR->nKetaMask ){
					dData = dKetaMask( 16.0, ppNR->nInt, dData );
				}else if(nDec==0){
					if(nSelect == 3){
						dData = floor(dData);
					}else if(nSelect == 13){
						dData = ceil(dData);
					}
				}
//				else

				if( ppNR->nZeroSuppress ){
					_stprintf(szFormat,TEXT("%%0%dX"),nInt);
				}else{
					_stprintf(szFormat,TEXT("%%%dX"),nInt);
				}

				_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
			}
		}
		break;

		// todo 1. 8バイト型の追加
	case NUM_SIZE_LLONG:
		NumStringFromLONGLONGNumber( ppNR, pnnrSelNum, nCardinal, nSign, dProp, dOfst, nSelect, nDec, nInt, nComma, pszStringDisp, dRawVal, szFormat );
		break;

	case NUM_SIZE_FLOAT: // 2:float
		{
			float fData = 0.0;
			IPSSIsNumrData( pnnrSelNum, (void*)&fData );
			dData = (double)fData;
			if( isNaN(dData) ){
				// float over flow
				Num_setStr_float_ovf(pszStringDisp, nInt, nDec);
				return FALSE;
			}
			dData = (double)fData;

			*dRawVal = dData;
	
			if ( DO_SCALING( dData, dProp, dOfst ) ){
				Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
				return FALSE;
			}

//[NSV3 Porting] : Removed below part
#ifndef _LINUX
			// 後でfloatに格納し直すので、float範囲に収まっているかをここで確認
			fData = (float)fabs(dData);
			if( (dData != 0.0) && ((fData < FLT_MIN) || (FLT_MAX < fData)) ) {
				// float over flow
				Num_setStr_float_ovf(pszStringDisp, nInt, nDec);
				return FALSE;
			}
#endif /*OS9000*/

			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 10.0, ppNR->nInt, dData );
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt );
			if( nComma != -1 && nDec > 0 ){
				nInt++;
			}

			if(dData < 0.0){
				nInt++;
			}

			if( nComma != -1 ){		// ,付き
				_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
			} else {
				if(nDec>0){
					nInt++;	// 小数点付き
				}
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT(" %%0%d.%df"),nInt+nDec,nDec);
				}else{
					_stprintf(szFormat,TEXT(" %%%d.%df"),nInt+nDec,nDec);
				}
			}
			
			//表示する桁にあわせて繰り上げを行う。
			dDataOrg = dData;
			dData = PARTSCMN_AdvanceNumber(dData,nDec);
			if(std::fabs(dData) == 0){ dData = 0;} //[NSV3 Porting]
			// todo 3. 2013.05.08 [APT13-003] 値が丸められて、0.0になる場合があり、元の値で先頭に空白入れるかどうか判断する
			_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0)? &szFormat[1]:szFormat),dData);
			
//======================================================
//[NSV3 Porting] Rounding of values greter then 15 digit integer while reading the value from PLC
//======================================================
#ifdef _LINUX 			
			int32 temp=0;
			double temp_1 = 0,  temp_2 = 0;
			int space_indx = 0;	//to count no. of spaces at the begining of the string
			int int_count = 0;
			for(;pszStringDisp[space_indx]==0x20; space_indx++);
			TCHAR *pszStringDisp_dmy = pszStringDisp+space_indx;	//dummy pointer 
			if(nDec != 0)											//decimal point is zero, shoundn't go for round-off
			{
				for(;pszStringDisp[space_indx + int_count]!=0x2E; int_count++);

				if (nInt > 16 && dData != 0 && ((space_indx + int_count) >= (space_indx+15)))
				{
					if(dData < 0)
					{
						temp = (int32)pszStringDisp_dmy[16];
					}
					else
					{
						temp = (int32)pszStringDisp_dmy[15];
					}
					if(temp >= 0x35)	//to check if 16th digit is greater than 5
					{
						//rounding off 15th digit
						if(dData < 0)
						{
							temp_2 = pow((double)10, (double)(nInt - 18));
						}
						else
						{
							temp_2 = pow((double)10, (double)(nInt - 17));
						}
						temp_1 = ((double)10 - (temp - 0x30));
						temp_1 = temp_1 * temp_2;
						if(dData < 0)
						{
							dData = dData - temp_1;
						}
						else
						{
							dData = dData + temp_1;
						}
					}

					_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0)? &szFormat[1]:szFormat),dData);
					//replacing digit from 16th place with 0
					for(int i = space_indx+15; pszStringDisp[i] != 0x2E; i++)
					{
						pszStringDisp[i] = (TCHAR)'0';
					}
				}
			}
#endif
			
#ifdef _LINUX
			IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#endif /* _OS9000 */
			PNLAddComma(pszStringDisp, nInt, nDec, nComma, dData);
		}
		break;

	/* 2003.07.30 APT03-022 上限値が直値の場合はDOUBLE型なのでケース追加 */
	case NUM_SIZE_DOUBLE:
		{
			IPSSIsNumrData( pnnrSelNum, (void*)&dData );

			if( isNaN(dData) ){
				// float over flow
				Num_setStr_float_ovf(pszStringDisp, nInt, nDec);
				return FALSE;
			}

			*dRawVal = dData;

			if ( DO_SCALING( dData, dProp, dOfst ) ){
				Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
				return FALSE;
			}

			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 10.0, ppNR->nInt, dData );
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt );
			if( nComma != -1 && nDec > 0 ){
				nInt++;
			}

			if(dData < 0.0){
				nInt++;
			}

			if( nComma != -1 ){		// ,付き
				_stprintf(szFormat,TEXT(" %%%d.%df"),(nInt+nComma+nDec),nDec);
			} else {
				if(nDec>0){
					nInt++;	// 小数点付き
				}
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT(" %%0%d.%df"),nInt+nDec,nDec);
				}else{
					_stprintf(szFormat,TEXT(" %%%d.%df"),nInt+nDec,nDec);
				}
			}
			
			//表示する桁にあわせて繰り上げを行う。
			dDataOrg = dData;
			dData = PARTSCMN_AdvanceNumber(dData,nDec);

			// todo 3. 2013.05.08 [APT13-003] 丸められて、0.0になる場合があり、元の値で先頭に空白入れるかどうか判断する
			_stprintf(pszStringDisp,getFORMAT((dDataOrg < 0.0)? &szFormat[1]:szFormat),dData);
						
#ifdef _LINUX
			IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#endif /* _OS9000 */
			PNLAddComma(pszStringDisp, nInt, nDec, nComma, dData);
		}
		break;

	case NUM_SIZE_BCD_SHORT:	// 3:bcd short
		{
			WORD wBCD;
			short nBin,fErr;

			wBCD = 0; fErr = 0;
			IPSSIsNumrData( pnnrSelNum, (void*)&wBCD );
			nBin = IPSSConvBcd2Bin(wBCD,nSign,nCardinal,&fErr,ppNR->nInt);
			if(fErr){
				Num_setStr_float_ovf( pszStringDisp, nInt, 0 );
				return FALSE;
			}

			dData = (double)nBin;
		}

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			return FALSE;
		}

		if( nSelect == 0 && ppNR->nKetaMask ){
			dData = dKetaMask( 10.0, ppNR->nInt, dData );
		}else if( nDec == 0 ){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}
//		else

		nInt = PNLInt( dData, nInt );

		nComma = PNLComma( dData, nComma );
		if( nComma != -1 && nDec > 0 ){
			nInt++;
		}

		if( nComma != -1 ){		// ,付き
			if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
				_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
			}else{
				_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
			}
		} else {
			if(nDec>0){
				nInt++;	// 小数点付き
			}
			if( ppNR->nZeroSuppress != 0 ){
				_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
			}else{
				_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
			}
		}

		//表示する桁にあわせて繰り上げを行う。
		dData = PARTSCMN_AdvanceNumber( dData, nDec );
		
		_stprintf(pszStringDisp,getFORMAT(szFormat),dData);	

//#ifdef _LINUX
			IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
		PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
		break;

	case NUM_SIZE_BCD_LONG:		// 4:bcd long
		{
			unsigned long ulBCD;
			long lBin;
			short fErr;

			ulBCD = 0; lBin = 0; fErr = 0;
			IPSSIsNumrData( pnnrSelNum, (void*)&ulBCD );
			lBin = IPSSConvDBcd2Bin(ulBCD,nSign,nCardinal,&fErr,ppNR->nInt);

			if(fErr){
				Num_setStr_float_ovf( pszStringDisp, nInt, 0 );
				return FALSE;
			}

			dData = (double)lBin;
		}

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			return FALSE;
		}
		
		if( nSelect == 0 && ppNR->nKetaMask ){
			dData = dKetaMask( 10.0, ppNR->nInt, dData );
		}else if(nDec==0){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}
//		else

		nComma = PNLComma( dData, nComma );
		nInt = PNLInt( dData, nInt );
		if( nComma != -1 && nDec > 0 ){
			nInt++;
		}

		if( 0 == (nCardinal & 0xe) ){
			/* dec */
			if( nComma != -1 ){		// ,付き
				if( nDec == 0 && ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
				}else{
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nComma+nDec),nDec);
				}
			} else {
				if(nDec>0){
					nInt++;	// 小数点付き
				}
				if( ppNR->nZeroSuppress != 0 ){
					_stprintf(szFormat,TEXT("%%0%d.%df"),(nInt+nDec),nDec);
				}else{
					_stprintf(szFormat,TEXT("%%%d.%df"),(nInt+nDec),nDec);
				}
			}

			//表示する桁にあわせて繰り上げを行う。
			dData = PARTSCMN_AdvanceNumber( dData, nDec );

			_stprintf(pszStringDisp,getFORMAT(szFormat),dData);	

//#ifdef _LINUX
			IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031  桁・符号表示を補正する
			PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
		}
		break;

	case NUM_SIZE_OB_BYTE:		// OCT/BIN (byte)
		dData = IsNumrSIZE_BYTE( pnnrSelNum, nSign );

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			return FALSE;
		}
		
		if(nDec==0){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}

		if( nCardinal == 0 ){ // OCT

			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 8.0, ppNR->nInt, dData );
			}

			if( ppNR->nZeroSuppress != 0 ){
				_stprintf(szFormat,TEXT("%%0%do"),nInt);
			}else{
				_stprintf(szFormat,TEXT("%%%do"),nInt);
			}
			_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
		} else {			  // BIN
			unsigned long	ulData = (unsigned long)dData;
			if(nSelect > 0){
				_stprintf(pszStringDisp,_T("H%04X"),ulData);
				break;
			}
			WORD wBit = (nType == NUM_SIZE_OB_SHORT) ? 0x8000 : 0x80;
			int i,j;
			for(i=0,j=0;wBit!=0;i++,wBit>>=1){
				pszStringDisp[i] = '0'+((ulData & wBit)? 1:0);
				j++;
				if(ppNR->nComma==1 && (j%4)==0 && j != 16){
					pszStringDisp[++i] = ',';
				}
			}
			pszStringDisp[i]=0;
		}
		break;

	case NUM_SIZE_OB_SHORT:		// OCT/BIN (short)
		{
			WORD wData = 0;
			IPSSIsNumrData( pnnrSelNum, (void*)&wData );
			dData = (double)wData;
		}

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			return FALSE;
		}
		
		if(nDec==0){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}

		if( nCardinal == 0 ){ // OCT
			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 8.0, ppNR->nInt, dData );
			}

			if( ppNR->nZeroSuppress != 0 ){
				_stprintf(szFormat,TEXT("%%0%do"),nInt);
			}else{
				_stprintf(szFormat,TEXT("%%%do"),nInt);
			}
			_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
		} else {			  // BIN
			unsigned long	ulData = (unsigned long)dData;
			if(nSelect > 0){
				_stprintf(pszStringDisp,_T("H%04X"),ulData);
			}else{
				WORD	wBit = (nType == NUM_SIZE_OB_SHORT) ? 0x8000 : 0x80;
				int		i,j;
				for(i=0,j=0;wBit!=0;i++,wBit>>=1){
					pszStringDisp[i] = '0'+((ulData & wBit)? 1:0);
					j++;
					if(ppNR->nComma==1 && (j%4)==0 && j != 16){
						pszStringDisp[++i] = ',';
					}
				}
				pszStringDisp[i]=0;
			}
		}
		break;

	case NUM_SIZE_OB_LONG:		// OCT/BIN (long)
		{
			unsigned long ulData = 0;
			IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
			dData = (double)ulData;
		}

		*dRawVal = dData;

		if ( DO_SCALING( dData, dProp, dOfst ) ){
			Num_setStr_float_ovf( pszStringDisp, nInt, nDec );
			return FALSE;
		}
		
		if(nDec==0){
			if(nSelect == 3){
				dData = floor(dData);
			}else if(nSelect == 13){
				dData = ceil(dData);
			}
		}

		if( nCardinal == 0 ){ // OCT
			if( nSelect == 0 && ppNR->nKetaMask ){
				dData = dKetaMask( 8.0, ppNR->nInt, dData );
			}

			if( ppNR->nZeroSuppress != 0 ){
				_stprintf(szFormat,TEXT("%%0%do"),nInt);
			}else{
				_stprintf(szFormat,TEXT("%%%do"),nInt);
			}
			_stprintf(pszStringDisp,getFORMAT(szFormat),(unsigned long)dData);
		} else {			  // BIN
			unsigned long	ulData = (unsigned long)dData;
			if(nSelect > 0){
				_stprintf(pszStringDisp,_T("H%08X"),ulData);
			}else{
				int	i,j;
				unsigned long	ulBit;
				for(i=0,j=0,ulBit=0x80000000;ulBit!=0;i++,ulBit>>=1){
					pszStringDisp[i] = '0'+((ulData & ulBit)? 1:0);
					j++;
					if(ppNR->nComma==1 && (j%4)==0 && j!=32){
						pszStringDisp[++i] = ',';
					}
				}
				pszStringDisp[i]=0;
			}
		}
		break;
	}

	// 単位文字列を付け加える
	_tcscat(pszStringDisp, szUnit);

	// LINT/ULINT/LREALについて、テンポラリ入力欄上下限値で16桁以上は表示できないので空白表示化

	// 部品の数値タイプを取得し直す
	nType = NUM_nType( pHandle, ppNR );

	if ( nType == NUM_SIZE_LLONG || nType == NUM_SIZE_DOUBLE ){
		// LINT/ULINT/LREALの場合

		// テンポラリ入力欄に表示できない桁数は空白表示する
		if ( nSelect || nSelect2 ){
			short	tmpinp_width = str_width_TMPINP(ppNR, nSelect );
			// 上下限値の場合⇒テンポラリ入力欄表示用
			TRACE12(("LR:nSelect=%d, nSelect2=%d\n", nSelect, nSelect2 ));

			// テンポラリ入力欄に表示可能文字桁数の設定は存在しない。
			// 「部品クライアント領域の横幅÷フォント文字幅」で求めるしかない
			// ただしスケーラブルゴシックを用いた場合は表示文字毎に幅が変化する
			// ここでは標準の入力パッドの桁幅の制限に留める。
			// 標準テンキーの桁幅はテンキー種別やＮＳ機種によって異なり、それをstr_width_TMPINP()で求める
			TRACE12(("LR:wcslen==%d _ %d\n", wcslen( pszStringDisp ), tmpinp_width ));
			if ( wcslen( pszStringDisp ) > tmpinp_width ){
				// もし先頭に空白があって長くなっている場合は、その空白を削る
				int		lx = 0;
				bool	spc = true;
				for ( int i = 0; pszStringDisp[i]; i++ ){
					if ( spc && (pszStringDisp[i] == 0x20) ){
						continue;
					}
					spc = false;
					pszStringDisp[lx++] = pszStringDisp[i];
				}
				if ( ! spc ){
					pszStringDisp[lx] = 0;
				}
				if ( lx > tmpinp_width ){
					// 空白を削っても長い場合は非表示にする
					pszStringDisp[0] = 0;
				}
				TRACE12(("LR:>>wcslen=%d\n", lx ));
			}
			TRACE12(("LR:[%04X]\n", pszStringDisp[0] ));
		}
	}

	*dResultVal = dData;
	return(TRUE);
}



//-------------------------------------------------------------------------------------
// 数値→文字列の変換を行う関数なので、NumNumberFromString.cppから、ここに移動
//-------------------------------------------------------------------------------------

static int PNLConvBin2Bcd(WORD *wData,short nSign,short nFlag)
{
	WORD w,val,n[4];
	short s,nSignData;
	int i;

	ASSERT((nSign != 0) || (wData != NULL));
	// [SAKAUE_2000_10_06]
	// [10000以上はBCDとは認められないのでエラー終了する]
	if(nSign==0 && *wData >= 10000) return -1;		// 00.10.21 K.Konomi unsignedの時のみ

	ASSERT(wData != NULL);

	nSignData = 1;
	if(nSign){
		s = (short)*wData;
		if(s < 0){
			nSignData = -1;
			w = (WORD)(s*(-1));
		} else {
			w = (WORD)s;
		}
	} else {
		w = *wData;
	}
	for(i=0;i<4;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<4;i++){
		val *= 0x10;
		val += n[3-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x8000) return -1;		// error
			*wData = val | 0x8000;
		} else {	// 上位４ビットがsign
			if(val & 0xf000) return -1;		// error
			*wData = val | 0xf000;
		}
	} else {
		*wData = val;
	}
	return 0;
}

static int PNLConvDBin2Bcd(ULONG *ulData,short nSign,short nFlag)
{
	ULONG w,val,n[8];
	long s,nSignData;
	int i;

	ASSERT((nSign != 0) || (ulData != NULL));
	// [SAKAUE_2000_10_06]
	// [100000000以上はDBCDとは認められないのでエラー終了する]
	if(nSign==0 && *ulData >= 100000000) return -1;		// 00.10.21 K.Konomi unsignedの時のみ

	ASSERT(ulData != NULL);
	nSignData = 1;
	if(nSign){
		s = (long)*ulData;
		if(s < 0){
			nSignData = -1;
			w = (ULONG)(s*(-1));
		} else {
			w = (ULONG)s;
		}
	} else {
		w = *ulData;
	}
	for(i=0;i<8;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<8;i++){
		val *= 0x10;
		val += n[7-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x80000000) return -1;		// error
			*ulData = val | 0x80000000;
		} else {	// 上位４ビットがsign
			if(val & 0xf0000000) return -1;		// error
			*ulData = val | 0xf0000000;
		}
	} else {
		*ulData = val;
	}
	return 0;
}

// GetRangeString()から、、を
// 定数上限値：		getLIMIT_DEFAULT_UPPER()
// 定数下限値：		getLIMIT_DEFAULT_UNDER()
// を求める処理を分離


//---------------------------------------------
// 上下限監視、入力上下限値を間接指定した場合の数値変換処理
static bool getLIMIT_INDIRECT(
	NUM_NUM_RUN&	numr		// 変換後の上下限値
,	unsigned short	nType		// 数値型
,	short			nSign		// 符号あり・なし
,	short			Cardinal	// 進数
,	short			nDec		// 小数部あり・なし
,	double			dVal		// 変換前の数値
,	short			bIND		// 直接指定(定数) or 間接指定
,	TCHAR*			szBuf		// BCD間接指定時は文字列を直接返す
,	short			nLimitType	// 入力上下限の改善対応
){
	switch(nType){
	case NUM_SIZE_BYTE:
		if(Cardinal == CARDINAL_10 ){ // 10進
			if( nDec == 0 ){
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_WORD;
					numr.data.wData = (WORD)(BYTE)dVal;
				}else{			// 符号あり
					numr.nType = TYPE_SHORT;
					numr.data.sData = (short)(char)dVal;
				}
			} else {
				numr.nType = TYPE_DOUBLE;
				numr.data.dData = dVal;
			}
		} else {	// 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = (WORD)(BYTE)dVal;
		}
		break;

	case NUM_SIZE_SHORT: // short
		if(Cardinal == CARDINAL_10 ){ // 10進
			if( nDec == 0 ){
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_WORD;
					numr.data.wData = (WORD)dVal;
				}else{
					numr.nType = TYPE_SHORT;
					numr.data.wData = (short)dVal;
				}
			} else {
				numr.nType = TYPE_DOUBLE;
				numr.data.dData = dVal;
			}
		} else {	// 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = (WORD)dVal;
		}
		break;

	case NUM_SIZE_LONG: // long
		if(Cardinal == CARDINAL_10 ){ // 10進
			if( nDec == 0 ){
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_ULONG;
					numr.data.ulData = (ULONG)dVal;
				} else {
					numr.nType = TYPE_LONG;
					numr.data.lData = (long)dVal;
				}
			}else{
				numr.nType = TYPE_DOUBLE;
				numr.data.dData = dVal;
			}
		} else {	// 16進
			numr.nType = TYPE_ULONG;
			numr.data.ulData = (ULONG)dVal;
		}
		break;

	// todo 1.
	case NUM_SIZE_LLONG: // long long
		if(Cardinal == CARDINAL_10 ){ // 10進
			if(nSign == 0){
				// 符号なし
				if( nDec == 0 ){
					#ifdef _LINUX
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
					#else
					numr.nType = TYPE_ULINT;
					numr.data.ullData = (ULONGLONG)dVal;
					#endif
				}else{
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}
			} else {
				// 符号あり
				if( nDec == 0 ){
					#ifdef _LINUX
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
					#else
					numr.nType = TYPE_LINT;
					numr.data.llData = (LONGLONG)dVal;
					#endif
				}else{
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}
			}
		}
		break;

	case NUM_SIZE_FLOAT: // float
		numr.nType = TYPE_FLOAT;
		numr.data.fData = (float)dVal;
		break;

	case NUM_SIZE_DOUBLE:	// Double
		numr.nType = TYPE_DOUBLE;
		numr.data.dData = dVal;
		break;

	case NUM_SIZE_OB_BYTE: // OCT/BIN byte
		numr.nType = TYPE_WORD;
		numr.data.wData = (WORD)(BYTE)dVal;
		break;

	case NUM_SIZE_OB_SHORT: // OCT/BIN short
		numr.nType = TYPE_WORD;
		numr.data.wData = (WORD)dVal;
		break;

	case NUM_SIZE_OB_LONG: // OCT/BIN long
		numr.nType = TYPE_ULONG;
		numr.data.ulData = (ULONG)dVal;
		break;
		
	case NUM_SIZE_BCD_SHORT:
		numr.nType = TYPE_WORD;
		if ( nLimitType ==1) {
			if(nSign == 0){ // 符号なし
				numr.data.wData = (WORD)dVal;
			} else {								// 入力上下限の改善対応,差値指定の上下限値を計算する>>
				if (dVal>=0){
					numr.data.sData = (short)dVal;
				}else{							
					dVal = 0 - dVal;
					if (Cardinal == 0)
					{
						dVal = (long)dVal | 0xf000;
					}
					else
					{
						dVal = (long)dVal | 0x8000;
					}
					numr.data.sData = (short)dVal;
				}
			}										// 入力上下限の改善対応,差値指定の上下限値を計算する<<
		}else{
			if(nSign == 0){ // 符号なし
				numr.data.wData = (WORD)dVal;
			} else {
				numr.data.sData = (short)dVal;
			}
		}
		if( bIND ){
			// 間接指定は変換不要
			if(PNLConvBin2Bcd(&numr.data.wData,nSign,Cardinal) < 0){
				#ifdef _LINUX
				_stprintf(szBuf,"####");
				#else /*OS9000*/
				_tcscpy(szBuf,_T(""));
				LoadString(IPSSGetInstanceRC(pHandle), IDS_NUMIORUN_4SHARP, szBuf, 16);
				#endif /*OS9000*/
				return	true;
			}
		}
		break;

	case NUM_SIZE_BCD_LONG:
		numr.nType = TYPE_ULONG;
		if ( nLimitType ==1) {
			if(nSign == 0){ // 符号なし
				numr.data.ulData = (ULONG)dVal;
			} else {								// 入力上下限の改善対応,差値指定の上下限値を計算する>>
				if (dVal>=0){
					numr.data.ulData = (ULONG)dVal;
				} else {
					// dValはlong型(Win版では_int64)のため0x80000000以上はマイナスと判断されてしまう
					if(((Cardinal == 0) && ((((int64)dVal & 0xF0000000) == 0x80000000) || (((int64)dVal & 0xF0000000) == 0x90000000)))
						|| ((Cardinal == 1) && ((((int64)dVal & 0xF0000000) == 0x70000000) || (((int64)dVal & 0xF0000000) == 0x60000000)))){
						numr.data.ulData = (ULONG)dVal;
					} else {
						dVal = 0 - dVal;
						if (Cardinal == 0)
						{
							dVal = (ULONG)dVal | 0xf0000000;
						}
						else
						{
							dVal = (ULONG)dVal | 0x80000000;
						}
						numr.data.ulData = (ULONG)dVal;
					}
				}
			}										// 入力上下限の改善対応,差値指定の上下限値を計算する<<
		}else{
			if(nSign == 0){ // 符号なし
				numr.data.ulData = (ULONG)dVal;
			} else {
				numr.data.lData = (long)dVal;
			}
		}
		if( bIND ){
			// 間接指定は変換不要
			if(PNLConvDBin2Bcd(&numr.data.ulData,nSign,Cardinal) < 0){
				#ifdef _LINUX
				_stprintf(szBuf,"########");
				#else /*OS9000*/
				_tcscpy(szBuf,_T(""));
				LoadString(IPSSGetInstanceRC(pHandle), IDS_NUMIORUN_8SHARP, szBuf, 16);
				#endif /*OS9000*/
				return	true;
			}
		}
		break;
	}

	return	false;
}


// 数値格納形式に応じて、既定の上限値を求めます
static bool	getLIMIT_DEFAULT_UPPER(
	NUM_NUM_RUN&	numr		// 変換後の上下限値
,	unsigned short	nType		// 数値型
,	short			nSign		// 符号あり・なし
,	short			Cardinal	// 進数
,	short			nDec		// 小数部あり・なし
,	TCHAR*			szBuf		// BCD間接指定時は文字列を直接返す
){
	switch(nType){
	case NUM_SIZE_FLOAT:	// float
	case NUM_SIZE_DOUBLE:	// double
		//  浮動小数点型では、上下限値は空白表示とします
		#ifdef _LINUX
		_stprintf(szBuf,_T(""));
		#else /* _OS9000 */
		_tcscpy(szBuf,_T(""));
		#endif /* _OS9000 */

		// szBufを直接編集して、ここで抜けます
		return	true;

	case NUM_SIZE_BYTE:
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_SHORT;
			numr.data.sData = 127;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = 0xFF;
		}
		break;

	case NUM_SIZE_SHORT: // short
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_SHORT;
			numr.data.wData = 32767;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = 0xFFFF;
		}
		break;

	case NUM_SIZE_LONG: // long
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_LONG;
			numr.data.ulData = 0x7FFFFFFF;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_ULONG;
			numr.data.ulData = 0xFFFFFFFF;
		}
		break;

	// todo 1.
	case NUM_SIZE_LLONG: // long long
		if(Cardinal == CARDINAL_10 ){ // 10進
			if(nSign == 0){
				// 符号なし
				numr.nType = TYPE_ULINT;
				#ifdef _LINUX
				numr.data.ullData.h_ul = 0xFFFFFFFFL;
				numr.data.ullData.l_ul = 0xFFFFFFFFL;
				#else
				numr.data.ullData = 0xFFFFFFFFFFFFFFFF;
				#endif
			} else {
				// 符号あり
				numr.nType = TYPE_LINT;
				#ifdef _LINUX
				// エンディアン反転して格納
				numr.data.ullData.h_ul = 0xE950FFFFL;//LINTの上限値は有効桁を制限した値、9223372036854770000→0x7FFFFFFFFFFFFE950
				numr.data.ullData.l_ul = 0xFFFF7FFFL;//テンキーの上限値欄に表示される値がCX-Dと異なるため設定値を修正した
				#else
				numr.data.llData = 0x7FFFFFFFFFFFFFFF;
				#endif
			}
		}
		break;

	case NUM_SIZE_BCD_SHORT:
		numr.nType = TYPE_WORD;
		if( (nSign == 0) || ((Cardinal & 1) ==0) ){
			// 符号なし or 符号あり・BCD1
			numr.data.wData = 0x9999;
		} else {
			// BCD1以外の符号あり
			numr.data.wData = 0x7999;
		}
		break;

	case NUM_SIZE_BCD_LONG:
		numr.nType = TYPE_ULONG;
		if( (nSign == 0) || ((Cardinal & 1) ==0) ){
			// 符号なし or 符号あり・BCD1
			numr.data.ulData = 0x99999999;
		} else {
			// BCD1以外の符号あり
			numr.data.ulData = 0x79999999;
		}
		break;

	case NUM_SIZE_OB_BYTE: // OCT/BIN byte
		numr.nType = TYPE_WORD;
		numr.data.wData = 0xFF;
		break;

	case NUM_SIZE_OB_SHORT: // OCT/BIN short
		numr.nType = TYPE_WORD;
		numr.data.wData = 0xFFFF;
		break;

	case NUM_SIZE_OB_LONG: // OCT/BIN long
		numr.nType = TYPE_ULONG;
		numr.data.ulData = 0xFFFFFFFF;
		break;
	}

	return	false;
}


// 数値格納形式に応じて、既定の下限値を求めます
static bool	getLIMIT_DEFAULT_UNDER(
	NUM_NUM_RUN&	numr		// 変換後の上下限値
,	unsigned short	nType		// 数値型
,	short			nSign		// 符号あり・なし
,	short			Cardinal	// 進数
,	short			nDec		// 小数部あり・なし
,	TCHAR*			szBuf		// BCD間接指定時は文字列を直接返す
){
	switch(nType){
	case NUM_SIZE_FLOAT:	// float
	case NUM_SIZE_DOUBLE:	// double
		// 浮動小数点型では、上下限値は空白表示とします
		#ifdef _LINUX
		_stprintf(szBuf,_T(""));
		#else /* _OS9000 */
		_tcscpy(szBuf,_T(""));
		#endif /* _OS9000 */

		// szBufを直接編集して、ここで抜けます
		return	true;

	case NUM_SIZE_BYTE:
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_SHORT;
			numr.data.sData = -128;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = 0;
		}
		break;

	case NUM_SIZE_SHORT: // short
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_SHORT;
			numr.data.sData = -32768;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_WORD;
			numr.data.wData = 0;
		}
		break;

	case NUM_SIZE_LONG: // long
		if((Cardinal == CARDINAL_10) && (nSign != 0) ){
			// 10進・符号あり
			numr.nType = TYPE_LONG;
			numr.data.lData = 0x80000000L;
		} else {
			// 10進・符号なし or 16進
			numr.nType = TYPE_ULONG;
			numr.data.ulData = 0;
		}
		break;

		// todo 1.
	case NUM_SIZE_LLONG: // long long
		if(Cardinal == CARDINAL_10 ){ // 10進
			if(nSign == 0){ // 符号なし
				numr.nType = TYPE_ULINT;
				#ifdef _LINUX
				numr.data.ullData.h_ul = 0;
				numr.data.ullData.l_ul = 0;
				#else
				numr.data.ullData = 0;
				#endif
			} else { // 符号あり
				numr.nType = TYPE_LINT;
				#ifdef _LINUX
				//  エンディアン反転して格納
				numr.data.ullData.h_ul = 0x00000000L;
				numr.data.ullData.l_ul = 0x00008000L;
				#else
				numr.data.llData = 0x8000000000000000;
				#endif
			}
		}
		break;

	case NUM_SIZE_BCD_SHORT:
		numr.nType = TYPE_WORD;
		numr.data.wData = (nSign == 0) ? 0 : 0xF999;
		break;

	case NUM_SIZE_BCD_LONG:
		numr.nType = TYPE_ULONG;
		numr.data.ulData = (nSign == 0) ? 0 : 0xF9999999;
		break;

	case NUM_SIZE_OB_BYTE: // OCT/BIN byte
		numr.nType = TYPE_WORD;
		numr.data.wData = 0;
		break;

	case NUM_SIZE_OB_SHORT: // OCT/BIN short
		numr.nType = TYPE_WORD;
		numr.data.wData = 0;
		break;

	case NUM_SIZE_OB_LONG: // OCT/BIN long
		numr.nType = TYPE_ULONG;
		numr.data.ulData = 0;
		break;
	}

	return	false;
}


/**
 指定の上下限値を文字列に変換する関数である <BR>
 @param		pHandle <BR>
				I:部品ハンドル <BR>
 @param		nSel <BR>
				I:上限／下限フラグ(1:上限値、2:下限値) <BR>
 @param		szBuf <BR>
				O:変換結果格納先 <BR>
 @param		ppNR <BR>
				I:部品データ <BR>

 @return		void

 @see			EventParts()

 @note			2004-06-21 NSV7 リソース直書きをやめる <BR>

 @todo 1.	2009.11.18 [NSV840] NEX対応 SINT型およびLINT型の対応
 @todo 2.	2014.09.25 [WinRun] 入力上下限の改善対応
*/
void GetRangeString(void *pHandle, int nSel, TCHAR *szBuf, PPANEL_NUM_RUN ppNR)
{
	ASSERT(((nSel != 1) && (nSel != 2)) || (ppNR != NULL));

	double	dRawVal;		// NUM_NumStringFromNumber()の引数に必要なだけで、値は使用しない
	double	dResultVal;		// NUM_NumStringFromNumber()の引数に必要なだけで、値は使用しない
	short	nSign = ppNR->nSign;			// 符号あり・なし
	short	nDec  = ppNR->nDec;				// 小数部桁数
	short	Cardinal = ppNR->nCardinal;		// 進数
	unsigned short	nType = NUM_nType( pHandle, ppNR );	/* 格納形式をセット */
	NUM_NUM_RUN		numr;
	short			fErr;

	/* 10進数以外の場合はnDecFlag=falseとする→固定値の場合はDouble型で処理する */
	/* [注意]Cardinalだけでは10進数かどうか判断できない！ */
	bool	nDecFlag = true;

	if( (Cardinal!=CARDINAL_10) && (nSign==0) && NUM_IS_BIN(nType) ){
		/* 10進数ではない */
		/* 符号無し       */
		/* UINT or UDINT or ULINT or USINT  */
		nDecFlag = false;	/* この時は16進数 */
	}

	if( NUM_IS_OB(nType) ){
		/* OCT or BIN */
		nDecFlag = false;	/* この時は2進数or8進数 */
	}

	// 上限値 : チェック不要 or 直接指定 or 間接指定で値取得済み
	if((nSel == 1) && (!ppNR->nInpUpperFg || (ppNR->numrInpUpper.nType < TYPE_LOCAL)) ){
		/* APT03-022 上限値が直値の場合はDOUBLE型なので格納形式を合わせる */
		if( (ppNR->numrInpUpper.nType==TYPE_DOUBLE) && (nDecFlag) ){
			nType = NUM_SIZE_DOUBLE;		// DOUBLE型で処理させる
		}
		if(!ppNR->nInpUpperFg || ppNR->numrInpUpper.nType==TYPE_NON){
			// 上限チェック無効 または 設定値無効

			// デフォルトの上限値を適用
			if ( getLIMIT_DEFAULT_UPPER(numr, nType, nSign, Cardinal, nDec, szBuf) ){
				// 浮動小数点型は空白表示
				return;
			}

			// スケール変換の値で比較する場合は４、そのままで比較する場合は３
			nSel = (ppNR->nUnitCheck) ? 4 : 3;
		} else {
			// 直接指定で設定値有効 or 間接指定値取得済み
			double	dVal;
			if ( (nType == NUM_SIZE_LLONG) && (ppNR->numrInpUpper.nNum == 0)){
				// LINT or ULINT: 上下限間接指定
				dVal = IPSSIsNumrDoubleINT64( &ppNR->numrInpUpper, nSign );
			}else{
				dVal = IPSSIsNumrDouble(&ppNR->numrInpUpper);
			}
			// todo 2. 入力上下限の改善対応
			if ( ppNR->nLimitType == 1 ) {
				// 差値指定の上下限値を計算する
				bool dnIND = (ppNR->addressInpUpper.nType<TYPE_LOCAL);
				if (!dnIND ){
					if (nType == NUM_SIZE_BCD_SHORT ) {
						dVal = (double) IPSSConvBcd2Bin((WORD)dVal,nSign,Cardinal,&fErr,4);
						dVal = DDataLimitChange ( pHandle, nSel, dVal );
						short i, n[4];
						long ddData = (long)dVal;
						for(i=0;i<4;i++){
							n[i] = (short)(ddData % 10);
							ddData /=10;
						}
						ddData = 0;
						for(i=3;i>=0;i--){
							ddData <<=4;
							ddData += n[i];
						}
						dVal = ddData;
					}else if (nType == NUM_SIZE_BCD_LONG ) {
						dVal = (double) IPSSConvDBcd2Bin((DWORD)dVal,nSign,Cardinal,&fErr,8);
						dVal = DDataLimitChange ( pHandle, nSel, dVal );
						short i, n[8];
						int64 ddData;
						ddData = (int64)dVal;
						for(i=0;i<8;i++){
							n[i] = (short)(ddData % 10);
							ddData /=10;
						}
						ddData = 0;
						for(i=7;i>=0;i--){
							ddData <<=4;
							ddData += n[i];
						}
						dVal = (double)ddData;
					}else if ((nType != NUM_SIZE_BCD_LONG ) && (nType != NUM_SIZE_BCD_SHORT )) 
					dVal = DDataLimitChange ( pHandle, nSel, dVal );
				} else {
				dVal = DDataLimitChange ( pHandle, nSel, dVal );
				}
			}
			bool	nIND = (ppNR->addressInpUpper.nType<TYPE_LOCAL);
			if ( getLIMIT_INDIRECT(numr, nType, nSign, Cardinal, nDec, dVal, nIND, szBuf,ppNR->nLimitType) ){
				// BCDの場合は文字列を直接返す
				return;
			}

			nSel = 3;
		}

		// 指定の上下限値を文字列に変換する
		numr.nNum = 1;
		numr.nValid = 1;
		NUM_NumStringFromNumber(pHandle, nSel, szBuf, &numr, &dRawVal, &dResultVal);		// nSel == 3 or 4
		return;
	}

	// 下限値 : チェック不要 or 直接指定 or 間接指定で値取得済み
	if((nSel == 2) && (!ppNR->nInpUnderFg || (ppNR->numrInpUnder.nType < TYPE_LOCAL)) ){
		/* APT03-022 下限値が直値の場合はDOUBLE型なので格納形式を合わせる */
		if( (ppNR->numrInpUnder.nType==TYPE_DOUBLE) && (nDecFlag) ){
			nType = NUM_SIZE_DOUBLE;		// DOUBLE型で処理させる
		}

		if(!ppNR->nInpUnderFg || ppNR->numrInpUnder.nType==TYPE_NON){
			// 上限チェック無効 または 直接指定で設定値無効

			// デフォルトの下限値を適用
			if ( getLIMIT_DEFAULT_UNDER(numr, nType, nSign, Cardinal, nDec, szBuf) ){
				// 浮動小数点型は空白表示
				return;
			}

			// スケール変換の値で比較する場合は１４、そのままで比較する場合は１３
			nSel = (ppNR->nUnitCheck) ? 14 : 13;
		} else {
			// 直接指定で設定値有効 or 間接指定値取得済み
			double	dVal;
			if ( (nType == NUM_SIZE_LLONG) && (ppNR->numrInpUnder.nNum == 0)){
				// LINT or ULINT: 上下限間接指定
				dVal = IPSSIsNumrDoubleINT64( &ppNR->numrInpUnder, nSign );
			}else{
				dVal = IPSSIsNumrDouble(&ppNR->numrInpUnder);	// 下限値固定値はdoubleで格納されている
			}
			// todo 2. 入力上下限の改善対応
			if ( ppNR->nLimitType == 1 ) {
				// 差値指定の上下限値を計算する
					bool dnIND = (ppNR->addressInpUnder.nType<TYPE_LOCAL);
					if (!dnIND ){
						if (nType == NUM_SIZE_BCD_SHORT ) {
							dVal = (double) IPSSConvBcd2Bin((WORD)dVal,nSign,Cardinal,&fErr,4);
							dVal = DDataLimitChange ( pHandle, nSel, dVal );
							short i, n[4];
							long ddData = (long)dVal;
							for(i=0;i<4;i++){
								n[i] = (short)(ddData % 10);
								ddData /=10;
							}
							ddData = 0;
							for(i=3;i>=0;i--){
								ddData <<=4;
								ddData += n[i];
							}
							dVal = ddData;
						}else if (nType == NUM_SIZE_BCD_LONG ) {
							dVal = (double) IPSSConvDBcd2Bin((DWORD)dVal,nSign,Cardinal,&fErr,8);
							dVal = DDataLimitChange ( pHandle, nSel, dVal );
							short i, n[8];
							int64 ddData;
							ddData = (int64)dVal;
							for(i=0;i<8;i++){
								n[i] = (short)(ddData % 10);
								ddData /=10;
							}
							ddData = 0;
							for(i=7;i>=0;i--){
								ddData <<=4;
								ddData += n[i];
							}
							dVal = (double)ddData;
						}else if ((nType != NUM_SIZE_BCD_LONG ) && (nType != NUM_SIZE_BCD_SHORT )) 
						dVal = DDataLimitChange ( pHandle, nSel, dVal );
					}else {
				dVal = DDataLimitChange ( pHandle, nSel, dVal );
				}
			}
			bool	nIND = (ppNR->addressInpUnder.nType < TYPE_LOCAL);
			if ( getLIMIT_INDIRECT(numr, nType, nSign, Cardinal, nDec, dVal, nIND, szBuf,ppNR->nLimitType) ){
				// BCDの場合は文字列を直接返す
				return;
			}

			nSel = 13;
		}

		// 指定の上下限値を文字列に変換する
		numr.nNum = 1;
		numr.nValid = 1;
		NUM_NumStringFromNumber(pHandle, nSel, szBuf, &numr, &dRawVal, &dResultVal);		// nSel = 13 or 14
		return;
	}

	// チェック要 and 間接指定
	// 指定の上下限値を文字列に変換する
	NUM_NumStringFromNumber(pHandle, nSel, szBuf, NULL, &dRawVal, &dResultVal);				// nSel = 1 or 2
}
/**
 差値指定の上下限値を計算する関数である <BR>
 @param		pHandle <BR>
				I:部品ハンドル <BR>
 @param		nSel <BR>
				I:上限／下限フラグ(1:上限値、2:下限値、3:監視上限値、4:監視下限値) <BR>
 @param		dVal <BR>
				O:変換前の上下限 <BR>

 @return		double

 @see			DDataLimitChange()

*/

#define			MAX_S64_F		  9223372036854775807.0
#define			MIN_S64_F		 -9223372036854775808.0
#define			MAX_U64_F		 18446744073709551615.0
#define			MIN_U64_F		                    0.0

double DDataLimitChange ( void *pHandle, int nSel, double dVal ) {

	PPANEL_NUM_RUN	ppNR		= (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	unsigned short	nType		= NUM_nType( pHandle, ppNR );				// 数値のタイプ
	short			nSign		= ppNR->nSign;								// 符号あり・なし
	short			nDec		= ppNR->nDec;								// 小数部桁数
	short			Cardinal	= ppNR->nCardinal;							// 進数
	short			nInt		= ppNR->nInt;								// 整数部桁数
	double 			dData		= 0.0;
	TCHAR 			szNum[(STRING_MAX_CHAR+1)*2] = {0};
	double 			dRawValLimit= 0.0,dResultValLimit= 0.0;
	double 			dDataLimit	= 0.0;
	int 			nRet		= FALSE;
	short			fErr;
	NUM_NUM_RUN		numr_upper,numr_under;
	// 下限値と下限値監視値が正数しかない
	if ( dVal < 0.0 ) {
		return 0;
	}
	if (NULL == pHandle) {
		return dVal;
	}

	if (nSel == UPPER_SEL || nSel == UNDER_SEL) {
		nRet = NUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawValLimit,&dResultValLimit);
	}
	if (nRet != FALSE) {
		dDataLimit = (ppNR->nUnitCheck)? dResultValLimit:dRawValLimit;		// 変換後の値と比較するか？ 生値と比較するか？
	} else {
		return dVal;
	}
	
	if ( nSel == UPPER_SEL ) {
		dData = dDataLimit + dVal;	// 上限値（「モニタ値」＋「入力上限値もしくは上限値監視に設定されている値」）

 		// デフォルトの上限値を適用
		if ( getLIMIT_DEFAULT_UPPER(numr_upper, nType, nSign, Cardinal, nDec, szNum) ){
			// 浮動小数点型は無処理
			return dData;
		}
		switch(nType){
			case NUM_SIZE_BYTE:
				if ((Cardinal == CARDINAL_10) && (nSign != 0) ) {
					// 10進・符号あり
					if(dData > numr_upper.data.sData/*127*/)
						dData = numr_upper.data.sData;
 				} else {
					// 10進・符号なし or 16進
					if(dData > numr_upper.data.wData/*0xFF*/)
						dData = numr_upper.data.wData;
 				}
				break;
					
			case NUM_SIZE_SHORT: // short
				if ((Cardinal == CARDINAL_10) && (nSign != 0) ) {
					// 10進・符号あり
					if(dData > numr_upper.data.wData/*32767*/)
						dData = numr_upper.data.wData;
 				} else {
					// 10進・符号なし or 16進
					if(dData > numr_upper.data.wData/*0xFFFF*/)
						dData = numr_upper.data.wData;
 				}
					break;
					
			case NUM_SIZE_LONG: // long
				if(dData > numr_upper.data.ulData/*0x7FFFFFFF or 0xFFFFFFFF*/)
					dData = numr_upper.data.ulData;
 				break;
					
						// todo 1.
			case NUM_SIZE_LLONG: // long long
				if(Cardinal == CARDINAL_10 ){ // 10進
					if(nSign == 0){
						// 符号なし
						if(dData > MAX_U64_F)
							dData = MAX_U64_F;
					} else {
						// 符号あり
						if(dData > MAX_S64_F)
							dData = MAX_S64_F;
					}
				}
				break;
					
			case NUM_SIZE_BCD_SHORT:
					numr_upper.data.dData = (double) IPSSConvBcd2Bin(numr_upper.data.wData,nSign,Cardinal,&fErr,4);
	 				if (dData > numr_upper.data.dData/*0x9999 or 0x7999*/)
						dData = numr_upper.data.dData;
 				break;
					
			case NUM_SIZE_BCD_LONG:
					numr_upper.data.dData = (double) IPSSConvDBcd2Bin(numr_upper.data.ulData,nSign,Cardinal,&fErr,8);
					if (dData > numr_upper.data.dData/*0x99999999 or 0x79999999*/)
						dData = numr_upper.data.dData;
 				break;
					
			case NUM_SIZE_OB_BYTE: // OCT/BIN byte
				if (dData > numr_upper.data.wData/*0xFF*/)
					dData = numr_upper.data.wData;
 				break;
					
			case NUM_SIZE_OB_SHORT: // OCT/BIN short
				if (dData > numr_upper.data.wData/*0xFFFF*/)
					dData = numr_upper.data.wData;
 				break;
					
			case NUM_SIZE_OB_LONG: // OCT/BIN long
				if (dData > numr_upper.data.ulData/*0xFFFFFFFF*/)
					dData = numr_upper.data.ulData;
 				break;
		}

	}else if ( nSel == UNDER_SEL ) {
		dData = dDataLimit - dVal;	// 下限値（「モニタ値」 -「入力上限値もしくは上限値監視に設定されている値」）
 		if ( getLIMIT_DEFAULT_UNDER(numr_under, nType, nSign, Cardinal, nDec, szNum) ){
			// 浮動小数点型は無処理
			return dData;
		} 
	
		switch(nType){
		case NUM_SIZE_BYTE:
			if ((Cardinal == CARDINAL_10) && (nSign != 0) ) {
				// 10進・符号あり
				if(dData < numr_under.data.sData/*-128*/)
					dData = numr_under.data.sData;
			} else {
				// 10進・符号なし or 16進
				if(dData < numr_under.data.wData/*0*/)
					dData =numr_under.data.wData;
			}
			break;
			
		case NUM_SIZE_SHORT: // short
			if ((Cardinal == CARDINAL_10) && (nSign != 0) ) {
				// 10進・符号あり
				if(dData < numr_under.data.sData/*-32768*/)
					dData = numr_under.data.sData;
			} else {
				// 10進・符号なし or 16進
				if(dData < numr_under.data.wData/*0*/)
					dData =numr_under.data.wData;
			}
			break;
			
		case NUM_SIZE_LONG: // long
			if ((Cardinal == CARDINAL_10) && (nSign != 0) ) {
				// 10進・符号あり
				if(dData < numr_under.data.lData/*0x80000000L*/)
					dData = numr_under.data.lData;
			} else {
				// 10進・符号なし or 16進
				if(dData < numr_under.data.ulData/*0*/)
					dData =numr_under.data.ulData;
			}
			break;
			
			// todo 1.
		case NUM_SIZE_LLONG: // long long
			if(Cardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){
					// 符号なし
					if(dData < MIN_U64_F)
						dData = MIN_U64_F;
				} else {
					// 符号あり
					if(dData < MIN_S64_F)
						dData = MIN_S64_F;
				}
			}
			break;
			
		case NUM_SIZE_BCD_SHORT:
				numr_under.data.dData = (double) IPSSConvBcd2Bin(numr_under.data.wData,nSign,Cardinal,&fErr,4);
				if(dData < numr_under.data.dData/*0 or 0xF999*/)
					dData = numr_under.data.dData;
			break;
			
		case NUM_SIZE_BCD_LONG:
				numr_under.data.dData = (double) IPSSConvDBcd2Bin(numr_under.data.ulData,nSign,Cardinal,&fErr,8);
				if (dData < numr_under.data.dData/*0 or 0xF9999999*/)
					dData = numr_under.data.dData;
			break;
			
		case NUM_SIZE_OB_BYTE: // OCT/BIN byte
			if(dData < numr_under.data.wData/*0*/)
				dData = numr_under.data.wData;
			break;
			
		case NUM_SIZE_OB_SHORT: // OCT/BIN short
			if(dData < numr_under.data.wData/*0*/)
				dData = numr_under.data.wData;
			break;
			
		case NUM_SIZE_OB_LONG: // OCT/BIN long
			if(dData < numr_under.data.ulData/*0*/)
				dData = numr_under.data.ulData;
			break;
		}
	}
	
	return dData;
}
