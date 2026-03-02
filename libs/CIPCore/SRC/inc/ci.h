/****************************************************************************
**
** File Name
** ---------
**
** CI.H
**
*****************************************************************************
**
** Description
** -----------
**
** ControlNet International basic definitions.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#include <cb.h> 		/* ComBuf support								   */

#ifndef CI_H
#define CI_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Bit definitions for packet Control byte.
**
**---------------------------------------------------------------------------
*/
#define CI_CTRL_FIXED_TAG		0x01  	/* fixed tag packet 				*/
#define CI_CTRL_TAG_PAD 		0x02  	/* tag pad							*/
#define CI_CTRL_DATA_PAD		0x04  	/* data pad 						*/
#define CI_CTRL_WORD_DATA		0x08  	/* word data (!byte data)			*/
#define CI_CTRL_ACCEPT_ALWAYS	0x10  	/* always accept gen tag packets	*/

/*---------------------------------------------------------------------------
**
** IOI Segment Type Mask and Values
**
**---------------------------------------------------------------------------
*/
#define CI_SEGMENT_TYPE_MASK	 0xE0	/* IOI Segment Type Mask		   */

#define CI_PATH_SEGMENT 		 0x00	/* Path type segment indicator	   */
#define CI_LOGICAL_SEGMENT		 0x20	/* logical type segment indicator  */
#define CI_NETWORK_SEGMENT		 0x40	/* when/how to send 			   */
#define CI_SYMBOLIC_SEGMENT 	 0x60	/* symbolic type segment indicator */
#define CI_DATA_SEGMENT 		 0x80	/* data segment indicator		   */

/*---------------------------------------------------------------------------
**
** IOI path segment types and formats.
**
** Segment syntax:
**
**	  [ps][xx]						   - 8 bit node address xx
**	  [ps][ss][xxxx]... 			   - ss byte long node address xxxx
**
**---------------------------------------------------------------------------
*/
#define CI_PATH_SEG_SIZE_MASK	 0x10

#define CI_PATH_SEG_8_BIT		 0x00
#define CI_PATH_SEG_N_BIT		 0x10

#define CI_PATH_SEG_PORT_MASK	 0x07

/*---------------------------------------------------------------------------
**
** IOI logical segment types & formats.
**
** Segment syntax:
**
**	  [ls][xx]						   - 8 bit logical segment xx
**	  [ls][pp][xx][xx]				   - 16 bit logical segment xxxx
**	  [34][04][kkkk][kkkk][kkkk][kkkk] - Electronic key
**
**	  where:
**		 ls is 20 =  8 bit class
**			   21 = 16 bit class
**			   24 =  8 bit instance
**			   25 = 16 bit instance
**			   2c =  8 bit connection point
**			   2d = 16 bit connection point
**			   30 =  8 bit attribute number
**			   31 = 16 bit attribute number
**		 pp is a pad byte
**		 xx,xxxx are the identifiers
**		 kkkk are electronic key structure values
**
**---------------------------------------------------------------------------
*/
#define CI_LOGICAL_SEG_TYPE_MASK	0x1C

#define CI_LOGICAL_SEG_CLASS		0x00
#define CI_LOGICAL_SEG_INSTANCE 	0x04
#define CI_LOGICAL_SEG_STRUCTURE	0x08
#define CI_LOGICAL_SEG_CON_POINT	0x0C
#define CI_LOGICAL_SEG_ATTRIBUTE	0x10
#define CI_LOGICAL_SEG_KEY			0x14

#define CI_LOGICAL_SEG_FORMAT_MASK	0x03

#define CI_LOGICAL_SEG_8_BIT		0x00
#define CI_LOGICAL_SEG_16_BIT		0x01
#define CI_LOGICAL_SEG_32_BIT		0x02

#define CI_LOGICAL_SEG_KEY_FORMAT_KEY		0x04
#define CI_LOGICAL_SEG_KEY_FORMAT_SERIAL	0x05

/*---------------------------------------------------------------------------
**
** IOI network segment types & formats.
**
** Segment syntax:
**
**	  [41][xx] - Schedule segment  - xx = Starting NUT + Update Interval
**	  [42][yy] - Fixed tag segment - yy = Fixed tag to use
**	  [43][zz] - production ihibit segment - zz = minimum ms between productions
**
**---------------------------------------------------------------------------
*/
#define CI_NETWORK_SEG_TYPE_MASK	0x1F

#define CI_NETWORK_SEG_SCHEDULE 	0x01
#define CI_NETWORK_SEG_FIXED_TAG	0x02
#define CI_NETWORK_SEG_PROD_INHIBIT 0x03
#define CI_NETWORK_SEG_SAFETY		0x10

#define CI_NETWORK_SEG_FORMAT_MASK	0x10

