/**
	@file Setting.cpp
	@brief 
 *
 *  Created on: 2010/04/20
 *      Author: aimnext
 */

#include "Setting.h"
#include "stdio.h"

Setting::Setting():defaultVal(""), settingFile( NULL ){}
Setting::~Setting() {}

/**
	@brief iniファイル名セット
*/
bool Setting::setSettingFile( const char* fileName)
{
	if(settingFile != NULL)
		delete[] settingFile;
	
	settingFile = new char [strlen(fileName)+1];
	if( settingFile == NULL ){
		return false;
	}

	strcpy( settingFile, fileName );
	return true;
}
	
/**
	@brief 値取得
*/
bool Setting::getVal(const char* section , const char *entry , int *value )
{
	if( getVal( section , entry , strBuf , bufSize ) ){
		uchar rsltLen = FgwStringToNumeric( strBuf , value , 0);
		if( rsltLen > 0 ){
			return true;
		}
	}

	return false; 		
}

/**
	@brief 値取得
*/
bool Setting::getVal(const char* section , const char *entry , char *value , int bufLen)
{
	if( settingFile == NULL ){
		return false;
	}

	GetPrivateProfileString( section , entry , defaultVal , value , bufLen , settingFile);

	return	strlen(value) > 0;
}
	
/**
	@brief 値取得
*/
bool Setting::setVal(const char* section , const char *entry , int value)
{
	sprintf( strBuf,"%d\n",value ); 
	return setVal( section ,entry , strBuf);
}

/**
	@brief 値取得
*/
bool Setting::setVal(const char* section , const char *entry , const char *value)
{
	if( settingFile == NULL ){
		return false;
	}

	uchar rsltLen =  WritePrivateProfileString( section, const_cast<char*>(entry), const_cast<char*> (value), settingFile);
	return	rsltLen > 0;
} 

/**
	@brief 値取得
*/
bool Setting::getMapVal(const char* section , const char *entry , const char* keyComp , char *val)
{
	if( !getVal( section , entry , strBuf , bufSize) )
		return false;

	char keyBuf[MaxValueLen+1];

	bool found =false;
	for ( parser.setInput( strBuf ) ; parser.next( keyBuf , val ) ; ){
		if( strcmp( keyBuf , keyComp ) == 0 ){
			found = true;
			break;
		}
	} 
	if( found )
		return true;
	else{
		strcpy( val ,"");
		return false;
	} 
}

/**
	@brief 値取得
*/
bool Setting::getMapVal(const char* section , const char *entry , const char* keyComp, int *val)
{
	if( !getVal( section , entry , strBuf , bufSize) )
		return false;

	char keyBuf[MaxValueLen+1];

	bool found =false;
	for ( parser.setInput( strBuf ) ; parser.next( keyBuf , val ) ; ){
		if( strcmp( keyBuf , keyComp ) == 0 ){
			found = true;
			break;
		}
	} 
	if( found )
		return true;
	else{
		*val = 0;
		return false;
	} 	
}

/**
	@brief 値取得
*/
bool Setting::getMapVal(const char* section , const char *entry , int keyComp , char *val)
{
	if( !getVal( section , entry , strBuf , bufSize) )
		return false;

	int keyBuf;

	bool found =false;
	for ( parser.setInput(strBuf) ; parser.next(&keyBuf , val) ; ){
		if( keyBuf == keyComp ){
			found = true;
			break;
		}
	} 
	if (found)
		return true;
	else {
		strcpy(val ,"");
		return false;
	} 
}

/**
	@brief 値取得
*/
bool Setting::getMapVal(const char* section , const char *entry , int keyComp , int *val)
{
	if (!getVal(section , entry , strBuf , bufSize))
		return false;

	int keyBuf;

	bool found =false;
	for ( parser.setInput(strBuf) ; parser.next(&keyBuf , val) ; ){
		if (keyBuf == keyComp) {
			found = true;
			break;
		}
	} 
	if (found)
		return true;
	else{
		*val = 0;
		return false;
	} 
}

/**
	@brief キー取得
*/
bool Setting::getMapKey(const char* section, const char *entry, char* key, const char *valComp)
{
	if (!getVal(section, entry, strBuf, bufSize))
		return false;

	char valBuf[MaxValueLen+1];

	bool found =false;
	for ( parser.setInput( strBuf ) ; parser.next( key , valBuf ) ; ){
		if( strcmp( valBuf , valComp ) == 0 ){
			found = true;
			break;
		}
	} 
	if( found )
		return true;
	else{
		strcpy( key ,"");
		return false;
	} 
}

