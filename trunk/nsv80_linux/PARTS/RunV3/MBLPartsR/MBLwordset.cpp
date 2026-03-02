// @(h) MBLwordset.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

//==================================================================
//NSV3 Porting: Flag to unswap long data from Multifunction button Planio 647
//==================================================================
#ifdef _LINUX
extern COMMON_DATA *wincmn;
#endif
/**
 * ワードボタン上下限検査処理を行う関数です。\n
 *   数値格納形式を考慮し検査を行う。\n
 *
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ(未使用)  \n
 * @param int	nDataType \n
 *         I:   格納形式(0:INT/1:UINT/2:DINT/3:UDINT/4:float/5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ\n
 *				/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @paramPNUM_NUM 		pnumInp \n
 *         I/O: 変換した値を返す数値共用体データのポインタ  \n
 *         (nInc=1の時、関数から戻る時INC/DECされた値が入る)  \n
 *         (nInc=2の時、Popupﾒﾆｭｰの設定値が入る)  \n
 * @param ADDRESS_NUM 	addrVal \n
 *         I: アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrVal \n
 *         I: nInc=0の時、変換元のNUM_NUM_RUNデータ  \n
 *         I: nInc=1の時、INC/DECする場合のNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrUpper \n
 *         I: 下限値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrUpper \n
 *         I: 上限値データが入ったNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrUnder \n
 *         I: 下限値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrUnder \n
 *         I: 下限値データが入ったNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrInc \n
 *         I: 増減値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN pnnrInc \n
 *         I: NULL=INC/DECなし／NULL≠INC/DECあり)  \n
 * @param int nInc \n
 *         I: 0=直値/1=INC/DEC/2=Popupﾒﾆｭｰ/3=AND/4=OR/5=XOR  \n
 *
 * @return	short 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/-3:パラメータ異常
 *
 * @see	EventParts
 *
 * @note NSV5BCD対応:Ver5.0以降のﾃﾞｰﾀ時のみ呼び出される\n
*/
static short BcdRangeCheck(void *pHandle, unsigned short nDataType, PNUM_NUM pNum,
						ADDRESS_NUM *addrVal,   NUM_NUM_RUN nnrVal,
						ADDRESS_NUM *addrUpper, NUM_NUM_RUN nnrUpper,
						ADDRESS_NUM *addrUnder, NUM_NUM_RUN nnrUnder,
						ADDRESS_NUM *addrInc,	NUM_NUM_RUN *nnrInc,
						int nInc)
{
	short nRet=0;
	double	dVal=0, dUpper=0, dUnder=0;
	NUM_NUM numInp = {0};
	short 	fErr = 0;
	BOOL	fBcdVal=1;
	short	nFlag = 0;		// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)

	// 増加減データがある場合、格納形式毎に値を増加減しておき
	if ( nInc == 0 ) {
		// 直値のときは、書き込む値をBCD変換するかどうか判断する
		if( IPSSIsLocalDevice( pHandle, addrVal ) ){
			// 間接指定なのでBCD変換なし
			fBcdVal = 0;
		} else {
			// 直接指定なのでBCD変換する
			fBcdVal = 1;
		}
	} else if (nInc==2) {
		// Popupメニューの場合、
		memcpy(&nnrVal,pNum,sizeof(NUM_NUM));		// Popupﾒﾆｭｰの設定値をNUM_NUM_RUNにコピーする
	} else {
		// タイプ毎で増減する値＋モニタ値しておく(増加減時は、データを符号付きで扱う)
		switch ( nnrInc->nType ) {
		case TYPE_WORD:			// WORD(unsigned short)型
		case TYPE_SHORT:		// short型
			if( IPSSIsLocalDevice( pHandle, addrVal ) ){
				// 増減値が間接指定
				if((nDataType==IPSS_NUM_SEL_BCD2S)|| 	//10:符号付きBCD1ﾜｰﾄﾞ(1)
				   (nDataType==IPSS_NUM_SEL_BCD2)) {	// 5:BCD1ﾜｰﾄﾞ
					nFlag = 1;							// 上位1ﾋﾞｯﾄを符号と見る
				}
				/// 演算処理の場合は、モニタ値そのままで演算する
				if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
					nInc == MBL_WORDSET_CALC_XOR ){
					;
				} else {
					nnrVal.data.sData=IPSSConvBcd2Bin(nnrVal.data.sData,// BCD ﾃﾞｰﾀ
										1, 				// 符号
										nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
										&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
										4);				// 整数部桁
					if( fErr ) { return 0; }
				}
			}
			if(nDataType==IPSS_NUM_SEL_BCD2S){ 	//10:符号付きBCD1ﾜｰﾄﾞ(1)
				nFlag = 1;
			} else {
				nFlag = 0;
			}
			/// 演算処理の場合は、指定値そのままで演算する
			if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
				nInc == MBL_WORDSET_CALC_XOR ){
				;
			} else {
				nnrInc->data.sData=IPSSConvBcd2Bin(nnrInc->data.sData,// BCD ﾃﾞｰﾀ
										1, 				// 符号
										nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
										&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
										4);				// 整数部桁
				if( fErr ) { return 0; }
			}
			nnrVal.nType = TYPE_SHORT;

			if( nInc == MBL_WORDSET_CALC_AND ){
				nnrVal.data.sData &= nnrInc->data.sData;
			}else if( nInc == MBL_WORDSET_CALC_OR ){
				nnrVal.data.sData |= nnrInc->data.sData;
			}else if( nInc == MBL_WORDSET_CALC_XOR ){
				nnrVal.data.sData ^= nnrInc->data.sData;
			}else{
				nnrVal.data.sData += nnrInc->data.sData;
			}
			/// 演算処理の場合は、演算したデータに対して最後にBCD変換を行う。
			if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
				nInc == MBL_WORDSET_CALC_XOR ){
				nnrVal.data.sData=IPSSConvBcd2Bin(nnrVal.data.sData,// BCD ﾃﾞｰﾀ
									1, 				// 符号
									nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
									&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
									4);				// 整数部桁
				if( fErr ) { return 0; }
			}

			break;
		case TYPE_ULONG:		// unsigned long型
		case TYPE_LONG:			// long型
			if( IPSSIsLocalDevice( pHandle, addrVal ) ){
				// 増減値が間接指定
				if((nDataType==IPSS_NUM_SEL_BCD2SL) ||	// 10:符号付きBCD2ﾜｰﾄﾞ(1)
				   (nDataType==IPSS_NUM_SEL_BCD2S)) {	// 6:BCD2ﾜｰﾄﾞ
					nFlag = 1;							// 上位1ﾋﾞｯﾄを符号と見る
				}
				/// 演算処理の場合は、モニタ値そのままで演算する
				if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
					nInc == MBL_WORDSET_CALC_XOR ){
					;
				} else {
					nnrVal.data.lData=IPSSConvDBcd2Bin(nnrVal.data.lData,// BCD ﾃﾞｰﾀ
										1, 				// 符号
										nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
										&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
										8);				// 整数部桁
					if( fErr ) { return 0; }
				}
			}
			if(nDataType==IPSS_NUM_SEL_BCD2SL) {	// 10:符号付きBCD2ﾜｰﾄﾞ(1)
				nFlag = 1;
			} else {
				nFlag = 0;
			}
			/// 演算処理の場合は、指定値そのままで演算する
			if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
				nInc == MBL_WORDSET_CALC_XOR ){
				;
			} else {
				nnrInc->data.lData=IPSSConvDBcd2Bin(nnrInc->data.lData,// BCD ﾃﾞｰﾀ
									1, 				// 符号
									nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
									&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
									8);				// 整数部桁
				if( fErr ) { return 0; }
			}
			nnrVal.nType = TYPE_LONG;
			if( nInc == MBL_WORDSET_CALC_AND ){
				nnrVal.data.lData &= nnrInc->data.lData;
			}else if( nInc == MBL_WORDSET_CALC_OR ){
				nnrVal.data.lData |= nnrInc->data.lData;
			}else if( nInc == MBL_WORDSET_CALC_XOR ){
				nnrVal.data.lData ^= nnrInc->data.lData;
			}else{
				nnrVal.data.lData += nnrInc->data.lData;
			}
			/// 演算処理の場合は、演算したデータに対して最後にBCD変換を行う。
			if( nInc == MBL_WORDSET_CALC_AND || nInc == MBL_WORDSET_CALC_OR ||
				nInc == MBL_WORDSET_CALC_XOR ){
				nnrVal.data.lData=IPSSConvDBcd2Bin(nnrVal.data.lData,// BCD ﾃﾞｰﾀ
									1, 				// 符号
									nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
									&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
									8);				// 整数部桁
				if( fErr ) { return 0; }
			}
			break;
		default:
			// 値が無効
			return 0;
		}
	}

	// 上下限検査用元データを取得する
	if ( fBcdVal ) {
		dVal = IPSSIsNumrDouble(( NUM_NUM_RUN*)&nnrVal);			// 上下限検査用に変換する前の値取得
	} else {
		dVal = MBLBcdGetNumrLong(1, nDataType, nnrVal, &fErr);
		if( fErr ) { return 0; }
	}

	// 上限値を取得する
	if( IPSSIsLocalDevice( pHandle, addrUpper ) ){
		// 間接指定なのでBCD変換なし
		dUpper = MBLBcdGetNumrLong(1, nDataType, nnrUpper, &fErr);
		if( fErr ) { return 0; }
	} else {
		// 直接指定なのでそのまま取得
		dUpper = IPSSIsNumrDouble(( NUM_NUM_RUN*)&nnrUpper);		// 上下限検査用に変換する前の値取得
	}

	// 下限値を取得する
	if( IPSSIsLocalDevice( pHandle, addrUnder ) ){
		// 間接指定なのでBCD変換なし
		dUnder = MBLBcdGetNumrLong(1, nDataType, nnrUnder, &fErr);
		if( fErr ) { return 0; }
	} else {
		// 直接指定なのでそのまま取得
		dUnder = IPSSIsNumrDouble(( NUM_NUM_RUN*)&nnrUnder);		// 上下限検査用に変換する前の値取得
	}

	// 上下限を検査する
	// 不具合62 修正　2007.05.12→
	if ( nInc < 3 && nInc >= 0) {
		if(dVal > dUpper) {
			return -1;		// 上限値オーバー
		} else if(dVal < dUnder) {
			return -2;		// 下限値オーバー
		}
 	}
	// 不具合62 修正　2007.05.12←

	// 上下限検査がOKなので元データを直値の場合のみ格納形式で変換しNUM_NUM構造体に返す
	if ( fBcdVal ) {
		// 直値なのでBCD変換する
		if( (nRet=IPSSNumericalForm(pHandle,nDataType, ( NUM_NUM_RUN*)&nnrVal, &numInp)) < 1 ) {
			// 値が無効
			return nRet;
		}
	} else {
		// 間接指定したモニタ値なのでそのまま
		memcpy(&numInp, &nnrVal,sizeof(NUM_NUM));	// NUM_NUMをコピーする
	}
	memcpy(pNum, &numInp,sizeof(NUM_NUM));		// 変換したNUM_NUMをコピーする

	return 1;
}

