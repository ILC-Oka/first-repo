// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"
#include "TagListCommon.h"
#include "TagUtl.h"
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

static	MBLRESULT	MBLStringCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int nUnicode, WORD* pTempWord );	// protectedなメンバ関数
static	int MBLCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord);	// protectedなメンバ関数
static	int MBLGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// protectedなメンバ関数
static	int MBLGetUTF16StringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// protectedなメンバ関数
static	int MBLGetMultiByteStringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// protectedなメンバ関数
static	int	MBLConvertStringToMultiByte(PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, char* szBuf, int& nullAddSizeByte);
static	int	MBLConvertStringToUTF16(PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, int& nullAddSizeByte);
static	int	MBLConvertStringToUTF8(void* pHandle,PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, char* szBuf, int& nullAddSizeByte);

/**
 * MBLAllocStringの説明 \n
 * 文字列セット機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocString( void* pHandle )
{
	PPANEL_MULTIFUNC_SETSTRING_RUN	pSetstring	= NULL;

	pSetstring = ( PPANEL_MULTIFUNC_SETSTRING_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_SETSTRING_RUN ) );
	if( pSetstring == NULL ){
		 return NULL;
	}

	return pSetstring;
}

/**
 * MBLLoadStringの説明 \n
 * 文字列セット機能情報の読出しを行う \n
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
long MBLLoadString( void* pHandle, void* pData, FILE* fp )			
{
	PPANEL_MULTIFUNC_SETSTRING_RUN	pSetstring	= NULL;
	int								i			= 0;

	pSetstring = ( PPANEL_MULTIFUNC_SETSTRING_RUN )pData;

	/* ファイルから文字列セット機能情報取得 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_SETSTRING( pSetstring, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( pSetstring, sizeof( PANEL_MULTIFUNC_SETSTRING_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_SETSTRING( pSetstring );
#endif /* CPU_BIGEND */

	// UTF8の場合、1文字3byteのケースもあるため、ワーストケースでメモリ確保する。
	pSetstring->szSendStr = ( WCHAR* )calloc( ( MBL_STRINGSET_MAX + 1 ), UNIT_SIZE_OF_UTF8 );
	if( pSetstring->szSendStr == NULL ){
		MBL_MEM_FREE( pSetstring );
		return 1;
	}

	if( pSetstring->nStrLen > 0 ){
		// 文字列取得
		if( IPSSfread( pSetstring->szSendStr, sizeof( WCHAR ) * ( pSetstring->nStrLen + 1 ), 1, fp ) != 1 ){
			return 1;
		}

#ifdef CPU_BIGEND
		/* エンディアン変換 */
		for( i = 0; i < pSetstring->nStrLen; i++ ){
			IPSSChgEndian16( ( short* )&pSetstring->szSendStr[i] );
		}
#endif /* CPU_BIGEND */
	}
		
	return 0;
}

/**
 * MBLSetAddressStringの説明 \n
 * 文字列セット機能情報のモニタ処理を行う \n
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
void MBLSetAddressString( void* pHandle, void* pData, short nSynchronized, short nType )
{
	PPANEL_MULTIFUNC_SETSTRING_RUN	pSetstring	= NULL;
	int								nLen		= 0;
	int								i			= 0;

	pSetstring = ( PPANEL_MULTIFUNC_SETSTRING_RUN )pData;

	int	nUnicode=PARTS_GET_CHARCODE_TYPE(pSetstring);
	/* 非同期書込 */
	if( !nSynchronized ){
		/* モニタ情報作成 */
		if( nType == 0 ){
			switch(nUnicode)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
					nLen = ( ( MBLGetMultiByteStringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax) + 1 ) / 2 );	// +1はチャネル切り上げを意味します。
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// 設定がUTF16
					nLen = (  MBLGetUTF16StringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax ));
					break;
				case PARTS_CHARCODE_UTF8:		// 設定がUTF8
					// 文字数をチャネル数に変換します。1文字3byteの場合があるので、最大ケースでモニタします。
					nLen = ( ( MBLGetUTF8StringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax) + 1 ) / 2 );	// +1はチャネル切り上げを意味します。
					break;
			}
			if( nLen > 0 ){
				IPSSDeviceAdrCopy2NumDefaultEx( pHandle, &pSetstring->numrStart, &pSetstring->addrStart, nLen );				
			}
		/* モニタ登録 */
		}else{
			switch(nUnicode)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
					nLen = ( ( MBLGetMultiByteStringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax) + 1 ) / 2 );	// +1はチャネル切り上げを意味します。
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// 設定がUTF16
					nLen = (  MBLGetUTF16StringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax)) ;
					break;
				case PARTS_CHARCODE_UTF8:		// 設定がUTF8
					// 文字数をチャネル数に変換します。1文字3byteの場合があるので、最大ケースでモニタします。
					nLen = ( ( MBLGetUTF8StringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax) + 1 ) / 2 );	// +1はチャネル切り上げを意味します。
					break;
			}
			if( nLen > 0 ){
				/* 文字列の先頭を登録 */
				IPSSDeviceAdr2Local( pHandle, &pSetstring->numrStart, &pSetstring->addrStart, CHECK_BYTE_CHANNEL );
				for( i = 1; i < nLen; i++ ){
					IPSSDeviceAdr2LocalEx( pHandle, NULL, &pSetstring->addrStart,i , CHECK_BYTE_CHANNEL );
				}
			}
		}
	}	
}

