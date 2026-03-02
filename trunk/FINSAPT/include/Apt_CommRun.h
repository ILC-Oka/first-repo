// ==========================================================================
// @(h) Apt_CommRun.h 			ver 01.01 ( 2000.09.05 �㌴�@�q�� )
// @(h) Apt_CommRun.h 			ver 01.00 ( 1999.11.24 �㌴�@�q�� )

// @(s)
// A-PT�p����Run�p�w�b�_�[
// �{�t�@�C���̓��[�U�֐��^��`���i�ŋ��ʓI��
// �g�p����萔��ϐ��Ɋւ���w�b�_�[�t�@�C���ł���B
//				 
// ==========================================================================

// 2000.09.05	INI�ǂݍ��݂��o�b�t�@�T�C�Y���`
// 2000.09.07	LocalNetworks�̍ő吔���`
// 2002.12.13	�O�H�p�̒�`��ǉ�	*A*
// 2004.03.16	���f���p�̒�`��ǉ�(NSV6)
// [NSV800] 20080324 �f�o�C�X���j�^��CJ2�Ή�
// ==========================================================================

#ifndef _APT_COMMRUN_H_INC
#define _APT_COMMRUN_H_INC 1

#include	<tchar.h>


// ==========================================================================
//	�萔�錾
// ==========================================================================

#define TSW_MESH_X			16				///< TSW�̃��b�V���T�C�Y�i���j
#define TSW_MESH_Y			16				///< TSW�̃��b�V���T�C�Y�i�c�j
#define SCRN_SIZE_X			800				///< ��ʃT�C�Y�i���j
#define SCRN_SIZE_Y			600				///< ��ʃT�C�Y�i�c�j

/* ----- Ini file ----- */
#define INITYP_NON			0				///< ��������
#define INITYP_SHORT		1				///< ���l�f�[�^
#define INITYP_IP			2				///< IP�A�h���X�^�C�v(0.0.0.0)
#define INITYP_UNITEXT		3				///< UNICODE������
#define INITYP_TEXT			4				///< ������(���l�ϊ��p)
#define INITYP_TIMEOUT		5				///< �^�C���A�E�g�f�[�^(�l�~1000-100)

#ifdef _LINUX
#define CMU_INI_FILENAME		_T("/ComuConfig.ini")
#else  /*LINUX*/
#define CMU_INI_FILENAME		_T("\\ComuConfig.ini")
#endif /*LINUX*/

/* �V�X�e�����j���[�Ŕėp�g�p����$TR�̐擪�A�h���X�ƃT�C�Y 2000.09.05 */
#define ADR_SYSMENU_TR		30		///< $TR�擪
#define SZ_SYSMENU_TR		770		///< $TR�Ō�
#define SZ_SYSMENU_XGA_TR	834		///< $TR�Ō�(XGA:NS15)

/* INI�ǂݍ��݃T�C�Y 2000.09.05 */
#define SZ_INI_NORMAL		128		///< /* �ʏ��INI�ǂݍ��݃T�C�Y */
#define SZ_INI_IPTABLE		6144	///< /* IPTable�̍ő� */
#define SZ_INI_ROUTEPATH	260		///< /* ���[�g�p�X�̓ǂݍ��݃T�C�Y */ /*NSV800*/

/*  FgwAPT.ini - RouteTable - LocalNetworks �ő�l�ǉ� 2000.09.07 */
#define MAX_LOCALNETWORKS	20		///< /* LocalNetworks�ő吔 */

/* �ʐM������` */
//#define NET_NTLINK			1		///< /* NT Link    */
//#define NET_ETN				2       ///< /* Ethernet   */

/* APT�ڑ�ȯ�ܰ��ԍ� */
#define NETNO_SERIAL_A		111		///< �V���A��A�̃l�b�g���[�N�ԍ�
#define NETNO_SERIAL_B		112		///< �V���A��B�̃l�b�g���[�N�ԍ�
#define NETNO_SERIAL_RUTA	116		///< �H�̃l�b�g���[�N�ԍ�
#define NETNO_SERIAL_RUTB	117		///< �H�̃l�b�g���[�N�ԍ�


