/****************************************************************************
**
** File Name
** ---------
**
** NetCfgC.h
**
*****************************************************************************
**
** Description
** -----------
**
** User environment definition for cip core
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef NETCFG_H
#define NETCFG_H

/****************************************************************************
**
** ID (identity) section
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Default id.
**
**---------------------------------------------------------------------------
*/
#define ID_DEF_VENDOR               47
#define ID_DEF_PRODUCT_TYPE         0x0c
#define ID_DEF_PRODUCT_CODE         0x0019
#define ID_DEF_MAJOR_REVISION       1
#define ID_DEF_MINOR_REVISION       1
#define ID_DEF_SERIAL_NUMBER        1
#define ID_DEF_PRODUCT_NAME_LEN     11
#define ID_DEF_PRODUCT_NAME         "UZ01-CNS21U"

/* #define  ID_USE_GET_IDENTITY */

/****************************************************************************
**
** TN (Tag name server) section
**
*****************************************************************************
*/
#define TN_USE_SERVICE

#define TN_MAX_INSTANCES                400

#define TN_SYMBOL_SIZE_MAX_BYTE         128
#define TN_SYMBOL_REGIST_MAX_BYTE       256

#define TN_HASH_SIZE                    40
#define TN_HASH_MULTIPLIER_1ST          53
#define TN_HASH_MULTIPLIER_2ND          29

/* #define  TN_USE_CF           */
/* #define  TN_USE_ACCESS_RIGHT */
/* #define  TN_USE_QUERY        */

#define TN_NV_WORK_RAM_SIZE_BYTE        56000

/****************************************************************************
**
** SY (assembly) section
**
*****************************************************************************
*/
#define SY_USE_SERVICE

#define SY_MAX_INSTANCE                 126
#define SY_MAX_CONNECTIONS              126

#define SY_MAX_MEMBERS                  8   /* Max 8    */
#define SY_MAX_MEMBER_PATH_SIZE         4   /* in Byte  */

#define SY_MAX_REG_ERROR_CODE           32

/****************************************************************************
**
** BF (buffer fragment mapper) section
**
*****************************************************************************
*/
#define BF_USE_SERVICE

/****************************************************************************
**
** CM (connection manager) section
**
*****************************************************************************
*/
/* #define  CM_USE_LARGE_FOPEN */

/****************************************************************************
**
** CC (connection configuration) section
**
*****************************************************************************
*/
#define CC_USE_SERVICE

#define CC_MAX_INSTANCES                126
#define CC_INSTANCE_REC_SIZE            328
#define CC_MAX_FWD_REQUEST				16

/****************************************************************************
**
** MR (message router) section
**
*****************************************************************************
*/
#define MR_USER_OBJECTS                 20
#define MR_CORE_OBJECTS                 10

#define MR_MAX_SERVICE_TRANS_RECS       32

/****************************************************************************
**
** NA (application interface services) section
**
*****************************************************************************
*/
/* #define  NA_USE_C3_INDICATE */
#define NA_CIPCORE_PANIC_CODE           0xFFFFFFFE

/****************************************************************************
**
** CD (communication driver) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Supported Communication Device Objects.
**
**---------------------------------------------------------------------------
*/
#define CD_SM_OBJECTS       /* Include ControlNet Objs          */
#define CD_PC_OBJECTS       /* Include PC21Bus Backplane Objs   */
/* #define CD_EN_OBJECTS */ /* Include Ethernet Objs            */
/* #define CD_SL_OBJECTS */ /* Include Serial Objs              */
/* #define CD_GN_OBJECTS */ /* Include General Objs             */

#define CD_INIT_START_SM            FALSE
#define CD_INIT_START_PC            TRUE
#define CD_INIT_START_EN            FALSE
#define CD_INIT_START_SL            FALSE
#define CD_INIT_START_GN            FALSE

