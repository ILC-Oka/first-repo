/*****************************************************************************/
/* (C)	Copyright OMRON  Corporation 2007									 */
/*				All Rights Reserved 										 */
/*****************************************************************************/
#ifndef	__CIPCOMMON_H_
#define	__CIPCOMMON_H_

#ifdef __cplusplus
extern "C" {
#endif


/*------------------------------------------------------------------------------*/
/* CIP Object ID (Refer to pp.177,178, CIP Common Specifications Vol 1, Ed 3.2) */
/*------------------------------------------------------------------------------*/
#define CIP_CLASS_IDENTITY							0x0001
#define CIP_CLASS_MESSAGE_ROUTER					0x0002
#define CIP_CLASS_DEVICENET							0x0003
#define CIP_CLASS_ASSEMBLY							0x0004
#define CIP_CLASS_CONNECTION						0x0005
#define CIP_CLASS_CONNECTION_MANAGER				0x0006
#define CIP_CLASS_REGISTER							0x0007
#define CIP_CLASS_DISCRETE_INPUT_POINT				0x0008
#define CIP_CLASS_DISCRETE_OUTPUT_POINT				0x0009
#define CIP_CLASS_ANALOG_INPUT_POINT				0x000A
#define CIP_CLASS_ANALOG_OUTPUT_POINT				0x000B
#define CIP_CLASS_PRESENCE_SENSING					0x000E
#define CIP_CLASS_PARAMETER							0x000F
#define CIP_CLASS_PARAMETER_GROUP					0x0010
#define CIP_CLASS_GROUP								0x0012
#define CIP_CLASS_DISCRETE_INPUT_GROUP				0x001D
#define CIP_CLASS_DISCRETE_OUTPUT_GROUP				0x001E
#define CIP_CLASS_DISCRETE_GROUP					0x001F
#define CIP_CLASS_ANALOG_INPUT_GROUP				0x0020
#define CIP_CLASS_ANALOG_OUTPUT_GROUP				0x0021
#define CIP_CLASS_ANALOG_GROUP						0x0022
#define CIP_CLASS_POSITION_SENSOR					0x0023
#define CIP_CLASS_POSITION_CONTROLLER_SUPERVISOR	0x0024
#define CIP_CLASS_POSITION_CONTROLLER				0x0025
#define CIP_CLASS_BLOCK_SEQUENCER					0x0026
#define CIP_CLASS_COMMAND_BLOCK						0x0027
#define CIP_CLASS_MOTOR_DATA						0x0028
#define CIP_CLASS_CONTROL_SUPERVISOR				0x0029
#define CIP_CLASS_ACDC_DRIVE						0x002A
#define CIP_CLASS_ACKNOWLEDGE_HANDLER				0x002B
#define CIP_CLASS_OVERLOAD							0x002C
#define CIP_CLASS_SOFTSTART							0x002D
#define CIP_CLASS_SELECTION							0x002E
#define CIP_CLASS_S_DEVICE_SUPERVISOR				0x0030
#define CIP_CLASS_S_ANALOG_SENSOR					0x0031
#define CIP_CLASS_S_ANALOG_ACTUATOR					0x0032
#define CIP_CLASS_S_SINGLE_STAGE_CONTROLLER			0x0033
#define CIP_CLASS_S_GAS_CALIBRATION					0x0034
#define CIP_CLASS_TRIP_POINT						0x0035
#define CIP_CLASS_FILE								0x0037
#define CIP_CLASS_S_PARTIAL_PRESSURE				0x0038
#define CIP_CLASS_SAFETY_SUPERVISOR					0x0039
#define CIP_CLASS_SAFETY_VALIDATOR					0x003A
#define CIP_CLASS_SAFETY_DISCRETE_OUTPUT_POINT		0x003B
#define CIP_CLASS_SAFETY_DISCRETE_OUTPUT_GROUP		0x003C
#define CIP_CLASS_SAFETY_DISCRETE_INPUT_POINT		0x003D
#define CIP_CLASS_SAFETY_DISCRETE_INPUT_GROUP		0x003E
#define CIP_CLASS_SAFETY_DUAL_CHANNEL_OUTPUT		0x003F
#define CIP_CLASS_S_SENSOR_CALIBRATION				0x0040
#define CIP_CLASS_EVENT_LOG							0x0041
#define CIP_CLASS_MOTION_AXIS						0x0042
#define CIP_CLASS_TIME_SYNC							0x0043
#define CIP_CLASS_CONTROLNET						0x00F0
#define CIP_CLASS_CONTROLNET_KEEPER					0x00F1
#define CIP_CLASS_CONTROLNET_SCHEDULING				0x00F2
#define CIP_CLASS_CONNECTION_CONFIGURATION			0x00F3
#define CIP_CLASS_PORT								0x00F4
#define CIP_CLASS_TCPIP_INTERFACE					0x00F5
#define CIP_CLASS_ETHERNET_LINK						0x00F6


/*------------------------------------------------------------------*/
/* CIP Reserved Class Attribute ID for All Object Class				*/
/* (Refer to pp.136,137, CIP Common Specifications Vol 1, Ed 3.2)	*/
/*------------------------------------------------------------------*/
#define CIP_CA_REVISION									0x0001
#define CIP_CA_MAX_INSTANCE								0x0002
#define CIP_CA_NUMBER_OF_INSTANCES						0x0003
#define CIP_CA_OPTIONAL_ATTRIBUTE_LIST					0x0004
#define CIP_CA_OPTIONAL_SERVICE_LIST					0x0005
#define CIP_CA_MAXIMUM_ID_NUMBER_CLASS_ATTRIBUTES		0x0006
#define CIP_CA_MAXIMUM_ID_NUMBER_INSTANCE_ATTRIBUTES	0x0007


/*------------------------------------------------------------------------------*/
/* CIP Service Code (Refer to pp.1154, CIP Common Specifications Vol 1, Ed 3.2) */
/*------------------------------------------------------------------------------*/
#define CIP_SC_GET_ATTRIBUTES_ALL			0x01
#define CIP_SC_SET_ATTRIBUTES_ALL			0x02
#define CIP_SC_GET_ATTRIBUTE_LIST			0x03
#define CIP_SC_SET_ATTRIBUTE_LIST			0x04
#define CIP_SC_RESET						0x05
#define CIP_SC_START						0x06
#define CIP_SC_STOP							0x07
#define CIP_SC_CREATE						0x08
#define CIP_SC_DELETE						0x09
#define CIP_SC_MULTIPLE_SERVICE_PACKET		0x0A
#define CIP_SC_APPLY_ATTRIBUTES				0x0D
#define CIP_SC_GET_ATTRIBUTE_SINGLE			0x0E
#define CIP_SC_SET_ATTRIBUTE_SINGLE			0x10
#define CIP_SC_FIND_NEXT_OBJECT_INSTANCE	0x11
#define CIP_SC_ERROR_RESPONSE				0x14
#define CIP_SC_RESTORE						0x15
#define CIP_SC_SAVE							0x16
#define CIP_SC_NO_OPERATION					0x17
#define CIP_SC_GET_MEMBER					0x18
#define CIP_SC_SET_MEMBER					0x19
#define CIP_SC_INSERT_MEMBER				0x1A
#define CIP_SC_REMOVE_MEMBER				0x1B
#define CIP_SC_GROUPSYNC					0x1C


/*------------------------------------------------------------------------------------------*/
/* CIP General Status Code (Refer to pp.1209,1210, CIP Common Specifications Vol 1, Ed 3.2) */
/*------------------------------------------------------------------------------------------*/
#define CIP_GSC_SUCCESS											0x00
#define CIP_GSC_CONNECTION_FAILURE								0x01
#define CIP_GSC_RESOURCE_UNAVAILABLE							0x02
#define CIP_GSC_INVALID_PARAMETER_VALUE							0x03
#define CIP_GSC_PATH_SEGMENT_ERROR								0x04
#define CIP_GSC_PATH_DESTINATION_UNKNOWN						0x05
#define CIP_GSC_PARTIAL_TRANSFER								0x06
#define CIP_GSC_CONNECTION_LOST									0x07
#define CIP_GSC_SERVICE_NOT_SUPPORTED							0x08
#define CIP_GSC_INVALID_ATTRIBUTE_VALUE							0x09
#define CIP_GSC_ATTRIBUTE_LIST_ERROR							0x0A
#define CIP_GSC_ALREADY_IN_REQUESTED_MODE_STATE					0x0B
#define CIP_GSC_OBJECT_STATE_CONFLICT							0x0C
#define CIP_GSC_OBJECT_ALREADY_EXISTS							0x0D
#define CIP_GSC_ATTRIBUTE_NOT_SETTABLE							0x0E
#define CIP_GSC_PRIVILEGE_VIOLATION								0x0F
#define CIP_GSC_DEVICE_STATE_CONFLICT							0x10
#define CIP_GSC_REPLY_DATA_TOO_LARGE							0x11
#define CIP_GSC_FRAGMENTATION_OF_A_PRIMITIVE_VALUE				0x12
#define CIP_GSC_NOT_ENOUGH_DATA									0x13
#define CIP_GSC_ATTRIBUTE_NOT_SUPPORTED							0x14
#define CIP_GSC_TOO_MUCH_DATA									0x15
#define CIP_GSC_OBJECT_DOES_NOT_EXIST							0x16
#define CIP_GSC_SERVICE_FRAGMENTATION_SEQUENCE_NOT_IN_PROGRESS	0x17
#define CIP_GSC_NO_STORED_ATTRIBUTE_DATA						0x18
#define CIP_GSC_STORE_OPERATION_FAILURE							0x19
#define CIP_GSC_ROUTING_FAILURE_REQUEST_PACKET_TOO_LARGE		0x1A
#define CIP_GSC_ROUTING_FAILURE_RESPONSE_PACKET_TOO_LARGE		0x1B
#define CIP_GSC_MISSING_ATTRIBUTE_LIST_ENTRY_DATA				0x1C
#define CIP_GSC_INVALID_ATTRIBUTE_VALUE_LIST					0x1D
#define CIP_GSC_EMBEDDED_SERVICE_ERROR							0x1E
#define CIP_GSC_VENDOR_SPECIFIC_ERROR							0x1F
#define CIP_GSC_INVALID_PARAMETER								0x20
#define CIP_GSC_WRITE_ONCE_VALUE_OR_MEDIUM_ALREADY_WRITTEN		0x21
#define CIP_GSC_INVALID_REPLY_RECEIVED							0x22
#define CIP_GSC_KEY_FAILURE_IN_PATH								0x25
#define CIP_GSC_PATH_SIZE_INVALID								0x26
#define CIP_GSC_UNEXPECTED_ATTRIBUTE_IN_LIST					0x27
#define CIP_GSC_INVALID_MEMBER_ID								0x28
#define CIP_GSC_MEMBER_NOT_SETTABLE								0x29
#define CIP_GSC_GROUP_2_ONLY_SERVER_GENERAL_FAILURE				0x2A


/*-----------------------------------------------------------------------------------------*/
/* CIP Extended Status Code (Refer to pp.113-119, CIP Common Specifications Vol 1, Ed 3.2) */
/*-----------------------------------------------------------------------------------------*/
#define CIP_ESC_CONNECTION_IN_USE_OR_DUPLICATE_FORWAD_OPEN												0x0100
#define CIP_ESC_TRANSPORT_CLASS_AND_TRIGGER_COMBINATION_NOT_SUPPORTED									0x0103
#define CIP_ESC_OWNERSHIP_CONFLICT																		0x0106
#define CIP_ESC_TARGET_CONNECTION_NOT_FOUND																0x0107
#define CIP_ESC_INVALID_NETWORK_CONNECTION_PARAMETER													0x0108
#define CIP_ESC_INVALID_CONNECTION_SIZE																	0x0109
#define CIP_ESC_TARGET_FOR_CONNECTION_NOT_CONFIGURED													0x0110
#define CIP_ESC_RPI_NOT_SUPPORTED																		0x0111
#define CIP_ESC_OUT_OF_CONNECTIONS																		0x0113
#define CIP_ESC_VENDOR_ID_OR_PRODUCT_CODE_MISMATCH														0x0114
#define CIP_ESC_PRODUCT_TYPE_MISMATCH																	0x0115
#define CIP_ESC_REVISION_MISMATCH																		0x0116
#define CIP_ESC_INVALID_PRODUCED_OR_CONSUMED_APPLICATION_PATH											0x0117
#define CIP_ESC_INVALID_OR_INCONSISTENT_CONFIGURATION_APPLICATION_PATH									0x0118
#define CIP_ESC_NON_LISTEN_ONLY_CONNECTION_NOT_OPENED													0x0119
#define CIP_ESC_TARGET_OBJECT_OUT_OF_CONNECTIONS														0x011A
#define CIP_ESC_RPI_IS_SMALLER_THAN_THE_PRODUCTION_INHIBIT_TIME											0x011B
#define CIP_ESC_CONNECTION_TIMED_OUT																	0x0203
#define CIP_ESC_UNCONNECTED_REQUEST_TIMED_OUT															0x0204
#define CIP_ESC_PARAMETER_ERROR_IN_UNCONNECTED_REQUEST_SERVICE											0x0205
#define CIP_ESC_UNCONNECTED_ACKNOWLEDGE_WITHOUT_REPLY													0x0207
#define CIP_ESC_NO_BUFFER_MEMORY_AVAILABLE																0x0301
#define CIP_ESC_NETWORK_BANDWIDTH_NOT_AVAILABLE_FOR_DATA												0x0302
#define CIP_ESC_NO_CONSUMED_CONNECTION_ID_FILTER_AVAILABLE												0x0303
#define CIP_ESC_NOT_CONFIGURED_TO_SEND_SCHEDULED_PRIORITY_DATA											0x0304
#define CIP_ESC_SCHEDULE_SIGNATURE_MISMATCH																0x0305
#define CIP_ESC_SCHEDULE_SIGNATURE_VALIDATION_NOT_POSSIBLE												0x0306
#define CIP_ESC_PORT_NOT_AVAILABLE																		0x0311
#define CIP_ESC_LINK_ADDRESS_NOT_VALID																	0x0312
#define CIP_ESC_INVALID_SEGMENT_IN_CONNECTION_PATH														0x0315
#define CIP_ESC_ERROR_IN_FORWARD_CLOSE_SERVICE_CONNECTION_PATH											0x0316
#define CIP_ESC_SCHEDULING_NOT_SPECIFIED																0x0317
#define CIP_ESC_LINK_ADDRESS_TO_SELF_INVALID															0x0318
#define CIP_ESC_SECONDARY_RESOURCES_UNAVAILABLE															0x0319
#define CIP_ESC_RACK_CONNECTION_ALREADY_ESTABLISHED														0x031A
#define CIP_ESC_MODULE_CONNECTION_ALREADY_ESTABLISHED													0x031B
#define CIP_ESC_MISCELLANEOUS																			0x031C
#define CIP_ESC_REDUNDANT_CONNECTION_MISMATCH															0x031D
#define CIP_ESC_NO_MORE_USER_CONFIGURABLE_LINK_CONSUMER_RESOURCES_AVAILABLE_IN_THE_PRODUCING_MODULE		0x031E
#define CIP_ESC_NO_USER_CONFIGURABLE_LINK_CONSUMER_RESOURCES_AVAILABLE_IN_THE_PRODUCING_MODULE			0x031F
#define CIP_ESC_NETWORK_LINK_IN_PATH_TO_MODULE_IS_OFFLINE												0x0800
#define CIP_ESC_NO_TARGET_APPLICATION_DATA_AVAILABLE													0x0810
#define CIP_ESC_NO_ORIGINATOR_APPLICATION_DATA_AVAILABLE												0x0811
#define CIP_ESC_NOT_CONFIGURED_FOR_OFF_SUBNET_MULTICAST													0x0813


/* Logical Segment type */
#define	CIP_LOGICAL_SEGMENT_CLASS			0x20
#define	CIP_LOGICAL_SEGMENT_INSTANCE		0x24
#define CIP_LOGICAL_SEGMENT_ATTRIBUTE		0x30

#define	CIP_ANSI_EXTENDED_SYMBOL_SEGMENT	0x91

#define	CIP_LOGICAL_FORMAT_8BIT				0x00
#define	CIP_LOGICAL_FORMAT_16BIT			0x01
#define	CIP_LOGICAL_FORMAT_32BIT			0x02

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* __CIPCOMMON_H_ */