//
//	(c) Copyright OMRON Corporation 2000
//	All Rights Reserved

// FgwError
//	General perpose error recorder
//
//	2000.3.20 : Y.Nishiyama 
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Fgw/FgwConfig.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwError.h>

//====================================================
//	Global Variable
//====================================================
pFgwErrorStack gFgwError;
//===================================
//	METHODS
//===================================

//--------------------------------
//
//--------------------------------
pFgwErrorStack FgwErrorStack_new(
	DWORD size
	)
{
	pFgwErrorStack stack;

	stack = (pFgwErrorStack)calloc( 
					1, 
					sizeof(tFgwErrorStack) + sizeof(tFgwErrorCode) * size
					);
	if ( stack == NULL )
		return stack;

	stack->size = size;
	FgwErrorStack_clear(stack);
	return stack;
}
//--------------------------------
//
//--------------------------------
void FgwErrorStack_delete(
	pFgwErrorStack stack
	)
{
	if ( stack != NULL )
		free(stack);
}
//--------------------------------
//
//--------------------------------
void FgwErrorStack_clear(
	pFgwErrorStack stack
	)
{
	int index;
	pFgwErrorCode errorCode;

	//commented for runtime performance
	//ZeroMemory(stack, sizeof(*stack));
	errorCode = &(stack->errors);

	for ( index = 0; index < stack->size; index++)
	{
		errorCode->type = eFgwErrorType_None;
		errorCode++;
	}

	stack->numErrors = 0;
}
//--------------------------------
//
//--------------------------------
BOOL FgwErrorStack_decode(
	pFgwErrorStack stack,
	DWORD index,
	LPSTR buffer,
	DWORD bufferSize
	)
{
	pFgwErrorCode errorCode;

	if ( (buffer == NULL) || (bufferSize <= 0))
		return FALSE;

	if ( (stack == NULL) || (stack->size==0) )
	{
		strncpy( buffer, "ErrorStack:invalid error stack", bufferSize);
		return FALSE;
	}

	if ( stack->numErrors <= index )
	{
		strncpy( buffer, "ErrorStack:no more pushed error", bufferSize);
		return FALSE;
	}

	errorCode = &(&(stack->errors))[index];
	if ( errorCode->decoder == NULL )
	{
		FgwErrorDecoder_default(errorCode, buffer, bufferSize);
		return TRUE;
	}

	(*errorCode->decoder)(errorCode, buffer, bufferSize);
	return TRUE;
}
//--------------------------------
//
//--------------------------------
void FgwErrorStack_push(
	pFgwErrorStack stack,
	tFgwErrorType type,
	DWORD code,
	LPTSTR file,
	DWORD line,
	tFgwErrorDecoder decoder
	)
{
	pFgwErrorCode errorCode;

	if ( (stack == NULL) || (stack->size <= 0) )
		return;

	//shift stack
	{
		int index;
		for ( index = stack->size - 1; index > 0; index--)
			(&stack->errors)[index] = (&stack->errors)[index-1];
	}

	//push new data
	errorCode = &(&stack->errors)[0];
	errorCode->type = type;
	errorCode->code = code;
	errorCode->file = file;
	errorCode->line = line;
	errorCode->decoder = decoder;

	//increment numErrors
	stack->numErrors++;
	if ( stack->numErrors > stack->size )
		stack->numErrors = stack->size;
}
//--------------------------------
//
//--------------------------------
DWORD FgwErrorDecoder_os(
	pFgwErrorCode code,
	LPTSTR buffer,
	DWORD bufferSize
	)
{
	if ( (buffer == NULL ) || ( bufferSize == 0))
		return 0;

	sprintf( buffer, "OS(%s@%lu):", code->file, code->line );
	return strlen( strncat(buffer, strerror(code->code), bufferSize) );
}
//--------------------------------
//
//--------------------------------
DWORD FgwErrorDecoder_default(
	pFgwErrorCode code,
	LPTSTR buffer,
	DWORD bufferSize
	)
{
	if ( (buffer == NULL ) || ( bufferSize == 0))
		return 0;

	sprintf( buffer, "%s@%lu : error type %d code %#lx", 
				code->file,
				code->line,
				code->type, 
				code->code 
				);
	return strlen(buffer);
}
//--------------------------------
//
//--------------------------------
void FgwError_delete()
{
	if ( gFgwError != NULL )
		FgwErrorStack_delete(gFgwError);
	gFgwError = NULL;
}
//--------------------------------
//
//--------------------------------
void FgwError_new()
{
	if ( gFgwError == NULL )
	{
		gFgwError = FgwErrorStack_new(cFGWERRORSTACK_DEFAULTSIZE);
		atexit(FgwError_delete);
	}
}
//--------------------------------
//
//--------------------------------
BOOL FgwError_setStackSize(
	DWORD size
	)
{
	FgwError_delete();
	if( (gFgwError = FgwErrorStack_new(size)) == NULL )
		return FALSE;
	return TRUE;
}
//--------------------------------
//
//--------------------------------
void FgwError_clear(
	)
{
	if ( gFgwError != NULL )
		FgwErrorStack_clear( gFgwError);
}
//--------------------------------
//
//--------------------------------
void FgwError_push(
	tFgwErrorType type,
	DWORD code,
	LPTSTR file,
	DWORD line,
	tFgwErrorDecoder decoder
	)
{
	FgwErrorStack_push( gFgwError, type, code, file, line, decoder );
}
//--------------------------------
//
//--------------------------------
BOOL FgwError_decode(
	DWORD index,
	LPSTR buffer,
	DWORD bufferSize
	)
{
	return  FgwErrorStack_decode( gFgwError, index, buffer, bufferSize );
}
//==================================================
// FgwError_GetLastError()
//==================================================
DWORD FgwError_getLastError()
{
	if ( (gFgwError == NULL) || (gFgwError->size == 0))
		return errno;

	if ( gFgwError->numErrors == 0)
		return 0;
	return (&gFgwError->errors)[0].code;
}
//==================================================
//
//==================================================
void FgwError_setLastError(
	DWORD errorCode
	)
{
	errno = errorCode;
}
//===================================
//-------------------------------
//	display error stack
//-------------------------------
void FgwError_simpleDisplayStack(
	void
	)
{
	int index;

	printf("--ERROR STACK--top-----\n");
	for(index = 0; ; index++)
	{
		char buf[512];
		if ( ! FgwError_decode( index, buf, sizeof(buf)) )
			break;
		printf("%s\n", buf);
	}
	printf("--ERROR STACK--bottom--\n");
}

