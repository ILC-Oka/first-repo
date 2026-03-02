/*
 * $(s)
 * ファイル名
 *			GCNumbmp.cxx
 *
 * 機能
 *			ビットマップテキスト（専用コントロール）
 *
 * 主関数
 *			[必須]
 *			GCNumbmp()		        - オブジェクトの種類の設定およびビットマップテキストの各メンバ変数の初期化を行う。
 *			~GCNumbmp()	        	- デストラクタ
 *          ImportProperty()        - プロパティ設定をGCNumbmpオブジェクトの設定として取り込む。
 *          OnDraw()                - GCNumbmpオブジェクトのクライアント領域の描画処理を行う。
 *			GCDefMP()               - 外部からのイベントメッセージの振り分けを行い、対応関数の呼び出しを行っている。
 *          GCDefCBMP()             - 外部からのコールバックメッセージの振り分けを行い、対応関数の呼び出しを行っている。
 *			
 *          [描画]
 *
 * 著作権
 *			Copyright(c) 2007 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 2007.9.15   YG.DAI )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( 2007.09.15  ILC         )
 *				- ビットマップテキスト専用コントロール新規作成
 *
 */
#include <stdlib.h>
#include <string.h>
#include "gcpanel.hpp"
#include "gcscreen.hpp"
#include "gcnumbmp.hpp"
#include <gprivate.h>
//////////////////////////////////////////////////////////////////////
// 構築/消滅
//////////////////////////////////////////////////////////////////////

GCNumbmp::GCNumbmp()
{
	m_usType = GNUMBMP;
	m_usNumBitmapID	= 0;
	m_usDigit = 0;
	m_pNumberString	= NULL;
	m_pStringRect		= NULL;
	m_pusImageID		= NULL;
	m_ucAutoCalcMode	= TRUE;
}

GCNumbmp::~GCNumbmp()
{

}

/*
*	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
*
*	<summary>		:	イベントメッセージプロシージャ
*
*	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
*						(i)long lLParam;		付加情報下位
*						(i)long lUParam;		付加情報上位
*
*	<return>		:	-1:		対応するイベントが存在しない。
*						0以上:	イベントに依存
*
*	<description>	:	外部からのイベントメッセージの振り分けを行い、
*						対応関数の呼び出しを行っている。
*						GNumbmpでは無処理となる。
*						
*						汎用イベントの振分処理は、
*						GDefMsg( message, method )
*							message:メッセージ種類
*							method:呼び出す関数
*						で追加できる
*/
GCClassMP( GCNumbmp )
GCInheritMP( GCControl )

/*
*	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
*
*	<summary>		:	コールバックイベントメッセージプロシージャ
*
*	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
*						(i)unsigned short usID;	子オブジェクトのID
*						(i)long lLParam;		付加情報下位
*						(i)long lUParam;		付加情報上位
*
*	<return>		:	-1:		対応するイベントが存在しない。
*						0以上:	イベントに依存
*
*	<description>	:	外部からのコールバックメッセージの振り分けを行
*						い、対応関数の呼び出しを行っている。
*						GNumbmpでは無処理である。
*
*						汎用コールバックイベントの振分処理は、
*						GDefCBMsg( message, id, method )
*							message:メッセージ種類
*							id:コールバック処理を呼び出したオブジェクトのID
*							method:呼び出す関数
*						で追加できる
*/
GCClassCBMP( GCNumbmp )
GCEndClassCBMP()

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GNumBmpProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCNumbmpオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGNumBmpProperty*にキャストしている。
 *						引数にはGNumBmpProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCNumbmp::ImportProperty( const GBaseWindowProperty *pImport )
{
	GNumBmpProperty *pProperty;
	short nRet;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE ) {
		return FALSE;
	}

	pProperty = (GNumBmpProperty*)pImport;

	m_usNumBitmapID = pProperty->usNumBitmapID;
	m_usDigit = pProperty->usDigit;

	/* 桁数に応じた作業用領域を確保する */
	nRet = AllocWorkBuffer( );

	return nRet;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GLabelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCNumbmpオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGNumbmpProperty*にキャストしている。
 *						引数にはGNumbmpProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
