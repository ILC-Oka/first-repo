/****************************************************************************
**
** File Name
** ---------
**
** NetCfgN.h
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
#define ID_DEF_PRODUCT_TYPE         0x0e
#define ID_DEF_PRODUCT_CODE         0x001b
#define ID_DEF_MAJOR_REVISION       1
#define ID_DEF_MINOR_REVISION       1
#define ID_DEF_SERIAL_NUMBER        1
#define ID_DEF_PRODUCT_NAME_LEN     11
#define ID_DEF_PRODUCT_NAME         "UZ01-NETC01"

#define ID_USE_GET_IDENTITY

/****************************************************************************
**
** TN (Tag name server) section
**
*****************************************************************************
*/
#define TN_USE_SERVICE

#define TN_MAX_INSTANCES                40000

#define TN_SYMBOL_SIZE_MAX_BYTE         128
#define TN_SYMBOL_REGIST_MAX_BYTE       256

#define TN_HASH_SIZE                    4000
#define TN_HASH_MULTIPLIER_1ST          97
#define TN_HASH_MULTIPLIER_2ND          29

#define TN_USE_CF
#define TN_USE_ACCESS_RIGHT
#define TN_USE_QUERY

#define TN_NV_WORK_RAM_SIZE_BYTE        1400000

/****************************************************************************
**
** SY (assembly) section
**
*****************************************************************************
*/
/* #define  SY_USE_SERVICE  */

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
/* #define  CC_USE_SERVICE */

#define CC_MAX_INSTANCES                126
#define CC_INSTANCE_REC_SIZE            328
#define CC_MAX_FWD_REQUEST				16

/****************************************************************************
**
** MR (message router) section
**
*****************************************************************************
*/
#define MR_USER_OBJECTS                 40
#define MR_CORE_OBJECTS                 10

#define MR_MAX_SERVICE_TRANS_RECS       64

/****************************************************************************
**
** NA (application interface services) section
**
*****************************************************************************
*/
#define NA_USE_C3_INDICATE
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
/* #define CD_SM_OBJECTS */ /* Include ControlNet Objs          */
#define CD_PC_OBJECTS       /* Include PC21Bus Backplane Objs   */
#define CD_EN_OBJECTS       /* Include Ethernet Objs            */
#define CD_SL_OBJECTS       /* Include Serial Objs              */
/* #define CD_GN_OBJECTS */ /* Include General Objs             */

#define CD_INIT_START_SM            FALSE
#define CD_INIT_START_PC            TRUE
#define CD_INIT_START_EN            FALSE
#define CD_INIT_START_SL            FALSE
#define CD_INIT_START_GN            FALSE

#define CD_CONTROLNET_PORT          0
#define CD_PC21BUS_PORT             1
#define CD_ETHERNET_PORT            2
#define CD_SERIAL_USB_PORT          3
#define CD_SERIAL_232_PORT          4
#define CD_GENERAL_PORT             0

#define CD_LAST_PORT                CD_SERIAL_232_PORT
#define CD_DEFAULT_PORT             CD_PC21BUS_PORT
#define CD_RESET_WAIT_PORT          CD_PC21BUS_PORT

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
/* #define CD_USE_CLASS_1 */

#define CD_NUM_CLASS_1                  0
#define CD_NUM_CLASS_3                  256
#define CD_NUM_CONNECTIONS              256

#define CD_CN_GEN_TAG_MAX               256
#define CD_PC_GEN_TAG_MAX               256
#define CD_EN_GEN_TAG_MAX               256
#define CD_SL_GEN_TAG_MAX               256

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
/* #define SM_USE_IFTAG */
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

#define SL_CD_HOST_MACID                0x01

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
#define UM_UCMM_MAX_CLIENT_TRANS_RECS   32
#define UM_UCMM_MAX_SERVER_TRANS_RECS   32
#define UM_UCMM_MAX_TRANS_RECS          ( UM_UCMM_MAX_CLIENT_TRANS_RECS + UM_UCMM_MAX_SERVER_TRANS_RECS )

#define UM_CI_TRANS_REC_MASK        0x03ff  /* UCMM transaction rec num mask   */
#define UM_CI_SEQ_NO_INCR           0x0400  /* UCMM sequence num incr value    */

#define UM_LC_TRANS_REC_MASK        0x001f  /* UCMM transaction rec num mask   */
#define UM_LC_SEQ_NO_INCR           0x0020  /* UCMM sequence num incr value    */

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
/* #define GS_WDT_USE */