/* �v���g�R����� */
#define	FGW_SERVICE			11
#define HLK0				"HLK0"		///< ��ʃ����N �|�[�gA
#define HLK1				"HLK1"		///< ��ʃ����N �|�[�gB
#define NTLK0				"NTLK0"		///< NT�����N �|�[�gA
#define NTLK1				"NTLK1"		///< NT�����N �|�[�gB
#define BCR0				"BCR0"		///< �o�[�R�[�h���[�_A
#define BCR1				"BCR1"		///< �o�[�R�[�h���[�_B
#define FGWETN				"ETN"		///< Ethernet
#define CLK					"CLK"		///< Contoller Link
#define CS1INN0				"CS1INN0"	///< SYSMAC-CS�{�[�h(NSJ�w�ʕ���PLC�{�[�h)
#define MPRO0				"MPRO0"		/*A*/
#define MPRO1				"MPRO1"		/*A*/
#define THERMO0				"THERMO0"	/*B*/
#define THERMO1				"THERMO1"	/*B*/
#define MEMLINK0			"MEMLINK0"	/*B*/
#define MEMLINK1			"MEMLINK1"	/*B*/
#define HSVM0				"HSVM0"		/*NSV6*/
#define HSVM1				"HSVM1"		/*NSV6*/
#define MVEN0				"MVEN0"		/*NSV660*/
#define MVEN1				"MVEN1"		/*NSV660*/
#define CWAYF0				"CWAYF0"	/*NSV660*/
#define CWAYF1				"CWAYF1"	/*NSV660*/
#define ETN_CIP				"ETN_CIP"	/*NSV800*/
#define APETN               "APETN"     /*MODBUSTCP*/

/// �v���g�R���ԍ���`
typedef enum _PROTOCOL_NUMBER{
	PRT_NONE = 1,				/*A 1*/
	PRT_NTLK1,					/*A 2*/
	PRT_NTLKN,					/*A 3*/
	PRT_MPRO,					/*A 4*/
	PRT_BCR,					/*A 5*/
	PRT_THERMO,					/*B 6*/
	PRT_MEMLINK,				/*B 7*/
	PRT_HLK,					/*B 8*/
	PRT_HSVM,					/*NSV6 9*/
	PRT_SENSOR,					/*NSV6 10*/
	PRT_MVEN,					/*NSV660 11*/
	PRT_MVEN_SI = 11,			/*NSV660 11*/
	PRT_MVEN_FX,				/*NSV660 12*/
	PRT_MI_C24,					/*NSV660 13*/
	PRT_CWAYF,					/*NSV660 14*/
	PRT_MVEN_RTU,				/*NSV670 15*/
	PRT_MVEN_CWAY_XD,			/*NSV700 16*/
	PRT_MVEN_DF1_SLC,			/*NSV800 17*/
	PRT_MVEN_DF1_PLC5,			/*NSV800 18*/
	PRT_MVEN_DF1_CTRL_COMPACT,	/*NSV800 19*/
	PRT_MVEN_MIQ_QNA,			/*NSV700 20*/	
	PRT_MVEN_FA_M3,				/*NSV700 21*/
}PROTOCOL_NUMBER;

/// �v���g�R��MAX��
#define PRT_MAX_NUM			22

/// �V���A���|�[�gA,B��`
typedef enum _SERIAL_PORT_NAME{
	SERIAL_PORTA = 0,
	SERIAL_PORTB,
}SERIAL_PORT_NAME;

/// �V���A���|�[�g��
const WORD SERIAL_PORT_NUM = 2;

/// DF1���ĺٔ���}�N��
#define IS_DF1_PROTOCOL( Protocol ) ( Protocol == PRT_MVEN_DF1_SLC || Protocol == PRT_MVEN_DF1_PLC5 || Protocol == PRT_MVEN_DF1_CTRL_COMPACT )