#define CD_CONTROLNET_PORT          2
#define CD_PC21BUS_PORT             1
#define CD_ETHERNET_PORT            0
#define CD_SERIAL_USB_PORT          0
#define CD_SERIAL_232_PORT          0
#define CD_GENERAL_PORT             0

#define CD_LAST_PORT                CD_CONTROLNET_PORT
#define CD_DEFAULT_PORT             CD_PC21BUS_PORT
#define CD_RESET_WAIT_PORT          CD_CONTROLNET_PORT

#define CD_CONTROLNET_TYPE          3
#define CD_PC21BUS_TYPE             128
#define CD_ETHERNET_TYPE            4
#define CD_SERIAL_USB_TYPE          129
#define CD_SERIAL_232_TYPE          130
#define CD_DEVICENET_TYPE           5

#define CD_CONTROLNET_NAME          "ControlNet"
#define CD_PC21BUS_NAME             "CS1Bus"
#define CD_ETHERNET_NAME            "Ethernet"
#define CD_SERIAL_USB_NAME          "USB"
#define CD_SERIAL_232_NAME          "Serial"
#define CD_DEVICENET_NAME           "DeviceNet"

#define CD_CONTROLNET_NAME_SIZE     10
#define CD_PC21BUS_NAME_SIZE        6
#define CD_ETHERNET_NAME_SIZE       8
#define CD_SERIAL_USB_NAME_SIZE     3
#define CD_SERIAL_232_NAME_SIZE     6
#define CD_DEVICENET_NAME_SIZE      9

#define CD_CONTROLNET_CLASS         0xF0
#define CD_PC21BUS_CLASS            0xC5
#define CD_ETHERNET_CLASS           0xF5
#define CD_SERIAL_USB_CLASS         0xC6
#define CD_SERIAL_232_CLASS         0xC7
#define CD_GENERAL_CLASS            0x03

#define CD_PORT_OBJ_PATH_SIZE       4

/*---------------------------------------------------------------------------
**
** Lower bound on the unconnected transmit retry timeout. (in ms)
**
**---------------------------------------------------------------------------
*/
#define CD_CONTROLNET_MIN_LINK_TIMEOUT      100L
#define CD_PC21BUS_MIN_LINK_TIMEOUT         5000L
#define CD_ETHERNET_MIN_LINK_TIMEOUT        5000L
#define CD_SERIAL_MIN_LINK_TIMEOUT          5000L

#define CN_UCMM_RETRY_LIMIT                 3
#define PC_UCMM_RETRY_LIMIT                 1
#define EN_UCMM_RETRY_LIMIT                 1
#define SL_UCMM_RETRY_LIMIT                 1

#define CD_PC21BUS_FORWARD_REQ_TIMEOUT      5000L
#define CD_ETHERNET_FORWARD_REQ_TIMEOUT     5000L
#define CD_SERIAL_FORWARD_REQ_TIMEOUT       5000L

#define CD_PC21BUS_RESET_WAIT_TIMEOUT       1000L
#define CD_ETHERNET_RESET_WAIT_TIMEOUT      1000L
#define CD_SERIAL_RESET_WAIT_TIMEOUT        1000L

#define CD_MAX_UCMM_TIMEOUT                 5000L

/*---------------------------------------------------------------------------
**
** Max number of class 0,1 and class 3 connections allowed.
** These numbers are used to define the number of transports allowed
** at any given time.
**
**---------------------------------------------------------------------------
*/
/* #define CD_USE_CLASS_0 */
#define CD_USE_CLASS_1

#define CD_NUM_CLASS_1                  127
#define CD_NUM_CLASS_3                  127
#define CD_NUM_CONNECTIONS              127

#define CD_CN_GEN_TAG_MAX               127
#define CD_PC_GEN_TAG_MAX               127
#define CD_EN_GEN_TAG_MAX               127
#define CD_SL_GEN_TAG_MAX               127

/*---------------------------------------------------------------------------
**
** Maximum data size.
**
**---------------------------------------------------------------------------
*/
#define CD_MAC_HEADER_SIZE              8