/**
 * MBLGetValueの説明 \n
 * データ取得 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLGetValue( void *pHandle, WORD wAction, WORD wType,
						PNUM_NUM_RUN pumrValue,
						ADDRESS_NUM *addrValue,   NUM_NUM_RUN numrValue,
						ADDRESS_NUM *addressUVal, NUM_NUM_RUN numrUVal,
						ADDRESS_NUM *addressLVal, NUM_NUM_RUN numrLVal,
						ADDRESS_NUM *addrWrite, NUM_NUM_RUN numrWrite )
{
	NUM_NUM numValue	= { 0 };
	short	nRet		= 0;

	memcpy( &numValue, pumrValue, sizeof( NUM_NUM ) );

	/* BCD */
	if( MBL_IS_BCD( wType ) ){
		nRet = BcdRangeCheck( pHandle, wType, &numValue,
							  addrValue,	numrValue,
							  addressUVal,	numrUVal,
							  addressLVal,	numrLVal,
							  addrWrite,	&numrWrite,
							  wAction );
		if( nRet == -1 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );
		}else if( nRet == -2 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );
		}else{
			;
		}
		memcpy( pumrValue, &numrWrite, sizeof( NUM_NUM_RUN ) );
		memcpy( pumrValue, &numValue, sizeof( NUM_NUM ) );

		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, wAction, 0 );
	/* BCD以外 */
	}else{
		/* 実数 */
		if( wType == MBL_FORMAT_REAL ){
#ifdef _LINUX
			float f;
			TCHAR szStr[256 + 1];
			CHAR szMulti[128 + 1];
			memmove( &f, &numrValue.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti,"%f", &numrValue.data.fData );

			memmove( &f, &numrUVal.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti, "%f", &numrUVal.data.fData );

			memmove( &f, &numrLVal.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti,  "%f", &numrLVal.data.fData );
#endif
			if( numrValue.data.fData > numrUVal.data.fData ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

			}else if( numrValue.data.fData < numrLVal.data.fData ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

			}else{
				;
			}
		/* 2WORD */
		}else if( MBL_IS_2WORD( wType ) ){
			/* 符号付き */
			if( MBL_IS_SIGN( wType ) ){
				if( numrValue.data.lData > numrUVal.data.lData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( numrValue.data.lData < numrLVal.data.lData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

				}else{
					;
				}
			/* 符号無し */
			}else{
				if( numrValue.data.ulData > numrUVal.data.ulData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( numrValue.data.ulData < numrLVal.data.ulData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

				}else{
					;
				}
			}
		/* 1BYTE */
		}else if( MBL_IS_BYTE( wType ) ){
			/* 符号付き */
			if( MBL_IS_SIGN( wType ) ){
				double	d = IPSSIsNumrDoubleByte(&numrValue, TYPE_CHAR);
				if( d > IPSSIsNumrDoubleByte(&numrUVal, TYPE_CHAR) ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( d < IPSSIsNumrDoubleByte(&numrLVal, TYPE_CHAR) ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

				}else{
					numrValue.nType = TYPE_SHORT;
					numrValue.data.sData = (SHORT)(char)d;
				}
			/* 符号無し */
			}else{
				double	d = IPSSIsNumrDoubleByte(&numrValue, TYPE_BYTE);
				if( d > IPSSIsNumrDoubleByte(&numrUVal, TYPE_BYTE) ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( d < IPSSIsNumrDoubleByte(&numrLVal, TYPE_BYTE) ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );
				}else{
					numrValue.nType = TYPE_WORD;
					numrValue.data.sData = (WORD)(BYTE)d;
				}
			}
		/* 1WORD  */
		}else{
			/* 符号付き */
			if( MBL_IS_SIGN( wType ) ){
				if( numrValue.data.sData > numrUVal.data.sData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( numrValue.data.sData < numrLVal.data.sData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

				}else{
					;
				}
			/* 符号無し */
			}else{
				if( numrValue.data.wData > numrUVal.data.wData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_HIGHRANGE );

				}else if( numrValue.data.wData < numrLVal.data.wData ){
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, wAction, PANEL_ERROR_LOWRANGE );

				}else{
					;
				}
			}
		}
	}

	memcpy( pumrValue, &numrWrite, sizeof( NUM_NUM_RUN ) );
	memcpy( pumrValue, &numrValue, sizeof( NUM_NUM ) );

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, wAction, 0 );
}

