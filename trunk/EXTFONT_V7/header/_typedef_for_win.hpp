///	@file
///	@brief	Windows 32bit 環境で OS9 を一部エミュレートするための型定義、マクロ定義、ユーティリティ関数を含みます
///	@author	TAKAHASHI Daisuke (OMRON HMI)

#pragma once

#if defined(_WIN32)

#include <stdlib.h>
typedef unsigned long       DWORD;
typedef unsigned char       BYTE;
typedef unsigned short      WORD;
typedef float               FLOAT;
typedef double              DOUBLE;
typedef FLOAT               *PFLOAT;
typedef int                 INT;
typedef unsigned int        UINT;
typedef unsigned int        *PUINT;
typedef void				*PVOID;

typedef DWORD				COLORREF;

//#include <windows.h>

	///	符号なし8ビット整数型
	/*typedef unsigned __int8		u_int8;
	///	符号なし16ビット整数型
	typedef unsigned __int16	u_int16;
	///	符号なし32ビット整数型
	typedef unsigned __int32	u_int32;
	///	符号つき8ビット整数型
	typedef          __int8		  int8;
	///	符号つき16ビット整数型
	typedef          __int16	  int16;
	///	符号つき32ビット整数型
	typedef          __int32	  int32;
	///	符号なしキャラクタ型
	typedef unsigned char       u_char;
	///	OS9のエラーコード型
typedef unsigned int   u_int32;
typedef unsigned short u_int16;
typedef unsigned char   u_int8;
typedef int 	int32;
typedef short	int16;
typedef u_int32 signal_code;
typedef u_int32 process_id;
typedef u_int32 error_code;
#define _SIZE_T		unsigned long
typedef	_SIZE_T		size_t;
#define SUCCESS 	0
#define NULL 0
	///	@note 0は成功、それ以外の値は何らかのエラーを示す
	//typedef unsigned __int32	error_code;
	///	MAUIの座標を示す型をエミュレートします
	/*typedef unsigned __int32	GFX_DIMEN;
	///	MAUIの描画コンテキスト型をエミュレートします
	typedef HDC					DRW_CONTEXT_ID;
	///	MAUIのピクセル値型をエミュレートします
	typedef COLORREF			GFX_PIXEL;
	///	MAUIのコーディングメソッド型
	typedef unsigned __int32	GFX_CM;*/
typedef u_int32 GFX_CM;
typedef int32 GFX_POS;			/* X or Y coordinate in pixels */
typedef u_int32 GFX_DIMEN;		/* Width or Height in pixels */
typedef int32 GFX_OFFSET;		/* X or Y coordinate in pixels */
typedef u_int32 GFX_PIXEL;		/* Pixel value */
typedef int32 GFX_ANGLE;		/* Angle in 64ths of a degree */

typedef u_int32 GFX_RGB;		/* RGB color */
typedef u_int32 GFX_YUV;		/* YUV color */
typedef u_int32 GFX_A1_RGB;		/* RGB color with alpha flag */
typedef u_int32 GFX_YCBCR;		/* YCbCr color */
typedef u_int32 GFX_1A7_RGB;	/* RGB color with alpha flag & value */
typedef u_int32 GFX_1A7_YCBCR;	/* YCbCr color with alpha flag & value */
typedef int BOOLEAN;

typedef int WIN_MSG_MASK;

typedef void * INP_DEV_ID;
typedef void * WIN_DEV_ID;
typedef void * GFX_DEV_ID;
typedef void * GFX_VPORT_ID;
typedef void * GFX_CURSOR_ID;
	///	MAUIのドローマップをエミュレートします
	///	@note	Windows環境で必要な最小限のメンバのみ含みます。<!--
	///		-->このため、この GFX_DMAP 型の宣言は、MAUI のものとは異なります。
	typedef struct {
		GFX_CM		coding_method;
		GFX_DIMEN	width;
		GFX_DIMEN	height;
		u_int32		line_size;
		void*		pixmem;
	}							GFX_DMAP;

	///	OS9 の owner_id 型をエミュレートします
	typedef unsigned __int32	owner_id;
	
	///	関数の成功を意味します