#define CD_MAX_SCHEDULED_BAND_SIZE      476     /* 510 - ( 8 + sizeof( kp_TuiFrameType ) )          */
#define CD_MAX_SCHEDULED_DATA_SIZE      468     /* 510 - ( ( 8 + sizeof( kp_TuiFrameType ) ) + 8 )  */
#define CD_MAX_UNSCHEDULED_DATA_SIZE    502     /* 510 - 8 */

/*---------------------------------------------------------------------------
**
** ControlNet communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define SM_USE_IFTAG
#define SM_MAX_IFTAG                    2
#define SM_MAX_IF_MESSAGE_QUEUE         25

/*---------------------------------------------------------------------------
**
** PC21BUS communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define PC_CD_MESSAGE_ID                0x00
#define PC_CD_MESSAGE_POOL              0xFFFF

/*---------------------------------------------------------------------------
**
** Serial communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define SL_CD_MESSAGE_ID                0x0002
#define SL_CD_MESSAGE_POOL              0xFFFF

#define SL_CD_MAX_PORT                  2
#define SL_CD_PORT_USB                  0
#define SL_CD_PORT_RS232C               1

/*---------------------------------------------------------------------------
**
** Ethernet communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define EN_TCP_MAX_HOSTNAME_LENGTH      64
#define EN_TCP_MAX_DOMAINNAME_LENGTH    48

#define EN_MAX_TCP_SOCKETS              30
#define EN_MAX_INCOMING_CONNECTIONS     25
#define EN_MAX_OUTGOING_CONNECTIONS     25

/* #define EN_USE_CLASS_1 */
/* #define EN_USE_REAL_UDP */

#define EN_C1SEQUENCE_OFFSET_BYTE       60
#define EN_C1SEQUENCE_OFFSET_WORD       30
#define EN_REAL_HEADER_BYTE             62      /* Ethernet Header      : 14 +          */
                                                /* IP Header            : 20 +          */
                                                /* UDP Header           :  8 +          */
                                                /* ENCAP Header         : 18 +          */
                                                /* C1 Sequence count    :  2            */

#ifdef  EN_USE_REAL_UDP
#define ER_TX_RATE_TICK_TIME            500L    /* 500us    */
#else
#define ER_TX_RATE_TICK_TIME            1000L   /* 1ms      */
#endif
#define	ER_TX_MAX_RATE_TIME				0xffffffff

#define EI_MAX_IP_LIST                  512

/****************************************************************************
**
** UM (Unconnected Message Manager UCMM) configuration
**
*****************************************************************************
*/
#define UM_UCMM_MAX_CLIENT_TRANS_RECS   16
#define UM_UCMM_MAX_SERVER_TRANS_RECS   16
#define UM_UCMM_MAX_TRANS_RECS          ( UM_UCMM_MAX_CLIENT_TRANS_RECS + UM_UCMM_MAX_SERVER_TRANS_RECS )

#define UM_CI_TRANS_REC_MASK        0x03ff  /* UCMM transaction rec num mask   */
#define UM_CI_SEQ_NO_INCR           0x0400  /* UCMM sequence num incr value    */

#define UM_LC_TRANS_REC_MASK        0x000f  /* UCMM transaction rec num mask   */
#define UM_LC_SEQ_NO_INCR           0x0010  /* UCMM sequence num incr value    */

/****************************************************************************
**
** Diagnostic counter configuration
**
*****************************************************************************
*/
/* #define  UM_USE_DIAGNOSTIC */
/* #define  PC_USE_DIAGNOSTIC */
/* #define  SM_USE_DIAGNOSTIC */

/****************************************************************************
**
** GS (General Services) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Watch dog refresh
**
**---------------------------------------------------------------------------
*/
#define GS_WDT_USE

