	
#define	BARCODE_BUF_LEN	128					/* バーコード受信バッファ長(pipe's max)*/

typedef struct {
	long	SetInfo;						/* 設定情報(bit)*/
	char	text[BARCODE_BUF_LEN*2];			/* 受信データ		*/
}BarCodeData;

#define		AUTO_ENTER		(1<<0)			/* 自動確定		*/

#define		STX				0x02
#define		ETX				0x03

#define		DATA_MAX_LEN	40