/**
 * MBLFuncStringの説明 \n
 * 文字列セットを行う \n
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
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合、ｱﾄﾞﾚｽ+0の位置にﾊﾞｲﾄ数、ｱﾄﾞﾚｽ+1に文字列をｾｯﾄする
 */
MBLRESULT MBLFuncString( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring;
	short	nWord	= 0;
	short	nLen	= 0;
	int		i		= 0;
	int		nRet	= 0;
	WORD*	pw;
	char*	pc;
	int sizeLen = 0;
	int	sizeLenChannel=0;
	int	nullAddSizeByte=0;
	WCHAR szSendStr[(MBL_STRINGSET_MAX+2)] = { 0 };
	char szBuf[(MBL_STRINGSET_MAX+2)*UNIT_SIZE_OF_UTF8] = { 0 };		// ﾏﾙﾁﾊﾞｲﾄ用ﾜｰｸﾊﾞｯﾌｧ	UTF8の場合、1文字3バイトのケースがあるので、単位を3とする。

	pSetstring = ( PPANEL_MULTIFUNC_SETSTRING_RUN )pData;

	// ユニコード設定をセット
	int	nUnicode=PARTS_GET_CHARCODE_TYPE(pSetstring);

	wcscpy( szSendStr, pSetstring->szSendStr );

	// 文字コード設定を確認します。
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
			sizeLen=MBLConvertStringToMultiByte(pSetstring,szSendStr,szBuf,nullAddSizeByte);

			// 奇数バイトなら+1してチャネルに丸めます。
			if ( ( sizeLen & 1 ) != 0 ){
				szBuf[sizeLen] = 0;
				sizeLen++;
				nullAddSizeByte++;
			}
			// 文字列数（byte）をチャネル単位にします。
			sizeLenChannel = sizeLen/2;
			// 書き込むデータを指定します。
			pc = ( char* )szBuf;
#ifndef _LINUX
			// 文字コードがマルチバイトで書き込み先がBigEndianならデータの上位下位を入れ替える。
			BOOL bCpuLittleEnd = FALSE;
			bCpuLittleEnd = IPSSIsCpuLittleEnd( pHandle, &pSetstring->addrStart );
			if(!bCpuLittleEnd)
			{
				pw = ( WCHAR* )pc;
				for( i = 0; i < sizeLenChannel; i++){
					pw[i] = ( ( WORD )( pw[i] >> 8 ) & 0xffL ) | ( ( WORD )( pw[i] & 0xffL ) << 8 );
				}
			}
#endif /* _LINUX */
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// 設定がUTF16
			sizeLenChannel=MBLConvertStringToUTF16(pSetstring, szSendStr, nullAddSizeByte);
			// 書き込むデータを指定します。
			pc = ( char* )szSendStr;
			break;
		case PARTS_CHARCODE_UTF8:		// 設定がUTF8
			sizeLen=MBLConvertStringToUTF8(pHandle, pSetstring, szSendStr, szBuf, nullAddSizeByte);

			// 文字列数をチャネル単位に丸めます。
			if ( ( sizeLen & 1 ) != 0 ){
				// 00.9.20 K.Konomi 奇数の時はワードHighを０ｸﾘｱしておく
				szBuf[sizeLen] = 0;
				sizeLen++;
				nullAddSizeByte++;
			}

			// サイズ（バイト）をチャネルに丸めます。ただし、現在はsizeLenはこの後使用されません。2009.11.26 N.II
			sizeLenChannel = sizeLen/sizeof(WORD);

			// 書き込むデータを指定します。
			pc = ( char* )szBuf;
			break;
	}

	pw = ( WCHAR* )pc;

	/* 上位／下位入れ換え */
	if( pSetstring->nSwap ){
		for( i = 0; i < sizeLenChannel; i++){
			pw[i] = ( ( WORD )( pw[i] >> 8 ) & 0xffL ) | ( ( WORD )( pw[i] & 0xffL ) << 8 );
		}
	}

	/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
	char szStBuf[(STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8] = {0};			// todo 1. DF1 ST対応(ﾕﾆｺｰﾄﾞ/ﾏﾙﾁﾊﾞｲﾄ共用)	UTF8の場合、1文字3バイトのケースがあるので、単位を3とする。
	if( IPSSCheckExistenceSTAdreess( pHandle, &pSetstring->addrStart ) ) {
		/// SF1且つSTｱﾄﾞﾚｽの場合は、先頭にﾊﾞｲﾄ数を2byteのサイズで格納する
		WORD	nByte = 0;
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
				nByte = strlen(szBuf);				// 文字列ﾊﾞｲﾄ数算出
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// 設定がUTF16
				nByte = (wcslen(szSendStr)*sizeof(WCHAR));		// 文字列ﾊﾞｲﾄ数算出
				break;
			case PARTS_CHARCODE_UTF8:		// 設定がUTF8
				nByte = strlen(szBuf);				// 文字列ﾊﾞｲﾄ数算出
				break;
		}
		memcpy(szStBuf,&nByte,sizeof(WORD));	// 文字列ﾊﾞｲﾄ数ｾｯﾄ
		memcpy(&szStBuf[2],pw,nByte);			// 文字列格納
		pw = (PWORD)szStBuf;
		sizeLenChannel += 1;								// ﾊﾞｲﾄ数格納分加算
	}
	else
	{	// DF1以外の場合、タグを使用しているかどうかを確認する。
		MBLRESULT	tagCheckResult=0;
		// タグを使用している場合、sizeLenChannel分、データを書き込むことが出来るかどうか確認する。
		// なお、オーバーする場合、NULLを外せば書込み可能となるのであれば、NULLを外したサイズをsizeLenChannelに入れて返す。
		tagCheckResult = MBLStringCheckTagSize( pHandle, (void*)(&pSetstring->addrStart), sizeLenChannel, nullAddSizeByte, nUnicode, pw );
		if(0 != tagCheckResult)
		{	// タグで、かつ、タグサイズが書き込むデータより小さい場合
			// エラーをそのまま上位に返す。書き込みは行わない。
			return tagCheckResult;
		}
		else
		{	// タグでない場合、もしくはタグであってもサイズ的に問題ない場合
			// 何もしません。
		}
	}

	/* 常に同期書き込みとする */
	if( IPSSSetMemData( pHandle, &pSetstring->addrStart, ( void* )pw, sizeLenChannel, 0, CHECK_BYTE_CHANNEL, false ) < 0 ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_STRINGSET, 0, PANEL_ERROR_WRITE );
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_STRINGSET, 0, 0 );	
}