/*---------------------------------------------------------------------------
**
** Definition of General Services Heap and Fault Sizes
**
**---------------------------------------------------------------------------
*/
#define GS_TOTAL_HEAP_SIZE              279L*1024L  /* Static + 2KByte  */

#define GS_HEAP_MIN_BLK_SIZE            16          /* size of smallest heap block   */
#define GS_HEAP_MAX_BLK_SIZE            576         /* size of max block (in bytes)  */
#define GS_HEAP_MAX_CAPACITIES          256

#define GS_HEAP_NUM_PARTITIONS          6           /* num of memory heap partitions */

/* 120416Byte */
#define GS_PARTITION_SIZES              16,  32,  48, 128, 256, 576
#define GS_PARTITION_CAPACITIES        320, 520, 320, 256, 256, 256
#define GS_PARTITION_THROTTLES           1,   1,   1,   1,   1,   1

/*---------------------------------------------------------------------------
**
** Definition of debug options
**
**---------------------------------------------------------------------------
*/
/* #define GS_DEB_HEAP_ALLOC    */
/* #define GS_DEB_EM_WRITE_LOG  */
/* #define GS_DEB_HEAP_FILCHK   */
/* #define GS_DEB_HEAP_PRTCHK   */

/* #define GS_EM_WRITE_ADDRESS      ( 0xa8030000 )  */

/****************************************************************************
**
** OE (operating environment) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Timer tick source & speed (in ms).
**
**---------------------------------------------------------------------------
*/
#define CIP_OS_SYSTEM_CLOCK             10
#define CIP_TIMER_TICK_PRIOD            10

/*---------------------------------------------------------------------------
**
** Interrupt mask level.
**
**---------------------------------------------------------------------------
*/
#define CIP_INT_MASK_LEVEL              15

/*---------------------------------------------------------------------------
**
** Task IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_TID_GS_TIMER                21      /* Timer service                        */

#ifdef CD_SM_OBJECTS
#define CIP_TID_SM_CD_CONFIG            22      /* ControlNet CD Configuration          */
#define CIP_TID_SM_CD_TX_UNSCH          23      /* ControlNet CD TX Unscheduled         */
#ifdef SM_USE_IFTAG
#define CIP_TID_SM_IF                   24      /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_TID_PC_CD_CONFIG            25      /* PC21Bus Backplane CD Configuration   */
#define CIP_TID_PC_CD_TX_UNSCH          26      /* PC21Bus Backplane CD TX Unscheduled  */
#define CIP_TID_PC_CD_RX_UNSCH          27      /* PC21Bus Backplane CD RX Unscheduled  */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_TID_SL_CD_CONFIG                    /* Serial CD Configuration              */
#define CIP_TID_SL_CD_TX_UNSCH                  /* Serial CD TX Unscheduled             */
#define CIP_TID_SL_CD_RX_UNSCH                  /* Serial CD RX Unscheduled             */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_TID_EN_CD_CONFIG                    /* Ethernet CD Configuration            */
#define CIP_TID_EN_CD_TX_UNSCH                  /* Ethernet CD TX Unscheduled           */
#define CIP_TID_EN_CD_PASSIVE_WAIT              /* Ethernet CD Encap Msg Passive Wait   */
#define CIP_TID_EN_CD_OUTGOING                  /* Ethernet CD Encap Msg Outgoing       */
#define CIP_TID_EN_CD_ENCAP_RECV                /* Ethernet CD Encap Msg Receive
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#define CIP_TID_EN_CD_ENCAP_SEND                /* Ethernet CD Encap Msg Send
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#endif

#ifdef CD_SM_OBJECTS
#define CIP_TID_KP_SEQ                  28      /* Keeper Object Sequence Task          */
#define CIP_TID_KP_MSG                  29      /* Keeper Object Message Task           */
#define CIP_TID_SM_PARSER               30      /* SMAC ASIC Receive Parser             */
#define CIP_TID_SM_STATE                31      /* SMAC ASIC CNet Object                */
#define CIP_TID_SM_TX_SCH               32      /* SMAC ASIC Scheduled Transmission     */
#endif