/*---------------------------------------------------------------------------
**
** Definition of General Services Heap and Fault Sizes
**
**---------------------------------------------------------------------------
*/
#define GS_TOTAL_HEAP_SIZE              690L*1024L

#define GS_HEAP_MIN_BLK_SIZE            16      /* size of smallest heap block   */
#define GS_HEAP_MAX_BLK_SIZE            2032    /* size of max block (in bytes)  */
#define GS_HEAP_MAX_CAPACITIES          512

#define GS_HEAP_NUM_PARTITIONS          6       /* num of memory heap partitions */

/* 313440 Byte */
#define GS_PARTITION_SIZES              32,  64,  128,  576,  800, 2032
#define GS_PARTITION_CAPACITIES        512, 512,  512,  512,  154,   27
#define GS_PARTITION_THROTTLES           1,   1,    1,    1,    1,    1

/*---------------------------------------------------------------------------
**
** Definition of debug options
**
**---------------------------------------------------------------------------
*/
#define GS_DEB_HEAP_ALLOC
/* #define GS_DEB_EM_WRITE_LOG                      */
/* #define GS_DEB_HEAP_FILCHK                       */
/* #define GS_DEB_HEAP_PRTCHK                       */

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
#define CIP_OS_SYSTEM_CLOCK             1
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
#define CIP_TID_GS_TIMER                150     /* Timer service                        */

#ifdef CD_SM_OBJECTS
#define CIP_TID_SM_CD_CONFIG                    /* ControlNet CD Configuration          */
#define CIP_TID_SM_CD_TX_UNSCH                  /* ControlNet CD TX Unscheduled         */
#ifdef SM_USE_IFTAG
#define CIP_TID_SM_IF                           /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_TID_PC_CD_CONFIG            151     /* PC21Bus Backplane CD Configuration   */
#define CIP_TID_PC_CD_TX_UNSCH          152     /* PC21Bus Backplane CD TX Unscheduled  */
#define CIP_TID_PC_CD_RX_UNSCH          153     /* PC21Bus Backplane CD RX Unscheduled  */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_TID_SL_CD_CONFIG            154     /* Serial CD Configuration              */
#define CIP_TID_SL_CD_TX_UNSCH          155     /* Serial CD TX Unscheduled             */
#define CIP_TID_SL_CD_RX_UNSCH          156     /* Serial CD RX Unscheduled             */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_TID_EN_CD_CONFIG            157     /* Ethernet CD Configuration            */
#define CIP_TID_EN_CD_TX_UNSCH          158     /* Ethernet CD TX Unscheduled           */
#define CIP_TID_EN_CD_PASSIVE_WAIT      159     /* Ethernet CD Encap Msg Passive Wait   */
#define CIP_TID_EN_CD_OUTGOING          160     /* Ethernet CD Encap Msg Outgoing       */
#define CIP_TID_EN_CD_ENCAP_RECV        161     /* Ethernet CD Encap Msg Receive
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#define CIP_TID_EN_CD_ENCAP_SEND        191     /* Ethernet CD Encap Msg Send
                                                     ( + EN_MAX_TCP_SOCKETS )           */
#endif

#ifdef CD_SM_OBJECTS
#define CIP_TID_KP_SEQ                          /* Keeper Object Sequence Task          */
#define CIP_TID_KP_MSG                          /* Keeper Object Message Task           */
#define CIP_TID_SM_PARSER                       /* SMAC ASIC Receive Parser             */
#define CIP_TID_SM_STATE                        /* SMAC ASIC CNet Object                */
#define CIP_TID_SM_TX_SCH                       /* SMAC ASIC Scheduled Transmission     */
#endif

#define CIP_TID_MR                      221     /* Message Router Object                */
#define CIP_TID_TN                      222     /* Tag name server Object               */

#ifdef CD_SM_OBJECTS
#define CIP_TID_CN                              /* ControlNet Object                    */
#endif

#define CIP_TID_UM                      223     /* UCMM processing                      */
#define CIP_TID_ID                      224     /* Identity Object                      */
#define CIP_TID_CM                      225     /* Connection Manager Object            */

#ifdef SY_USE_SERVICE
#define CIP_TID_SY                              /* Assembly Object                      */
#endif

#ifdef CC_USE_SERVICE
#define CIP_TID_CC                      231     /* Connection Config/Scheduling Object  */
#endif