*/
void GCNumbmp::ExportProperty( GBaseWindowProperty *pExport )
{
	GNumBmpProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCControl::ExportProperty( pExport );

	/* GNumBmpPropertyにキャスト */
	pProperty = (GNumBmpProperty*)pExport;

	pProperty->usNumBitmapID = m_usNumBitmapID;
	pProperty->usDigit = m_usDigit;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GWDC *pDC:	;描画コンテキスト
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCNumbmpオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
*/
void GCNumbmp::DrawControl( GCWDC *pDC )
{
	GRect grClient;
	HGDRAW hDraw;
	GRect grClip;			/* クリッピング領域矩形 */
	GRect grClipClient;		/*クリッピング領域とクライアント領域のAND*/
	short i;
	short nStrLen;	/* 現在設定されている文字列長 */
	GRect grDigit;			/* 各桁の表示領域矩形 */
	GRect grInceptRect;		/* 各桁の矩形とクリッピング領域、クライアント領域の重畳矩形 */
	GLine glDigit;			/* [X]表示用 */

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	GetClientRect( &grClient );

	/* クリッピング領域取得 */
	GDGetClipRect(hDraw, &grClip);

	/*クライアント領域とクリッピング領域のAND*/
	if(GRInceptRect(&grClient, &grClip, &grClipClient) == FALSE ){
		/*クライアント領域とクリッピング領域が重なっていない場合、無処理*/
		return;
	}

	/* 文字数の取得 */
	nStrLen = (short)_gtslen( m_pNumberString );

	/* 各桁に対する処理 */
	for(i=0; i < nStrLen; i++) {
		/* 各桁の矩形領域取得 */
		GRDuplicateRect( &(m_pStringRect[i]), &grDigit );

		/* 1文字分の領域とクリッピング領域が重なるかどうかの判定 */
		if(GRInceptRect(&grDigit, &grClipClient, &grInceptRect) == TRUE) {
			if(m_pusImageID[i] != 0) {
				/* イメージIDに対応した画像の表示 */
				/*1文字分の領域、クリッピング領域、クライアント領域のAND領域内に描画*/
				GDDrawImageResource( hDraw, m_pusImageID[i], 
									(short)(grDigit.nXmin),
									(short)(grDigit.nYmin),
									(short)(grDigit.nXmax - grDigit.nXmin + 1),
									(short)(grDigit.nYmax - grDigit.nYmin + 1)
									);
			} else {
				/* 表示すべきイメージが存在しない(非対応文字)ため、[X]を表示 */

				/*コントロール領域からはみ出す場合は描画を行わない*/
				if( (grDigit.nXmax <= grClipClient.nXmax) && (grDigit.nYmax <= grClipClient.nYmax) ){
						
					/* 描画属性の設定 >> */
					GDSetPenColor( hDraw, 0 );		/* 線色:黒(0)[Lab限定] */
					GDSetPenSize( hDraw, 1, 1 );	/* 線サイズ:1x1 */
					GDSetPenDash( hDraw, 0 );		/* 線パタン:0(実線) */
					GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW, 1 );	
													/* 塗りつぶしパターン：背景塗りつぶし、背景色：白(1)[Lab限定] */
					/* 描画属性の設定 << */

					GDDrawRect( hDraw, &grDigit );	/*背景矩形描画*/

					GLSetLine( &glDigit, grDigit.nXmin, grDigit.nYmin, grDigit.nXmax, grDigit.nYmax );
					GDDrawLine( hDraw, &glDigit );								/*直線描画(1)*/
					
					GLSetLine( &glDigit, grDigit.nXmax, grDigit.nYmin, grDigit.nXmin, grDigit.nYmax );
					GDDrawLine( hDraw, &glDigit );								/*直線描画(2)*/
				}
			}
		}
	}
}

/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	領域自動計算モード変更
 *
 *	<parameter>		:	(i)unsigned char ucMode; :自動計算モード
 *						
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	表示領域の領域自動計算モードの変更を行う。
 *						ucModeにTRUEを設定した場合、領域自動計算ONとなる。
 *						ucModeにFALSEを設定した場合、領域自動計算OFFとなる。
 */
