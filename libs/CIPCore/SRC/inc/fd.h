/****************************************************************************
**
** File Name
** ---------
**
** FD.H
**
*****************************************************************************
**
** Description
** -----------
**
** Fundamental Definitions Component.
**
** This source file contains fundamental definitions of data types and
** constants that have scope across the multiple components.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef FD_H
#define FD_H

/****************************************************************************
**
** Product Spec
**
*****************************************************************************
*/
/* Product Series */
#ifndef		NS
	#define	NS
#endif

/* Support OS */
#ifndef		LINUX
	#define	LINUX
#endif

/****************************************************************************
**
** Symbolic Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** These are the symbolic constants for true and false used in boolean
** data type comparisons.
**
**---------------------------------------------------------------------------
*/
#if defined ( __OS_ELX ) || defined ( OS9000 ) || defined ( LINUX )
	#ifndef		FALSE
		#define	FALSE		0
	#endif

	#ifndef		TRUE
		#define	TRUE		1
	#endif
#endif

/*---------------------------------------------------------------------------
**
** NULL
** EXTFUNC
**
**---------------------------------------------------------------------------
*/
#undef	NULL
#ifndef NULL
	#define NULL		0
#endif
#define EXTFUNC 		extern

/*---------------------------------------------------------------------------
**
** These are the symbolic constants for common radix values in integer math.
**
**---------------------------------------------------------------------------
*/
#define DECIMAL 		10
#define HEX 			16
#define OCTAL			08

/****************************************************************************
**
** Fundamental Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** The standard boolean data type.
** The standard signed 8, 16, and 32 bit data types (respectively).
** The standard unsigned 8, 16, and 32 bit data types (respectively).
**
**---------------------------------------------------------------------------
*/
typedef unsigned char	BOOL8;
typedef signed char		INT8;
typedef signed short		INT16;
typedef signed long 		INT32;

typedef unsigned char	UINT8;
typedef unsigned short	UINT16;
typedef unsigned long	UINT32;

/****************************************************************************
**
** Endian Conversion Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Masks for extracting the low or high byte from a word.
** Masks for extracting the low or high word from a double word.
** Masks for extracting any of the four bytes in a doubleword.
**
**---------------------------------------------------------------------------
*/
#define cCIP_LOBYTE			0x00ff
#define cCIP_HIBYTE			0xff00

#if 0
#define LOWORD			0x0000ffffL
#define HIWORD			0xffff0000L
#endif /*0*/

/*---------------------------------------------------------------------------
**
** Data type for little endian signed word, unsigned word, and
** unsigned longword.
**
**---------------------------------------------------------------------------
*/
typedef INT16			LeINT16;
typedef UINT16		LeUINT16;
typedef UINT32		LeUINT32;

/*---------------------------------------------------------------------------
**
** C/C++ Function Pointer Types - With and without parameters
**
**---------------------------------------------------------------------------
*/
typedef 	void	( *WDTFunction )( void );
typedef 	void	( *AppCallbackFunction )( UINT16 );

#ifdef EN_USE_REAL_UDP
	typedef void*	( *RxCopyFunction)( void *, UINT16, UINT8 * );
	typedef void*	( *TxCopyFunction )( void *, UINT16 );
	typedef BOOL8	( *GetBufferFunction )( void *, UINT16, UINT16 ** );
#else
	typedef void	( *RxCopyFunction)( void *, UINT16, UINT8 * );
	typedef void	( *TxCopyFunction )( void *, UINT8 *, UINT16, UINT16 );
#endif /*EN_USE_REAL_UDP*/

#endif

