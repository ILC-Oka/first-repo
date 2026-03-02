/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 20002
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "FgwProfile.h"
#include "FgwGenlib.h"

extern FILE * _openPrivateProfile(const char *filename, char* mode);


//////////////////////////////////////////////////////
//  profile operation
//////////////////////////////////////////////////////
// create profile line 
static pFgwProfileNode _createNode(const char* line)
{
	pFgwProfileNode	newNode;
	char text[cFGWPROFILE_BUFFSIZE];
	char workBuf[cFGWPROFILE_BUFFSIZE];
	register char* bp;
	register char* tmpp;

	// create object
	newNode = (pFgwProfileNode) malloc(sizeof(tFgwProfileNode));
	if (newNode == NULL) 
	{
		return NULL;
	}
	memset(newNode, 0x00, sizeof(tFgwProfileNode));
	
	// set node type
	memset(workBuf, 0x00, sizeof(workBuf));
	strncpy(workBuf, line, sizeof(workBuf));
	bp = FgwString_cutHeadAndTailSpace(workBuf);
	if (bp == NULL)
	{
		newNode->lineText = strdup("");
		newNode->type = FGWPROFILE_TYPE_TEXT;
		return newNode;
	}

	if (*bp == '[')	// SECTION
	{
		bp++;
		if ( (tmpp = strchr(bp, ']')) == NULL ){
			free(newNode);
			return NULL;
		}
		*tmpp = '\0';
		sprintf(text, "[%s]", FgwString_cutHeadAndTailSpace(bp));
		newNode->lineText = strdup(text);
		newNode->type = FGWPROFILE_TYPE_SECTION;
	} 
	else if (*bp == ';' || *bp == '#')	// COMMENT
	{
		sprintf(text, "%s", bp);
		newNode->lineText = strdup(text);
		newNode->type = FGWPROFILE_TYPE_COMMENT;
		return newNode;
	}
	else if ((tmpp = strchr(bp, '=')) != NULL)	// ENTRY
	{
		char *entryName, *entryValue;
		
		*tmpp = '\0';
		entryName = FgwString_cutTailSpace(bp);
		tmpp++;
		entryValue = FgwString_cutHeadSpace(tmpp);
		if (*entryName == NULL)
		{
			free(newNode);
			return NULL;
		}
		sprintf(text, "%s=%s", entryName, entryValue);
		newNode->lineText = strdup(text);
		newNode->type = FGWPROFILE_TYPE_ENTRY;
	}
	else	// TEXT
	{
		newNode->lineText = strdup(bp);
		newNode->type = FGWPROFILE_TYPE_TEXT;
	}
	
	return newNode;
}

//--------------------------------------------
// add line
static pFgwProfileNode  _addNode(const char* line, pFgwProfileHandle control)
{
	pFgwProfileNode	newNode;
	
	// add to list
	newNode = _createNode(line);
	if (newNode == NULL) 
		return NULL;
	newNode->prev = control->last;
	newNode->next = NULL;
	if (control->last == NULL) {
		control->top = newNode;
		control->last = newNode;
	} else {
		control->last->next = newNode;
		control->last = newNode;
	}
	
	return newNode;
}

//--------------------------------------------
// insert line
static pFgwProfileNode  _insertNode(
	pFgwProfileNode insertNode, 
	const char* line,
	pFgwProfileHandle control)
{
	pFgwProfileNode	newNode;
	
	if (insertNode == NULL)
	{
		return NULL;
	}

	// insert to list
	newNode = _createNode(line);
	if (newNode == NULL) 
		return NULL;
	
	newNode->prev = insertNode->prev;
	newNode->next = insertNode;
	insertNode->prev = newNode;
	if (newNode->prev == NULL)
		control->top = newNode;
	else
		newNode->prev->next = newNode;
	
	return newNode;
}

//--------------------------------------------
// delete line
static void _deleteNode(pFgwProfileNode deleteNode, pFgwProfileHandle control)
{
	pFgwProfileNode prev, next;
	
	if (deleteNode == NULL)
		return;
	prev = deleteNode->prev;
	next = deleteNode->next;
	
	if (prev != NULL)
		prev->next = next;
	else
		control->top = next;
	
	if (next != NULL)
		next->prev = prev;
	else
		control->last = prev;
	
	if (deleteNode->lineText)
		free(deleteNode->lineText);
	free(deleteNode);
}

static void _deleteAllNode(pFgwProfileHandle control)
{
	while (control->top != NULL)
	{
		_deleteNode(control->top, control);
	}
}