/**
 * MBLFreeStringの説明 \n
 * 文字列セット機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : 文字列セット機能情報 \n
 * @return	NONE \n
 */
void MBLFreeString( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring = (PPANEL_MULTIFUNC_SETSTRING_RUN)pData;

	pSetstring = ( PPANEL_MULTIFUNC_SETSTRING_RUN )pData;

	MBL_MEM_FREE( pSetstring->szSendStr );
}


/**
 * MBLStringCheckTagSizeの説明 \n
 * 書き込み先がタグかどうかを確認し、タグならばサイズをチェックする。\n
 * また、Stringタグだった場合はNULLを付加できるか確認し、付加できる余裕があるなら付加します。\n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * 			void*	addrStart \n
 *				I : ADDRESS_NUM情報へのポインタ \n
 * 			long&	lLen \n
 *				IO : 書き込むデータのサイズ（チャネル） \n
 *					NULLを外せば書き込みできる場合、NULLを外したチャネルサイズを返す。\n
 * 			int		nullAddSizeByte \n
 *				I : 追加されたNULLのバイト数 \n
 * 			int		nUnicode \n
 *				I : 文字コードID（MB, UTF16, UTF8） \n
 * 			WORD*	pTempWord \n
 *				IO : 書込みデータの先頭アドレス \n
 *					バッファサイズのチェックは行っていないため、要注意。\n
 * @return	MBLRESULT	タグでない場合、もしくはタグでも問題なく書き込める場合、0を返す。 \n
 *						タグの場合で、かつ、タグサイズが書き込むデータのサイズより小さい場合、\n
 *						MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_STRINGSET, 0, PANEL_ERROR_WRITE )\n
 */
