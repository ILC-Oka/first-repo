
#ifndef _STRUCT_ADDR_H_
#define _STRUCT_ADDR_H_

#define FILE_NAME_MAX 12                        //  ファイル名(拡張子込)

////////////////////////////////////////////////////////////////////////////////
// 構造体定義
////////////////////////////////////////////////////////////////////////////////

#pragma pack(2)

//  ネットワークVLINKS共有メモリ構造体
typedef struct _ADDR_NET_VLINKS{
    short nHostID;                              //  ホストコンピュータID
    long  lNum;                                 //  共有メモリ番号
}ADDR_NET_VLINKS, *PADDR_NET_VLINKS;

//  ローカルデバイス構造体
typedef struct _LOCAL_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nNetworkFg:1;                //  1:ネットワーク指定あり
    unsigned short nStationFg:1;                //  1:局番指定あり
    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 ～ 15:CM16)
    unsigned short nDev:8;						//	デバイス種類
	unsigned short xxx:2;                       //  予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx:2;                       //  予約(0固定)
    unsigned short nDev:8;						//	デバイス種類
    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 ～ 15:CM16)
    unsigned short nStationFg:1;                //  1:局番指定あり
    unsigned short nNetworkFg:1;                //  1:ネットワーク指定あり
#endif /* CPU_BIGEND */
	WORD wNetwork;								//	ネットワーク番号
	WORD wStation;								//	局番
    long lAddress;                              //  アドレス
}LOCAL_DEVICE, *PLOCAL_DEVICE;

//  アドレス or 数値共用体 
typedef struct _ADDRESS_NUM{
    unsigned short nType:8;                     //  アドレスタイプ
    unsigned short nValid:1;                    //  1:データ値が有効(RUN)
    unsigned short xxx:7;                       //  アドレスタイプ
    union _DATA3{
        char cData;                             //  char型 
        BYTE bData;                             //  byte(unsigned char)型 
        short sData;                            //  short型
        WORD wData;                             //  WORD(unsigned short)型
        long lData;                             //  long型
        unsigned long ulData;                   //  unsigned long型
        float fData;                            //  float型
        double dData;                           //  double型
        long lCB;                               //  共有メモリCB
        long lCW;                               //  共有メモリCW
        ADDR_NET_VLINKS addrnetAddr;            //  ネットワークVLINKS
        LOCAL_DEVICE localdevDev;               //  ローカルデバイス
    } data;
}ADDRESS_NUM, *PADDRESS_NUM;


//  数値共用体(ラン専用) 
typedef struct _NUM_NUM_RUN{
    unsigned short nType:8;                     //  アドレスタイプ
    unsigned short nValid:1;                    //  1:データ値が有効(RUN)
    unsigned short nInit:1;                     //  1:初期化済み
    unsigned short nNum:1;                      //  1:定数 NSV603X
    unsigned short xxx:5;                       //  予備
    union _DATA4{
        char cData;                             //  char型 
        BYTE bData;                             //  byte(unsigned char)型 
        short sData;                            //  short型
        WORD wData;                             //  WORD(unsigned short)型
        long lData;                             //  long型
        unsigned long ulData;                   //  unsigned long型
        float fData;                            //  float型
        double dData;                           //  double型
        long lCB;                               //  共有メモリCB
        long lCW;                               //  共有メモリCW
    } data;
	WORD wLocalNum;								//	ローカルDVの登録番号
}NUM_NUM_RUN, *PNUM_NUM_RUN;


//  数値共用体 
typedef struct _NUM_NUM{
    unsigned short nType:8;                     //  アドレスタイプ
    unsigned short nValid:1;                    //  1:データ値が有効(RUN)
    unsigned short xxx:7;                       //  アドレスタイプ
    union _DATA2{
        char cData;                             //  char型 
        BYTE bData;                             //  byte(unsigned char)型 
        short sData;                            //  short型
        WORD wData;                             //  WORD(unsigned short)型
        long lData;                             //  long型
        unsigned long ulData;                   //  unsigned long型
        float fData;                            //  float型
        double dData;                           //  double型
        long lCB;                               //  共有メモリCB
        long lCW;                               //  共有メモリCW
    } data;
}NUM_NUM, *PNUM_NUM;

//  ==== フォント ====
#define FONT_NAME_LENGTH            32          //  フォント名の長さ 

#pragma pack()

#pragma pack(2)
//  フォント指定構造体 
typedef struct _IPSS_FONT {
#ifdef _UNICODE
    TCHAR szFontName[FONT_NAME_LENGTH+1];        //  フォント名 
#else
    TCHAR szFontName[(FONT_NAME_LENGTH+1)*2];        //  フォント名 
#endif
    short nFontPoint;                           //  フォントのポイント数 
    WORD wFontStyle;                            //  フォントスタイル 
    BYTE bFontColor;                            //  フォントの色 

} IPSS_FONT, *PIPSS_FONT;

typedef struct _IPSS_CAPTION{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nCaptionAttrH : 4;           //  銘板の位置 横 
    unsigned short nCaptionOfstH : 8;           //  銘板の位置 横オフセット 
    unsigned short xxx : 4;                     //  予約(0固定)
    unsigned short nCaptionAttrV : 4;           //  銘板の位置 縦 
    unsigned short nCaptionOfstV : 8;           //  銘板の位置 縦オフセット 
    unsigned short yyy : 4;                     //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx : 4;                     //  予約(0固定)
    unsigned short nCaptionOfstH : 8;           //  銘板の位置 横オフセット 
    unsigned short nCaptionAttrH : 4;           //  銘板の位置 横 
    unsigned short yyy : 4;                     //  予約(0固定)
    unsigned short nCaptionOfstV : 8;           //  銘板の位置 縦オフセット 
    unsigned short nCaptionAttrV : 4;           //  銘板の位置 縦 
#endif /* CPU_BIGEND */
    IPSS_FONT font;                            //  フォント情報 
}IPSS_CAPTION,*PIPSS_CAPTION;

typedef struct _ISS_MACRO {
	ULONG ulByteSize;			// pDataのバイトサイズ
	void *pBuf;					// データ格納エリア
}IPSS_MACRO,*PIPSS_MACRO;

#endif//_STRUCT_ADDR_H_