#define SUCCESS						(0)
	///	未対応のサービスエラーを意味します
#define EOS_UNKSVC					(-1)
	///	コーディングメソッド（モノクロビットマップ）
#define GFX_CM_1BIT					(1)
#define GFX_CM_4BIT					(4)
	///	コーディングメソッド（RGB555）
#define GFX_CM_RGB555				(15)
	///	コーディングメソッド（RGB565）
#define GFX_CM_RGB565				(16)
	///	コーディングメソッド（RGB655）
#define GFX_CM_RGB655				(17)
	///	コーディングメソッド（RGB888）
#define GFX_CM_RGB888				(24)
	///	コーディングメソッド（64バイト境界にアライメントされている）
	///	@note GFX_CM_1BIT, GFX_CM_RGBxxx との OR で指定します
#define GFX_CM_4BIT_64BYTE_ALIGN		(0x9C000004)
	///	コーディングメソッド（4バイト境界にアライメントされている）
	///	@note GFX_CM_1BIT, GFX_CM_RGBxxx との OR で指定します
#define GFX_CM_4BIT_4BYTE_ALIGN		(0x98000004)

	///	符号なし16ビット整数のバイトオーダーを逆転した値を返します
	inline u_int16 inverse_byte_order(u_int16 src)
	{
		return ((src << 8) & 0xFF00)  |  ((src >> 8) & 0x00FF);
	}
	///	符号なし32ビット整数のバイトオーダーを逆転した値を返します
	inline u_int32 inverse_byte_order(u_int32 src)
	{
		return ((src << 24) & 0xFF000000) |
			   ((src <<  8) & 0x00FF0000) |
			   ((src >>  8) & 0x0000FF00) |
			   ((src >> 24) & 0x000000FF);
	}

#endif

#ifdef _LINUX
	///	�����Ȃ�16�r�b�g�����̃o�C�g�I�[�_�[���t�]�����l��Ԃ��܂�
	inline u_int16 inverse_byte_order(u_int16 src)
	{
		return ((src << 8) & 0xFF00)  |  ((src >> 8) & 0x00FF);
	}
	///	�����Ȃ�32�r�b�g�����̃o�C�g�I�[�_�[���t�]�����l��Ԃ��܂�
	inline u_int32 inverse_byte_order(u_int32 src)
	{
		return ((src << 24) & 0xFF000000) |
				((src <<  8) & 0x00FF0000) |
				((src >>  8) & 0x0000FF00) |
				((src >> 24) & 0x000000FF);
	}

	inline unsigned long long inverse_byte_order(unsigned long long src)
	{
//		src = ((src << 40) & 0x0000FF0000000000) |
//				((src << 24) & 0x00000FF000000000) |
//				((src << 40) & 0xFF00000000000000) |
//				((src << 24) & 0x00FF000000000000) |
//				((src >> 40) & 0x0000000000FF0000) |
//				((src >> 24) & 0x00000000FF000000) |
//				((src >> 40) & 0x00000000000000FF) |
//				((src >> 24) & 0x000000000000FF00);
		return ((src << 56) & 0xFF00000000000000) |
				((src << 40) & 0x00FF000000000000) |
				((src << 24) & 0x0000FF0000000000) |
				((src << 8) & 0x000000FF00000000) |
				((src >> 8) & 0x00000000FF000000) |
				((src >> 24) & 0x0000000000FF0000) |
				((src >> 40) & 0x000000000000FF00) |
				((src >> 56) & 0x00000000000000FF);
	}

	inline u_int32 inverse_2byte_order(u_int32 src)
	{
		return ((src << 16) & 0xFFFF0000) |
				//((src <<  8) & 0x00FF0000) |
				//((src >>  8) & 0x0000FF00) |
				((src >> 16) & 0xFFFF);
	}

#endif