#define CIP_TID_PT                      226     /* Port Object                          */
#define CIP_TID_NV                      227     /* Non-Volatile Service                 */
#define CIP_TID_NA_SRV                  228     /* Core server interface service        */
#define CIP_TID_NA                      229     /* Core application interface service   */
#define CIP_TID_NA_API                  230     /* Core API service                     */

#ifdef CD_EN_OBJECTS
#define CIP_TID_EN_CD_UDP_RECV          232     /* Ethernet CD Encap UDP Receive        */
#define CIP_TID_EN_CD_UDP_SEND          233     /* Ethernet CD Encap UDP Send           */
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
#define CIP_TID_EN_CD_CLASS1_RECV               /* Ethernet CD Class1 UDP Receive       */
#endif
#define CIP_TID_EN_CD_CLASS1_SEND               /* Ethernet CD Class1 RPI Send          */
#endif
#endif

#ifdef CD_SM_OBJECTS
#define CIP_TID_SM_CD_STREAM_B                  /* ControlNet CD Stream B Submit        */
#define CIP_TID_SM_CD_STREAM_C                  /* ControlNet CD Stream C Submit        */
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
#define CIP_STK_GS_TIMER                1536    /* Timer service                        */

#ifdef CD_SM_OBJECTS
#define CIP_STK_SM_CD_CONFIG                    /* ControlNet CD Configuration          */
#define CIP_STK_SM_CD_TX_UNSCH                  /* ControlNet CD TX Unscheduled         */
#ifdef SM_USE_IFTAG
#define CIP_STK_SM_IF                           /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_STK_PC_CD_CONFIG            1536    /* PC21Bus Backplane CD Configuration   */
#define CIP_STK_PC_CD_TX_UNSCH          1536    /* PC21Bus Backplane CD TX Unscheduled  */
#define CIP_STK_PC_CD_RX_UNSCH          1536    /* PC21Bus Backplane CD RX Unscheduled  */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_STK_SL_CD_CONFIG            1536    /* Serial CD Configuration              */
#define CIP_STK_SL_CD_TX_UNSCH          1536    /* Serial CD TX Unscheduled             */
#define CIP_STK_SL_CD_RX_UNSCH          1536    /* Serial CD RX Unscheduled             */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_STK_EN_CD_CONFIG            4604    /* Ethernet CD Configuration            */
#define CIP_STK_EN_CD_TX_UNSCH          4604    /* Ethernet CD TX Unscheduled           */
#define CIP_STK_EN_CD_PASSIVE_WAIT      4604    /* Ethernet CD Encap Msg Passive Wait   */
#define CIP_STK_EN_CD_OUTGOING          4604    /* Ethernet CD Encap Msg Outgoing       */
#define CIP_STK_EN_CD_ENCAP_RECV        4604    /* Ethernet CD Encap Msg Receive        */
#define CIP_STK_EN_CD_ENCAP_SEND        4604    /* Ethernet CD Encap Msg Send           */
#endif

#ifdef CD_SM_OBJECTS
#define CIP_STK_KP_SEQ                          /* Keeper Object Sequence Task          */
#define CIP_STK_KP_MSG                          /* Keeper Object Message Task           */
#define CIP_STK_SM_PARSER                       /* SMAC ASIC Receive Parser             */
#define CIP_STK_SM_STATE                        /* SMAC ASIC CNet Object                */
#define CIP_STK_SM_TX_SCH                       /* SMAC ASIC Scheduled Transmission     */
#endif

#define CIP_STK_MR                      1536    /* Message Router Object                */
#define CIP_STK_TN                      1536    /* Tag name server Object               */

#ifdef CD_SM_OBJECTS
#define CIP_STK_CN                              /* ControlNet Object                    */
#endif

#define CIP_STK_UM                      1536    /* UCMM processing                      */
#define CIP_STK_ID                      1536    /* Identity Object                      */
#define CIP_STK_CM                      4604    /* Connection Manager Object            */

#ifdef SY_USE_SERVICE
#define CIP_STK_SY                              /* Assembly Object                      */
#endif

#ifdef CC_USE_SERVICE
#define CIP_STK_CC                      4604    /* Connection Config/Scheduling Object  */
#endif

#define CIP_STK_PT                      1536    /* Port Object                          */
#define CIP_STK_NV                      1536    /* Non-Volatile Service                 */
#define CIP_STK_NA_SRV                  1536    /* Core server interface service        */
#define CIP_STK_NA                      4604    /* Core application interface service   */
#define CIP_STK_NA_API                  1536    /* Core API service                     */