/**
 * MBLFuncWordsetValuesetの説明 \n
 * ワードデータセット \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncWordsetValueset( void* pHandle, PPANEL_MULTIFUNC_WORDSET_RUN pWordData, short nSynchronized )
{
	MBLRESULT		mblResult	= 0;
	short			nRet		= 0;
	int				nRet1		= 0;
	int				nRet2		= 0;
	int				nRet3		= 0;
	int				nRet4		= 0;
	NUM_NUM_RUN		numrValue	= { 0 };

	nRet1 = MBLGetMemData( pHandle, &pWordData->addrWrite, &pWordData->numrWrite, nSynchronized, pWordData->wType );
	nRet2 = MBLGetMemData( pHandle, &pWordData->addrValue, &pWordData->numrValue, nSynchronized, pWordData->wType );
	nRet3 = MBLGetMemData( pHandle, &pWordData->addressUVal, &pWordData->numrUVal, nSynchronized, pWordData->wType );
	nRet4 = MBLGetMemData( pHandle, &pWordData->addressLVal, &pWordData->numrLVal, nSynchronized, pWordData->wType );
	if( ( nRet1 < 0 ) || ( nRet2 < 0 ) || ( nRet3 < 0 ) || ( nRet4 < 0 ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_READ );
	}

	mblResult = MBLGetValue( pHandle, pWordData->wAction, pWordData->wType,
							 &numrValue,
							 &pWordData->addrValue,	pWordData->numrValue,
							 &pWordData->addressUVal,	pWordData->numrUVal,
							 &pWordData->addressLVal,	pWordData->numrLVal,
							 &pWordData->addrWrite,	pWordData->numrWrite );

	if( MBL_MULTIFUNC_ISERROR( mblResult ) ){
		return mblResult;
	}

	if( MBLSetMemData( pHandle, &pWordData->addrWrite, &numrValue, nSynchronized, pWordData->wType ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_WRITE );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordData->wAction, 0 );
}

/**
 * MBLFuncWordsetValuecountの説明 \n
 * ワードデータインクリメント \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncWordsetValuecount( void* pHandle, PPANEL_MULTIFUNC_WORDSET_RUN pWordData, short nSynchronized )
{
	short	nRet	= 0;
	int		nRet1	= 0;
	int		nRet2	= 0;
	int		nRet3	= 0;
	int		nRet4	= 0;
	double	d1		= 0;
	double	d2		= 0;
	double	dU		= 0;
	double	dL		= 0;
	NUM_NUM_RUN numrValue = { 0 };
	NUM_NUM numValue = { 0 };

	nRet1 = MBLGetMemData( pHandle, &pWordData->addrWrite, &pWordData->numrWrite, nSynchronized, pWordData->wType );
	nRet2 = MBLGetMemData( pHandle, &pWordData->addrValue, &pWordData->numrValue, nSynchronized, pWordData->wType );
	nRet3 = MBLGetMemData( pHandle, &pWordData->addressUVal, &pWordData->numrUVal, nSynchronized, pWordData->wType );
	nRet4 = MBLGetMemData( pHandle, &pWordData->addressLVal, &pWordData->numrLVal, nSynchronized, pWordData->wType );
	if( ( nRet1 < 0 ) || ( nRet2 < 0 ) || ( nRet3 < 0 ) || ( nRet4 < 0 ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_READ );
	}

	/* BCD */
	if( MBL_IS_BCD( pWordData->wType ) ){
		nRet = BcdRangeCheck( pHandle, pWordData->wType, &numValue,
							  &pWordData->addrValue,	pWordData->numrValue,
							  &pWordData->addressUVal,	pWordData->numrUVal,
							  &pWordData->addressLVal,	pWordData->numrLVal,
							  &pWordData->addrWrite,	&pWordData->numrWrite,
							  pWordData->wAction );
		if( nRet == -1 ){
			/* 折り返し有り */
			if( pWordData->nUwrap ){
				/* 間接指定の場合、値そのまま */
				if( MBL_IS_ADDRESS( pWordData->addressLVal.nType ) ){
					memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM ) );
				/* 直接指定の場合、BCD変換 */
				}else{
					nRet = IPSSNumericalForm( pHandle, pWordData->wType, &pWordData->numrLVal, &numValue );
					/* 値の有効／無効チェック */
					if( nRet < 1 ){
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}
			/* 折り返し無し */
			}else{
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
			}
		}else if( nRet == -2 ){
			/* 折り返し有り */
			if( pWordData->nLwrap ){
				/* 間接指定の場合、値そのまま */
				if( MBL_IS_ADDRESS( pWordData->addressUVal.nType ) ){
					memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM ) );
				/* 直接指定の場合、BCD変換 */
				}else{
					nRet = IPSSNumericalForm( pHandle, pWordData->wType, &pWordData->numrUVal, &numValue );
					/* 値の有効／無効チェック */
					if( nRet < 1 ){
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}
			/* 折り返し無し */
			}else{
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
			}
		}else{
			;
		}
	}else{
		memcpy( &numValue, &pWordData->numrWrite, sizeof( NUM_NUM ) );
		/* 実数 */
		if( pWordData->wType == MBL_FORMAT_REAL ){
#ifdef _LINUX
			float f;
			TCHAR szStr[256 + 1];
			CHAR szMulti[128 + 1];
			memmove( &f, &numValue.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti,"%f", &numValue.data.fData );

			memmove( &f, &pWordData->numrValue.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti,"%f",&pWordData->numrValue.data.fData );

			memmove(&f, &pWordData->numrUVal.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti, "%f", &pWordData->numrUVal.data.fData );

			memmove( &f, &pWordData->numrLVal.data.fData, sizeof( float ) );
			_isnan_os9( &f );
			_stprintf( szStr, ("%lf"), f );		//[NSV3 Porting]
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf( szMulti, "%f", &pWordData->numrLVal.data.fData );
#endif
			numValue.data.fData += pWordData->numrValue.data.fData;
			if( numValue.data.fData > pWordData->numrUVal.data.fData ){
				if( pWordData->nUwrap ){
					memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM ) );
				}else{
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
				}
			}else if( numValue.data.fData < pWordData->numrLVal.data.fData ){
				if( pWordData->nLwrap ){
					memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM ) );
				}else{
					return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
				}
			}else{
				;
			}
		}else if( MBL_IS_2WORD( pWordData->wType ) ){
			if( MBL_IS_SIGN( pWordData->wType ) ){
				d1 = numValue.data.lData;
				d2 = pWordData->numrValue.data.lData;
				dU = pWordData->numrUVal.data.lData;
				dL = pWordData->numrLVal.data.lData;
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if( d1 < dL ){
					if( pWordData->nLwrap ){
						memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.lData += pWordData->numrValue.data.lData;
				}

			} else {
				d1 = numValue.data.ulData;
				d2 = pWordData->numrValue.data.lData;
				dU = pWordData->numrUVal.data.ulData;
				dL = pWordData->numrLVal.data.ulData;
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM_RUN ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if( d1 < dL ){
					if( pWordData->nLwrap ){
						memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM_RUN ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.ulData += pWordData->numrValue.data.ulData;
				}
			}
		}else if( MBL_IS_BYTE( pWordData->wType ) ){
			if( MBL_IS_SIGN( pWordData->wType ) ){
				d1 = ifcCHARonCHANNEL(numValue.data);
				d2 = IPSSIsNumrDoubleByte(&pWordData->numrValue, TYPE_CHAR);
				dU = IPSSIsNumrDoubleByte(&pWordData->numrUVal,  TYPE_CHAR);
				dL = IPSSIsNumrDoubleByte(&pWordData->numrLVal,  TYPE_CHAR);
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						numValue.data.sData = (short)(char)dL;
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if( d1 < dL ){
					if( pWordData->nLwrap ){
						numValue.data.sData = (short)(char)dU;
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.sData = (short)(char)d1;
				}

			} else {
				d1 = ifcBYTEonCHANNEL(numValue.data);
				d2 = IPSSIsNumrDoubleByte(&pWordData->numrValue, TYPE_CHAR);
				dU = IPSSIsNumrDoubleByte(&pWordData->numrUVal,  TYPE_BYTE);
				dL = IPSSIsNumrDoubleByte(&pWordData->numrLVal,  TYPE_BYTE);
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						numValue.data.wData = (WORD)(BYTE)dL;
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if( d1 < dL ){
					if( pWordData->nLwrap ){
						numValue.data.wData = (WORD)(BYTE)dU;
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.wData = (WORD)(BYTE)d1;
				}
			}
		}else{
			if( MBL_IS_SIGN( pWordData->wType ) ){
				d1 = (double)numValue.data.sData;
				d2 = (double)pWordData->numrValue.data.sData;	//加減算値は符号付で扱う
				dU = (double)pWordData->numrUVal.data.sData;
				dL = (double)pWordData->numrLVal.data.sData;
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if( d1 < dL ){
					if( pWordData->nLwrap ){
						memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.sData += pWordData->numrValue.data.sData;
				}
			} else {
				d1 = (double)numValue.data.wData;
				d2 = (double)pWordData->numrValue.data.sData;	//加減算値は符号付で扱う
				dU = (double)pWordData->numrUVal.data.wData;
				dL = (double)pWordData->numrLVal.data.wData;
				d1 += d2;
				if( d1 > dU ){
					if( pWordData->nUwrap ){
						memcpy( &numValue, &pWordData->numrLVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
					}
				}else if(d1 < dL){
					if( pWordData->nLwrap ){
						memcpy( &numValue, &pWordData->numrUVal, sizeof( NUM_NUM ) );
					}else{
						return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
					}
				}else{
					numValue.data.wData += pWordData->numrValue.data.sData;
				}
			}
		}
	}

	memcpy( &numrValue, &pWordData->numrWrite, sizeof( NUM_NUM_RUN ) );
	memcpy( &numrValue, &numValue, sizeof( NUM_NUM ) );

	if( MBLSetMemData( pHandle, &pWordData->addrWrite, &numrValue, nSynchronized, pWordData->wType  ) < 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_WRITE );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordData->wAction, 0 );
}

/**
 * MBLFuncWordsetPopupの説明 \n
 * ポップアップデータセット \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @todo 1 2011.7.28[APT11-022] ポップアップから数値をセットする場合、BCDで値を設定できない不具合を修正
 */
MBLRESULT MBLFuncWordsetPopup( void* pHandle, PPANEL_MULTIFUNC_WORDSET_RUN pWordData, short nSynchronized )
{
	MBLRESULT mblResult				= 0;
	WORD	wSize					= 0;
	LPCTSTR szItem[MAX_POPUP_MENU]	= { 0 };
	int		nTb[MAX_POPUP_MENU]		= { 0 };
	RECT	rBounds					= { 0 };
	RECT	rectFrame				= { 0 };
	WORD	wCurLang				= 0;
	NUM_NUM_RUN numrValue				= { 0 };
	int		nCnt					= 0;
	int		nRet					= 0;
	int		nRet1					= 0;
	int		nRet2					= 0;
	int		nRet3					= 0;
	int		nRet4					= 0;
	int		i						= 0;


	wCurLang = IPSSGetCurrentLanguage( pHandle );
	wSize = pWordData->addrValue.data.wData;
	if( wSize <= 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_BUG );
	}

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	for( i = 0, nCnt = 0; i < wSize; i++ ){
		if( pWordData->ppnlPopup[ i + wCurLang * wSize].addrValue.nType != TYPE_NON ){
			nTb[nCnt] = i;
			szItem[nCnt] = ( LPCTSTR )&pWordData->ppnlPopup[ i + wCurLang * wSize].szItem[0];
			nCnt++;
		}
	}
	if( nCnt ==0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_BUG );
	}

	nRet = IPSSPopUpMenu( pHandle, wSize, pWordData->nDirection, szItem, &rBounds, &rectFrame );
	if( nRet < 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_CANCEL );
	}
	memcpy( &numrValue, &pWordData->ppnlPopup[nTb[nRet] + wCurLang * wSize].addrValue,sizeof( NUM_NUM ) );
	numrValue.nNum = 1;
	
	//todo.1 nValid が有効でない場合、数値の変換処理でとめられるためnvalidを有効にするように処理を追加する。
	numrValue.nValid = 1;	

	//2007.04.28 不具合46修正
	//popup メニューが表示される時に、設定値の間接指定アドレスが無効になる。
	nRet1 = MBLGetMemData( pHandle, &pWordData->addressUVal, &pWordData->numrUVal, nSynchronized, pWordData->wType );
	nRet2 = MBLGetMemData( pHandle, &pWordData->addressLVal, &pWordData->numrLVal, nSynchronized, pWordData->wType );
	if( ( nRet1 < 0 ) || ( nRet2 < 0 ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_READ );
	}

	//2007.04.28 不具合46修正
	//popup メニューが表示される時に、設定値の間接指定アドレスが無効になる。
	mblResult = MBLGetValue( pHandle, pWordData->wAction, pWordData->wType,
							 &numrValue,
							 &pWordData->addrValue,		numrValue,
							 &pWordData->addressUVal,	pWordData->numrUVal,
							 &pWordData->addressLVal,	pWordData->numrLVal,
   							 &pWordData->addrWrite,		pWordData->numrWrite );

	if( MBL_MULTIFUNC_ISERROR( mblResult ) ){
		return mblResult;
	}

	if( MBLSetMemData( pHandle, &pWordData->addrWrite, &numrValue, nSynchronized, pWordData->wType ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_WRITE );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordData->wAction, 0 );
}

