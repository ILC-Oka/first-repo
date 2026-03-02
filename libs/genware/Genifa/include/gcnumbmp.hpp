#ifndef _GCNUMBMP_HPP_
#define _GCNUMBMP_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

#define MAX_DIGIT_NUM 32	/*桁数最大値*/

class GCNumbmp : public GCControl  
{
public:
	GCNumbmp();
	virtual ~GCNumbmp();

	virtual short ImportProperty( const GBaseWindowProperty *pImport );
	virtual void ExportProperty( GBaseWindowProperty *pExport );
	virtual void DrawControl( GCWDC *pDC );
	
//	virtual short IsCaptionOutOfBounds( void );
//	virtual short IsCaptionScrollFinish( void );
//	virtual short CalcStringRec( void );
	virtual short ChangeCalcMode( unsigned char ucMode );
	virtual short SetNumberString( GTCHAR* pNumString );
	virtual short GetNumberString( GTCHAR* pNumString, long lMaxCount );
	virtual short SetNumBitmapDataID( unsigned short usID );
	virtual unsigned short GetNumBitmapDataID( void );
	virtual short SetDigit( unsigned short usDigit );
	virtual unsigned short GetDigit( void );
	virtual void Delete( void );

	/*
	*	<summary>		:	GNumbmp用内部関数プロトタイプ宣言
	*
	*	<description>	:	GNumbmp用の内部関数のプロトタイプを宣言である。
	*						
	*						
	*/
	virtual short CalcStringRect( void );
	virtual void ConvertNumBitmapImageID( void );
	virtual short AllocWorkBuffer( void );
	virtual void FreeWorkBuffer( void );

protected:
	/* GCNumbmpのメンバ変数 */
	unsigned short m_usNumBitmapID;			/* ビットマップリソースID	*/
	unsigned short m_usDigit;					/* 表示桁数 */
	GTCHAR* m_pNumberString;					/* 表示文字列 */
	GRect* m_pStringRect;						/* 表示各桁矩形領域配列 */
	unsigned char m_ucAutoCalcMode;			/* 領域自動計算モード */
	unsigned short* m_pusImageID;				/* 表示各桁イメージID配列 */

	
	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCNUMBMP_HPP_ */
