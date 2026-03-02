/** @file
	@brief SBSWモニタデータ取得用・宣言部
*/
#ifndef __SBSW_DATA_GET_H__
#define __SBSW_DATA_GET_H__

#include "SBSWDataMemory.h"

/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SBSWDataGet{
public:
	SBSWDataGet(SharedMemory*  smem):mem(smem){}
	virtual bool get(unsigned short _id, unsigned char *_buf){
		return mem->get(_id, _buf);
	}
	virtual int  getHostId() = 0;
	virtual ~SBSWDataGet(){}
private:
	SharedMemory  *mem;
};

/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SBDataGet : public SBSWDataGet {
public:
	SBDataGet():SBSWDataGet(&sbData){}
	virtual int  getHostId(){return SB_HOST_ID;}
	virtual ~SBDataGet(){}
private:
	SBDataMemory   sbData;
};

/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SWDataGet : public SBSWDataGet {
public:
	SWDataGet():SBSWDataGet(&swData){}
	virtual int  getHostId(){return SW_HOST_ID;}
	virtual ~SWDataGet(){}
private:
	SWDataMemory   swData;

};

#endif //__SBSW_DATA_GET_H__