//--------------------------------------------
// get section
static pFgwProfileNode  _getSectionNode(pFgwProfileNode startNode, const char* section, short direction)
{
	pFgwProfileNode	current;
	pFgwProfileNode	sectionNode = NULL;
	char	actualSection[cFGWPROFILE_BUFFSIZE];
	
	// argument check
	if (startNode == NULL) 
	{
		return NULL;
	}
	if (direction == FGWPROFILE_SEARCH_DIRECTION_MATCH)
	{
		if (section == NULL)
		{
			return NULL;
		}
		sprintf(actualSection, "[%s]", section);
	}

	// search section.
	if (direction == FGWPROFILE_SEARCH_DIRECTION_MATCH)
		current = startNode;
	else if (direction == FGWPROFILE_SEARCH_DIRECTION_NEXT)
		current = startNode->next;
	else
		current = startNode->prev;
	while ( current != NULL)
	{
		if (current->type == FGWPROFILE_TYPE_SECTION)
		{
			if (direction != FGWPROFILE_SEARCH_DIRECTION_MATCH)
			{
				sectionNode =  current;
				break;
			}
		
			if (strncmp(current->lineText, actualSection, strlen(actualSection)) == 0)
			{
				sectionNode =  current;
				break;
			}
		}
		
		if (direction == FGWPROFILE_SEARCH_DIRECTION_PREV)
			current = current->prev;
		else
			current = current->next;
	}
	
	return sectionNode;
}


//--------------------------------------------
// get entry node
static pFgwProfileNode _getEntryNode(pFgwProfileNode startNode, const char* entry, short direction)
{
	pFgwProfileNode	current;
	pFgwProfileNode	entryNode = NULL;
	char	actualEntry[cFGWPROFILE_BUFFSIZE];

	// argument check
	if (startNode == NULL) 
		return NULL;
	if (direction == FGWPROFILE_SEARCH_DIRECTION_MATCH)
	{
		if (entry == NULL)
			return NULL;
		sprintf(actualEntry, "%s=", entry);
	}
	
	// search entry
	if (direction == FGWPROFILE_SEARCH_DIRECTION_MATCH)
	{
		if (startNode->type == FGWPROFILE_TYPE_SECTION)
			current = startNode->next;
		else
			current = startNode;
	}
	else if (direction == FGWPROFILE_SEARCH_DIRECTION_NEXT)
		current = startNode->next;
	else
		current = startNode->prev;
	while ( current != NULL)
	{
		if (current->type == FGWPROFILE_TYPE_SECTION)
			break;
		
		if (current->type == FGWPROFILE_TYPE_ENTRY)
		{
			if (direction != FGWPROFILE_SEARCH_DIRECTION_MATCH)
			{
				entryNode =  current;
				break;
			}
			
			if (strncmp(current->lineText, actualEntry, strlen(actualEntry)) == 0)
			{
				entryNode = current;	// find entry!!
				break;
			}
		}

		if (direction == FGWPROFILE_SEARCH_DIRECTION_PREV)
			current = current->prev;
		else
			current = current->next;
	}

	return entryNode;
}

//////////////////////////////////////////////////////
//  Load profile
//////////////////////////////////////////////////////
HANDLE FgwProfile_new()
{
	pFgwProfileHandle	control;
	
	control = (pFgwProfileHandle) malloc(sizeof(tFgwProfileHandle));
	if (control == NULL)
	{
//		fprintf(stderr, "Failed malloc()\n");
		return NULL;
	}
	memset(control, 0x00, sizeof(tFgwProfileHandle));
	return control;
}

BOOL FgwProfile_load(
	HANDLE handle,
	const char *filename)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	FILE *fp;
	char buf[cFGWPROFILE_BUFFSIZE];
	BOOL bRet;
	
	// check and clear handle
	if (handle == NULL)
	{
		return FALSE;
	}
	_deleteAllNode(control);
	
	// file open
	fp = _openPrivateProfile(filename, "r");
	if (fp == NULL) {
		return FALSE;
	}
	strcpy(control->filename, filename);
	
	bRet = TRUE;
	while ( ! feof(fp) )
	{
		//read a line data
		if ( fgets(buf, sizeof(buf), fp) == NULL )
			break;
			
		// add node
		if (_addNode(buf, control) == NULL)
		{
			_deleteAllNode(control);
			bRet = FALSE;
			break;
		}
	}
	fclose(fp);
	return bRet;
}

//////////////////////////////////////////////////////
//  delete profile
//////////////////////////////////////////////////////
void FgwProfile_delete(HANDLE handle)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	
	if (control != NULL)
	{
		_deleteAllNode(control);
		free(control);
	}
}