/**
 * MBLFuncWordsetCalcの説明 \n
 * 計算データセット \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncWordsetCalc( void* pHandle, PPANEL_MULTIFUNC_WORDSET_RUN pWordData, short nSynchronized )
{
	MBLRESULT		mblResult = 0;

	int				nRet			= 0;
	int				nRet1			= 0;
	int				nRet2			= 0;
	int				nRet3			= 0;
	int				nRet4			= 0;
	NUM_NUM_RUN		numrValue		= { 0 };
	NUM_NUM			numValue		= { 0 };
	WORD			wData			= 0;
	WORD			wData1			= 0;
	WORD			wData2			= 0;
	unsigned long	ulData			= 0;
	unsigned long	ulData1			= 0;
	unsigned long	ulData2			= 0;

		
	nRet1 = MBLGetMemData( pHandle, &pWordData->addrWrite, &pWordData->numrWrite, nSynchronized, pWordData->wType );
	nRet2 = MBLGetMemData( pHandle, &pWordData->addrValue, &pWordData->numrValue, nSynchronized, pWordData->wType );
	nRet3 = MBLGetMemData( pHandle, &pWordData->addressUVal, &pWordData->numrUVal, nSynchronized, pWordData->wType );
	nRet4 = MBLGetMemData( pHandle, &pWordData->addressLVal, &pWordData->numrLVal, nSynchronized, pWordData->wType );
	if( ( nRet1 < 0 ) || ( nRet2 < 0 ) || ( nRet3 < 0 ) || ( nRet4 < 0 ) ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_READ );
	}

	/* BCD */
	if( MBL_IS_BCD( pWordData->wType ) ){
		nRet = BcdRangeCheck( pHandle, pWordData->wType, &numValue,
							  &pWordData->addrValue,	pWordData->numrValue,
							  &pWordData->addressUVal,	pWordData->numrUVal,
							  &pWordData->addressLVal,	pWordData->numrLVal,
							  &pWordData->addrWrite,	&pWordData->numrWrite,
							  pWordData->wAction );
		if( nRet == -1 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );

		}else if( nRet == -2 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );

		}else{
			;
		}

	/* BCD以外 */
	}else{
		/* 2WORDS */
		if( MBL_IS_2WORD( pWordData->wType ) ){
			ulData1 = pWordData->numrWrite.data.ulData;
			ulData2 = pWordData->numrValue.data.ulData;
			if( pWordData->wAction == MBL_WORDSET_CALC_AND ){
				ulData = ulData1 & ulData2;
			}else if( pWordData->wAction == MBL_WORDSET_CALC_OR ){
				ulData = ulData1 | ulData2;
			}else{	/* XOR */
				ulData = ulData1 ^ ulData2;
			}
			// 2007.04.28 不具合047修正-->
			//AND/XOR/ORを算出する時に、最大値と最小値の監視アドレスが無効であるので、処理する必要がないです。
			//if( ulData > pWordData->numrUVal.data.ulData ){
			//	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
			//}else if( ulData < pWordData->numrLVal.data.ulData ){
			//	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
			//}else{
			//	numValue.data.ulData = ulData;
			//}
			numValue.data.ulData = ulData;
			// 2007.04.28 不具合047修正<--
		/* 1BYTE */
		}else if( MBL_IS_BYTE( pWordData->wType ) ){
			BYTE	bData;
			BYTE	bData1 = ifcBYTEonCHANNEL(pWordData->numrWrite.data);
			BYTE	bData2 = IPSSIsNumrDoubleByte(&pWordData->numrValue, TYPE_NON);
			if( pWordData->wAction == MBL_WORDSET_CALC_AND ){
				bData = bData1 & bData2;
			}else if( pWordData->wAction == MBL_WORDSET_CALC_OR ){
				bData = bData1 | bData2;
			}else{	/* XOR */
				bData = bData1 ^ bData2;
			}
			numValue.data.wData = (WORD)bData;

		}else{
			wData1 = pWordData->numrWrite.data.wData;
			wData2 = pWordData->numrValue.data.wData;
			if( pWordData->wAction == MBL_WORDSET_CALC_AND ){
				wData = wData1 & wData2;
			}else if( pWordData->wAction == MBL_WORDSET_CALC_OR ){
				wData = wData1 | wData2;
			}else{	/* XOR */
				wData = wData1 ^ wData2;
			}
			// 2007.04.28 不具合047修正-->
			//AND/XOR/ORを算出する時に、最大値と最小値の監視アドレスが無効であるので、処理する必要がないです。
			//if( wData > pWordData->numrUVal.data.wData ){
			//	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_HIGHRANGE );
			//}else if( wData < pWordData->numrLVal.data.wData ){
			//	return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_LOWRANGE );
			//}else{
			//numValue.data.wData = wData;
			//}
			numValue.data.wData = wData;
			// 2007.04.28 不具合047修正<--
		}	
	}

	memcpy( &numrValue, &pWordData->numrWrite, sizeof( NUM_NUM_RUN ) );
	memcpy( &numrValue, &numValue, sizeof( NUM_NUM ) );

	if( MBLSetMemData( pHandle, &pWordData->addrWrite, &numrValue, nSynchronized, pWordData->wType ) < 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pWordData->wAction, PANEL_ERROR_WRITE );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordData->wAction, 0 );
}

