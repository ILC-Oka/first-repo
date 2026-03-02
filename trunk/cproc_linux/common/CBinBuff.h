/** @file
	@brief データセット用バッファクラス（インターフェイス）・宣言部
*/

#ifndef  __CBINBUFF_H__
#define  __CBINBUFF_H__


#include "CBuffer.h"


const int  NO_DATA = 0;
const int  DEFALT_DATA_LEN = 1024;

/** @class
	@brief バイナリデータセット用バッファクラス
*/
class CBinBuff : public CBuffer{
public:
	///Initalize the buffer
	virtual  bool clear();
	///append BYTE to the end of buffer
	virtual  bool append(BYTE);
	///append WORD to the end of buffer
	virtual  bool append(WORD);
	///append DWORD to the end of buffer
	virtual  bool append(DWORD);
	///append BYTE[] to the end of buffer
	virtual  bool append(const BYTE[], int size);
	///append a string pointed by char * to the end of buffer
	virtual  bool append(const char *);
	
	///insert BYTE to the p position of buffer
	virtual  bool insert(int p, BYTE);
	///insert WORD to the p position
	virtual  bool insert(int p,WORD);
	///insert DWORD to the p position
	virtual  bool insert(int p,DWORD);
	///insert BYTE[] to the p position
	virtual  bool insert(int p, const BYTE[], int size);
	///insert a string pointed by char * to the p position
	virtual  bool insert(int p, const char *);

	///replace BYTE to the p position of buffer
	virtual  bool replace(int p, BYTE);
	///replace WORD to the p position
	virtual  bool replace(int p,WORD);
	///replace DWORD to the p position
	virtual  bool replace(int p,DWORD);
	///replace BYTE[] to the p position
	virtual  bool replace(int p, const BYTE[], int size);
	///replace a string pointed by char * to the p position
	virtual  bool replace(int p, const char *);

	
	///The length of buffer in bytes
	virtual int getLen() const {return m_len;};
	///returns binary buffer that is up to maxsize in size
	virtual int getBinBuf(const BYTE[], int maxsize);
//  returns Ascii buffer that is up to maxsize in size
//	virtual int GetASCBuf(char *, int maxsize);
	///allocate buffer to hold up to size bytes.
	virtual bool setBufLen(int size);
	///
	virtual bool extBufLen(int size);
	///internal use only, should not call this method in app, may be removed in future
	virtual const BYTE* getBuffer()const {return m_buf;}
	///Test if the buffer is the same as toBeCompared
	virtual bool isEqual(BYTE toBeCompared[] , int size);
	/// sort buf
	virtual bool sort(size_t size);
	/// search buf
	virtual int search(const void *sKey, size_t size);
	/// optimize buf
	virtual bool optimize(size_t size);

	CBinBuff();
	CBinBuff(int maxsize);
	CBinBuff(const CBinBuff &);
	CBinBuff & operator=(const CBinBuff &);
	virtual ~CBinBuff();
private:
	void allocateBuf(int size);
	bool reAllocateBuf(int size);
	void freedBuf();
	BYTE* m_buf;
	///length of m_buf
	int m_len;
	///Max_length of m_buf
	unsigned int m_maxsize;
	///sizeof offset
	int add_offset;
	bool maxSizeCheck( int t_size );
	bool appendData(char* data, int size );
	bool replaceData(int pnt, char* data, int size);
	bool insertData(int pos, char* data, int size);
//	int	 bufComp(const BYTE *src, const BYTE *dst);
	
};

#endif //__CBINBUFF_H__