#ifdef CD_EN_OBJECTS
#define CIP_STK_EN_CD_UDP_RECV          4604    /* Ethernet CD Encap UDP Receive        */
#define CIP_STK_EN_CD_UDP_SEND          4604    /* Ethernet CD Encap UDP Send           */
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
#define CIP_STK_EN_CD_CLASS1_RECV               /* Ethernet CD Class1 UDP Receive       */
#endif
#define CIP_STK_EN_CD_CLASS1_SEND               /* Ethernet CD Class1 API Send          */
#endif
#endif

#ifdef CD_SM_OBJECTS
#define CIP_STK_SM_CD_STREAM_B                  /* ControlNet CD Stream B Submit        */
#define CIP_STK_SM_CD_STREAM_C                  /* ControlNet CD Stream C Submit        */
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
#define PRI_BASE_C0                     12      /* Critical section                     */
#define PRI_BASE_C1                     15      /* Driver level                         */
#define PRI_BASE_C2                     15      /* Utility level                        */
#define PRI_BASE_C3                     15      /* Application interface level          */
#define PRI_BASE_C4                     15      /* Local object level                   */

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
#define CIP_EID_KP_SEQ_WAIT
#define CIP_EID_KP_MSG_WAIT
#define CIP_EID_SM_SCREENER
#define CIP_EID_SM_TONE
#define CIP_EID_SM_SELFTEST
#define CIP_EID_SM_RX_AVAIL
#define CIP_EID_SM_TX_AVAIL
#define CIP_EID_SM_TMINUS_DONE
#endif

/*
** Message queue
*/
#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_TX_UNSCH_QUEUE
#define CIP_EID_SM_CD_CONFIG_QUEUE
#endif

#ifdef CD_PC_OBJECTS
#define CIP_EID_PC_CD_TX_UNSCH_QUEUE        10
#define CIP_EID_PC_CD_CONFIG_QUEUE          11
#endif

#ifdef CD_SL_OBJECTS
#define CIP_EID_SL_CD_TX_UNSCH_QUEUE        12
#define CIP_EID_SL_CD_CONFIG_QUEUE          13
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_TX_UNSCH_QUEUE        14
#define CIP_EID_EN_CD_CONFIG_QUEUE          15
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
#define CIP_EID_EN_CD_RPI_TX
#endif
#endif
#endif

#define CIP_EID_MR_QUEUE                    16
#define CIP_EID_TN_QUEUE                    17

#ifdef CD_SM_OBJECTS
#define CIP_EID_CN_QUEUE
#endif

#define CIP_EID_UM_QUEUE                    18
#define CIP_EID_ID_QUEUE                    19
#define CIP_EID_CM_QUEUE                    20

#ifdef SY_USE_SERVICE
#define CIP_EID_SY_QUEUE
#endif

#ifdef CC_USE_SERVICE
#define CIP_EID_CC_QUEUE                    21
#endif

#ifdef CD_SM_OBJECTS
#define CIP_EID_KP_QUEUE
#endif

#define CIP_EID_PT_QUEUE                    22

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_STATE_QUEUE
#define CIP_EID_SM_SCH_TX_QUEUE
#define CIP_EID_SM_STOP_TUI
#define CIP_EID_SM_WRITE_TUI
#endif

#define CIP_EID_NV_QUEUE                    23
#define CIP_EID_NA_QUEUE                    24

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_ENCAP_RELEASE         25      /*  ( + EN_MAX_TCP_SOCKETS )    */
#endif

/*
** Application I/F
*/
/* application response wait  */
#define CIP_EID_IR_DV_RESET_CHECK           55
#define CIP_EID_IR_DV_CONFIG_CHECK          56
#define CIP_EID_IR_ME_OPEN                  57
#define CIP_EID_IR_ME_OPEN_COMPLETE         58
#define CIP_EID_IR_ME_CLOSE                 59
#define CIP_EID_IR_ME_DATA_ACCESS           60
#define CIP_EID_IR_MS_WRITE                 61
#define CIP_EID_IR_MS_READ                  62
#define CIP_EID_IR_MS_CLEAR                 63
#define CIP_EID_IR_MS_SUM_CHECK             64
#define CIP_EID_IR_MS_EXIST_CHECK           65
#define CIP_EID_IR_MS_START_PARAMETER       66
#define CIP_EID_IR_MS_START_WITH_RANGE      67
#define CIP_EID_IR_MS_END_PARAMETER         68
#define CIP_EID_IR_MS_WRITE_DATA_BLOCK      69
#define CIP_EID_IR_MS_READ_DATA_BLOCK       70
#define CIP_EID_IR_MS_ABORT                 71
#define CIP_EID_IR_ST_DEVICE_STS_GET        72
#define CIP_EID_IR_UM_HANDLE_CHECK          73
#define CIP_EID_IR_UM_ACCESS_CHECK          74