/**
 * MBLFuncWordsetDigitの説明 \n
 * 未サポート \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncWordsetDigit( void* pHandle, PPANEL_MULTIFUNC_WORDSET_RUN pWordData, short nSynchronized )
{
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordData->wAction, 0 );
}

/**
 * MBLAllocWordsetの説明 \n
 * ワードセット機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocWordset( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_WORDSET_RUN ) );
}

/**
 * MBLLoadWordsetの説明 \n
 * ワードセット機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : 文字列セット機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadWordset( void* pHandle, void* pData, FILE* fp )
{
	ASSERT(pData != NULL);

	PPANEL_MULTIFUNC_WORDSET_RUN pWordset;
	PPANEL_MULTIFUNC_PARTS_RUN pMem = (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);

	pWordset = ( PPANEL_MULTIFUNC_WORDSET_RUN )pData;

	// ワードセット機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_WORDSET(pWordset, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pWordset, sizeof( PANEL_MULTIFUNC_WORDSET_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// ワードセット機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_WORDSET(pWordset);
#endif /* CPU_BIGEND */

	pWordset->ppnlPopup = NULL;

	// 不具合46修正　-->
	if (pWordset->wAction == MBL_WORDSET_POPUP) {	// ポップアップメニュー表示
	// 不具合46修正　<--
		if (pWordset->addrValue.nType == TYPE_WORD && pWordset->addrValue.data.wData > 0) {
			// メニューあり
			short nSize = pWordset->addrValue.data.wData;
			PPANEL_MULTIFUNC_POPUP_MENU pPopup = (PPANEL_MULTIFUNC_POPUP_MENU)calloc(1, sizeof(PANEL_MULTIFUNC_POPUP_MENU)*pMem->nLang*pWordset->addrValue.data.wData);
			if (pPopup == NULL) {
				return 1;
			}

			// ポップアップメニュー情報取得
#ifdef SH_4
			if (get_PANEL_MULTIFUNC_POPUP_MENU(pPopup, pMem->nLang*nSize, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( pPopup, sizeof( PANEL_MULTIFUNC_POPUP_MENU ) * pMem->nLang * nSize, 1, fp ) != 1 ){
#endif /* SH_4 */
				free(pPopup);
				pPopup = NULL;
				return 1;
			}

#ifdef CPU_BIGEND
			// ポップアップメニュー情報エンディアン変換
			for(short j=0; j<pMem->nLang; j++){
				for(short k=0 ; k<nSize; k++){
					for(short l=0 ; l<PAGE_COMMENT_SIZE; l++){
						IPSSChgEndian16((short*)&pPopup[j*nSize+k].szItem[l]);
					}
					IPSSChgEndianAdr(&pPopup[j*nSize+k].addrValue);
				}
			}
#endif /* CPU_BIGEND */
			pWordset->ppnlPopup = pPopup;
		}
	}
	return 0;
}

