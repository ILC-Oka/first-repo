/** @file
	@brief OS-9共有メモリ処理クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "SharedMemory.h"
#include "nsconst.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
外部変数宣言
*/
///共有メモリエリア
memory_area* SharedMemory::data_area = NULL;

/** 
	@brief コンストラクタ
*/
SharedMemory::SharedMemory()
{
	if(data_area != NULL){
		return;
	}
	
//#ifdef _LINUX
	//とりあえず動かすための間に合わせ
	//data_area = (memory_area*)calloc(1, sizeof(memory_area*));
//#else
	u_int32 *mod_exec = NULL;
	mh_com  *mod_head = NULL;
	u_int16 attrev = mkattrevs(MA_REENT, 0); /* MA_REENT: module share */
	u_int16 tylang = 0;
	char* name;

	name = (char*)AREA_NAME;
	if( _os_link(&name, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0){
		data_area = (memory_area*)mod_exec;
	}else{
		exit(-1);
	}
//#endif
}

/** 
	@brief 共有リソースの破棄
*/
void SharedMemory::destroy()
{
	if(data_area == NULL) return;

//#ifdef _LINUX
	//free(data_area);
//#else
	char *name = (char*)AREA_NAME;
	u_int32 tylang = 0;
	_os_unload(name, tylang);
	data_area = NULL;
//#endif
}