#define CIP_TID_MR                      33      /* Message Router Object                */
#define CIP_TID_TN                      34      /* Tag name server Object               */

#ifdef CD_SM_OBJECTS
#define CIP_TID_CN                      35      /* ControlNet Object                    */
#endif

#define CIP_TID_UM                      36      /* UCMM processing                      */
#define CIP_TID_ID                      37      /* Identity Object                      */
#define CIP_TID_CM                      38      /* Connection Manager Object            */

#ifdef SY_USE_SERVICE
#define CIP_TID_SY                      39      /* Assembly Object                      */
#endif

#ifdef CC_USE_SERVICE
#define CIP_TID_CC                      40      /* Connection Config/Scheduling Object  */
#endif

#define CIP_TID_PT                      41      /* Port Object                          */
#define CIP_TID_NV                      42      /* Non-Volatile Service                 */
#define CIP_TID_NA_SRV                  43      /* Core server interface service        */
#define CIP_TID_NA                      44      /* Core application interface service   */
#define CIP_TID_NA_API                  45      /* Core API service                     */

#ifdef CD_EN_OBJECTS
#define CIP_TID_EN_CD_UDP_RECV                  /* Ethernet CD Encap UDP Receive        */
#define CIP_TID_EN_CD_UDP_SEND                  /* Ethernet CD Encap UDP Send           */
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
#define CIP_TID_EN_CD_CLASS1_RECV               /* Ethernet CD Class1 UDP Receive       */
#endif
#define CIP_TID_EN_CD_CLASS1_SEND               /* Ethernet CD Class1 API Send          */
#endif
#endif

#ifdef CD_SM_OBJECTS
#define CIP_TID_SM_CD_STREAM_B          46      /* ControlNet CD Stream B Submit        */
#define CIP_TID_SM_CD_STREAM_C          47      /* ControlNet CD Stream C Submit        */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_TID_TP                              /* TCP/IP Interface                     */
#define CIP_TID_EL                              /* Ethernet link                        */
#define CIP_TID_EI                              /* Ethernet list identity               */
#define CIP_TID_EV                              /* Ethernet non-volatile storage util   */
#ifdef EN_USE_CLASS_1
#define CIP_TID_ER                              /* Ethernet realtime driver             */
#endif
#endif

/*---------------------------------------------------------------------------
**
** Task Stack Size ( Byte )
**
**---------------------------------------------------------------------------
*/
#define CIP_STK_GS_TIMER                512     /* Timer service                        */

#ifdef CD_SM_OBJECTS
#define CIP_STK_SM_CD_CONFIG            512     /* ControlNet CD Configuration          */
#define CIP_STK_SM_CD_TX_UNSCH          512     /* ControlNet CD TX Unscheduled         */
#ifdef SM_USE_IFTAG
#define CIP_STK_SM_IF                   512     /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_STK_PC_CD_CONFIG            512     /* PC21Bus Backplane CD Configuration   */
#define CIP_STK_PC_CD_TX_UNSCH          512     /* PC21Bus Backplane CD TX Unscheduled  */
#define CIP_STK_PC_CD_RX_UNSCH          512     /* PC21Bus Backplane CD RX Unscheduled  */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_STK_SL_CD_CONFIG                    /* Serial CD Configuration              */
#define CIP_STK_SL_CD_TX_UNSCH                  /* Serial CD TX Unscheduled             */
#define CIP_STK_SL_CD_RX_UNSCH                  /* Serial CD RX Unscheduled             */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_STK_EN_CD_CONFIG                    /* Ethernet CD Configuration            */
#define CIP_STK_EN_CD_TX_UNSCH                  /* Ethernet CD TX Unscheduled           */
#define CIP_STK_EN_CD_PASSIVE_WAIT              /* Ethernet CD Encap Msg Passive Wait   */
#define CIP_STK_EN_CD_OUTGOING                  /* Ethernet CD Encap Msg Outgoing       */
#define CIP_STK_EN_CD_ENCAP_RECV                /* Ethernet CD Encap Msg Receive        */
#define CIP_STK_EN_CD_ENCAP_SEND                /* Ethernet CD Encap Msg Send           */
#endif