/* CPU_TYPE(FgeHlk.ini) */
const char CPU_TYPE_GEN_MEMOBUS[]			= "GEN_MEMOBUS";			///< MEMOBUS���j�b�g
const char CPU_TYPE_GEN_CWAYF_XD[]			= "GEN_CWAYF_XD";			///< XtraDrive���j�b�g
const char CPU_TYPE_GEN_MIQ_QNA[]			= "GEN_MIQ_QNA";			///< �O�HQ�V���[�Y�iMC�v���g�R���j���j�b�g
const char CPU_TYPE_GEN_DF1[]				= "GEN_DF1";				///< Rockwell DF1�̃��j�b�g
const char CPU_TYPE_GEN_DF1_SLC[]			= "GEN_DF1_SLC";			///< Rockwell DF1 SLC�̃��j�b�g
const char CPU_TYPE_GEN_DF1_PLC5[]			= "GEN_DF1_PLC5";			///< Rockwell DF1 PLC-5�̃��j�b�g
const char CPU_TYPE_GEN_DF1_CTRL_COMPACT[]	= "GEN_DF1_CTRL_COMPACT";	///< Rockwell DF1 ControlLogix/CompactLogix�̃��j�b�g
const char CPU_TYPE_GEN_YOKOGAWA_CLINK[]	= "GEN_YOKOGAWA_CLINK";		///< ����FA-M3���j�b�g

/* DF1�̒ʐM�ݒ�֘A */
/// �G���[�`�F�b�N CRC-16
const char ERR_CHK_CRC[] = "CRC-16";
/// �G���[�`�F�b�N BCC
const char ERR_CHK_BCC[] = "BCC";
/// ��d�ʐM���[�h �S��d
const char DUPLEX_FULL[] = "FULL";
/// ��d�ʐM���[�h ����d�}�X�^
const char DUPLEX_HALF[] = "HALF";

/* ����FA-M3�̒ʐM�ݒ�֘A */
/// �T���`�F�b�N ����
const char SUM_CHK_BCC[] = "BCC";
/// �T���`�F�b�N �Ȃ�
const char SUM_CHK_NONE[] = "NONE";
/// �I�[���� ����
const char TERMINATOR_CR[] = "CR";
/// �I�[���� �Ȃ�
const char TERMINATOR_NONE[] = "NONE";

/* �}���`�x���_�v���g�R������p�}�N�� */
/// mltSetProfieComuInf���g�p����@�픻��}�N��
/// ( Siemens,�O�HFX,MELSEC-A�v�Z�@�����N,MEMOBUS,XtraDrive,�O�HQ�V���[�Y�iMC�v���g�R���j),DF1,����FA-M3
#define IS_USE_MLTSETPROF( Protocol ) ( Protocol == PRT_MVEN_SI || Protocol == PRT_MVEN_FX \
									|| Protocol == PRT_MI_C24 || Protocol == PRT_MVEN_RTU \
									|| Protocol == PRT_MVEN_CWAY_XD || Protocol == PRT_MVEN_MIQ_QNA \
									|| IS_DF1_PROTOCOL( Protocol )	|| Protocol == PRT_MVEN_FA_M3 )
									
/// MVEN�g�p����}�N��
///�iSiemens,�O�HFX,MELSEC-A�v�Z�@�����N,MEMOBUS,XtraDrive,�O�HQ�V���[�Y�iMC�v���g�R���j�j,DF1,����FA-M3
#define IS_MVEN( Protocol ) ( Protocol == PRT_MVEN_SI || Protocol == PRT_MVEN_FX \
									|| Protocol == PRT_MI_C24 || Protocol == PRT_MVEN_RTU \
									|| Protocol  == PRT_MVEN_CWAY_XD || Protocol == PRT_MVEN_MIQ_QNA \
									|| IS_DF1_PROTOCOL( Protocol )	 || Protocol == PRT_MVEN_FA_M3 )
									
/// LOCALNET91�Ԏg�p����}�N��
/// (��ʃ����N,Siemens,�O�HFX,MELSEC-A�v�Z�@�����N,MEMOBUS,XtraDrive,�O�HQ�V���[�Y�iMC�v���g�R���j�j,DF1
#define IS_LOCALNET_TYPE_HLK( Protocol ) ( Protocol == PRT_HLK || IS_MVEN( Protocol ) )





/* �ݒ萔 */
#define CNT_HOSTNAME		18
#define CNT_HOSTDISP		8