/**
	@brief キー取得
*/
bool Setting::getMapKey(const char* section, const char *entry, char* key, int valComp)
{
	if (!getVal( section , entry , strBuf , bufSize))
		return false;

	int valBuf;

	bool found =false;
	for (parser.setInput(strBuf) ; parser.next(key , &valBuf) ; ){
		if (valBuf == valComp) {
			found = true;
			break;
		}
	} 
	if ( found )
		return true;
	else {
		strcpy(key ,"");
		return false;
	}
}

/**
	@brief キー取得
*/
bool Setting::getMapKey(const char* section , const char *entry , int*  key , const char *valComp)
{
	if (!getVal( section , entry , strBuf , bufSize))
		return false;

	char valBuf[MaxValueLen+1];

	bool found =false;
	for (parser.setInput( strBuf ) ; parser.next( key , valBuf ) ;){
		if (strcmp(valBuf , valComp) == 0) {
			found = true;
			break;
		}
	} 
	if (found)
		return true;
	else{
		*key = 0;
		return false;
	} 

}

/**
	@brief キー取得
*/
bool Setting::getMapKey(const char* section , const char *entry , int*  key , int valComp)
{
	if (!getVal( section , entry , strBuf , bufSize))
		return false;

	int valBuf;

	bool found =false;
	for (parser.setInput( strBuf ) ; parser.next( key , &valBuf ) ;) {
		if (valBuf == valComp) {
			found = true;
			break;
		}
	} 
	if (found)
		return true;
	else {
		*key = 0;
		return false;
	}

} 

// -------------------------- Map text Parser --------------------------------

MapParser::MapParser(){}
MapParser::~MapParser(){}

bool MapParser::setInput( char *inputBuf){
	memset(mapTextBuf,0,MaxValueLen*8 + 1);
	if( strlen(inputBuf) > MaxValueLen*8 ){
		return false;
	}else{
		strcpy(mapTextBuf,inputBuf);
		mapTextPtr = mapTextBuf;
		return true;
	}
}

bool MapParser::next(char *key , char *val){
	strcpy(key,"");
	strcpy(val,"");

	// get 1st value
	mapTextPtr = strtok( mapTextPtr , ",(\n ");
	if( mapTextPtr == NULL )
		return false;
	// set 1st value
   	strcpy(key , mapTextPtr); 
	
	// get 2nd value
	mapTextPtr = strtok( NULL , ")\n ");
	if( mapTextPtr == NULL )
		return false;
	strcpy(val , mapTextPtr);
	
	mapTextPtr = NULL;
	return true; 
}

bool MapParser::next( char *key , int* val){
	if( next( key , valBuf )){
		sscanf( valBuf , "%d", val);
		return true;
	}
	else
		return false; 
}
bool MapParser::next( int  *key , char* val){
	if( next( keyBuf , val )){
		sscanf( keyBuf , "%d", key);
		return true;
	}
	else
		return false;
}
bool MapParser::next( int  *key , int*  val){
	if( next( keyBuf , valBuf )){
		sscanf( keyBuf , "%d", key);
		sscanf( valBuf , "%d", val);
		return true;
	}
	else
		return false;
}



// -------------------------- Host Setting --------------------------------
HostSetting::HostSetting():setting(NULL),currentHostIdx(0),hostCount(0){
	setting = new Setting();
}
HostSetting::~HostSetting(){
	if( setting != NULL)
		delete setting;
}

bool HostSetting::setSettingFile(const char* fileName){
	
	setting->setSettingFile(fileName);
	return	setting->getVal( HostCountSection , HostCountEntry , &hostCount );
}


void HostSetting::setScanParam( const char *entry, 	const char *val){
	strcpy( scanEntry ,    entry);
	strcpy( scanEntryVal , val); 
}

void HostSetting::setScanParam( const char *entry, 	int val){
	char intToStrBuf[MaxValueLen + 1];
	sprintf(intToStrBuf,"%d",val);
	strcpy( scanEntry ,    entry);
	strcpy( scanEntryVal , intToStrBuf);
}

bool HostSetting::getCurrentHostInfo(const char* entry , 	char *val)
{
	return	setting->getVal( currentHostSection , entry ,val , MaxValueLen );
}

bool HostSetting::getCurrentHostInfo(const char* entry , 	int *val)
{
	return	setting->getVal( currentHostSection , entry ,val);
}


bool HostSetting::scanNext()
{
	char valBuf[MaxValueLen + 1];
	bool found = false;
	do{
		currentHostIdx++;
		sprintf( currentHostSection , HostSection,currentHostIdx );
		if ( setting->getVal( currentHostSection , scanEntry ,  valBuf, MaxValueLen ) ){
			if( strcmp( scanEntryVal , valBuf ) == 0 ){
				found = true;
			}
		} 
	}while( !found && currentHostIdx <= hostCount );
	
	return	found;
}
