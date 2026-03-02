/*#include <apthwchk.h>*/
#ifdef _OS9000
#include <MAUI/maui.h>
#endif

/***	ﾊﾞｲﾄのﾗｲﾄ･ﾘｰﾄﾞ時のﾊﾞｲﾄ数	***/
#define		DATA_C_8		1
#define		DATA_C_16		2
#define		DATA_C_32		4

/***		ポート番号定義			***/
#define		PORT00			 0
#define		PORT01			 1
#define		PORT02			 2
#define		PORT03			 3
#define		PORT04			 4
#define		PORT05			 5
#define		PORT06			 6
#define		PORT07			 7
#define		PORT08			 8
#define		PORT09			 9
#define		PORT10			10
#define		PORT11			11
#define		PORT12			12
#define		PORT13			13
#define		PORT14			14
#define		PORT15			15
#define		PORT16			16
#define		PORT17			17
#define		PORT18			18
#define		PORT19			19

#define		PORT_MAX		19		/* ポート最大値			*/

/* ポート番号に対応するビット1定義	*/
#define		PORT00_BIT		0x0001
#define		PORT01_BIT		0x0002
#define		PORT02_BIT		0x0004
#define		PORT03_BIT		0x0008
#define		PORT04_BIT		0x0010
#define		PORT05_BIT		0x0020
#define		PORT06_BIT		0x0040
#define		PORT07_BIT		0x0080
#define		PORT08_BIT		0x0100
#define		PORT09_BIT		0x0200
#define		PORT10_BIT		0x0400
#define		PORT11_BIT		0x0800
#define		PORT12_BIT		0x1000
#define		PORT13_BIT		0x2000
#define		PORT14_BIT		0x4000
#define		PORT15_BIT		0x8000
#define		PORT16_BIT		0x0001
#define		PORT17_BIT		0x0002
#define		PORT18_BIT		0x0004
#define		PORT19_BIT		0x0008

/***  メモリカード容量定義	***/
#define		ZADD_MEM_MASK	(PORT08_BIT | PORT07_BIT)
#define		ZADD_MEM_P_00	0
#define		ZADD_MEM_P_08	PORT07_BIT					/*  8MB	*/
#define		ZADD_MEM_P_16	PORT08_BIT					/* 16MB	*/
#define		ZADD_MEM_P_32	(PORT08_BIT | PORT07_BIT)	/* 32MB	*/

/***  輝度調節定義   ***/
#define		ZBLT_MASK		(PORT10_BIT | PORT09_BIT)
#define		ZBLT_HI			 0							/* 高輝度	*/
#define		ZBLT_M2			PORT09_BIT					/* 中輝度２	*/
#define		ZBLT_M1			PORT10_BIT					/* 中輝度２	*/
#define		ZBLT_LW			(PORT10_BIT | PORT09_BIT)	/* 低輝度	*/

/**   表示デバイス   ***/
#define		ZLCDTYP_MASK 	(PORT06_BIT | PORT05_BIT)
#define		ZLCDTPY_TFT	 	0				  			/* TFT		*/
#define		ZLCDTYP_STN	 	PORT05_BIT		  			/* STN		*/
#define		ZLCDTYP_EL	 	PORT06_BIT	  				/* EL		*/
#define		ZLCBTYP_MONO 	(PORT06_BIT | PORT05_BIT)	/*モノクロ	*/

/***   表示デバイスサイズ   ***/
#define		ZLCDSIZ_MASK	(PORT04_BIT | PORT03_BIT)
#define		ZLCDSIZ_800_600	0							/* 800 x 600	*/
#define		ZLCDSIZ_640_480	POR_03_BIT					/* 640 x 480	*/
#define		ZLCDSIZ_320_240	PORT04_BIT					/* 320 x 240	*/
#define		ZLCDSIZ_UNDEF	(PORT04_BIT | PORT03_BIT)	/* 未定義		*/

/***	関数定義	***/
/***	各種ﾎﾟｰﾄへwriteする		*/
error_code port_write(int, int);
error_code io_write(void *, u_int32, u_int32);

/***	各種ﾎﾟｰﾄからreadする	*/
error_code port_read(int, int);
error_code io_read(void *, u_int32 *, u_int32);

/***	ﾋﾟﾝ間ｼｮｰﾄ検査ｻﾌﾞﾙｰﾁﾝ		*/
error_code hw_ck_mem_sub(void *, int, Z_result *);
error_code hw_ck_from_mem_sub(void *, void *, int, Z_result *);

/***	ﾀｯﾁﾊﾟﾈﾙをopenする	*/
error_code open_touch(char *, MSG_MBOX_ID *, INP_DEV_ID *);

/***	ﾀｯﾁﾊﾟﾈﾙからreadする	*/
error_code read_touch(GFX_POS *, GFX_POS *, INP_PTR_SUBTYPE *, MSG_MBOX_ID);

/***	ﾀｯﾁﾊﾟﾈﾙをcloseする	*/
error_code close_touch(MSG_MBOX_ID, INP_DEV_ID);

/***	demoｴﾗｰ			*/
error_code demo_error(error_code ec, char *str, ...);


#define	ADDR_EI()	io_write( ( void * )0xB6000004 , 0x1f,DATA_C_16)