/* ���b�Z�[�W������ */
#define MBT_DEVMON			0x0100
#define MBT_PRCN			0x0200

#define MBM_TIMEOUT			0x0001

#define TIT_DEVMON			"�f�o�C�X���j�^"
#define TIT_PRCN			"�v���R��"

#define MES_TIMEOUT			"�ʐM�^�C���A�E�g"


// ==========================================================================
//	�\���̐錾
// ==========================================================================

#pragma pack(2)

typedef struct _CPU_FX{
		short		nMcalNo;		///< �Ǳ��ڽ
		short		nMcpuNo;		///< PC�ԍ�
		short		nMessageWait;	///< �`���E�F�C�g
}CPU_FX, *PCPU_FX;

typedef struct _CPU_SI{
		short		nMPIAddr_PT;	///< NS MPI���ڽ
		short		nMPIAddr_PLC;	///< PLC MPI���ڽ
		short		nMPIAddr_MAX;	///< �ő� MPI���ڽ
		short		nSlotNo_CPU;	///< �ۯĔԍ�
		short		nRackNo_PLC;	///< ׯ��ԍ�
}CPU_SI, *PCPU_SI;

typedef struct _CPU_FA_M3{
		short		nErrCheck;		///< �T���`�F�b�N
		short		nTerminator;	///< �I�[����
}CPU_FA_M3, *PCPU_FA_M3;


typedef struct _MVEN_INF{
	short		nSp;				///< �ʐM���x
	short		nDat;				///< �ް��ޯ�
	short		nStop;				///< �į���ޯ�
	short		nPrty;				///< ���è
	short 		nCpuType;			///< CPU�`�� 11:Siemense/12:FX
	union _INFO{
		CPU_FX 		stCpu_FX;		///< �O�HFX
		CPU_SI 		stCpu_SI;		///< Siemense
        CPU_FA_M3 	stCpu_FA_M3;	///< ����FA-M3
	} data;
}MVEN_INF, *PMVEN_INF;

typedef struct _FGW_INF {				///< FinsGateway���
	short		nSrvCnt;				///< �T�[�r�X��
	short		nSerialA;				///< �V���A���`�g�p���
	short		nSerialB;				///< �V���A���a�g�p���
	short		nEtn;					///< �C�[�T�l�b�g���
	short		nEtherNetIP;			///< EtherNet/IP���
	short		nClk;					///< �C�[�T�l�b�g���
	short		nBarSet;				///< �o�[�R�[�h�I��

	short		nTimeOut;				///< �^�C���A�E�g
	short		nRetryCnt;				///< ���g���C��
	short		nAutoRevert;			///< �������A

	short		nHlk0_Sp;				///< SerialA���
	short		nNtlk0_Sp;
	short		nNtlk0_No;
	short		nMpro0_Sp;				/* �O�H�v���R���|�[�g�ʐM���x *A*/
	short		nMpro0_2pif;			/* �O�H�v���R���|�[�g2PIF	  *A*/
	short		nBar0_Dat;
	short		nBar0_Stop;
	short		nBar0_Prty;
	short		nBar0_Sp;
	short		nThermo0_Sp;			/* ���x���ߊ� �ʐM���x		  *B*/
	short		nMem0_Dat;				/* �����������N				  *B*/
	short		nMem0_Stop;
	short		nMem0_Prty;
	short		nMem0_Sp;
	short		nMem0_Flow;
	short		nMem0_Res;
	short		nModem0_Sp;				/* NSV6:���f�� */
	short		nModem0_Dat;
	short		nModem0_Stop;
	short		nModem0_Prty;
	MVEN_INF	stMven0;					/* NSV660:MVEN */

	short		nPLCboard;				/* NSV5:PLC�{�[�h�g�p�L�� */

	short		nHlk1_Sp;				///< SerialB���
	short		nNtlk1_Sp;
	short		nNtlk1_No;
	short		nMpro1_Sp;				/* �O�H�v���R���|�[�g�ʐM���x *A*/
	short		nMpro1_2pif;			/* �O�H�v���R���|�[�g2PIF	  *A*/
	short		nBar1_Dat;
	short		nBar1_Stop;
	short		nBar1_Prty;
	short		nBar1_Sp;
	short		nThermo1_Sp;			/* ���x���ߊ� �ʐM���x		  *B*/
	short		nMem1_Dat;				/* �����������N				  *B*/
	short		nMem1_Stop;
	short		nMem1_Prty;
	short		nMem1_Sp;
	short		nMem1_Flow;
	short		nMem1_Res;
	short		nModem1_Sp;				/* NSV6:���f�� */
	short		nModem1_Dat;
	short		nModem1_Stop;
	short		nModem1_Prty;
	MVEN_INF	stMven1;				/* NSV660:MVEN */

	short		nNet;					///<ETN���
	short		nNode;
	short		nIP[4];
	short		nSub[4];
	short		nGW[4];
	char		cMac[16];
	short		nSpeed;
	u_int16		nFTP;					/* NSV5:FTP */

	short		nClkNet;				///<CLK���
	short		nClkNode;
	short		nClkSp;
	short		nClkStart;
	short		nClkStat;
	short		nClkStatAdr;
} FGW_INF;