static	MBLRESULT	MBLStringCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int nUnicode, WORD* pTempWord )
{
	// タグを使用している場合、lLen分、データを書き込むことが出来るかどうか確認する。
	char	tagName[MAX_CONTENTS_BYTE_SIZE]={0};		// タグ名用テンポラリバッファ
	int		tagUnitSize=0;								// タグのデータサイズ
	int		tagType=0;									// タグのデータ型
	DWORD	dwArrayElementNum=0;						// タグが配列の場合の要素数
	int		tagByteSize=0;								// タグのサイズ（byte）
	int		lLenByte=lLen*sizeof(WORD);					// 文字列（NULL含む）のサイズ（byte）
	int		stringSizeByte=lLenByte-nullAddSizeByte;	// 文字列（NULL含まない）のサイズ（byte）

	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle, (ADDRESS_NUM*)addrStart,tagType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、そのまま次の処理に行きます。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		tagUnitSize=IPSSChangeDataTypeToDataSize( pHandle, tagType );
		// データを書き込むことが可能かどうか、確認します。
		tagByteSize=tagUnitSize*dwArrayElementNum;
		if(lLenByte>tagByteSize)
		{	// 書き込み先のサイズより、書き込むデータが大きい場合
			// 付加したNULLを抜いたら書き込みできるかどうかを確認します。
			lLenByte-=nullAddSizeByte;
			// 引いた結果が奇数バイトなら、結局、丸められるので、丸めたサイズで確認を行う。
			if(lLenByte&1)
			{
				lLenByte++;
			}
			if(lLenByte>tagByteSize)
			{	// 付加したNULLを引いても書き込みできない場合は、そのままエラーを表示します。
				// 変換用バッファをクリアします。
				WCHAR	numBuff=0;
				WCHAR	tagNameWide[TGCHK_TAGNAMESIZE+1]={0};	// +1はNULL分

				IPSSGetTagName(pHandle, (ADDRESS_NUM*)addrStart,tagName,MAX_CONTENTS_BYTE_SIZE);
				// ここに来たときはタグ確定なので、返り値は見ません。
				// エラーメッセージ用にタグ名を変換します。タグ名は他のタグエラーにあわせて20文字に制限します。
				MultiByteToWideChar( CP_UTF8, 0, (char*)tagName,-1,(WCHAR*)tagNameWide, (TGCHK_TAGNAMESIZE+1));
				// タグ名は他のタグエラーにあわせて20文字に制限します。
				tagNameWide[TGCHK_TAGNAMESIZE]=0;

				// エラーメッセージを表示し、戻ります。
				IPSSMsbContinueID2String(pHandle, IDS_STRING_TAG_IS_SMALL,(_TCHAR*)tagNameWide, (_TCHAR*)&numBuff);
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_STRINGSET, 0, PANEL_ERROR_WRITE );
			}
			else
			{	// 付加したNULLを引いたら書き込める場合は、書込みサイズ（チャネル）を上に返します。
				lLen=lLenByte/2;
			}
		}
		else
		{	// 書き込み先のサイズより、書き込むデータが同じか小さい場合。
			lLen=MBLCheckAdditionalNullNecessity(nUnicode,stringSizeByte,nullAddSizeByte,lLen,tagByteSize,tagType,pTempWord);
		}
	}
	return 0;
}


/**
 * MBLCheckAdditionalNullNecessityの説明 \n
 * 書き込み先がStringタグかどうかを確認し、StringタグならばNULLを付加します。\n
 * ただし、まだNULLがついていない場合で、かつ、バッファにNULLを書き込む余裕がある場合に限ります。\n
 * @param	int		nUnicode	\n
 *				I : 文字コード \n
 * 			int		stringSizeByte \n
 *				I : 書き込むデータサイズ（NULL含まず）（byte） \n
 * 			int		nullAddSizeByte \n
 *				I : 書き込むデータのうちNULLサイズ（byte） \n
 * 			int		lLen \n
 *				I : 書き込むデータサイズ（NULL含む）（チャネル） \n
 * 			int		tagByteSize \n
 *				I : 書き込み先エリアのサイズ（byte） \n
 * 			int		tagType \n
 *				I : 書き込み先エリアのタグ型 \n
 * 			WORD*	pTempWord \n
 *				I : 書込みデータのバッファアドレス \n
 * @return	int		書き込みデータのサイズ（チャネル） \n
 */
static	int MBLCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord)
{
	// Stringタグかどうかを確認します。
	if(IsStringType(tagType))
	{	// Stringタグだった場合
		// NULLが既に付加されていないか確認します。
		if(0 == nullAddSizeByte)
		{	// NULLが付加されていない場合
			switch(nUnicode)
			{
				default:
				case PARTS_CHARCODE_UTF16:
					// NULLを付加してもバッファオーバーしないか確認。
					if((stringSizeByte+sizeof(WCHAR)) <= tagByteSize)
					{	// 2byte以上余裕がある場合
						// NULLを付加してデータを書き込みます。書き込みはチャネル単位で行います。
						lLen=stringSizeByte/2;
						pTempWord[lLen]=(WORD)0;
						lLen++;
						// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
					}
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				case PARTS_CHARCODE_UTF8:		// UTF8
					// NULLを付加してもバッファオーバーしないか確認します。
					if((stringSizeByte+1) <= tagByteSize)
					{	// オーバーしない場合
						// NULLを付加して奇数バイトになったか確認します。
						if(0 != ((stringSizeByte+1)&1))
						{	// 奇数バイトの場合
							// チャネルに丸めてもオーバーしないか確認します。
							if((stringSizeByte+2) <= tagByteSize)
							{	// オーバーしない場合
								lLen=stringSizeByte/2;
								pTempWord[lLen]=(WORD)0;
								lLen++;
								// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
							}
							else
							{	// オーバーする場合
								// NULLは付加できないということなので、なにもしません。
							}
						}
						else
						{	// 偶数バイトの場合
							// NULLを付加します。
							stringSizeByte++;
							// 上位に返すためにチャネルサイズに丸めてセットします。
							lLen=stringSizeByte/2;
							// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
						}
					}
					else
					{	// オーバーする場合
						// NULLは付加しません。
					}
					break;
			}
		}
		else
		{	// NULLが付加されている場合
			// 何もしません。
		}
	}
	else
	{	// Stringタグでない場合
		// 何もせず、必要なデータのみ書き込む。
		// ホスト上に、ごみデータが残る場合があるが、モニタ後、文字コード変換時に捨てられるため、表示はされない。（データとして読み出しは行う。）
	}
	return lLen;
}