#ifdef CD_SM_OBJECTS
#define CIP_STK_KP_SEQ                  512     /* Keeper Object Sequence Task          */
#define CIP_STK_KP_MSG                  512     /* Keeper Object Message Task           */
#define CIP_STK_SM_PARSER               512     /* SMAC ASIC Receive Parser             */
#define CIP_STK_SM_STATE                512     /* SMAC ASIC CNet Object                */
#define CIP_STK_SM_TX_SCH               512     /* SMAC ASIC Scheduled Transmission     */
#endif

#define CIP_STK_MR                      512     /* Message Router Object                */
#define CIP_STK_TN                      512     /* Tag name server Object               */

#ifdef CD_SM_OBJECTS
#define CIP_STK_CN                      512     /* ControlNet Object                    */
#endif

#define CIP_STK_UM                      512     /* UCMM processing                      */
#define CIP_STK_ID                      512     /* Identity Object                      */
#define CIP_STK_CM                      512     /* Connection Manager Object            */

#ifdef SY_USE_SERVICE
#define CIP_STK_SY                      512     /* Assembly Object                      */
#endif

#ifdef CC_USE_SERVICE
#define CIP_STK_CC                      512     /* Connection Config/Scheduling Object  */
#endif

#define CIP_STK_PT                      512     /* Port Object                          */
#define CIP_STK_NV                      512     /* Non-Volatile Service                 */
#define CIP_STK_NA_SRV                  512     /* Core server interface service        */
#define CIP_STK_NA                      512     /* Core application interface service   */
#define CIP_STK_NA_API                  512     /* Core API service                     */

#ifdef CD_EN_OBJECTS
#define CIP_STK_EN_CD_UDP_RECV                  /* Ethernet CD Encap UDP Receive        */
#define CIP_STK_EN_CD_UDP_SEND                  /* Ethernet CD Encap UDP Send           */
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
#define CIP_STK_EN_CD_CLASS1_RECV               /* Ethernet CD Class1 UDP Receive       */
#endif
#define CIP_STK_EN_CD_CLASS1_SEND               /* Ethernet CD Class1 RPI Send          */
#endif
#endif

#ifdef CD_SM_OBJECTS
#define CIP_STK_SM_CD_STREAM_B          512     /* ControlNet CD Stream B Submit        */
#define CIP_STK_SM_CD_STREAM_C          512     /* ControlNet CD Stream C Submit        */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_STK_TP                              /* TCP/IP Interface                     */
#define CIP_STK_EL                              /* Ethernet link                        */
#define CIP_STK_EI                              /* Ethernet list identity               */
#define CIP_STK_EV                              /* Ethernet non-volatile storage util   */
#ifdef EN_USE_CLASS_1
#define CIP_STK_ER                              /* Ethernet realtime driver             */
#endif
#endif

/*---------------------------------------------------------------------------
**
** Task priorities
**
**---------------------------------------------------------------------------
*/
#define PRI_BASE_C0                     2       /* Critical section                     */
#define PRI_BASE_C1                     3       /* Driver level                         */
#define PRI_BASE_C2                     5       /* Utility level                        */
#define PRI_BASE_C3                     6       /* Application interface level          */
#define PRI_BASE_C4                     13      /* Local object level                   */

/*---------------------------------------------------------------------------
**
** Event IDs
**
**---------------------------------------------------------------------------
*/
/*
** Interrupt Flag
*/
#ifdef CD_SM_OBJECTS
#define CIP_EID_KP_SEQ_WAIT                 1
#define CIP_EID_KP_MSG_WAIT                 2
#define CIP_EID_SM_SCREENER                 3
#define CIP_EID_SM_TONE                     4
#define CIP_EID_SM_SELFTEST                 5
#define CIP_EID_SM_RX_AVAIL                 6
#define CIP_EID_SM_TX_AVAIL                 7
#define CIP_EID_SM_TMINUS_DONE              8
#endif

