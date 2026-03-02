#ifndef _GWDB_H_
#define _GWDB_H_

#ifdef __cplusplus
extern "C" {
#endif

/*	GUI DataBase Object構造体	*/
typedef struct _GDBObject{
	short (*GDBReadFunc)( void *pData, void *pRead,unsigned long ulSize );
									/*	読出し関数へのポインタ	*/
	short (*GDBWriteFunc)( void *pData, void *pWrite,unsigned long ulSize );
									/*	書込み関数へのポインタ	*/
	void *pData;					/*	変数の実体へのポインタ	*/
	
	unsigned long ulSize;			/*	変数の実体のデータサイズ */
} GDBObject;

/* GUIデータベースオブジェクトの最大数 */
#define GDATABASE_OBJECT_NUM_MAX	((unsigned short)256)

short GWDBReadData( unsigned short usGDBID, void *pData, unsigned long ulSize );					/* GUIデータベースからの読出し	*/
short GWDBWriteData( unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify );	/* GUIデータベースへの書込み	*/

void GWDBRequestUpdate( void );																		/* GUIデータベース更新要求		*/

short GWDBInit( const GDBObject *pDBObject, unsigned short usGDBNum  );								/* GUIデータベース初期化		*/
void GWDBQuit( void );																				/* GUIデータベース終了			*/

#ifdef __cplusplus
};
#endif


#endif	/* _GWDB_H_ */