/**
 * MBLGetUTF8StringMonitorSizeの説明。\n
 * マルチファンクション文字列セット部品でモニタするサイズ(Byte)を返す\n
 *
 * @param	void		*pHandle		I:部品ハンドル
 *			void*		addrStart		I:アドレス情報
 *			int			stringLength	I:部品に設定されている最大文字数
 *
 * @return	int		モニタ可能な最大バイト数 \n
 *					タグ以外なら文字数×UNIT_SIZE_OF_UTF8（byte）を返す。\n
 *					タグかつタグサイズが文字数以上で、文字数×UNIT_SIZE_OF_UTF8より小さい場合、タグサイズ（byte）を返す。\n
 *					タグかつタグサイズが文字数×UNIT_SIZE_OF_UTF8より大きい場合、文字数×UNIT_SIZE_OF_UTF8（byte）を返す。\n
 *					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×UNIT_SIZE_OF_UTF8（byte）を返す。（エラーは別の場所でチェックされます） \n
 *
 * @see	
 *
 */
static	int MBLGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength*UNIT_SIZE_OF_UTF8;	// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数×3byteがモニタ登録するバイト数になります。
		// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズがどの範囲にあるか確認します。
		if((stringLength<=tagByteSize)
		&& (tagByteSize<=stringMaxByteSize))
		{	// 文字数(個) <= タグサイズ(byte) <= 文字数×UNIT_SIZE_OF_UTF8(byte) 
			// タグサイズが文字数以上で、かつ、文字数×UNIT_SIZE_OF_UTF8より小さい場合、タグサイズがモニタ可能サイズとなる。
			stringMaxByteSize=tagByteSize;
		}
		else
		{	// タグサイズ(byte) > 文字数(個)×UNIT_SIZE_OF_UTF8(byte)の場合
			// タグサイズによって制限がかかることはないので、文字数×UNIT_SIZE_OF_UTF8がそのままモニタ可能サイズとなる。
			// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。

			// 文字数（個）よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			// 本来は文字数（stringLength）を返すべきですが、どうせエラーになるので、文字数×UNIT_SIZE_OF_UTF8を入れておきます。
			// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。
		}
//		if( (tagByteSize == stringMaxByteSize)
//		 && (0 != (stringMaxByteSize&1))
//		 && (IPSSCheckNexHost((WORD)(((ADDRESS_NUM*)addrStart)->data.localdevDev.wStation))) )
//		{	// タグサイズが文字サイズと同じで、かつ、奇数バイトで、NEXホストの場合
//			// 偶数に丸めます。
//			stringMaxByteSize&=0xFFFFFFFE;
//		}
	}
	return stringMaxByteSize;
}


/**
 * MBLConvertStringToMultiByteの説明 \n
 * 上位から受けた文字列をMultiByteに変換して返す。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 指定文字埋めは最大文字数分を指定文字で埋める。（文字数×2byteを埋めるわけではない。）
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	PPANEL_MULTIFUNC_SETSTRING_RUN		pSetstring \n
 *				I : 部品のパラメータ保持変数 \n
 * 			WCHAR*	szSendStr \n
 *				I : 変換元の文字列へのポインタ \n
 *					文字列の後ろはNULLでクリアされていること。\n
 * 			char*	szBuf \n
 *				O : 変換後のデータを返すbuffer \n
 *					bufferはNULLでクリアされていること。\n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（byte） \n
 */