/*
** Message queue
*/
#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_TX_UNSCH_QUEUE        9
#define CIP_EID_SM_CD_CONFIG_QUEUE          10
#endif

#ifdef CD_PC_OBJECTS
#define CIP_EID_PC_CD_TX_UNSCH_QUEUE        11
#define CIP_EID_PC_CD_CONFIG_QUEUE          12
#endif

#ifdef CD_SL_OBJECTS
#define CIP_EID_SL_CD_TX_UNSCH_QUEUE
#define CIP_EID_SL_CD_CONFIG_QUEUE
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_TX_UNSCH_QUEUE
#define CIP_EID_EN_CD_CONFIG_QUEUE
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
#define CIP_EID_EN_CD_RPI_TX
#endif
#endif
#endif

#define CIP_EID_MR_QUEUE                    13
#define CIP_EID_TN_QUEUE                    14

#ifdef CD_SM_OBJECTS
#define CIP_EID_CN_QUEUE                    15
#endif

#define CIP_EID_UM_QUEUE                    16
#define CIP_EID_ID_QUEUE                    17
#define CIP_EID_CM_QUEUE                    18

#ifdef SY_USE_SERVICE
#define CIP_EID_SY_QUEUE                    19
#endif

#ifdef CC_USE_SERVICE
#define CIP_EID_CC_QUEUE                    20
#endif

#ifdef CD_SM_OBJECTS
#define CIP_EID_KP_QUEUE                    21
#endif

#define CIP_EID_PT_QUEUE                    22

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_STATE_QUEUE              23
#define CIP_EID_SM_SCH_TX_QUEUE             24
#define CIP_EID_SM_STOP_TUI                 25
#define CIP_EID_SM_WRITE_TUI                26
#endif

#define CIP_EID_NV_QUEUE                    27
#define CIP_EID_NA_QUEUE                    28

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_ENCAP_RELEASE                 /*  ( + EN_MAX_TCP_SOCKETS )    */
#endif

/*
** Application I/F
*/
/* application response wait  */
#define CIP_EID_IR_DV_RESET_CHECK           29
#define CIP_EID_IR_DV_CONFIG_CHECK          30
#define CIP_EID_IR_ME_OPEN                  31
#define CIP_EID_IR_ME_OPEN_COMPLETE         32
#define CIP_EID_IR_ME_CLOSE                 33
#define CIP_EID_IR_ME_DATA_ACCESS           34
#define CIP_EID_IR_MS_WRITE                 35
#define CIP_EID_IR_MS_READ                  36
#define CIP_EID_IR_MS_CLEAR                 37
#define CIP_EID_IR_MS_SUM_CHECK             38
#define CIP_EID_IR_MS_EXIST_CHECK           39
#define CIP_EID_IR_MS_START_PARAMETER       40
#define CIP_EID_IR_MS_START_WITH_RANGE      41
#define CIP_EID_IR_MS_END_PARAMETER         42
#define CIP_EID_IR_MS_WRITE_DATA_BLOCK      43
#define CIP_EID_IR_MS_READ_DATA_BLOCK       44
#define CIP_EID_IR_MS_ABORT                 45
#define CIP_EID_IR_ST_DEVICE_STS_GET        46
#define CIP_EID_IR_UM_HANDLE_CHECK          47
#define CIP_EID_IR_UM_ACCESS_CHECK          48

