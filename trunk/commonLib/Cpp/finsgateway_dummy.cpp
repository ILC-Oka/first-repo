
#include "CprocCommonInclude.h"
#include <Fgw/EvtMem.h>
#include <Fgw/FgwProfile.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif



int read_line(FILE *fp, char *buffer)
{   int c = '\0';
    int i = 0;
     //Read one line from the source file
    while( (c = getc(fp)) != '\r' )
    {   if( c == EOF )          //return FALSE on unexpected EOF
            return 0;
    	buffer[i++] = (char)c;
    }
    c = getc(fp);
    return(1);
}

int get_private_profile_string(const char *section, const char *entry, const char *defaultvalue, char *value, int size, const char *file_name)
{
	FILE *fp = fopen(file_name, "r");
	char buffer[100] = {0};
	char *ep;
	char terminator = 0;
	ep = (char*)malloc( sizeof(char));
	char t_section[100] = {0};
	int len = strlen(entry);
	if (!fp) {
		return 0;
	}
	sprintf(t_section, "[%s]", section);  //Format the section name
	  //Read each line until section is matched of EOF is found.
	do {
		memset(buffer, 0, sizeof(buffer));
		if (!read_line(fp, buffer)) {
			fclose(fp);
			strncpy(value, defaultvalue != NULL?defaultvalue:&terminator, size);
			return (strlen(value));
		}
	} while (strcmp(buffer, t_section));
	 //Find the value for the specified key
	do {
		memset(buffer, 0, sizeof(buffer));
		if (!read_line(fp, buffer) || buffer[0] == '\0') {
			fclose(fp);
			strncpy(value, defaultvalue != NULL?defaultvalue:&terminator, size);
			return (strlen(value));
		}
	} while (strncmp(buffer, entry, len));
	ep = strrchr(buffer, '='); // Parse out the equal sign
	ep++;
	 //Copy up to buffer_len chars to buffer
	strncpy(value, ep, size - 1);

	value[size] = '\0';
//	fclose(fp);  //Clean up and return the amount copied
	return (strlen(value));
}

//event_id FinsGetEventId(void)
//{
//	return ( (event_id)0);
//}

//DWORD FgwError_getLastError()
//{
//	return 0;
//}
//
event_id WINAPI Fins_getEventHandle( HNET argHNet )
{
	return 0;
}

int Fins_getAndRemoveReceivedDataWithNoWait( HNET argHNet,LPFINSHEAD head,LPVOID message,DWORD messageLength)
{
	return 0;
}


//finsgateway
u_int32 APTProfile_getString(	const char * Section,
								const char * Entry,
								const char * defaultString,
								char * userBuffer,
								u_int32 userBufferSize,
								const char * iniFileName)
{
	int iRet = GetPrivateProfileString( Section, Entry, defaultString, userBuffer, (int)userBufferSize, iniFileName );
//================================================
//[NSV3 Porting]: to remove extra '\r' from buffer
//================================================
#ifdef _LINUX
	for(int i=0; userBuffer[i] != '\0'; i++)
	{
		if(userBuffer[i] == '\r')
		{
			userBuffer[i] = '\0';
		}
	}
#endif
	return iRet;
}

u_int32 APTProfile_getToken_TABLE(
								const char * Section,
								u_int32 NodeID,
								u_int32 index,
								const char * defaultString,
								char * userBuffer,
								u_int32 userBufferSize,
								const char * iniFileName)
{
	return 0;
}
													
u_int32 APTProfile_getNetID( const char * UnitName )
{
	return 0;
}