static	int	MBLConvertStringToMultiByte(PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, char* szBuf, int& nullAddSizeByte)
{
	// 変換前文字列の文字数を取得します。
	int	sizeLen = wcslen( szSendStr );

	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	// もし、文字数が最大書き込み可能文字数を超えていたら、丸めます。
	if(sizeLen >= pSetstring->wStrLenMax)
	{
		sizeLen=pSetstring->wStrLenMax;
		// 文字列をsizeLen文字分だけMultiByteに変換します。
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szSendStr, sizeLen, szBuf, MBL_STRINGSET_MAX + 1,  NULL, NULL );
		// 変換後に文字列のデータサイズを求めます。
		sizeLen = strlen( szBuf );
	}
	else
	{
		// 文字列を全てMultiByteに変換します。
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szSendStr, -1, szBuf, MBL_STRINGSET_MAX + 1,  NULL, NULL );

		// 指定文字で埋める必要があるかチェックします。
		int	nLen = strlen( szBuf );
		int	stringMaxLength=pSetstring->wStrLenMax*2;
		// 指定文字で埋める場合、メモリを全て埋めるのではなく、文字数を元に、制限をかけて、必要な分だけを埋める。
		if( pSetstring->nWay == MBL_STRINGSET_NULL )
		{	// NULLで埋める設定の場合
			// 最大文字数（pSetstring->wStrLenMax）から、今回書き込む文字数（wcslen( szSendStr )）を引けば、追加する指定文字数がわかる。
			int	specifiedCharLen = pSetstring->wStrLenMax-sizeLen;
			// 書き込むデータサイズに指定文字数を追加して、ループをまわす回数を求める。
			specifiedCharLen += nLen;

			// ループを回す前に、指定文字数を付加したらバッファをオーバーしてないか、再度確認し、オーバーしているならバッファ内に丸める。
			// なお、ループの回数はstringMaxLength変数を使用するので、処理としては、stringMaxLengthよりspecifiedCharLenが小さければ、そちらに丸めるという手法をとる。
			if(stringMaxLength > specifiedCharLen)
			{
				stringMaxLength = specifiedCharLen;
			}
			else
			{	
				// MultiByteの場合stringMaxLengthより大きくなることは、本来ありえないはず。
				// stringMaxLengthサイズ分を書き込む。
			}
			// 付加するNULLの個数を求める。
			nullAddSizeByte=stringMaxLength-nLen;

			// 初期化時にNULLで埋められているので、データを埋める必要はありません。ただし、NULLのエリアもデータを書き込む必要があるので、サイズを変更する必要があります。
			sizeLen=stringMaxLength;	// 最大ケースでデータを書き込みます。
			// これ以降はsizeLenをbyteとして扱います。
		}else if( pSetstring->nWay == MBL_STRINGSET_SPACE )
		{	//SPACEで埋める場合
			// 最大文字数（pSetstring->wStrLenMax）から、今回書き込む文字数（wcslen( szSendStr )）を引けば、追加する指定文字数がわかる。
			int	specifiedCharLen = pSetstring->wStrLenMax-wcslen( szSendStr );
			// 書き込むデータサイズに指定文字数を追加して、ループをまわす回数を求める。
			specifiedCharLen += nLen;

			// ループを回す前に、指定文字数を付加したらバッファをオーバーしてないか、再度確認し、オーバーしているならバッファ内に丸める。
			// なお、ループの回数はstringMaxLength変数を使用するので、処理としては、stringMaxLengthよりspecifiedCharLenが小さければ、そちらに丸めるという手法をとる。
			if(stringMaxLength > specifiedCharLen)
			{
				stringMaxLength = specifiedCharLen;
			}
			else
			{
				// stringMaxLengthサイズ分を書き込む。
			}
			for( int i=nLen; i < stringMaxLength; i++ ){
				szBuf[i] = TEXT(' ');
			}
			szBuf[stringMaxLength] = NULL;
			sizeLen=stringMaxLength;
		}
		else
		{	// サイズがオーバーしておらず、埋める設定でない場合
			// NULL分を+1します。
			sizeLen=nLen+1;
			nullAddSizeByte++;
		}
		
	}
//================================================================
// [NSV3 Porting] SWAP required for string display input handling
//================================================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
				WORD *szBuf_temp = (WORD *)szBuf;
				for (int i = 0;szBuf_temp[i] != 0;i++)
					szBuf_temp[i] = SWAPWORD(szBuf_temp[i]);
#endif
	return sizeLen;
}


/**
 * MBLConvertStringToUTF16の説明 \n
 * 上位から受けた文字列をUTF16に変換して返す。\n
 * 実際には上位からUTF16で、データを受けるので、変換は行わない。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	PPANEL_MULTIFUNC_SETSTRING_RUN		pSetstring \n
 *				I : 部品のパラメータ保持変数 \n
 * 			WCHAR*	szSendStr \n
 *				IO : 変換元/後の文字列へのポインタ \n
 *					文字列の後ろはNULLでクリアされていること。\n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（単位Channelなので注意） \n
 */
static	int	MBLConvertStringToUTF16(PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, int& nullAddSizeByte)
{
	// 変換前文字列の文字数を取得します。
	int	sizeLen = wcslen( szSendStr );

	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	// 最大文字数を超えているならそこで切る。
	if( sizeLen >= pSetstring->wStrLenMax )
	{
		sizeLen = pSetstring->wStrLenMax;
	}
	else
	{	// 最大文字数を超えていない場合
		// 文字数を求める。
		sizeLen = wcslen( szSendStr );
		// 指定文字埋めを確認する。
		if( pSetstring->nWay == MBL_STRINGSET_NULL )
		{	// NULLで埋める場合
			// 既にbufferはNULLで初期化されているはずなので、最大文字数をそのまま書き込む。
			nullAddSizeByte=(pSetstring->wStrLenMax-sizeLen)*sizeof(WCHAR);
			sizeLen = pSetstring->wStrLenMax;
		}else if( pSetstring->nWay == MBL_STRINGSET_SPACE )
		{	// SPACEで埋める場合
			for( int i = sizeLen; i < pSetstring->wStrLenMax; i++ ){
				szSendStr[i] = TEXT(' ');
			}
			szSendStr[pSetstring->wStrLenMax] = NULL;
			sizeLen=pSetstring->wStrLenMax;
		}
		else
		{	// 最大文字数を超えておらず、指定文字埋めもない場合
			sizeLen++; /* NULL文字を付加する */
			nullAddSizeByte+=sizeof(WCHAR);
		}
		// CB509 修正→←
	}
	return sizeLen;
}


