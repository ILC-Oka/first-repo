static unsigned short usGlobalErrorCode;

/*
*
*   <histroy>:  0.00    T.Terawaki      インタフェース作成	（2003/04/17)
*
*	<summary>:	エラーコード設定
*
*	<parameter>:	(i) unsigned short usErrorCode			:エラーコード
*
*	<return>:	なし
*
*	<description>:	外部変数として定義されているusGlobalErrorCodeに
*					エラーコード値を設定する。GENIFA2内で、描画ハン
*					ドルを引数として持たない関数は、この関数を用いて
*					エラーコード値の設定を行う。
*/
void	GDSetGlobalError(unsigned short usErrorCode )
{
	usGlobalErrorCode = usErrorCode;
}

/*
*
*   <histroy>:  0.00    T.Terawaki      インタフェース作成	（2003/04/17)
*
*	<summary>:	エラーコード取得
*
*	<parameter>:	なし
*
*	<return>:	エラーコード値
*
*	<description>:	この関数をコールする前に最後にGDSetGlobalErrorで設定された
*					usGlobalErrorCodeに格納されているエラーコード値を取得する。
*					GENIFA2内で、描画ハンドル(HGDRAW)を引数として持たない関数内
*					で障害が発生した場合は、この関数を用いてエラーコード値を取得
*					する。
*/
unsigned short	GDQueryGlobalError( void )	/*  ILC 引数がない場合の宣言修正) */
{
	return usGlobalErrorCode;
}