/**
 * MBLSetAddressWordsetの説明 \n
 * ワードセット機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : 画面切換機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressWordset( void* pHandle, void* pData, short nSynchronized, short nType )
{
	PPANEL_MULTIFUNC_WORDSET_RUN	pFunc	= NULL;

	pFunc	= ( PPANEL_MULTIFUNC_WORDSET_RUN )pData;

	/* 非同期書込時のみ */
	if( !nSynchronized ){
		/* モニタ情報作成 */
		if( nType == 0 ){
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrWrite, &pFunc->addrWrite );
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrValue, &pFunc->addrValue );
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrUVal, &pFunc->addressUVal );
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrLVal, &pFunc->addressLVal );
		/* モニタ登録 */
		}else{
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrWrite, &pFunc->addrWrite, pFunc->wType );
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrValue, &pFunc->addrValue, pFunc->wType );
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrUVal, &pFunc->addressUVal, pFunc->wType );
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrLVal, &pFunc->addressLVal, pFunc->wType );
		}
	}
}

/**
 * MBLFuncWordsetの説明 \n
 * ワードセットを行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : 画面切換機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncWordset( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	MBLRESULT mblResult					= 0;
	PPANEL_MULTIFUNC_WORDSET_RUN pFunc = NULL;

	/* 引数チェック */
	if( !pHandle || !pData ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, 0, PANEL_ERROR_BUG );
	}

	pFunc	= ( PPANEL_MULTIFUNC_WORDSET_RUN )pData;

	/* 動作で分岐 */
	switch( pFunc->wAction ){
	/* 値セット */
	case MBL_WORDSET_VALUESET:
		mblResult = MBLFuncWordsetValueset( pHandle, pFunc, nSynchronized );
		break;
	/* 値の加減 */
	case MBL_WORDSET_VALUECOUNT:
		mblResult = MBLFuncWordsetValuecount( pHandle, pFunc, nSynchronized );
		break;
	/* 値の演算 */
	case MBL_WORDSET_CALC_AND:
	case MBL_WORDSET_CALC_OR:
	case MBL_WORDSET_CALC_XOR:
		mblResult = MBLFuncWordsetCalc( pHandle, pFunc, nSynchronized );
		break;
	/* 桁の加減 */
	case MBL_WORDSET_DIGIT_INC:
	case MBL_WORDSET_DIGIT_DEC:
		mblResult = MBLFuncWordsetDigit( pHandle, pFunc, nSynchronized );
		break;
	/* ポップアップメニュー */
	case MBL_WORDSET_POPUP:
		mblResult = MBLFuncWordsetPopup( pHandle, pFunc, nSynchronized );
		break;
	/* サポート外 */
	default:
		mblResult = MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, pFunc->wAction, PANEL_ERROR_BUG );
	}

	return mblResult;
}