typedef struct _PROFILE_INF {			///<�ʐM�ݒ��ini file���
#ifdef _LINUX
	char		szIni[64];					///<�t�@�C����		//[NSV3 Porting] to store complete file name with path
	char		szSct[32];					///<�Z�N�V������
	char		szKey[32];					///<�L�[��
	char		szDef[32];					///<�����l
#else
	TCHAR		szIni[32];					///<�t�@�C����
	TCHAR		szSct[32];					///<�Z�N�V������
	TCHAR		szKey[32];					///<�L�[��
	TCHAR		szDef[32];					///<�����l
#endif
	short		nType;						///<�������
	long		lAddr;						///<�i�[�A�h���X
	long		lNum;						///<�A�h���X�g�p��
} PROFILE_INF;

typedef struct _INI_INF {			///<�ʐM�ݒ��ini file���
	char		szIni[64];					///<�t�@�C����
	char		szSct[32];					///<�Z�N�V������
	char		szKey[32];					///<�L�[��
	char		szDef[40];					///<�����l
} INI_INF;
	
typedef struct _INI_TEXTNUM {		///<�h�m�h���l�|�����Ή����
	char		szKey[16];					///<�G���g���[��
	char		szData[14];					///<INI�ݒ薼
	short		nData;						///<�ݒ�l
} INI_TEXTNUM;

typedef struct _IP_ADDR	{			///<���i���p�\����
	short		nIpAddr[4];
} IP_ADDR;

typedef struct _IP_TABLE	{		///<���i���p�\����
	short		nTop;
	short		nCnt;
	short		*Node;
	IP_ADDR		*IpAdr;
} IP_TABLE;
	