/**
 * MBLConvertStringToUTF8の説明 \n
 * 上位から受けた文字列をUTF8に変換して返す。\n
 * 文字列が部品に設定可能な最大文字数を超えていたら、最大文字数で切る。\n
 * 文字数に余裕があるなら、指定文字埋めを必要に応じて行う。\n
 * 指定文字埋めは最大文字数分を指定文字で埋める。（文字数×3byteを埋めるわけではない。）
 * 文字数に余裕があり、指定文字埋めが必要ないならNULLをつけて文字列とする。\n
 * @param	void*	pHandle\n
 *				I :	IPSSを使用するために必要なhandle\n
 *			PPANEL_MULTIFUNC_SETSTRING_RUN		pSetstring \n
 *				I : 部品のパラメータ保持変数 \n
 * 			WCHAR*	szSendStr \n
 *				I : 変換元の文字列へのポインタ \n
 *					文字列の後ろはNULLでクリアされていること。\n
 * 			char*	szBuf \n
 *				O : 変換後のデータを返すbuffer \n
 *					bufferはNULLでクリアされていること。\n
 * 			int&	nullAddSizeByte \n
 *				O : NULLを付加したbyte数 \n
 * @return	int		書き込みデータのサイズ（byte） \n
 */
static	int	MBLConvertStringToUTF8(void* pHandle, PPANEL_MULTIFUNC_SETSTRING_RUN pSetstring, WCHAR* szSendStr, char* szBuf, int& nullAddSizeByte)
{
	// 書き込み可能なバイトサイズを取得します。
	int	stringMaxLength=MBLGetUTF8StringMonitorSize(pHandle, (void*)(&pSetstring->addrStart), pSetstring->wStrLenMax);
	// 変換前文字列の文字数を取得します。
	int	sizeLen = wcslen( szSendStr );
	
	// 付加NULL数を念のために0クリアします。
	nullAddSizeByte=0;

	// もし、文字数が最大書き込み可能文字数を超えていたら、丸めます。（まず、文字数で丸めます。）
	if(sizeLen >= pSetstring->wStrLenMax)
	{
		sizeLen=pSetstring->wStrLenMax;
		// 文字列をsizeLen文字分だけUTF8に変換します。
		WideCharToMultiByte( CP_UTF8, 0, szSendStr, sizeLen, szBuf, (MBL_STRINGSET_MAX+2)*UNIT_SIZE_OF_UTF8,  NULL, NULL );
		// 次にサイズがオーバーしていないかチェックします。
		sizeLen = strlen( szBuf );
		// サイズがオーバーしているなら、そのままオーバーした値で書き込みに行く。その結果、書き込み前チェックにてエラーになる。
		// サイズが最大値と同じなら、そのまま最大値のサイズで書き込みを行う。NULLは書き込まない。
		// サイズがオーバーしていない場合も、そのままの値で書き込みに行く。NULLは書き込まない。
		// 結果、どのケースでもstrlenの返り値でそのまま書き込みに行くので、条件判断は不要。
	}
	else
	{
		// 文字列を全てUTF8に変換します。
		WideCharToMultiByte( CP_UTF8, 0, szSendStr, -1, szBuf, (MBL_STRINGSET_MAX+2)*UNIT_SIZE_OF_UTF8,  NULL, NULL );
		// 次にサイズがオーバーしていないかチェックします。
		int	nLen = strlen( szBuf );
		if ( nLen >= stringMaxLength )
		{	// サイズがオーバーしているなら、そのままオーバーした値で書き込みに行く。その結果、書き込み前チェックにてエラーになる。
			// サイズが最大値と同じなら、そのまま最大値のサイズで書き込みを行う。NULLは書き込まない。
			sizeLen=nLen;
		}
		else
		{	// サイズがオーバーしていない場合
			// 指定文字で埋める場合、確保したメモリをNULLやSPACE等の1byte文字で、全て埋めようとすると、文字数がオーバーする。
			// そのため、メモリを全て埋めるのではなく、文字数で制限をかけて、必要な分だけを埋める。
			if( pSetstring->nWay == MBL_STRINGSET_NULL )
			{	// NULLで埋める設定の場合
				// 最大文字数（pSetstring->wStrLenMax）から、今回書き込む文字数（sizeLen）を引けば、追加する指定文字数がわかる。
				int	specifiedCharLen = pSetstring->wStrLenMax-sizeLen;
				// 書き込むデータサイズに指定文字数を追加して、ループをまわす回数を求める。
				specifiedCharLen += nLen;

				// ループを回す前に、指定文字数を付加したらバッファをオーバーしてないか、再度確認し、オーバーしているならバッファ内に丸める。
				// なお、ループの回数はstringMaxLength変数を使用するので、処理としては、stringMaxLengthよりspecifiedCharLenが小さければ、そちらに丸めるという手法をとる。
				if(stringMaxLength > specifiedCharLen)
				{
					stringMaxLength = specifiedCharLen;
				}
				else
				{
					// stringMaxLengthサイズ分を書き込む。
				}
				// 付加するNULLの個数を求める。
				nullAddSizeByte=(stringMaxLength-nLen);

				// 初期化時にNULLで埋められているので、データを埋める必要はありません。ただし、NULL埋めされたエリアもデータとして書き込む必要があるので、サイズを変更する必要があります。
				sizeLen=stringMaxLength;	// 最大ケースでデータを書き込みます。
			}else if( pSetstring->nWay == MBL_STRINGSET_SPACE )
			{	//SPACEで埋める場合
				// 最大文字数（pSetstring->wStrLenMax）から、今回書き込む文字数（sizeLen）を引けば、追加する指定文字数がわかる。
				int	specifiedCharLen = pSetstring->wStrLenMax-sizeLen;
				// 書き込むデータサイズに指定文字数を追加して、ループをまわす回数を求める。
				specifiedCharLen += nLen;

				// ループを回す前に、指定文字数を付加したらバッファをオーバーしてないか、再度確認し、オーバーしているならバッファ内に丸める。
				// なお、ループの回数はstringMaxLength変数を使用するので、処理としては、stringMaxLengthよりspecifiedCharLenが小さければ、そちらに丸めるという手法をとる。
				if(stringMaxLength > specifiedCharLen)
				{
					stringMaxLength = specifiedCharLen;
				}
				else
				{
					// stringMaxLengthサイズ分を書き込む。
				}

				for( int i = nLen; i < stringMaxLength; i++ ){
					szBuf[i] = TEXT(' ');
				}
				szBuf[stringMaxLength] = NULL;
				sizeLen=stringMaxLength;
			}
			else
			{	// サイズがオーバーしておらず、埋める設定でない場合
				// NULL分を+1します。
				sizeLen=nLen+1;
				nullAddSizeByte++;
			}
		}
	}
//================================================================
// [NSV3 Porting] SWAP required for string display input handling
//================================================================
	#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
				WORD *szBuf_temp = (WORD *)szBuf;
				for (int i = 0;szBuf_temp[i] != 0;i++)
					szBuf_temp[i] = SWAPWORD(szBuf_temp[i]);
	#endif
	return	sizeLen;
}