/**
 * MBLFreeWordsetの説明 \n
 * ワードセット機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : 画面切換機能情報 \n
 * @return	NONE \n
 */
void MBLFreeWordset( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_WORDSET_RUN pFunc = NULL;

	pFunc = ( PPANEL_MULTIFUNC_WORDSET_RUN )pData;

	MBL_MEM_FREE( pFunc->ppnlPopup );
}

/**
 * MBLCommandWordsetの説明 \n
 * ワードセット機能に対する要求処理 \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @param	WORD	wCommand \n
 *				I : 要求種別 \n
 * @param	void*	pParam \n
 *				I : 付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果
 */
MBLRESULT MBLCommandWordset( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized)
{
	PPANEL_MULTIFUNC_WORDSET_RUN pWordset;

	pWordset = ( PPANEL_MULTIFUNC_WORDSET_RUN )pData;

	/* 引数チェック */
	if( !pHandle || !pWordset ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_WORDSET, 0, PANEL_ERROR_BUG );
	}

	switch( wCommand ){
	case MBL_COMMAND_GETACTION:
		/// 非同期の場合のみモニタ値を取得しておく
		if ( nSynchronized==0 ) {
			MBLGetMemData( pHandle, &pWordset->addrWrite, &pWordset->numrWrite, nSynchronized, pWordset->wType );
			MBLGetMemData( pHandle, &pWordset->addrValue, &pWordset->numrValue, nSynchronized, pWordset->wType );
			MBLGetMemData( pHandle, &pWordset->addressUVal, &pWordset->numrUVal, nSynchronized, pWordset->wType );
			MBLGetMemData( pHandle, &pWordset->addressLVal, &pWordset->numrLVal, nSynchronized, pWordset->wType );
		}
		break;
	case MBL_COMMAND_SETACTION:
		break;
	default:
		break;
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_WORDSET, pWordset->wAction, 0 );
}