#define CI_NETWORK_SEG_1_BYTE		0x00
#define CI_NETWORK_SEG_N_WORDS		0x10

/*---------------------------------------------------------------------------
**
** IOI symbolic segment not supported in the example code at this time.
**
**---------------------------------------------------------------------------
*/
/*---------------------------------------------------------------------------
**
** IOI data segment types & formats.
**
** Segment syntax:
**
**	  [ds][sw][xxxx][xxxx][xxxx] ...  - Simple data segment
**	  [ds][sb][xx][xx][xx] ... [pp]   - ANSI Extended Symbol segment
**
**	  where:
**		 ds  is 80 =  Simple data segment.
**				91 =  ANSI Extended Symbol segment
**		 sw  is size in 16 bit words.
**		 sb  is size in bytes.
**		 xx  is a byte datum.
**		 xxxx is a 16 bit word datum
**		 pp  is a pad byte (optional - only included if [sb] is odd)
**
**	  For more information see Chapter 4 section 3.2.2.6 of the
**	  ControlNet International spec.
**
**---------------------------------------------------------------------------
*/
#define CI_DATA_SEG_TYPE_MASK	 	0x1F

#define CI_DATA_SEG_SIMPLE			0x00   /* Simple data segment.		   */
#define CI_DATA_SEG_SYMBOL			0x11   /* ANSI Extended Symbol segment.*/

/*---------------------------------------------------------------------------
**
** Electronic key segment. Revision bit masks.
** If the updates OK bit is cleared, an exact revision munber match is required.
** A zero for the revision number means any number is acceptable.
**
**---------------------------------------------------------------------------
*/
#define CI_KEY_UPDATES_OK_MASK		0x80
#define CI_KEY_MAJOR_REV_MASK		0x7F

/*---------------------------------------------------------------------------
**
** Common Service Codes
**
**---------------------------------------------------------------------------
*/
#define CI_SC_REPLY_MASK			0x80

#define CI_SC_GET_ATTR_ALL			0x01
#define CI_SC_SET_ATTR_ALL			0x02
#define CI_SC_GET_ATTR_LIST 		0x03
#define CI_SC_SET_ATTR_LIST 		0x04
#define CI_SC_RESET 				0x05
#define CI_SC_START 				0x06
#define CI_SC_STOP					0x07
#define CI_SC_CREATE				0x08
#define CI_SC_DELETE				0x09
#define CI_SC_MULTIPLE_SERVICE		0x0A
#define CI_SC_APPLY_ATTRIBUTES		0x0D
#define CI_SC_GET_ATTR_SINGLE		0x0E
#define CI_SC_SET_ATTR_SINGLE		0x10
#define CI_SC_FIND_NEXT_OBJ_INST	0x11
#define CI_SC_ERROR_RESPONSE		0x14	/* Use for DeviceNet only 		*/
#define CI_SC_RESTORE				0x15
#define CI_SC_SAVE					0x16
#define CI_SC_NO_OP 				0x17
#define CI_SC_GET_MEMBER			0x18
#define CI_SC_SET_MEMBER			0x19
#define CI_SC_INSERT_MEMBER 		0x1A
#define CI_SC_REMOVE_MEMBER 		0x1B

