//--------------------------------------------------------------------
//  (C)Copyright OMRON Corporation 2006
//  All Rights Reserved.
//--------------------------------------------------------------------

	void CFileNameUtil();

	int ToOrgFileName(char *strFileName , unsigned char *outFileName);
	int Base32Decode(unsigned char* ucFileName, int nInputLength, unsigned char* strFileName);
	int ToMBCS(char *str, unsigned char* pMBCS, int *nLength);

    static void split1stOctet(const unsigned char& ch1, unsigned char& b1, unsigned char& b2);
    static void split2ndOctet(const unsigned char& ch2, unsigned char& b2, unsigned char& b3, unsigned char& b4);
    static void split3rdOctet(const unsigned char& ch3, unsigned char& b4, unsigned char& b5);
    static void split4thOctet(const unsigned char& ch4, unsigned char& b5, unsigned char& b6, unsigned char& b7);
    static void split5thOctet(const unsigned char& ch5, unsigned char& b7, unsigned char& b8);

    static unsigned char set1stOctet(unsigned char& b1, unsigned char& b2);
    static unsigned char set2ndOctet(unsigned char& b2, unsigned char& b3, unsigned char& b4);
    static unsigned char set3rdOctet(unsigned char& b4, unsigned char& b5);
    static unsigned char set4thOctet(unsigned char& b5, unsigned char& b6, unsigned char& b7);
    static unsigned char set5thOctet(unsigned char& b7, unsigned char& b8);


// -----------------------------------------------------------------------
//  Helper methods
// -----------------------------------------------------------------------

inline void split1stOctet(const unsigned char& ch1, unsigned char& b1, unsigned char& b2)
{
    b1 = ch1 >> 3;
    b2 = (ch1 & 0x07) << 2;
}

inline void split2ndOctet(const unsigned char& ch2, unsigned char& b2, unsigned char& b3, unsigned char& b4)
{
    b2 |= (ch2 >> 6);  // combine with previous value
    b3 = (ch2 & 0x3E) >> 1;
	b4 = (ch2 & 0x01) << 4;
}

inline void split3rdOctet(const unsigned char& ch3, unsigned char& b4, unsigned char& b5)
{
    b4 |= (ch3 >> 4);  // combine with previous value
    b5 = (ch3 & 0x0F) << 1;
}

inline void split4thOctet(const unsigned char& ch4, unsigned char& b5, unsigned char& b6, unsigned char& b7)
{
    b5 |= (ch4 >> 7);  // combine with previous value
    b6 = (ch4 & 0x7C) >> 2;
    b7 = (ch4 & 0x03) << 3;
}

inline void split5thOctet(const unsigned char& ch5, unsigned char& b7, unsigned char& b8)
{
    b7 |= (ch5 >> 5);  // combine with previous value
    b8 = (ch5 & 0x1F);
}

inline unsigned char set1stOctet(unsigned char& b1, unsigned char& b2)
{
    return (b1 << 3) | (b2 >> 2);
}

inline unsigned char set2ndOctet(unsigned char& b2, unsigned char& b3, unsigned char& b4)
{
    return (b2 << 6) | (b3 << 1) | (b4 >> 4);
}

inline unsigned char set3rdOctet(unsigned char& b4, unsigned char& b5)
{
    return (b4 << 4) | (b5 >> 1);
}

inline unsigned char set4thOctet(unsigned char& b5, unsigned char& b6, unsigned char& b7)
{
    return (b5 << 7) | (b6 << 2) | (b7 >> 3);
}

inline unsigned char set5thOctet(unsigned char& b7, unsigned char& b8)
{
    return (b7 << 5) | b8;
}