/* core response wait  */
#define CIP_EID_CR_NA_START                 76
#define CIP_EID_CR_NAM_OPEN                 77
#define CIP_EID_CR_NAM_CLOSE                78
#define CIP_EID_CR_NAM_CHANGE_MAC           79
#define CIP_EID_CR_NAM_ADD_OBJECT           80
#define CIP_EID_CR_NAM_ADD_OBJECT2          81
#define CIP_EID_CR_NAM_DEL_OBJECT           82
#define CIP_EID_CR_NAM_CLEAR_PARAM          83
#define CIP_EID_CR_NAU_MESSAGE_SEND         84
#define CIP_EID_CR_NA1_START_SCAN           85
#define CIP_EID_CR_NA1_STOP_SCAN            86
#define CIP_EID_CR_NA1_CLOSE_CONNECT        87
#define CIP_EID_CR_NAC_GET_MODERATOR        88

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_STREAM_B
#define CIP_EID_SM_CD_STREAM_C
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
#define CIP_SID_NV_RESOURCE                 150

#ifdef CD_EN_OBJECTS
#define CIP_SID_EN_SOCKET                   151
#define CIP_SID_EV_RESOURCE
#define CIP_SID_ER_CURRENT_PPS
#endif

#define CIP_SID_TN_BUFFER                   152
#define CIP_SID_MR_ROUTING_TBL              153
#define CIP_SID_CD_TRANSPORT_REC            154

/*
** Application I/F
*/
/* core response wait  */
#define CIP_SID_CR_NAM_OPEN                 155
#define CIP_SID_CR_NAM_CLOSE                156
#define CIP_SID_CR_NAM_CHANGE_MAC           157
#define CIP_SID_CR_NAM_ADD_OBJECT           158
#define CIP_SID_CR_NAM_ADD_OBJECT2          159
#define CIP_SID_CR_NAM_DEL_OBJECT           160
#define CIP_SID_CR_NAM_CLEAR_PARAM          161
#define CIP_SID_CR_NAU_MESSAGE_SEND         162
#define CIP_SID_CR_NA1_START_SCAN           163
#define CIP_SID_CR_NA1_STOP_SCAN            164
#define CIP_SID_CR_NA1_CLOSE_CONNECT        165
#define CIP_SID_CR_NAC_GET_MODERATOR        166

/* application response wait  */
#ifdef  ID_USE_GET_IDENTITY
#define CIP_SID_IR_ST_DEVICE_STS_GET        167
#endif
#define CIP_SID_IR_DV_CONFIG_CHECK          168

/*---------------------------------------------------------------------------
**
** MailBox IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_MID_NA                          20  /* CIP core public interface service    */
#define CIP_MID_NA_API                      21  /* CIP API service                      */

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
#define CIP_MID_SM_IF                           /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_MID_PC                          22  /* PC21Bus Backplane CD Unscheduled     */
#endif

#ifdef CD_SL_OBJECTS
#define CIP_MID_SL                          23  /* Serial CD Unscheduled                */
#endif

#ifdef CD_EN_OBJECTS
#define CIP_MID_EV                              /* Ethernet non-volatile storage util   */
#define CIP_MID_EN_OUT_GOING_ENCAP          24  /* Ethernet CD OutGoingEncap            */
#define CIP_MID_EN_CD_UDP_SEND              25  /* Ethernet CD UDP Send                 */
#define CIP_MID_EN_CD_ENCAP_RECV            26  /* Ethernet CD Encap Msg Receive
                                                     ( + EN_MAX_TCP_SOCKETS ) = 55      */
#define CIP_MID_EN_CD_ENCAP_SEND            56  /* Ethernet CD Encap Msg Send
                                                     ( + EN_MAX_TCP_SOCKETS ) = 85      */
#define CIP_MID_EN_CD_ENCAP_TEMP            86  /* Ethernet CD Encap Msg Temp
                                                     ( + EN_MAX_TCP_SOCKETS ) = 115     */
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
#define CIP_PID_SM_IF                           /* ControlNet CD Multi Protocol I/F     */
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_PID_PC                          1   /* PC21Bus Backplane CD Unscheduled     */
#endif

#define CIP_MAIL_MAX_SIZE                   32  /* in Byte  */

#endif