/*---------------------------------------------------------------------------
**
** Common General Response Codes
**
**---------------------------------------------------------------------------
*/
#define CI_GRC_SUCCESS				0x00  /* We done good...			   */
#define CI_GRC_FAILURE				0x01  /* Connection failure 		   */
#define CI_GRC_NO_RESOURCE			0x02  /* Resource(s) unavailable	   */
#define CI_GRC_BAD_DATA 			0x03  /* Obj specific data bad		   */
#define CI_GRC_BAD_PATH 			0x04  /* Path segment hosed 		   */
#define CI_GRC_BAD_CLASS_INSTANCE	0x05  /* Class/instance unknown 	   */
#define CI_GRC_PARTIAL_DATA 		0x06  /* Not all expected data sent    */
#define CI_GRC_CONN_LOST			0x07  /* Messaging connection lost	   */
#define CI_GRC_BAD_SERVICE			0x08  /* Unimplemented service code    */
#define CI_GRC_BAD_ATTR_DATA		0x09  /* Bad attribute data value	   */
#define CI_GRC_ATTR_LIST_ERROR		0x0A  /* Get/set attr list failed	   */
#define CI_GRC_ALREADY_IN_MODE		0x0B  /* Obj already in requested mode */
#define CI_GRC_BAD_OBJ_MODE 		0x0C  /* Obj not in proper mode 	   */
#define CI_GRC_OBJ_ALREADY_EXISTS	0x0D  /* Object already created 	   */
#define CI_GRC_ATTR_NOT_SETTABLE	0x0E  /* Set of get only attr tried    */
#define CI_GRC_PERMISSION_DENIED	0x0F  /* Insufficient access permission*/
#define CI_GRC_DEV_IN_WRONG_STATE	0x10  /* Device not in proper mode	   */
#define CI_GRC_REPLY_DATA_TOO_LARGE 0x11  /* Response packet too large	   */
#define CI_GRC_FRAGMENT_PRIMITIVE	0x12  /* Primitive value will fragment */
#define CI_GRC_CONFIG_TOO_SMALL 	0x13  /* Goldilocks complaint #1	   */
#define CI_GRC_UNDEFINED_ATTR		0x14  /* Attribute is undefined 	   */
#define CI_GRC_CONFIG_TOO_BIG		0x15  /* Goldilocks complaint #2	   */
#define CI_GRC_OBJ_DOES_NOT_EXIST	0x16  /* Non-existant object specified */
#define CI_GRC_NO_FRAGMENTATION 	0x17  /* Fragmentation not active	   */
#define CI_GRC_DATA_NOT_SAVED		0x18  /* Attr data not previously saved*/
#define CI_GRC_DATA_WRITE_FAILURE	0x19  /* Attr data not saved this time */
#define CI_GRC_REQUEST_TOO_LARGE	0x1A  /* Routing failure on request    */
#define CI_GRC_RESPONSE_TOO_LARGE	0x1B  /* Routing failure on response   */
#define CI_GRC_MISSING_LIST_DATA	0x1C  /* Attr data not found in list   */
#define CI_GRC_INVALID_LIST_STATUS	0x1D  /* Returned list of attr w/status*/
#define CI_GRC_SERVICE_ERROR		0x1E  /* Embedded service failed	   */
#define CI_GRC_CONN_RELATED_FAILURE 0x1F  /* Error in conn processing	   */
#define CI_GRC_WRITE_ONCE_FAILURE	0x21  /* Write once previously done    */
#define CI_GRC_INVALID_REPLY		0x22  /* Invalid reply received 	   */
#define CI_GRC_BAD_KEY_IN_PATH		0x25  /* Electronic key in path failed */
#define CI_GRC_BAD_PATH_SIZE		0x26  /* Invalid path size			   */
#define CI_GRC_UNEXPECTED_ATTR		0x27  /* Cannot set attr at this time  */
#define CI_GRC_INVALID_MEMBER		0x28  /* Member ID in list nonexistant */
#define CI_GRC_MEMBER_NOT_SETTABLE	0x29  /* Cannot set value of member    */

#define CI_GRC_STILL_PROCESSING 	0xFF  /* Special marker to indicate    */
										  /* we haven't finished processing*/
										  /* the request yet			   */

/*---------------------------------------------------------------------------
**
** Common Extend Response Codes
**
**---------------------------------------------------------------------------
*/
#define	CI_ERC_MAX_RESPONSE_SIZE	256

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Good reply header.
**
**---------------------------------------------------------------------------
*/
typedef struct CI_GoodReplyHeaderType
{
	UINT8 	bService;
   	UINT8 	bIoiSize;		  /* Always 0 */
	UINT8 	bGenStatus; 	  /* Always 0 */
	UINT8	bObjStatusSize;   /* Always 0 */
}
CI_GoodReplyHeaderType;

/*---------------------------------------------------------------------------
**
** DeviceNet Unconnected Send Good reply header.
**
**---------------------------------------------------------------------------
*/
typedef struct CI_DevUsGoodReplyHeaderType
{
	UINT8 	bService;
   	UINT8 	iTransId[ 2 ];
	UINT8 	bGenStatus; 	  /* Always 0 */
	UINT8	bObjStatusSize;   /* Always 0 */
}
CI_DevUsGoodReplyHeaderType;

/*---------------------------------------------------------------------------
**
** IOI structure.
**
**---------------------------------------------------------------------------
*/
typedef struct CI_IoiType
{
	UINT8	bService;
   	UINT8	bIoiSize;
   	/* UINT16 aiIoi[];	Implied field of variable length (zero or more)   */
}
CI_IoiType;

/*---------------------------------------------------------------------------
**
** IOI with class/instance structure.
**
**---------------------------------------------------------------------------
*/
typedef struct CI_IoiCIType
{
	UINT8 	bService;
   	UINT8 	bIoiSize;
   	UINT8 	bClassSeg;
   	UINT8 	bClass;
   	UINT8 	bInstanceSeg;
   	UINT8	bInstance;
}
CI_IoiCIType;

/*---------------------------------------------------------------------------
**
** Error reply header (sort of IOI-ish).
**
**---------------------------------------------------------------------------
*/
typedef struct CI_LeBadReplyHeaderType
{
	UINT8		bService;
   	UINT8		bIoiSize;		 	/* Always 0 */
   	UINT8		bGenStatus;
   	UINT8		bObjStatusSize;  	/* Usually 1 (but not always...) */
   	LeUINT16	iLeObjStatus;
}
CI_LeBadReplyHeaderType;

