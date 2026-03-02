/** @file
	@brief データセット用バッファクラス（インターフェイス）・宣言部
*/

#ifndef  __CBUFFER_H__
#define  __CBUFFER_H__

/** @class
	@brief データセット用バッファクラス
*/
class CBuffer {
public:
	virtual ~CBuffer(){};
	///Initalize the buffer
	virtual  bool clear()=0;
	///Append BYTE to the end of buffer
	virtual  bool append(BYTE)=0;
	///Append WORD to the end of buffer
	virtual  bool append(WORD)=0;
	///Append DWORD to the end of buffer
	virtual  bool append(DWORD)=0;
	///Append BYTE[] to the end of buffer
	virtual  bool append(const BYTE[], int size)=0;
	///Append a string pointed by char * to the end of buffer
	virtual  bool append(const char *)=0;
	
	///Replace BYTE to the p position of buffer
	virtual  bool replace(int p, BYTE)=0;
	///insert WORD to the p position
	virtual  bool replace(int p,WORD)=0;
	///Replace DWORD to the p position
	virtual  bool replace(int p,DWORD)=0;
	///Replace BYTE[] to the p position
	virtual  bool replace(int p, const BYTE[], int size)=0;
	///Replace a string pointed by char * to the p position
	virtual  bool replace(int p, const char *)=0;

	///insert BYTE to the p position of buffer
	virtual  bool insert(int p, BYTE)=0;
	///insert WORD to the p position
	virtual  bool insert(int p,WORD)=0;
	///insert DWORD to the p position
	virtual  bool insert(int p,DWORD)=0;
	///insert BYTE[] to the p position
	virtual  bool insert(int p,const BYTE[], int size)=0;
	///insert a string pointed by char * to the p position
	virtual  bool insert(int p, const char *)=0;
	
	///The length of buffer in bytes
	virtual int getLen() const=0;
	///returns binary buffer that is up to maxsize in size
	virtual  int getBinBuf(const BYTE[], int maxsize)=0;
//  returns Ascii buffer that is up to maxsize in size
//	virtual  int GetASCBuf(char *, int maxsize)=0;
	/// allocate buffer to hold up to size bytes.
	virtual bool setBufLen(int size)=0;
	/// sort buf
	virtual bool sort(size_t size) = 0;
	/// search buf
	virtual int search(const void *sKey, size_t size) = 0;
	/// optimize buf
	virtual bool optimize(size_t size) = 0;
};
#endif //__CBUFFER_H_


