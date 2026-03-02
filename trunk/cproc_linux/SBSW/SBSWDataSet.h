/** @file
	@brief SBSWモニタデータ取得用・宣言部
*/
#ifndef __SBSW_DATA_SET_H__
#define __SBSW_DATA_SET_H__

#include "SBSWDataMemory.h"


/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SBSWDataSet{
public:
	SBSWDataSet(SharedMemory* _mem):mem(_mem){}
	virtual bool set(unsigned short _id, const BYTE *_buf){
		return mem->set(_id, _buf);
	}
	virtual WORD  getAddrValue(const BYTE* _buf) = 0;
	virtual ~SBSWDataSet(){}
private:
	SharedMemory  *mem;
};

/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SBDataSet : public SBSWDataSet {
public:
	SBDataSet():SBSWDataSet(&sbData){}
	virtual WORD  getAddrValue(const BYTE* _buf){
		WORD tmp;
		tmp = (_buf[0] & 0xff) << 8;
		tmp += (_buf[1] & 0xff);
		tmp *= 16;
		tmp += (_buf[2] & 0xff);

		return tmp;
	}
	virtual ~SBDataSet(){}
private:
	SBDataMemory   sbData;
};

/** @class
	@brief SBSWモニタデータ取得用クラス・宣言部
*/
class SWDataSet : public SBSWDataSet {
public:
	SWDataSet():SBSWDataSet(&swData){}
	virtual WORD  getAddrValue(const BYTE* _buf){
		WORD tmp;
		tmp = (_buf[0] & 0xff) << 8;
		tmp += (_buf[1] & 0xff);
		return tmp;
	}
	virtual ~SWDataSet(){}
private:
	SWDataMemory   swData;

};

#endif //__SBSW_DATA_SET_H__