/*---------------------------------------------------------------------------
**
** Error reply header (sort of IOI-ish).
**
**---------------------------------------------------------------------------
*/
typedef struct CI_LeBadReplyHeaderAddType
{
	UINT8		bService;
	UINT8		bIoiSize;			/* Always 0 */
	UINT8		bGenStatus;
	UINT8		bObjStatusSize;
	/* UINT16 iLeObjStatus[];	Implied field of additional status (zero or more)   */
}
CI_LeBadReplyHeaderAddType;

/*---------------------------------------------------------------------------
**
** DeviceNet Error reply header (sort of IOI-ish).
**
**---------------------------------------------------------------------------
*/
typedef struct CI_LeDevBadReplyHeaderType
{
	UINT8		bService;
   	UINT8 		iTransId[ 2 ];
   	UINT8		bGenStatus;
   	UINT8		bObjStatusSize;  	/* Usually 1 (but not always...) */
   	UINT8		iLeObjStatus[ 2 ];
}
CI_LeDevBadReplyHeaderType;

/*---------------------------------------------------------------------------
**
** Electronic key segment.
** Most commonly found hanging around in forward open packets.
**
**---------------------------------------------------------------------------
*/
typedef struct CI_LeKeyType
{
   	LeUINT16 	iLeVendorId;
   	LeUINT16 	iLeProductType;
   	LeUINT16	iLeProductCode;
   	UINT8		bMajorRevision;
   	UINT8		bMinorRevision;
}
CI_LeKeyType;

typedef struct CI_KeyType
{
   	UINT16	iVendorId;
   	UINT16	iProductType;
   	UINT16	iProductCode;
   	BOOL8	fUpdatesAllowed;
   	UINT8	bMajorRevision;
   	UINT8	bMinorRevision;
}
CI_KeyType;

/*---------------------------------------------------------------------------
**
** Format of header for ControlNet generic (& hybrid) tag LPackets,
** with and without the transport header (sequence number).
**
**---------------------------------------------------------------------------
*/
typedef struct CI_LeGenTagTranHeaderType
{
   	UINT8		bSize;
   	UINT8		bControl;
   	UINT8		bTagPad;
   	UINT8		bTag0;
   	UINT8		bTag1;
   	UINT8		bTag2;
   	LeUINT16	iLeSeqCount;
}
CI_LeGenTagTranHeaderType;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#define CI_IoiSize( pIoi )	( sizeof( CI_IoiType ) + ( ( (CI_IoiType *)( pIoi ) )->bIoiSize << 1 ) )

EXTFUNC NaStatusType	CI_SearchMacPortKey	 		( UINT16 *piPort, UINT32 *plMacId, CI_KeyType *psKey, INT16 iPathSize, UINT8 *pbPath );
EXTFUNC UINT8			*CI_SearchSegment			( UINT8 bSegType, UINT8 bSegForm, UINT8 bSegMask, UINT8 *pbPath, INT16 iPathSize );
EXTFUNC UINT16			CI_CountSegment				( UINT8 bSegType, UINT8 bSegForm, UINT8 bSegMask, UINT8 *pbPath, INT16 iPathSize );
EXTFUNC UINT16			CI_BridgeCountCalc			( UINT16 iPathSize, UINT8 *pbPath );
EXTFUNC UINT8			CI_ParseElectronicKey		( CB_ComBufType *pCombuf, CI_KeyType *psKey, BOOL8 *pIsFound );
EXTFUNC BOOL8			CI_ParseLogicalSeg			( UINT8 **ppIOI, UINT8 *pbSize, UINT8 bSegType, UINT16 *pData, UINT8 *bStatus );
EXTFUNC BOOL8			CI_ParseDataSeg				( UINT8 **ppIOI, UINT8 *pbSize, UINT8 bSegType, UINT8 *pbDataSize, UINT8 **ppData, UINT8 *bStatus );
EXTFUNC UINT8			CI_ParseIoi					( CB_ComBufType *pCombuf, UINT16 *pClass, UINT16 *pInstAttr );
EXTFUNC void 			CI_PrependReplyHeader		( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus );
EXTFUNC void 			CI_PrependReplyHeaderExt	( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT16 iObjStatus );
EXTFUNC void			CI_PrependReplyHeaderAdd	( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT8 iAddStatusSize, UINT16 *pAddStatus );
EXTFUNC void			CI_DevPrependReplyHeaderExt	( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT16 iObjStatus, UINT16 iLeTransId );
EXTFUNC UINT16			CI_PhyMacToNetworkId		( UINT8 bPort, UINT32 lMac, UINT8 *pbNetworkId );

#endif
