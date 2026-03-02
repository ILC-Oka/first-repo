/**
	@file Setting.h
	@brief 設定ファイル読み込み
 *
 *  Created on: 2010/04/20
 *      Author: aimnext
 */

#ifndef SETTING_H_
#define SETTING_H_

#include "CommonDef.h"
#include "myprofile.h"

#include <cstring>
#include <FgwGenlib.h>
#include <FgwProfile.h>

const int MaxFileNameLen = 256;
const int MaxSectionLen	 = 32;
const int MaxEntryLen	 = 32;
const int MaxValueLen    = 32;

// scan Function used , when value is map / array / table -> ex: entry= ( key0, value0)(key1,value1),(key2,value2)... 
// caution bufVal will changed after scan , copy it to buffer first if you want the value not change;
class MapParser{
public :
	MapParser();
	virtual ~MapParser();
	
	bool setInput( char *input);
	bool next( char *key , char* val);
	bool next( char *key , int*  val);
	bool next( int  *key , char* val);
	bool next( int  *key , int*  val);

private :
   char mapTextBuf[ ( MaxValueLen*8 ) +1];
   char *mapTextPtr;
   char keyBuf[ MaxValueLen+1 ];
   char valBuf[	MaxValueLen+1 ];
};

class Setting {
public :
	Setting();
	virtual ~Setting();

	bool setSettingFile( const char* fileName);

	bool getVal(const char* section , const char *entry , int *value );
	bool getVal(const char* section , const char *entry , char *value , int bufLen);
	
	bool setVal(const char* section , const char *entry , int value);
	bool setVal(const char* section , const char *entry , const char *value); 
	
	// map<value1,value2> -> to get value2 ( getKey = false ) , we use value1 as comparison , and vice versa,o  
	bool getMapVal(	const char* section , const char *entry , const char* keyComp , char *val );
	bool getMapVal(	const char* section , const char *entry , const char* keyComp, int *val );
	bool getMapVal(	const char* section , const char *entry , int keyComp , char *val );
	bool getMapVal(	const char* section , const char *entry , int keyComp , int *val );
	
	bool getMapKey(	const char* section , const char *entry , char* key , const char *valComp );
	bool getMapKey(	const char* section , const char *entry , char* key , int valComp );
	bool getMapKey(	const char* section , const char *entry , int*  key , const char *valComp );
	bool getMapKey(	const char* section , const char *entry , int*  key , int valComp ); 
		

protected :
	static const int 	bufSize = MaxValueLen*8;
	char    	strBuf[ ( MaxValueLen*8 ) +1];
	const char  *defaultVal;

	char  		*settingFile;
	MapParser 	parser;
};


class HostSetting{
public :
	HostSetting();
	~HostSetting();

	bool setSettingFile(const char* fileName);
	// scan algorithm , find host that have  scanEntry and value == scanEntryVal
	void setScanParam(	const char *entry, 	const char *entryVal);
	void setScanParam(	const char *entry, 	int entryVal);
	
	// get current scanned host info
	bool getCurrentHostInfo(const char* entry , 	char *val);
	bool getCurrentHostInfo(const char* entry , 	int *val);

	// scan next host
	bool scanNext();
	   

private :
	Setting	*setting;

	char scanEntry[32];
	char scanEntryVal[32];
	char currentHostSection[32];

	int	 currentHostIdx;
	int  hostCount;
};

#endif /* SETTING_H_ */