short GCNumbmp::ChangeCalcMode( unsigned char ucMode )
{
	if( ucMode==TRUE ){
		m_ucAutoCalcMode = TRUE;
	
		/*文字列描画領域の再計算*/
		CalcStringRect();
		/*コントロール全体を再描画*/
		AddRefreshRect( NULL, TRUE );
	}
	else{
		m_ucAutoCalcMode = FALSE;
	}

	return TRUE;
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示用文字列の設定
 *
 *	<parameter>		:	(i)GTCHAR *pNumString; :表示用文字列
 *						
 *						
 *	<return>		:	処理ステータス
 *
 *	<description>	:	指定した文字列を表示用文字列として設定し、必要であれば表示更新処理を行う。
 *
 *	<exception>		:	pNumStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						表示用文字列に含まれる文字がビットマップテキストリソースの文字コードに含まれない場合：
 *						戻り値FALSE
 */
short GCNumbmp::SetNumberString( GTCHAR *pNumString )
{
	short i;
	short nLen;
	short nIsAllReDraw = FALSE;	/* 前面再描画フラグ */

	short nRet;

	GTCHAR orgString[MAX_DIGIT_NUM+1]; /* 元の文字列を保持 */

#ifdef CHECK_PARAMETER
	if (pNumString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	if( _gtscmp(pNumString, m_pNumberString) == 0 ){
		/*表示用文字列が、現在の文字列と同じ場合、無処理*/
		return TRUE;
	}
	
	if( ( _gtslen( m_pNumberString ) )
		|| ( m_ucAutoCalcMode==FALSE ) ){
		/*元の文字列が空の場合と自動計算なしの場合は、全面再描画をする*/
		nIsAllReDraw = TRUE;
	}else{
		/*再描画範囲を自動計算する場合は、元の文字列が必要*/
		_gtscpy( orgString, m_pNumberString );
	}


	/*表示用文字列のコピー*/
	memset( m_pNumberString, 0, ( sizeof(GTCHAR) * ( m_usDigit + 1 ) ) );
	nLen = (short)min( m_usDigit, _gtslen( pNumString ) );
	_gtsncpy( m_pNumberString, pNumString , m_usDigit );


	/*桁ごとのイメージの設定*/
	ConvertNumBitmapImageID( );
	
	
	/*自動領域計算ONの場合*/
	if( nIsAllReDraw == FALSE ){
		GRect grTempRect, grUnionRect;		/*再描画領域結合用矩形*/
		GRect grOldRect[MAX_DIGIT_NUM];				/*変更前の文字描画領域格納用*/
		unsigned char ucChangedWidth = FALSE;		/*幅変更フラグ*/

		/*変更前の文字描画領域を保存*/
		memcpy( grOldRect, m_pStringRect, MAX_DIGIT_NUM*sizeof(GRect) );

		/*文字描画領域の再計算*/
		nRet=CalcStringRect();
		if( nRet==FALSE ){
			return FALSE;
		}

		for( i=0; i<m_usDigit; i++){
			/*直前までに、描画領域の幅が変化している場合、それ以降の桁は全て再描画される*/
			if( ucChangedWidth == TRUE ){
				/*無条件に描画領域に追加*/
				GRUnionRect( &grUnionRect, &(m_pStringRect[i]), &grUnionRect );
				GRUnionRect( &grUnionRect, &grOldRect[i], &grUnionRect );
			}
			
			/*直前までの描画領域の幅に変化がない場合*/
			else{

					/*描画領域に変化がない場合*/
					if( (GREqualRect( &(m_pStringRect[i]), &grOldRect[i] ))==TRUE ){
						AddRefreshRect(  &(m_pStringRect[i]), TRUE );
					}
					/*描画領域の幅が変化した場合*/
					else if( (m_pStringRect[i].nXmin != grOldRect[i].nXmin) ||	(m_pStringRect[i].nXmax != grOldRect[i].nXmax) ){
							GRUnionRect( &(m_pStringRect[i]), &grOldRect[i], &grUnionRect );
							ucChangedWidth = TRUE;
					}
					/*描画領域の高さのみ変化した場合*/
					else{
							GRUnionRect( &(m_pStringRect[i]), &grOldRect[i], &grTempRect );
							AddRefreshRect( &grTempRect, TRUE );
					}
			}
		}
		
		if( ucChangedWidth == TRUE ){
			AddRefreshRect( &grUnionRect, TRUE );
		}
	}

	/*前面再描画の場合*/
	else{
		/*文字描画領域の再計算*/
		nRet=CalcStringRect();
		if( nRet==FALSE ){
			return FALSE;
		}

		AddRefreshRect( NULL, TRUE );
	}
	
	return TRUE;
}

/*
*	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
*
*	<summary>		:	表示用文字列の取得
*
*	<parameter>		:	(o)GTCHAR *pNumString; :文字列格納バッファ
* 						(i)long lMaxCount; :文字列格納バッファサイズ
* 						
*
*	<return>		:	処理ステータス
*
*	<description>	:	文字列格納バッファに、現在の表示用文字列の内容をコピーする
*
*	<exception>		:	pNumStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値FALSE
*/
short GCNumbmp::GetNumberString( GTCHAR *pNumString, long lMaxCount )
{
	unsigned long ulCount;
	GTCHAR *pNumstr;

#ifdef CHECK_PARAMETER
	if (pNumString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	
	if( (pNumString == NULL) || ( lMaxCount <= 0 ) ) {
		/* 文字列バッファサイズが不正な場合 */
		return FALSE;
	}
	
	/*格納用バッファを初期化*/
	memset( pNumString, 0, ( sizeof(GTCHAR) * ( lMaxCount ) ) );
	
	/*設定されている数値文字列がNULLの場合、空の文字列を返す*/
	if( m_pNumberString == NULL ){
		return TRUE;
	}
	
	
	/*文字列をコピー*/
	pNumstr=m_pNumberString;
	ulCount = min( (unsigned long)lMaxCount, _gtslen( pNumstr ) );
	_gtsncpy( pNumString, pNumstr, ulCount );
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	ビットマップテキストリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID; :ビットマップテキストリソースID
 *						
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	ビットマップテキストリソースIDの設定と、コントロールの全画面再描画を行う。
 *
 *	<exception>		:	usIDがビットマップリソースIDの範囲外の場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GCNumbmp::SetNumBitmapDataID( unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if ( usID<1 ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	m_usNumBitmapID = usID;
	/*桁ごとのイメージの設定*/
	ConvertNumBitmapImageID( );
	
	/*文字列描画領域の再計算*/
	CalcStringRect();
	/*コントロール全体を再描画*/
	AddRefreshRect( NULL, TRUE );
	
	return TRUE;
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	ビットマップテキストリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ビットマップリソースID
 *
 *	<description>	:	ビットマップテキストリソースIDを戻り値として返す。
 */
unsigned short GCNumbmp::GetNumBitmapDataID( )
{
	return m_usNumBitmapID;
}



/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示桁数設定
 *
 *	<parameter>		:	(i)unsigned short usDigit :表示文字列の桁数
 *						
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	表示桁数の設定と、コントロールの全画面再描画を行う。
 *
 *	<exception>		:	usDigitが範囲外の場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GCNumbmp::SetDigit( unsigned short usDigit )
{
	unsigned char ucType,ucPlane;
	GTCHAR gtStringBuf[MAX_DIGIT_NUM+1];
	short nRet;

#ifdef CHECK_PARAMETER
	if (usDigit<1 || usDigit>MAX_DIGIT_NUM) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/*数値文字列を取得*/
	_gtscpy( gtStringBuf, m_pNumberString );
	
	/* 作業用領域を解放する */
	FreeWorkBuffer( );
	
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );

	/*新たに設定した桁数分の作業領域を確保する*/
	nRet = AllocWorkBuffer( );
	if( nRet != TRUE ){
		return nRet;
	}

	/*もとの桁数より大きくなった場合、数値文字列を全て設定*/
	if( m_usDigit <= usDigit ){
		_gtscpy( m_pNumberString, gtStringBuf );
	}
	/*もとの桁数より小さくなった場合、新たに設定した桁数分設定*/
	else{
		_gtsncpy( m_pNumberString, gtStringBuf, usDigit );
		m_pNumberString[usDigit]='\0';
	}
	
	/*桁数の設定*/
	m_usDigit = usDigit;

	/*桁ごとのイメージの設定*/
	ConvertNumBitmapImageID( );
	
	/*文字列描画領域の再計算*/
	CalcStringRect();
	/*コントロール全体を再描画*/
	AddRefreshRect(NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示桁数取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	表示桁数
 *
 *	<description>	:	表示桁数を戻り値として返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
unsigned short GCNumbmp::GetDigit( )
{
	return m_usDigit;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCNumbmp::Delete( )
{
	unsigned char ucType,ucPlane;

	/* メモリ解放処理 */
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
	FreeWorkBuffer();

	/* 標準の解放処理実行 */
	GCControl::Delete();
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	ビットマップ表示用矩形領域計算処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	各桁に対応したImage情報を基に、表示用矩形領域計算を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GCNumbmp::CalcStringRect( )
{
	short i;
	short nStrLen;
	short nXpos = 0;
	short nW;
	short nH;
	unsigned short usImageID;
	GImage* gImage;
	GRect grNoChar = {0,0,0,0};	/* 文字がリソースにないときの矩形 */
	short nDefW, nDefH;			/* [X]マークの幅、高さ */

	nStrLen = (short)_gtslen(m_pNumberString);
	
	/* [X]表示 */
	/* 幅：(コントロールの高さ/2) */
	/* 高さ：コントロールの高さ */
	nDefH = GetHeight();
	nDefW = (short)(nDefH / 2);

	/* 先頭から文字列終端まで */
	for(i=0;i<nStrLen;i++){
		/*イメージリソースIDの取得*/
		usImageID=m_pusImageID[i];

		/* イメージIDの有効／無効判定 */
		if( usImageID != 0) {
			/* イメージリソースの幅と高さの取得 */
			gImage = GRCLoadImage( usImageID );
			nW = gImage->pImage->nWidth;
			nH = gImage->pImage->nHeight;
		} else {
			/* イメージリソース取得に失敗した場合、[X]表示 */
			nH = nDefH;
			nW = nDefW;
		}

		/* 矩形領域の計算 */
		GRSetRect( &m_pStringRect[i],
				nXpos, 0, (short)(nXpos + nW - 1), (short)(nH - 1) );

		/* 矩形先頭位置をイメージの幅と高さ分移動させる */
		nXpos = (short)( nXpos + nW );
	}

	/* 文字列終端から最大桁数まで */
	for(;i < m_usDigit; i++) {
		GRDuplicateRect( &grNoChar, &m_pStringRect[i] );
	}

	return TRUE;
}


/*
 *	<histroy>		:  1.00    M.Oebesu      関数作成		（2006/01/26)
 *
 *	<summary>		:	設定文字列に対して、ImageIDを割り当てる
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示文字列に対応したイメージIDを取得し、配列に格納する。
 *					:	本関数をコールする前に桁数（Digit)を設定しておく必要がある。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCNumbmp::ConvertNumBitmapImageID( )
{
	short i;
	unsigned short usDigit = m_usDigit;
	short nStrLen;

	nStrLen = (short)_gtslen( m_pNumberString );

	/* ImageID配列を初期化する */
	memset( m_pusImageID, 0, sizeof(unsigned short) * usDigit );

	/*桁ごとのイメージの設定*/
	for( i=0; i < nStrLen; i++){
		/* 表示用文字列に対応したイメージIDを取得し、配列に格納*/
		m_pusImageID[i] = GRCLoadNumBitmapImageID( m_usNumBitmapID, m_pNumberString[i] );
	}
}

/*
 *	<histroy>		:  1.00    M.Oebesu      関数作成		（2006/01/26)
 *
 *	<summary>		:	設定した桁数分の作業領域を確保する。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TURE:正常終了
 *					:	FALSE:メモリ領域の確保に失敗
 *
 *	<description>	:	ビットマップテキストに必要な領域を確保し、初期化する。
 *					:	本関数をコールする前に桁数（Digit)を設定しておく必要がある。
 *
 */
short GCNumbmp::AllocWorkBuffer( )
{
	unsigned short usDigit = m_usDigit;

	m_pNumberString = 
		(GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * (usDigit+1) );

	if( m_pNumberString == NULL){
		FreeWorkBuffer( );
		return FALSE;
	}

	m_pStringRect = 
		(GRect*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GRect) * usDigit );

	if( m_pStringRect == NULL){
		FreeWorkBuffer( );
		return FALSE;
	}
	
	m_pusImageID = 
		(unsigned short*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(unsigned short) * usDigit );
	
	if( m_pusImageID == NULL){
		FreeWorkBuffer( );
		return FALSE;
	}
	/* 初期化 */
	memset( m_pNumberString, 0, sizeof(GTCHAR) * (usDigit+1) );
	memset( m_pStringRect, 0, sizeof(GRect) * usDigit );
	memset( m_pusImageID, 0, sizeof(unsigned short) * usDigit );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.takahashi      関数作成		（2006/02/17)
 *
 *	<summary>		:	作業領域を解放する。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	作業領域を解放し、初期化する。

 */
void GCNumbmp::FreeWorkBuffer( )
{
	if( m_pNumberString != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pNumberString );
	}

	if( m_pStringRect != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pStringRect );
	}

	if( m_pusImageID != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pusImageID );
	}

	/* 初期化 */
	m_pNumberString = NULL;
	m_pStringRect = NULL;
	m_pusImageID = NULL;
}