/// [NSV800] FB/16: �Ǐo�݂̂Ȃ̂ŁA/fr0�ł͂Ȃ�/r0��̃t�@�C�����Q�Ƃ��A�Ǐo���Ԃ𔼌�����
// ==========================================================================
//	�e�[�u���E�񋓌^�錾
// ==========================================================================
/// HostTable.ini�̏��i��`�Q�Ɨp�j
#ifdef _LINUX
const INI_INF HostIni_Def[] = {
///* 0 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST2",	"Protocol",		"2" },
///* 1 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST3",	"Protocol",		"2" },
///* 2 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"Hosts",	"Hosts",		"3" },
///* 3 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"TimeOut",		"3000" },
///* 4 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"RetryCnt",		"5" },
///* 5 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"AutoRevert",	"1" },
///* 6 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"0111Max",		"127" },
///* 7 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"NetAddr",		"1" },				/* [NSV672] */
///* 8 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"NodeAddr",		"1" },				/* [NSV672] */
///* 9 */	{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST",		"HostType",		"1" },				/* [NSV672] */
///* 10 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"Hosts",	"Hosts",		"2" },				/* [NSV700] �z�X�g�̑��� */
///* 11 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST%s",	"HostNumber",	"0" },				/* [NSV700] �z�X�gID */
///* 12 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST%s",	"HostName",		"0" },				/* [NSV700] �z�X�g��*/
///* 13 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST%d",	"WordEndianInDWord",	"0" },		/* [NSV800] �_�u�����[�h�̃G���f�B�A��*/
///* 14 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST%d",	"MbCharOrderInWord",	"0" },		/* [NSV800] 1�����̃}���`�o�C�g������̏���*/
///* 15 */{ CXD_DATA_PATH "/CXDdata/Hosttable.ini",	"HOST%d",	"0101Max",				"127" },	/* [NSV800] 0101�ő吔*/
		/* 0 */	{ "/fr0/etc/Hosttable.ini",	"HOST2",	"Protocol",		"2" },
		/* 1 */	{ "/fr0/etc/Hosttable.ini",	"HOST3",	"Protocol",		"2" },
		/* 2 */	{ "/fr0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"3" },
		/* 3 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"TimeOut",		"3000" },
		/* 4 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"RetryCnt",		"5" },
		/* 5 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"AutoRevert",	"1" },
		/* 6 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"0111Max",		"127" },
		/* 7 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"NetAddr",		"1" },				/* [NSV672] */
		/* 8 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"NodeAddr",		"1" },				/* [NSV672] */
		/* 9 */	{ "/fr0/etc/Hosttable.ini",	"HOST",		"HostType",		"1" },				/* [NSV672] */
		/* 10 */{ "/fr0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"2" },				/* [NSV700] �z�X�g�̑��� */
		/* 11 */{ "/fr0/etc/Hosttable.ini",	"HOST%s",	"HostNumber",	"0" },				/* [NSV700] �z�X�gID */
		/* 12 */{ "/fr0/etc/Hosttable.ini",	"HOST%s",	"HostName",		"0" },				/* [NSV700] �z�X�g��*/
		/* 13 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"WordEndianInDWord",	"0" },		/* [NSV800] �_�u�����[�h�̃G���f�B�A��*/
		/* 14 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"MbCharOrderInWord",	"0" },		/* [NSV800] 1�����̃}���`�o�C�g������̏���*/
		/* 15 */{ "/fr0/etc/Hosttable.ini",	"HOST%d",	"0101Max",				"127" },	/* [NSV800] 0101�ő吔*/
};
#else //_LINUX
const INI_INF HostIni_Def[] = {
/* 0 */	{ "/r0/etc/Hosttable.ini",	"HOST2",	"Protocol",		"2" },
/* 1 */	{ "/r0/etc/Hosttable.ini",	"HOST3",	"Protocol",		"2" },
/* 2 */	{ "/r0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"3" },
/* 3 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"TimeOut",		"3000" },
/* 4 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"RetryCnt",		"5" },
/* 5 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"AutoRevert",	"1" },
/* 6 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"0111Max",		"127" },
/* 7 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"NetAddr",		"1" },				/* [NSV672] */
/* 8 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"NodeAddr",		"1" },				/* [NSV672] */
/* 9 */	{ "/r0/etc/Hosttable.ini",	"HOST",		"HostType",		"1" },				/* [NSV672] */
/* 10 */{ "/r0/etc/Hosttable.ini",	"Hosts",	"Hosts",		"2" },				/* [NSV700] �z�X�g�̑��� */
/* 11 */{ "/r0/etc/Hosttable.ini",	"HOST%s",	"HostNumber",	"0" },				/* [NSV700] �z�X�gID */
/* 12 */{ "/r0/etc/Hosttable.ini",	"HOST%s",	"HostName",		"0" },				/* [NSV700] �z�X�g��*/
/* 13 */{ "/r0/etc/Hosttable.ini",	"HOST%d",	"WordEndianInDWord",	"0" },		/* [NSV800] �_�u�����[�h�̃G���f�B�A��*/
/* 14 */{ "/r0/etc/Hosttable.ini",	"HOST%d",	"MbCharOrderInWord",	"0" },		/* [NSV800] 1�����̃}���`�o�C�g������̏���*/
/* 15 */{ "/r0/etc/Hosttable.ini",	"HOST%d",	"0101Max",				"127" },	/* [NSV800] 0101�ő吔*/
};
#endif //_LINUX

#pragma pack()



#endif			// _APT_COMMRUN_H_INC
