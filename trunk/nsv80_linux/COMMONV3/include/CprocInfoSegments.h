/** @file
	@brief メッセージ通信用定義：CIP通信テスト用、CIP-FINSカプセル化用
	@brief (Run⇔Cprocプロセス間通信I/F)
*/
#ifndef ___CPROCINFOSEGMENTS_H___
#define ___CPROCINFOSEGMENTS_H___

/** @class セグメント(char[]配列)の連なりを制御するためのクラス
	@brief seg0[segSize[0]], seg1[segSize[1]], seg2[segSize[2]];
*/
class CprocInfoSegments {
private:
	static const int MaxSegNum = 3;

	char*	segBuf;		// BYTE	seg0[segSize[0]], seg1[segSize[1]], seg2[segSize[2]];

	int		segNum;
	int		segSize[MaxSegNum];

public:
	//コンストラクタ
	CprocInfoSegments();
	CprocInfoSegments( char* _segBuf, int _segNum ){
		segBuf = _segBuf;
		segNum = _segNum;
	}

	// セグメント個数
	int  getSegNum(){
		return segNum;
	}
	void setSegNum(int _segNum ){
		segNum = _segNum;
	}

	// 指定セグメントのサイズ
	int  getSegSize(int index ){
		return segSize[index];
	}
	void setSegSize(int index, int size ){
		segSize[index] = size;
	}

	// 指定セグメントのバッファ先頭のオフセット
	int getSegOffset( int index ){
		int		offset = 0;
		for ( int ii = 1; ii <= index; ii++ ){
			offset += getSegSize( ii - 1 );
		}
		return	offset;
	}

	// 全セグメントのデータサイズの和
	int  getAllSegSize(){
		return	getSegOffset( getSegNum() );
	}

	// 指定セグメントの先頭ポインタ
	char* ptrSegment( int index ){
		return segBuf + getSegOffset( index );
	}

	// 指定セグメントからデータをコピー
	void getSegment( int index, char* dst, int size ){
		if ( size < 0 ){
			size = getSegSize( index );
		}
		memcpy( dst, ptrSegment( index ), size );
	}

	// 指定セグメントにデータをコピー
	void setSegment( int index, char* src, int size ){
		if ( size < 0 ){
			size = getSegSize( index );
		}
		memcpy( ptrSegment( index ), src, size );
	}

	// 指定セグメント全体をゼロクリア
	void clrSegment( int index ){
		memset( ptrSegment( index ), 0, getSegSize( index ) );
	}

	//デストラクタ
	~CprocInfoSegments(){
	}
};

#endif	//___CPROCINFOSEGMENTS_H___