/**
 * MBLGetUTF16StringMonitorSizeの説明。\n
 * マルチファンクション文字列セット部品でモニタするサイズ(Byte)を返す\n
 *
 * @param	void		*pHandle		I:部品ハンドル
 *			void*		addrStart		I:アドレス情報
 *			int			stringLength	I:部品に設定されている最大文字数
 *
 * @return	int		モニタ可能な最大ワード数 \n
 *					タグ以外なら文字数を返す。\n
 *					タグかつタグサイズが文字数×2以上の場合、文字数を返す。\n
 *					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×2（byte）を返す。（エラーは別の場所でチェックされます） \n
 * @see	
 *
 */
static	int MBLGetUTF16StringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength * sizeof(WCHAR);		// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数がモニタ登録するワード数になります。
		stringMaxByteSize=stringLength;
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズを確認します。
		if( tagByteSize>=stringMaxByteSize)
		{	// タグサイズ(byte) >= 文字数(個)*2(byte) 
			// タグサイズが文字数以上の場合、文字数がモニタ登録するワード数になります。
			stringMaxByteSize = stringLength;
		}
		else
		{	
			// 文字数（個）*2(byte)よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			// 本来は文字数（stringLength）を返すべきですが、どうせエラーになるので、文字数×2を入れておきます。
			// stringMaxByteSizeの初期値で文字数×2を入れているので、ここでは何もしません。
		}
	}
	return stringMaxByteSize;
}
	
/////////////////////////////////////////////////////////////////////////////
/**
* MBLGetMultiByteStringMonitorSizeの説明。\n
* 文字列部品でモニタするサイズ(Byte)を返す\n
*
* @param	void		*pHandle		I:部品ハンドル
*			void*		addrStart		I:アドレス情報
*			int			stringLength	I:部品に設定されている最大文字数
*
* @return	int		モニタ可能な最大バイト数 \n
*					タグ以外なら文字数を返す。\n
*					タグかつタグサイズが文字数より大きい場合、文字数を返す。\n
*					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×2（byte）を返す。（エラーは別の場所でチェックされます） \n
*
* @see	SetDeviceData, SetDeviceLocal, SetDeviceDefault
*
*/
int MBLGetMultiByteStringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength;						// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数がモニタ登録するbyte数になります。
		// stringMaxByteSizeの初期値で文字数を入れているので、ここでは何もしません。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズを確認します。
		if( tagByteSize>stringMaxByteSize)
		{	// タグサイズ(byte) > 文字数(個)(byte) 
			// タグサイズが文字数以上の場合、文字数がモニタ登録するbyte数になります。
			// stringMaxByteSizeの初期値で文字数を入れているので、ここでは何もしません。
		}
		else if( tagByteSize==stringMaxByteSize)
		{	// タグサイズ(byte)==文字数(個)(byte)
//			if((0 != (stringMaxByteSize&1))
//			&& (IPSSCheckNexHost((WORD)(((ADDRESS_NUM*)addrStart)->data.localdevDev.wStation))))
//			{	// Full読出しでサイズが奇数バイトの場合でホストがNEXの場合
//				// 偶数に丸めます。
//				stringMaxByteSize&=0xFFFFFFFE;
//			}
			// 偶数バイトなら何もしません。
		}
		else
		{	
			// 文字数（個）(byte)よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			stringMaxByteSize=stringLength * sizeof(WCHAR);
		}
	}
	return stringMaxByteSize;
}