//////////////////////////////////////////////////////
//  Save profile
//////////////////////////////////////////////////////
BOOL FgwProfile_saveAs(HANDLE handle, const char *filename)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	FILE *fp;
	pFgwProfileNode	current, next;
	
	if (control == NULL)
		return FALSE;

	if (filename == NULL)
		return FALSE;
		
	fp = _openPrivateProfile(filename, "w");
	if (fp == NULL) 
		return FALSE;
	
	current = control->top;
	while (current != NULL)
	{
		next = current->next;
		if (current->lineText != NULL)
			fprintf(fp, "%s\n", current->lineText);
		current = next;
	}
	fclose(fp);
	return TRUE;
}

BOOL FgwProfile_save(HANDLE handle)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;

	if (control == NULL)
		return FALSE;
	return FgwProfile_saveAs(handle, control->filename);
}


//////////////////////////////////////////////////////
//  get string
//////////////////////////////////////////////////////

//--------------------------------------------
static BOOL _isMultiLine(const char* line)
{
	int len;

	len = strlen(line);
	if (len == 0)
		return FALSE;

	if (*(line+len-1) == ',')
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}


int FgwProfile_getStringEx(
	const char* section,
	const char* entry,
	const char* defaultString,
	char* userbuf,
	int userbuflen,
	HANDLE handle
	)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	pFgwProfileNode	sectionNode, entryNode, node;
	char  *ptr;
	
	if (control == NULL || section == NULL || userbuf == NULL)
	{
		if ( defaultString != NULL )
		{
			strncpy( userbuf, defaultString, userbuflen);
			return strlen(userbuf);
		}
		else
			return 0;
	}

	// get section node
	sectionNode = _getSectionNode(control->top, section, FGWPROFILE_SEARCH_DIRECTION_MATCH);
	if (sectionNode == NULL)
	{
		if ( defaultString == NULL )
			return 0;

		strncpy( userbuf, defaultString, userbuflen);
		return strlen(userbuf);
	}

	// get entry node
	if (entry != NULL)
	{
		// specific entry
		register char *ubp = userbuf;
		int remain_len = userbuflen;

		entryNode = _getEntryNode(sectionNode, entry, FGWPROFILE_SEARCH_DIRECTION_MATCH);
		if (entryNode == NULL)
		{
			if ( defaultString == NULL )
				return 0;

			strncpy( userbuf, defaultString, userbuflen);
			goto lEND;
		}
		
		// copyto  user buffer
		ptr = strchr(entryNode->lineText, '=');
		ptr++;
		strncpy(ubp, ptr, remain_len);
		remain_len -= (strlen(ubp)+1);
		if ( remain_len <= 0){
			goto lEND;
		}

		ubp += strlen(ubp);

		// if last charactor is ',' , multi line
		node = entryNode;
		while (_isMultiLine(node->lineText) == TRUE)
		{
			node = node->next;
			if (node == NULL || node->type != FGWPROFILE_TYPE_TEXT)
			{
				goto lEND;
			}

			strncpy(ubp, node->lineText, remain_len);
			remain_len -= (strlen(ubp)+1);
			if ( remain_len <= 0){
				goto lEND;
			}

			ubp += strlen(ubp);
		} // while
	}
	else
	{
		//IF entry == NULL, get all data in section
		register char *ubp = userbuf;
		int remain_len = userbuflen;

		for (node = sectionNode->next; node != NULL; node = node->next)
		{
			if (node->type == FGWPROFILE_TYPE_SECTION)
				break;
			if (node->type == FGWPROFILE_TYPE_NON)
				continue;

			strncpy(ubp, node->lineText, remain_len);
			remain_len -= (strlen(ubp)+1);
			if ( remain_len <= 0)
			{
				break;
			}
			ubp += strlen(ubp);
		}
		*ubp = NULL;
		if ( ubp == userbuf && defaultString != NULL)
		{
			strncpy(userbuf, defaultString, userbuflen);
		}
	}
lEND:
	return strlen(userbuf);
}


//////////////////////////////////////////////////////
//  Set string
//////////////////////////////////////////////////////
BOOL FgwProfile_setStringEx(
	const char* section,
	const char* entry,
	const char* value,
	HANDLE handle
	)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	pFgwProfileNode	node, sectionNode, entryNode, insertNode = NULL;
	char	buf[cFGWPROFILE_BUFFSIZE];
	
	if (control == NULL || section == NULL || value == NULL)
		return FALSE;
	// get section node
	sectionNode = _getSectionNode(control->top, section, FGWPROFILE_SEARCH_DIRECTION_MATCH);
	if (sectionNode == NULL)
	{
		// add new section
		sprintf(buf, "[%s]", section);
		sectionNode = _addNode(buf, control);
		if (sectionNode == NULL)
			return FALSE;
	}
	
	// get entry node
	if (entry != NULL)
	{
		sprintf(buf, "%s=%s", entry, value);
		entryNode = _getEntryNode(sectionNode, entry, FGWPROFILE_SEARCH_DIRECTION_MATCH);
		if (entryNode != NULL)
		{
			insertNode = entryNode->prev;
			FgwProfileEntry_delete(section, entry, control);
		}
		else
		{
			insertNode = NULL;
		}
	}
	else
	{
		// if entry = null, add plane text.
		sprintf(buf, "%s", value);
		insertNode = NULL;
	}
	
	// search insert place
	if (insertNode == NULL)
	{
		for (node = sectionNode->next; node != NULL; node = node->next)
		{
			if (node->type == FGWPROFILE_TYPE_SECTION)
			{
				insertNode = node->prev;
				break;
			}
			insertNode = node;
		}
		if (insertNode == NULL)
			insertNode = sectionNode;
	}
	
	// set entry
	if (insertNode->next == NULL)
	{
		node = _addNode(buf, control);
	}
	else
	{
		node = _insertNode(insertNode->next, buf, control);
	}
	if (node == NULL)
	{
		return FALSE;
	}
	
	return TRUE;
}