/* core response wait  */
#define CIP_EID_CR_NA_START                 49
#define CIP_EID_CR_NAM_OPEN                 50
#define CIP_EID_CR_NAM_CLOSE                51
#define CIP_EID_CR_NAM_CHANGE_MAC           52
#define CIP_EID_CR_NAM_ADD_OBJECT           53
#define CIP_EID_CR_NAM_ADD_OBJECT2          54
#define CIP_EID_CR_NAM_DEL_OBJECT           55
#define CIP_EID_CR_NAM_CLEAR_PARAM          56
#define CIP_EID_CR_NAU_MESSAGE_SEND         57
#define CIP_EID_CR_NA1_START_SCAN           58
#define CIP_EID_CR_NA1_STOP_SCAN            59
#define CIP_EID_CR_NA1_CLOSE_CONNECT        60
#define CIP_EID_CR_NAC_GET_MODERATOR        61

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_STREAM_B              62
#define CIP_EID_SM_CD_STREAM_C              63
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_TP_QUEUE
#define CIP_EID_EL_QUEUE
#define CIP_EID_EI_QUEUE
#ifdef EN_USE_CLASS_1
#define CIP_EID_ER_QUEUE
#endif
#endif

/*---------------------------------------------------------------------------
**
** Semaphore IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_SID_NV_RESOURCE                 1

#ifdef CD_EN_OBJECTS
#define CIP_SID_EN_SOCKET
#define CIP_SID_EV_RESOURCE
#define CIP_SID_ER_CURRENT_PPS
#endif

#define CIP_SID_TN_BUFFER                   2
#define CIP_SID_MR_ROUTING_TBL              3
#define CIP_SID_CD_TRANSPORT_REC            4

/*
** Application I/F
*/
/* core response wait  */
#define CIP_SID_CR_NAM_OPEN                 5
#define CIP_SID_CR_NAM_CLOSE                6
#define CIP_SID_CR_NAM_CHANGE_MAC           7
#define CIP_SID_CR_NAM_ADD_OBJECT           8
#define CIP_SID_CR_NAM_ADD_OBJECT2          9
#define CIP_SID_CR_NAM_DEL_OBJECT           10
#define CIP_SID_CR_NAM_CLEAR_PARAM          11
#define CIP_SID_CR_NAU_MESSAGE_SEND         12
#define CIP_SID_CR_NA1_START_SCAN           13
#define CIP_SID_CR_NA1_STOP_SCAN            14
#define CIP_SID_CR_NA1_CLOSE_CONNECT        15
#define CIP_SID_CR_NAC_GET_MODERATOR        16

/* application response wait  */
#ifdef  ID_USE_GET_IDENTITY
#define CIP_SID_IR_ST_DEVICE_STS_GET
#endif
#define CIP_SID_IR_DV_CONFIG_CHECK          17

/*---------------------------------------------------------------------------
**
** MailBox IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_MID_NA                          21  /* CIP core public interface service    */
#define CIP_MID_NA_API                      22  /* CIP API service                      */

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
#define CIP_MID_SM_IF                       23  /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_MID_PC                          24  /* PC21Bus Backplane CD Unscheduled     */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_MID_SL                              /* Serial CD Unscheduled                */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_MID_EV                              /* Ethernet non-volatile storage util   */
#define CIP_MID_EN_OUT_GOING_ENCAP              /* Ethernet CD OutGoingEncap            */
#define CIP_MID_EN_CD_UDP_SEND                  /* Ethernet CD UDP Send                 */
#define CIP_MID_EN_CD_ENCAP_RECV                /* Ethernet CD Encap Msg Receive
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#define CIP_MID_EN_CD_ENCAP_SEND                /* Ethernet CD Encap Msg Send
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#define CIP_MID_EN_CD_ENCAP_TEMP                /* Ethernet CD Encap Msg Temp
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#endif

/*---------------------------------------------------------------------------
**
** Memory Pool IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_PID_NA                          1   /* CIP core public interface service    */

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
#define CIP_PID_SM_IF                       1   /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_PID_PC                          1   /* PC21Bus Backplane CD Unscheduled     */
#endif

#define CIP_MAIL_MAX_SIZE                   32  /* in Byte  */

#endif

