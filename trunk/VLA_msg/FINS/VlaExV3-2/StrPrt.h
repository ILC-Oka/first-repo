/////////////////////////////////////////////////////////////////////
// 共通処理プログラム
//
// 関数プロトタイプ
//
// SBPRT.H
//
//
/////////////////////////////////////////////////////////////////////

// 文字列共通関数
// CStrCom.cpp
long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg=0 );
short BcdToNum( char *cBcd, short nSize );
short WBcdToNum( WORD wBcd, short nFlg );

void strupr( char *buf );

