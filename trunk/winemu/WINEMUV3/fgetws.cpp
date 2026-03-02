// @(h) fgetws.c

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define BUFFER_SIZE	1024
static WCHAR wBuffer[BUFFER_SIZE+1];
static WCHAR *p;	// �Ȃ�static�̕K�v������́H
static int nBufCnt;	// �Ȃ�static�̕K�v������́H
static int nReadCnt;	// 2004-04-20	
static int nReadSizeSave;	// 2004-04-20	

/**
 * fgetws()で使用するバッファをクリアします。 \n
 * fgetws()を使用する場合、fopen()後に本関数を呼ぶ必要があります。\n
 * @param NONE \n
 * @return NONE \n
 *
 */
void fgetws_init()
{
	nBufCnt = 0;
	nReadCnt = 0;	// 2004-04-20
	memset(wBuffer,0,sizeof(wBuffer));
	return;
}

/**
 * 入力ストリーム (stream) から文字列を読み込み、string に格納します \n
 * @param wchar_t *string \n
 *      	O:データの格納場所 \n
 * @param int n \n
 * 			I:読み出す最大文字数 \n
 * @param FILE *stream \n
 * 			I:FILE 構造体へのポインタ  \n
 *
 * @return wchar_t NULL：ファイルの終端に達した !NULL：string \n
 *
 */

WCHAR *fgetws( WCHAR *string, int n, FILE *stream )
{
	int i =0;							// カウンタ
	int	nPos = 0;						// 格納先の書き込み位置

	while(1){
		// バッファが空ならファイルから読み込む
		if( nBufCnt <= 0 ){
			nBufCnt = fread(wBuffer,sizeof(WCHAR),BUFFER_SIZE,stream);
			if(nBufCnt <= 0){
				return NULL;
			}
#ifdef CPU_BIGEND
			for( i=0 ; i<nBufCnt ; i++ ){
				IPSSChgEndian16((short*)&wBuffer[i]);
			}
#endif /*CPU_BIGEND*/
			p = &wBuffer[0];
			nReadCnt++;		// 2004-04-20
			nReadSizeSave = nBufCnt;
		}

		if( *p==0x000A ){
			if((++p)==&wBuffer[BUFFER_SIZE]){
				nBufCnt = 0;
				continue;
			}
			nBufCnt--;
		}

		// 改行位置を検索する
		for( i=0 ; (i < n) && (i < nBufCnt) ; i++ ){
			if( (*(p+i)==0x000D) && (i+1<n) ){
				break;
			}
		}

		// データ格納場所にコピーする
		memcpy((string+nPos),p,sizeof(WCHAR)*i);

		// 改行まで来ていたら最後にNULLをセットして終了
		if( (*(p+i)==0x000D) && (i+1<n) ){
			string[nPos+i]=0x000D;
			string[nPos+i+1]='\0';
			p=p+(i+1);
			nBufCnt -= (i+1);
			break;
		}
		// バッファフルならバッファの最後にNULLを入れて終了
		else if( i==n ){
			string[nPos+n-1]='\0';	/* DB6123:ﾊﾞｯﾌｧの最後は(nPos+n-1)で求める */
			p=p+(n-1);
			nBufCnt -= (n-1);
			break;
		// ファイルの終端に達していたら終了
		}else if( feof(stream)!=0 ){
			string[nPos+i]='\0';
			nBufCnt=0;
			/* V40DB_3325 終端でデータ無しの場合はNULLを返す 2003.03.25 */
			if( i==0 ){
				return( NULL );
			}
			break;
		// ここに来る時は追加読み込みが必要
		}else{
			n -= i;
			nPos += i;
			nBufCnt = 0;
		}
	}

	return string;
}
/**
 * fgetws()を使用するときにseekする場合に使用する関数です。 \n
 * なお、初期位置はSEEK_SET以外は使用できません。 \n
 * @param		FILE *stream \n
 *				I/O:ファイルポインタ \n
 * @param		long offset \n
 *				I:オフセット(バイト単位で指定する。なお、2の倍数を指定すること) \n
 * @param		int origin \n
 *				I:初期位置 \n
 * @param		int nFlag \n
 *				I:fgetsを行ったときの先頭位置 \n
 * @return		int \n
 *				 0:成功 \n
 *				-1:失敗 \n
 */
int fgetws_seek(FILE *stream, long offset, int origin, int nFlag)
{
	int nOffset;
	int nRet = 0;
	
	switch(origin){
		case SEEK_SET:		// 先頭位置からoffsetの位置へ移動
			{
				if(offset % 2){
					nRet = -1;
					break;
				}
				nOffset = (offset / 2) - nFlag;
				if(nOffset < 0){
					nRet = -1;
					break;
				}
				long nStartPos, nEndPos;
				long nPos, nFileSize;
				nStartPos = (nReadCnt - 1) * BUFFER_SIZE;
				nEndPos = nReadCnt * BUFFER_SIZE - 1;
				// offsetが今読んでいるバッファに該当するか判定
				if(nOffset >= nStartPos && nOffset <= nEndPos){
					// 読んでいるバッファに該当する
					nBufCnt = nReadSizeSave - (nOffset - nStartPos);
					p = &wBuffer[nOffset - nStartPos];
				}else{
					// 読んでいるバッファに該当しない
					nPos = ftell(stream);				// 現在のファイルポインタの位置を取得
					fseek(stream, 0, SEEK_END);			// ファイルの最後へ移動
					nFileSize = ftell(stream);			// ファイルのサイズを取得
					fseek(stream, nPos, SEEK_SET);		// ファイルポインタを元の位置へ移動
					if(nFileSize < nOffset){			// 移動先がファイル内にあるか確認
						nRet = -1;
						break;
					}
					nPos = ((nOffset / BUFFER_SIZE) * BUFFER_SIZE + nFlag) * 2;		// これからバッファに読む位置を計算
					fseek(stream, nPos, SEEK_SET);									// ファイルポインタ移動
					nReadCnt = nOffset / BUFFER_SIZE + 1;							// 読み込んだ回数を計算
					nBufCnt = fread(wBuffer,sizeof(WCHAR), BUFFER_SIZE, stream);	// BUFFER_SIZE*sizeof(WCHAR)バイト読み出し

					nBufCnt -= (nOffset % BUFFER_SIZE);								// nBufCnt調整
					p = &wBuffer[nOffset % BUFFER_SIZE];							// p調整
				}
			}
			break;
		case SEEK_CUR:		// 現在位置からoffsetへ移動
		case SEEK_END:		// ファイル終端へ移動
		default:
			nRet = -1;
			break;
	}

	return nRet;
}

