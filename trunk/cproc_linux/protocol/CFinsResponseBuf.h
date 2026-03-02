/** @file
	@brief Finsレスポンスバッファクラス・宣言部
*/

#ifndef  ___CFINS_RESOPNSE_BUF_H___
#define  ___CFINS_RESOPNSE_BUF_H___

#include "RunMemory.h"
#include "CNSError.h"


/** @class
	@brief レスポンスバッファクラス(インターフェース)
*/
class CNSResponseBuf {
public:
	/// コンストラクタ
	CNSResponseBuf(SharedMemory *_memory, CNSComError *_err):
	memory(_memory), err(_err){}
	/// レスポンスデータ書き込み
	virtual int write(unsigned short id, const BYTE* data, int cmd, int proc)
		{ return memory->set(id, data, cmd, proc); }
	/// レスポンスデータ書き込み(Bit)
	virtual int writeBit(unsigned short id, short place, WORD data, int cmd, int proc)
		{ 
			BYTE buf[2];
			memory->get(id, buf, proc);
			short dst = BIN2SHORT((char*)buf);
			dst = (data) ? dst | place : dst & ~place;
			return memory->set(id, (BYTE *)&dst, cmd, proc);
		}
	virtual int write(unsigned short id, const BYTE* data, int proc)
		{ return memory->set(id, data, proc); }
	/// レスポンスデータ書き込み(Bit)
	virtual int writeBit(unsigned short id, short place, WORD data, int proc)
	{
		BYTE buf[2];
		memory->get(id, buf, proc);
		short dst = BIN2SHORT((char*)buf);
		dst = (data) ? dst | place : dst & ~place;
		return memory->set(id, (BYTE *)&dst, proc);
	}

	virtual int writeBitMulti(unsigned short id, unsigned short bitMask, WORD data, int cmd, int proc)
	{
		BYTE buf[2];
		memory->get(id, buf, proc);
		short dst = BIN2SHORT((char*)buf);
		dst = (dst & ~bitMask) | data;
		return memory->set(id, (BYTE *)&dst, cmd, proc);
	}

	/// エラー情報書き込み
	virtual bool setError( int _type, short _host, BYTE* _data, int proc){
		return err->set( _type, _host, _data, proc );
	}
	/// エラー情報書き込み
	virtual bool setError(int _type, short _host, BYTE* _data,  BYTE* finsAddr, int proc){
		return err->set(_type, _host, _data, finsAddr, proc);
	}
	virtual ~CNSResponseBuf(){}
private:
	SharedMemory *memory;  ///< モニターデータ用共有メモリアクセスオブジェクト
	CNSComError *err;  ///< エラー情報用共有メモリアクセスオブジェクト
};

/** @class
	@brief レスポンスバッファクラス(通常)
*/
class CFinsResponseBuf : public CNSResponseBuf{
public:
	///コンストラクタ
	CFinsResponseBuf():CNSResponseBuf(&runMemory, &err){}
	virtual ~CFinsResponseBuf(){}
private:
	RunMemory runMemory;  ///< Run-Cproc間共有メモリ
	CNSError  err;  ///<  Run-Cproc間エラー情報共有インターフェイス
};


#endif //___CFINS_RESOPNSE_BUF_H___
