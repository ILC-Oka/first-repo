/*
 *	(c) Copyright OMRON Corporation 1994-99
 *		All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/stat.h>

#include "FgwGenlib.h"

extern char* strrev(char* str);		//FgwGenlib.h

//--------------------------------------------
//--------------------------------------------
FILE * _openPrivateProfile(const char *filename, char* mode)
{
	//------------------------
	//check file existance
	//------------------------
	{
		struct stat fileStat;

		if ( stat(filename, &fileStat) == 0 )
		{
			//---------------------------------
			// open the file on current directory
			//---------------------------------
			FILE*	fp = fopen(filename, mode);
			if ( fp != NULL )
			{
				return fp;
			}
		}
	}

	//---------------------------------
	// open the file on default directory
	//---------------------------------
	{
		char gActualFilename[MAX_PATH];

		sprintf( gActualFilename, cFGWPROFILE_DEFAULTDIRECTORY "%s", filename);
		return fopen(gActualFilename, mode);
	}
}
//--------------------------------------------
//--------------------------------------------
BOOL WritePrivateProfileString(
	const char* section,
	const char* entry,
	const char* value,
	const char* fileName
	)
{
	char	buf[cFGWPROFILE_BUFFSIZE];
	char	workBuf[cFGWPROFILE_BUFFSIZE];
	FILE *fp;
	FILE *fpCopy;
	char *currentSection = NULL;
	char *currentEntry = NULL;
	register char *bp = buf;
	register char *tmpp;
	BOOL	bWrittenNewLine = FALSE;
	short	nextLine = 0;			//	Add by hatuno.

	fp = _openPrivateProfile(fileName, "r");
	if ( fp == NULL )
	{
		return FALSE;
	}

	//open the copy file
	fpCopy = tmpfile();
	if ( fpCopy == NULL )
	{
		fclose(fp);
		return FALSE;
	}

	while ( ! feof(fp) )
	{
		//read a line data
		bp = fgets(buf, sizeof(buf), fp);
		if ( bp == NULL )
			break;

		memcpy(workBuf, buf, sizeof(buf));
		bp = workBuf;

		//printf("read: %s", bp);

		bp += strspn(bp, " \t\r\n");

		switch( *bp )
		{
		case '\0':
			fputs(buf, fpCopy);
			break;

		case '[': /*SECTION DEFINITION*/
		{
			if ( currentSection != NULL && currentEntry == NULL )
			{
				fprintf(fpCopy, "%s=%s\r\n", entry, value);
				bWrittenNewLine = TRUE;
			}

			//
			bp++;
			tmpp = strchr(bp, ']');
			if ( tmpp == NULL )
			{
				fprintf(stderr, "Invalid Section: %s",buf);
				break;
			}
			*tmpp = '\0';

			//printf("get section:%s\n", bp);

			if ( strcmp( bp, section ) )
			{
				currentSection = NULL;
				fputs(buf, fpCopy);
			}
			else
			{
				currentSection = bp;
				fputs(buf, fpCopy);

				//write a new entry
				if ( entry == NULL )
				{
					fprintf(fpCopy, "%s\r\n", value);
					currentEntry = (char *)value;
					bWrittenNewLine = TRUE;
				}
			}
			break;
		}

		case ';': /* COMMENT */
			fputs(buf, fpCopy);
			break;

		default:  /* Maybe ENTRY */
			{
				if ( currentSection == NULL )
				{
					fputs(buf, fpCopy);
					break;
				}

				if ( entry == NULL )
					break;

				//printf("inSection: %s", bp);

				if( nextLine == 1 )
				{
					/*
					+-------------------- Cut last space ---------------+
					*/
					strrev(bp);
					bp = FgwString_cutHeadSpace(bp);
					strrev(bp);

					/*
					+-------------------- Check next line ---------------+
					*/
					if( bp[strlen(bp)-1] != ',' )
					{
						nextLine = 0;
					}
					break;
				}

				tmpp = strtok( workBuf, "=\r\n");
				{
					/*CUT LAST SPACE */
					int pos;
					strrev(tmpp);
					pos = strspn(tmpp, " \r\t");
					strrev(tmpp);
					if ( pos != 0)
						*(tmpp+strlen(tmpp)-pos) = '\0';
				}

				//printf("\t1st Token: %s,\n",tmpp);
				if ( strcmp( tmpp, entry ) )
				{
					fputs(buf, fpCopy);
					break;
				}

				//----- For warning. currentEntry = entry;
				currentEntry = (char *)entry;
				fprintf(fpCopy, "%s=%s\r\n", entry, value);
				bWrittenNewLine = TRUE;
				//	Add by hatuno. '99-12-26
				/*
				+-------------------- Cut last space ---------------+
				*/
				strrev(buf);
				bp = FgwString_cutHeadSpace(buf);
				strrev(buf);
				if( buf[strlen(buf)-2] == 0x2C )
				{
					nextLine = 1;
				}
				//	Add by hatuno. '99-12-26
				break;
			}
		}
	}
	if ( currentSection != NULL && currentEntry == NULL )
	{
		if ( entry == NULL )
			fprintf(fpCopy, "%s\r\n", value);
		else
			fprintf(fpCopy, "%s=%s\r\n", entry, value);
		bWrittenNewLine = TRUE;
	}
	//
	if ( ! bWrittenNewLine )
	{
		fprintf(fpCopy, "[%s]\n", section);
		if ( entry != NULL )
			fprintf(fpCopy, "%s=%s\r\n", entry, value);
		else
			fprintf(fpCopy, "%s\r\n", value);

		bWrittenNewLine = TRUE;
	}

	fclose(fp);

	////COPY tmpfile to ini file
	fp = _openPrivateProfile(fileName, "w");
	if ( fp == NULL )
	{
		return FALSE;
	}

	rewind(fpCopy);

	while ( ! feof(fpCopy) )
	{
		//read a line data
		bp = fgets(buf, sizeof(buf), fpCopy);
		if ( bp == NULL )
			break;

		fputs(buf, fp);
	}

	fclose(fpCopy);
	fclose(fp);

	return TRUE;
}
//--------------------------------------------
//--------------------------------------------
int GetPrivateProfileString(
	const char*section,
	const char*entry,
	const char*defaultString,
	char *userbuf,
	int userbuflen,
	const char*filename
	)
{
	FILE *fp;
	char *currentSection = NULL;
	char	buf[cFGWPROFILE_BUFFSIZE];
	register char *bp = buf;
	register char *tmpp;
	register char *ubp = userbuf;
	int		remain_len = userbuflen;
	BOOL	inNoEntrySection = FALSE;
	short	nextLine = 0;

	if ( userbuf != NULL )
	{
		*userbuf = '\0';
	}

	memset( buf, 0x0, sizeof( buf ) );

	fp = _openPrivateProfile(filename, "r");
	if ( fp == NULL )
	{
		if ( defaultString == NULL )
			return 0;

		if ( userbuf != NULL )
		{
			strncpy( userbuf, defaultString, userbuflen);
			return strlen(userbuf);
		}
		else
		{
			return strlen(defaultString);
		}
	}

	while ( ! feof(fp) )
	{
		bp = fgets(buf, sizeof(buf), fp);
		if ( bp == NULL )
			break;

		bp += strspn(bp, " \t\r\n");
		switch( *bp )
		{
			case '[': /*SECTION DEFINITION*/
			{
				bp++;
				tmpp = strchr(bp, ']');
				if ( tmpp == NULL ){
					fprintf(stderr, "Invalid Section: %s",buf);
					break;
				}
				*tmpp = '\0';
				if ( strcmp( bp, section ) )
				{
					currentSection = NULL;
					if ( inNoEntrySection)
					{
						inNoEntrySection = FALSE;
#ifdef DEBUG
						printf( "[Profile]	Goto Label.\n" );
#endif
						goto Label;
					}
				}
				else 
				{
					currentSection = bp;
					if ( entry == NULL )
						inNoEntrySection = TRUE;
				}
				break;
			}
			case ';': /* COMMENT */
				break;

			case '\0':
				if ( ! inNoEntrySection )
					break;
				//fall through
			default:  /* Maybe ENTRY */
			{
				if ( currentSection == NULL )
				{
					break;
				}

				//-----------------------------------------
				//IF entry == NULL, get all data in section
				//-----------------------------------------
				if ( inNoEntrySection )
				{
					strncpy(ubp, buf, remain_len);
					remain_len -= (strlen(ubp)+1);
					if ( remain_len <= 0){
						goto Label;
					}
					ubp += strlen(ubp);
					break;
				}

				//	Add by hatuno. '99-12-22
				if( nextLine == 1 )	
				{

					/*
					+-------------------- Cut last space ---------------+
					*/
					strrev(bp);
					bp = FgwString_cutHeadSpace(bp);
					strrev(bp);

					/*
					+-------------------- Cut last CR ---------------+
					*/
					if( *(ubp-1) == '\n' )
					{
						ubp--;
					}
					if( *(ubp-1) == '\r' )
					{
						ubp--;
					}
					strncpy(ubp, bp, remain_len);
					remain_len -= (strlen(ubp)+1);

					/*
					+-------------------- Check buff is full ---------------+
					*/
					if ( remain_len <= 1){
						goto Label;
					}

					ubp += strlen(ubp);
					if( *(bp + strlen(bp) - 1) != ',' )
					{
#ifdef DEBUG
						printf("[Test]	Terminate.\n");
#endif
						*ubp = '\0';
						++ubp;
						nextLine = 0;
						continue;
					}
					break;
				}

				//	Add by hatuno. '99-12-22
				tmpp = strtok( bp, "=\r\n");
				{/*CUT LAST SPACE */
					int pos;
					strrev(tmpp);
					pos = strspn(tmpp, " \t");
					strrev(tmpp);
					if ( pos != 0)
						*(tmpp+strlen(tmpp)-pos) = '\0';
				}

				if ( strcmp( tmpp, entry ) )
					break;

				tmpp = strtok(NULL, "\r\n");
				tmpp = FgwString_cutHeadSpace(tmpp);
				if ( tmpp == NULL )
				{
					//2nd token not found (e.g. entry=null)
					goto Label;
				}
				tmpp += strspn(tmpp, " \t\r\n");

				if ( remain_len < (int)strlen(tmpp))
					goto Label;

				strncpy(ubp, tmpp, remain_len);
				remain_len -= (strlen(ubp)+1);

				if ( remain_len <= 0){
					goto Label;
				}
				
				//	Add by hatuno. '99-12-22
				/*
				+--------------- Check multi line --------------+
				*/
				if( tmpp[strlen(tmpp)-1] == ',' )
				{
					ubp += strlen(ubp);
					*ubp = '\0';
					nextLine = 1;
					break;
				}
				//	Add by hatuno. '99-12-22

				ubp += (strlen(ubp)+1);
				*(ubp-1) = '\0';
				break;
			}
		}
	}

Label:
	if ( ubp == userbuf )
	{
		if ( defaultString != NULL )
		{
			strncpy(userbuf, defaultString, userbuflen);
			remain_len -= (strlen(userbuf)+1);
		}
	}
	else
	{
#ifdef DEBUG
		printf( "[Test]	userbuflen[%d] remainlen[%d]\n", userbuflen, remain_len );
		ipLib_showMemory( userbuf, 128 );
#endif
		userbuf[ userbuflen - remain_len - 1 ] = '\0';
	}

	fclose(fp);

	return	userbuflen - remain_len;
}
//--------------------------------------------
//--------------------------------------------
BOOL FgwProfile_setString(
	const char*section,
	const char*entry,
	const char* value,
	const char* rootFileName
	)
{
	char	sectionDirCopy[MAX_PATH];
	char	subFileName[MAX_PATH];
	char	currentFileName[MAX_PATH];
	char*	sectionDirCopyP = sectionDirCopy;
	char*	token;
	char*	prevSection = sectionDirCopy;
	int		iResult;

	// section must not be empty
	if ( section == NULL || *section == 0 )
		return	FALSE;

	memset( sectionDirCopy, 0, sizeof(sectionDirCopy));
	memcpy( sectionDirCopy, section, strlen(section)+1 );
	if ( rootFileName != NULL )
	{
		memcpy( currentFileName, rootFileName, strlen(rootFileName)+1);
	}
	else
	{
		memcpy( currentFileName, cFGWPROFILE_FILENAME, strlen( cFGWPROFILE_FILENAME)+1);
	}

	token = strtok( sectionDirCopyP, "/");
	sectionDirCopyP += strlen(token) + 1;

	while ( token != NULL )
	{
		iResult = GetPrivateProfileString( 
						token, 
						"SubProfile", 
						NULL, 
						subFileName, 
						sizeof(subFileName), 
						currentFileName
						);
		//----------------------------
		// IF coudn't find "SubProfile"
		//----------------------------
		if ( (iResult == 0) && (*sectionDirCopyP != '\0') )
		{
			return iResult;
		}

		token = strtok( sectionDirCopyP, "/");
		if ( token == NULL )
		{
			break;
		}

		sectionDirCopyP += strlen(token) + 1;
		memcpy( currentFileName, subFileName, sizeof(subFileName));
		prevSection = token;
	}

	return	WritePrivateProfileString(
					prevSection, 
					entry, 
					value,
					currentFileName
					);
}
//--------------------------------------------
//--------------------------------------------
int FgwProfile_getString(
	const char* sectionDir,
	const char* entry,
	const char* defaultString,
	char* userbuf,
	int userbuflen,
	const char* rootFileName
	)
{
	char	sectionDirCopy[MAX_PATH];
	char	currentFileName[MAX_PATH];
	char	subFileName[MAX_PATH];
	char*	token;
	char*	sectionDirCopyP = sectionDirCopy;
	char*	prevSection = sectionDirCopy;
	int		iResult;

	// section must not be empty
	if ( sectionDir == NULL || *sectionDir == 0 )
		return	FALSE;

	memset( sectionDirCopy, 0, sizeof(sectionDirCopy));
	memcpy( sectionDirCopy, sectionDir, strlen(sectionDir)+1 );
	if ( rootFileName != NULL )
	{
		memcpy( currentFileName, rootFileName, strlen(rootFileName)+1);
	}
	else
	{
		memcpy( currentFileName, cFGWPROFILE_FILENAME, strlen( cFGWPROFILE_FILENAME)+1);
	}

	token = strtok( sectionDirCopyP, "/");
	sectionDirCopyP += strlen(token) + 1;

	while ( token != NULL )
	{
#ifdef DEBUG
		printf("token: %s\n", token);
#endif //DEBUG

		iResult = GetPrivateProfileString( 
						token, 
						cFGWPROFILE_SUBPROFILEENTRY, 
						NULL, 
						subFileName, 
						sizeof(subFileName), 
						currentFileName
						);
		//----------------------------
		// IF coudn't find "SubProfile"
		//----------------------------
		if ( iResult == 0 )
		{
			break;
		}

		token = strtok( sectionDirCopyP, "/");
		if ( token == NULL )
		{
			break;
		}

		sectionDirCopyP += strlen(token) + 1;
		memcpy( currentFileName, subFileName, sizeof(subFileName));
		//fileNameP = subFileName;
		prevSection = token;
	}

	return	GetPrivateProfileString( 
					prevSection, 
					entry, 
					defaultString, 
					userbuf, 
					userbuflen, 
					currentFileName
					);
}