//////////////////////////////////////////////////////
//  get long value
//////////////////////////////////////////////////////
int	FgwProfile_getLongEx(
	char* section,
	char* entry,
	long defaultValue,
	long* valuePtr,
	HANDLE handle
	)
{
	char buf[cFGWPROFILE_BUFFSIZE];

	FgwProfile_getStringEx(
		section,
		entry,
		"",
		buf,
		sizeof( buf ),
		handle
		);

	if( strlen( buf ) == 0 )
	{
		*valuePtr = defaultValue;
	}
	else
	{
		if ( ! FgwStringToNumeric( buf, (int*)valuePtr, 0) )
			*valuePtr = defaultValue;
	}
	return( strlen( buf ) );
}


//////////////////////////////////////////////////////
//  get unsigned long value
//////////////////////////////////////////////////////
int	FgwProfile_getUnsignedLongEx(
	char* section,
	char* entry,
	unsigned long defaultValue,
	unsigned long* valuePtr,
	HANDLE handle
	)
{
	char buf[cFGWPROFILE_BUFFSIZE];

	FgwProfile_getStringEx(
		section,
		entry,
		"",
		buf,
		sizeof( buf ),
		handle
		);

	if( strlen( buf ) == 0 )
	{
		*valuePtr = defaultValue;
	}
	else
	{
		if ( ! FgwStringToUnsignedNumeric( buf, valuePtr, 0) )
			*valuePtr = defaultValue;
	}
	return( strlen( buf ) );
}


//////////////////////////////////////////////////////
//  delete section
//////////////////////////////////////////////////////
BOOL FgwProfileSection_delete(
	const char* section,
	HANDLE handle
	)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	pFgwProfileNode	sectionNode;
	
	// get section
	sectionNode = _getSectionNode(control->top, section, FGWPROFILE_SEARCH_DIRECTION_MATCH);
	if (sectionNode == NULL)
		return FALSE;

	// delete all entries
	FgwProfileEntry_delete(section, NULL, control);
	
	// delete section
	_deleteNode(sectionNode, control);
	
	return TRUE;
}

//////////////////////////////////////////////////////
//  delete entry
//////////////////////////////////////////////////////
BOOL FgwProfileEntry_delete(
	const char* section, 
	const char* entry,
	HANDLE handle
	)
{
	pFgwProfileHandle	control = (pFgwProfileHandle)handle;
	pFgwProfileNode	sectionNode;
	pFgwProfileNode	entryNode;
	pFgwProfileNode	node, deleteNode;
	
	// get section
	sectionNode = _getSectionNode(control->top, section, FGWPROFILE_SEARCH_DIRECTION_MATCH);
	if (sectionNode == NULL)
		return FALSE;
	
	// delete entry
	if (entry != NULL)
	{
		BOOL	isMultiLine;

		entryNode = _getEntryNode(sectionNode, entry, FGWPROFILE_SEARCH_DIRECTION_MATCH);
		if (entryNode == NULL)
			return FALSE;
		
		// if last charactor is ',' , multi line
		isMultiLine = _isMultiLine(entryNode->lineText);
		while (isMultiLine)
		{
			node = entryNode->next;
			if (node == NULL || node->type != FGWPROFILE_TYPE_TEXT)
				break;
	
			isMultiLine = _isMultiLine(node->lineText);
			_deleteNode(node, control);
		}
		_deleteNode(entryNode, control);
	} 
	else
	{
		// entry is NULL, delete all entries.  
		for (node = sectionNode->next; node != NULL; node = node->next)
		{
			if (node->type == FGWPROFILE_TYPE_SECTION)
				break;
			deleteNode = node;
			node = deleteNode->prev;
			_deleteNode(deleteNode, control);
		}
	}
	return TRUE;
}

