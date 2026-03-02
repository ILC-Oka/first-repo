//	2000.10.12 s.nakamura PANEL_SYSCB_LOG_ERR_OM(���������G���[�t���O)�ǉ�
//	2000.10.19 s.nakamura �ȉ�3�̃v���g�^�C�v�錾��ǉ� 
// 		int CheckScreenSaver(PPANEL_RUN_GLOBAL pprgGlobal);
// 		BOOL GetStat_fOnOffBright(void);
// 		WORD GetVal_wBrightMode(void);
// 
/**
* @file Run.h
* �������s�ɕK�v�ȋ��ʒ�`
* �S�̓I�Ȑݒ��ێ�����Global�ϐ��p�\���̂��܂�
*/


#ifndef _PNLRUN_INC
#define _PNLRUN_INC 1

#define RUN_DBG_PRINT   0  ///< �G���[���o�͗p

#include "PNLFILE.h"
#include "VLA_WIN.h"


//  OEM�t���O
#define OEM_MODE_NSD			7		///<  for NS-D  2000.12.12

//	�萔��`

#define APP_NAME_LEN 32						///<	�A�v���P�[�V��������
#define WINDOW_TITLE_LEN 64					///<	�^�C�g������
#define PROJECT_NAME 260					///<	�v���W�F�N�g����
#define STRING_MAX 260						///<	���[�h������
//#define MAX_PAGE_HIST 32					///<	�y�[�W�q�X�g���ő�
#define MAX_PAGE_HIST 33					///<	�y�[�W�q�X�g���ő�  2000.2.10 +1
#define COMMAND_BAR_ID 1					///<	�R�}���h�o�[ID
#define PASSWORD_RETRY 3					///<	�p�X���[�h��͉�
#define IDM_CHANGE_STYLE 0x100				///<	�E�B���h�E�X�^�C���ύX
#define IDM_CHANGE_STYLE2 0x101				///<	�E�B���h�E�X�^�C���ύX
#define MAX_MESSAGE_COM 156672				///<	���b�Z�[�W�ʐM�o�b�t�@�T�C�Y�isizeof(ENT_MON_HOST)*�_���j

											///< [NSV6]61440��156672�Ɋg��
#define PANEL_NAME TEXT("PANEL%d")			///<	VLINKS�ڑ���
#define PANEL_CB_MAX_SIZE (64L*1024L)		///<	CB�̍ő�_�� 
#define PANEL_CW_MAX_SIZE (512L*1024L)		///<	CW�̍ő�_�� 
#define PANEL_SB_MAX_SIZE 256L				///<	SB�̍ő�_�� 
#define PANEL_SW_MAX_SIZE 256L				///<	SW�̍ő�_�� 
#define PRJECT_FILTER TEXT("*." PRJECT_EXT)	///<	�v���W�F�N�g�I���t�B���^
#define FRAME_TIMER 1						///<	�ʐM�p�^�C�}�[ID
#define USER_TIMER 2						///<	���[�U��`���i�p�^�C�}�[ID
#define PAGE_TIMER 3						///<	���b�Z�[�W�ʐM�p�^�C�}�[ID
#define USER_TIME_INTERVAL 100				///<	���[�U��`���i�p�^�C�}�[����

/*------------------------------------------------------------------------------*/
// �V�X�e���r�b�g�������[
// �������}�b�v[NSV6����]
// ��SB�̈�(7CH)
// 0
// ~ OMRON��p������ؗ̈�
// 3
// 4
// ~ INTA��p������ؗ̈�F�����폜�������̈�
// 6
// ��SW�̈�(128CH)
// 0
// ~ OMRON��p������ؗ̈�(39CH)
// 38
// 39
// ~ INTA��p������ؗ̈�(32CH)�F�����폜�������̈�
// 70
// 71
// ~ �\��

// 89
// 90
// ~  INDEX�pܰ��̈�(10CH):�O��l��r�p
// 99
// 100
// ~ �\��

// 127
// 
/*------------------------------------------------------------------------------*/
#define PANEL_SYSCB_ALIVE 	    0			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_PAGE	    1			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_CAPTION	    2			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_CAPTIONOUT	3			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_LANG	    4			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_NOOPE	    5			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_WINDOW	    6			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_CURCOR	    7			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_CURCOROUT   8			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_DBLCLK      9			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_MOUSE      10			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_INPUT      11			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_ALARM_PAGE 12			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_ALARM_FILE 13			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_TIMER      14			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_EXIT       15			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_DISABLE    16			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_POPPAGE	   17			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_OPELOG0	   18			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_OPELOG1	   19			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_OPELOG2    20			///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SHAPE_FLICKER0    21	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SHAPE_FLICKER1    22	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SHAPE_FLICKER2    23	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SAVE_ALARMLOG     24	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SAVE_DATALOG      25	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SAVE_OPELOG		  26	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SAVE_ERRLOG       27	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_SAVE_CSVFILE	  28	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_MACRO_CYCLIC	  29	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_MACRO_ERR_ACTION  30	///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCB_MACRO_ERR_FLAG 31		///<	�V�X�e��CB�̃I�t�Z�b�g
#define PANEL_SYSCW_ALIVE       0			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_PAGE	    1			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_PAGEOUT	    2			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_LANGOUT		3			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_LANG	    4			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_NOOPE	    5			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_WINDOW	    6			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_ALARM_CNT   7			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_EVENT_CNT   8			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_SPECIAL_FLAG   9		///<	�V�X�e��CW�̃I�t�Z�b�g 2000.2.10 �ǉ�
#define PANEL_SYSCW_CURSOR_X   10			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_CURSOR_Y   11			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_TIMER      14			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_EXIT       15			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_DISABLE    16			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_POPPAGE	   17			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_POPPAGE0   18			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_POPPAGE1   19			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_POPPAGE2   20			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_OPELOG2    21			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_ALARM_ON   22			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_ALARM_OFF  23			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_ALARM_ID   24			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_MACRO_ERR_PAGE	   28	///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_MACRO_ERR_ID	   29	///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_MACRO_ERR_EVENT	   30	///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_MACRO_ERR_NO	   31	///<	�V�X�e��CW�̃I�t�Z�b�g
/********************************************************************************/
/*   �I��������p																*/
/********************************************************************************/
/// �ȉ��̐ݒ�́AConfigData.h�Œ�`����Ă���B�R���p�C�����Ƃ���Ȃ����ߕʒ�`�Ƃ���
/// ��ConfigData.h�C���������Γ����ɂ��Ă�������
/// SB_DATA_NUM = SB_DATA_NUM_RUN / SW_DATA_NUM=SW_DATA_NUM_RUN
#define SB_DATA_NUM_RUN		4		// SB�ő�CH��
#define SW_DATA_NUM_RUN		41		// SW�ő�CH�� [NSV700] 40->41:�װѵ�߼�ݒǉ�

// 00/08/03 add by naka (S)
#define PANEL_SYSMEM_OM_OFFSET   100		///<	OMRON ��p�����ւ�OFFSET
// 00/08/03 add by naka (E)
/*------------------------------------------------------------------------------*/
/* �V�X�e���r�b�g�������[�i���r�a�j 											*/
/*------------------------------------------------------------------------------*/
#define PANEL_SYSCB_OM_OFFSET   0			///<	OMRON ��p�����ւ�OFFSET
#define PANEL_SYSCB_OM_OFFSET_BIT  64		///<	OMRON ��p�����ւ�OFFSET
#define PANEL_SYSCB_OM_AREA     (SB_DATA_NUM_RUN)			///<	OMRON ��p�����֔z��OFFSET

#define PANEL_SYSCB_ALIVE_OM    0			///<	�����M����

#define PANEL_SYSCB_ALIVE2 	    (1+PANEL_SYSCB_OM_OFFSET)			///<	�ғ���

#define PANEL_SYSCB_PAGECHANGE  (2+PANEL_SYSCB_OM_OFFSET)			///<	��ʐ؂�ւ��X�g���[�u

#define PANEL_SYSCB_PAGEDISABLE (3+PANEL_SYSCB_OM_OFFSET)			///<	��ʐ؂芷������
#define PANEL_SYSCB_BATTERYLOW  (4+PANEL_SYSCB_OM_OFFSET)			///<[NSV6]�o�b�e���[�d���ቺ�ʒm
#define PANEL_SYSCB_INPUT_OM	5								///<	���l��̓p�b�h�\�����

#define PANEL_SYSCB_LIGHT1		(6+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�g���P�x
#define PANEL_SYSCB_LIGHT2		(7+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�g���P�x
#define PANEL_SYSCB_LIGHT3		(8+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�g��P�x
#define PANEL_SYSCB_LIGHTOFF	(9+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�gOFF
#define PANEL_SYSCB_LIGHTMODE	(10+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�gMODE
#define PANEL_SYSCB_LIGHTINF	(11+PANEL_SYSCB_OM_OFFSET)			///<  �o�b�N���C�g��

#define PANEL_SYSCB_BUZZER1		(12+PANEL_SYSCB_OM_OFFSET)			///<  �A���u�U�[
#define PANEL_SYSCB_BUZZER2		(13+PANEL_SYSCB_OM_OFFSET)			///<  �A���u�U�[�Z��
#define PANEL_SYSCB_BUZZER3		(14+PANEL_SYSCB_OM_OFFSET)			///<  �A���u�U�[����

#define PANEL_SYSCB_VIDEO_DISP  (15+PANEL_SYSCB_OM_OFFSET)			///<  �r�f�I�\������

#define PANEL_SYSCB_NTLKA		(16+PANEL_SYSCB_OM_OFFSET)			///<  �|�[�gA NT�����N�D��o�^(1:N)
#define PANEL_SYSCB_NTLKB		(17+PANEL_SYSCB_OM_OFFSET)			///<  �|�[�gB NT�����N�D��o�^(1:N)
#define PANEL_SYSCB_TMPKEY		(18+PANEL_SYSCB_OM_OFFSET)			///<  �e���|�����[��͗p2001.08.12 Ver2�Ή�


#define PANEL_SYSCB_NOOPE_OM	 18			///<	�^�b�`����Ȃ����m
#define PANEL_SYSCB_DISABLE_OM   19			///<	��͋֎~
#define PANEL_SYSCB_NUMDISABLE  (20+PANEL_SYSCB_OM_OFFSET)			///<	���l�������͋֎~
#define PANEL_SYSCB_SHAPE_FLICKER0_OM    21	///<	�}�`�t���b�J�i�ᑬ�j

#define PANEL_SYSCB_SHAPE_FLICKER1_OM    22	///<	�}�`�t���b�J�i�����j

#define PANEL_SYSCB_SHAPE_FLICKER2_OM    23	///<	�}�`�t���b�J�i�����j


#define PANEL_SYSCB_CONTRAST_P10 (20+PANEL_SYSCB_OM_OFFSET)			///<	�R���g���X�g�����i+10�i�K�j

#define PANEL_SYSCB_CONTRAST_P1  (21+PANEL_SYSCB_OM_OFFSET)			///<	�R���g���X�g�����i+1 �i�K�j

#define PANEL_SYSCB_CONTRAST_M1  (22+PANEL_SYSCB_OM_OFFSET)			///<	�R���g���X�g�����i-1 �i�K�j

#define PANEL_SYSCB_CONTRAST_M10 (23+PANEL_SYSCB_OM_OFFSET)			///<	�R���g���X�g�����i-10�i�K�j


#define PANEL_SYSCB_VIDEO_CAPTURE     (24+PANEL_SYSCB_OM_OFFSET)	///<	�r�f�I�L���v�`��

#define PANEL_SYSCB_PRT_START		(25+PANEL_SYSCB_OM_OFFSET)		///<	���J�n

#define PANEL_SYSCB_PRT_STOP		(26+PANEL_SYSCB_OM_OFFSET)		///<	����~
#define PANEL_SYSCB_PRT_TEST		(27+PANEL_SYSCB_OM_OFFSET)		///<	ýĈ��
#define PANEL_SYSCB_PRT_CLEAN		(28+PANEL_SYSCB_OM_OFFSET)		///<	ͯ�޸ذ�ݸ�

#define PANEL_SYSCB_PRT_STATREAD	(29+PANEL_SYSCB_OM_OFFSET)		///<	������ð���m�F�J�n

#define PANEL_SYSCB_PRT_STAT		(30+PANEL_SYSCB_OM_OFFSET)		///<	������ғ����

#define PANEL_SYSCB_PRT_ERROR		(31+PANEL_SYSCB_OM_OFFSET)		///<	������ð��

#define PANEL_SYSCB_ALARM_INIT 		  (32+PANEL_SYSCB_OM_OFFSET)	///<	�A���[����������

#define PANEL_SYSCB_SAVE_ALARMLOG_OM   33	///<	�A���[������ۑ�


#define PANEL_SYSCB_HBHW_INIT		(34+PANEL_SYSCB_OM_OFFSET)		///<	$HB/$HW����[NSV6.03]

#define PANEL_SYSCB_INIT_DATALOG      (35+PANEL_SYSCB_OM_OFFSET)	///<	�f�[�^���O����

#define PANEL_SYSCB_SAVE_DATALOG_OM    36	///<	�f�[�^���O�ۑ�


#define PANEL_SYSCB_INIT_OPELOG		  (37+PANEL_SYSCB_OM_OFFSET)	///<	���샍�O����

#define PANEL_SYSCB_SAVE_OPELOG_OM	   38	///<	���샍�O�ۑ�

#define PANEL_SYSCB_OPELOG0_OM	   	   39	///<	�@�\���i���샍�O���s

#define PANEL_SYSCB_OPELOG1_OM	       40	///<	��ʐ؂�ւ����샍�O���s

#define PANEL_SYSCB_OPELOG2_OM         41	///<	�}�N�����s���샍�O���s


#define PANEL_SYSCB_INIT_ERRLOG       (42+PANEL_SYSCB_OM_OFFSET)	///<	�G���[���O����

#define PANEL_SYSCB_SAVE_ERRLOG_OM       43	///<	�G���[���O�ۑ�

#define PANEL_SYSCB_MACRO_CYCLIC_OM	     44	///<	����}�N����~
#define PANEL_SYSCB_MACRO_ERR_ACTION_OM  45	///<	�}�N�����s���G���[����

#define PANEL_SYSCB_MACRO_ERR_FLAG_OM 	 46	///<	�}�N�����s�G���[�ʒm
#define PANEL_SYSCB_LOG_ERR_OM 	 	 	 47	///<	���������G���[�t���O
#define PANEL_SYSCB_CF_REMAIN			 48 ///< [NSV6]�������J�[�h�c�e�ʌx���X�e�[�^�X
#define PANEL_SYSCB_CF_POWEROFF			 49 ///< [NSV6]�������J�[�h�d��OFF���s

#define PANEL_SYSCB_CF_PULLSTATE		 50 ///< [NSV6]�������J�[�h���O���\�X�e�[�^�X
#define PANEL_SYSCB_SAVE_DLOGSTATE		 51 ///< [NSV6]�ް�۸ޒ��ۑ����׸�

#define PANEL_SYSCB_END_DBLKCTRL		 52 ///< [NSV650]�ް���ۯ����䊮��

#define PANEL_SYSCB_SCREEN_LOCK          53	///< [NSV650]��ذݾ��ދN���֎~�׸�(1=�֎~)

#define PANEL_SYSCB_LOGIN_LEVEL1         54	///< [NSV660]۸޲�����1�׸�

#define PANEL_SYSCB_LOGIN_LEVEL2         55	///< [NSV660]۸޲�����2�׸�

#define PANEL_SYSCB_LOGIN_LEVEL3         56	///< [NSV660]۸޲�����3�׸�

#define PANEL_SYSCB_LOGIN_LEVEL4         57	///< [NSV660]۸޲�����4�׸�

#define PANEL_SYSCB_LOGIN_LEVEL5         58	///< [NSV660]۸޲�����5�׸�


/*------------------------------------------------------------------------------*/
/* �V�X�e���r�b�g�������[�i���r�v�j 											*/
/*------------------------------------------------------------------------------*/
#define PANEL_SYSCW_OM_OFFSET   0			///<	OMRON ��p�����ւ�OFFSET
#define PANEL_SYSCW_OM_AREA     (SW_DATA_NUM_RUN)			///<	OMRON ��p�����֔z��OFFSET

#define PANEL_SYSCW_PAGEOUT_OM	 0			///<	�V�X�e��CW�̃I�t�Z�b�g
#define PANEL_SYSCW_POPPAGE0_OM  1			///<	�|�b�v�A�b�v�E�B���h�E�P��ʔԍ�
#define PANEL_SYSCW_POPPAGE0_X  (2+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�P���X���W

#define PANEL_SYSCW_POPPAGE0_Y  (3+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�P���Y���W

#define PANEL_SYSCW_POPPAGE1_OM  4			///<	�|�b�v�A�b�v�E�B���h�E�Q��ʔԍ�
#define PANEL_SYSCW_POPPAGE1_X  (5+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�Q���X���W

#define PANEL_SYSCW_POPPAGE1_Y  (6+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�Q���Y���W

#define PANEL_SYSCW_POPPAGE2_OM  7			///<	�|�b�v�A�b�v�E�B���h�E�R��ʔԍ�
#define PANEL_SYSCW_POPPAGE2_X  (8+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�R���X���W

#define PANEL_SYSCW_POPPAGE2_Y  (9+PANEL_SYSCW_OM_OFFSET)			///<	�|�b�v�A�b�v�E�B���h�E�R���Y���W

#define PANEL_SYSCW_LANGOUT_OM	 10			///<	���ݕ\�����̖��؂芷���ԍ�
//#define PANEL_SYSCW_ALIVE_OM     11			///<	�����M��
#define PANEL_SYSCW_PRINTMODE	(11+PANEL_SYSCW_OM_OFFSET)			///<	NSV6 ��ʈ��/��ʷ������؊�
/* 2000.10.4 s.nakamura DISABLE��NOOPE�̔ԍ����t�ɂȂ��Ă����̂ŏC�� */
#define PANEL_SYSCW_NOOPE_OM   12			///<	�^�b�`����Ȃ����m����
#define PANEL_SYSCW_DISABLE_OM	 13			///<	��͋֎~�����p�X���[�h


#define PANEL_SYSCW_DATETIMEM   (14+PANEL_SYSCW_OM_OFFSET)			///<	���ݓ�t

#define PANEL_SYSCW_DATETIMED   (15+PANEL_SYSCW_OM_OFFSET)			///<	���ݓ�t

#define PANEL_SYSCW_DATETIMEY   (16+PANEL_SYSCW_OM_OFFSET)			///<	���ݓ�t

#define PANEL_SYSCW_DATETIMEW   (17+PANEL_SYSCW_OM_OFFSET)			///<	���ݓ�t


#define PANEL_SYSCW_ALARM_CNT_OM    18			///<	�����A���[����
#define PANEL_SYSCW_ALARM_ON_OM     19			///<	�A���[���E�C�x���gON���̃A���[��ID�ԍ�
#define PANEL_SYSCW_ALARM_OFF_OM    20			///<	�A���[���E�C�x���gOFF���̃A���[��ID�ԍ�
#define PANEL_SYSCW_ALARM_ID_OM     21			///<	�A���[���E�C�x���g���i�������̃A���[��ID�ԍ�
#define PANEL_SYSCW_OPELOG2_OM      22			///<	���샍�O
#define PANEL_SYSCW_MACRO_ERR_NO_OM    23	///<	�}�N���G���[�ԍ�
#define PANEL_SYSCW_MACRO_ERR_PAGE_OM  24	///<	�}�N�������y�[�W�ԍ�
#define PANEL_SYSCW_MACRO_ERR_ID_OM    25	///<	�}�N���G���[�����@�\���iID
#define PANEL_SYSCW_MACRO_ERR_EVENT_OM 26	///<	�}�N���G���[���s�^�C�~���O

#define PANEL_SYSCW_INDEX0	   (27+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I0)
#define PANEL_SYSCW_INDEX1	   (28+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I1)
#define PANEL_SYSCW_INDEX2	   (29+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I2)
#define PANEL_SYSCW_INDEX3	   (30+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I3)
#define PANEL_SYSCW_INDEX4	   (31+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I4)
#define PANEL_SYSCW_INDEX5	   (32+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I5)
#define PANEL_SYSCW_INDEX6	   (33+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I6)
#define PANEL_SYSCW_INDEX7	   (34+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I7)
#define PANEL_SYSCW_INDEX8	   (35+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I8)
#define PANEL_SYSCW_INDEX9	   (36+PANEL_SYSCW_OM_OFFSET)	///<	�A�h���X�C���f�b�N�X(I9)

#define PANEL_SYSCW_LOG_GROUP (37+PANEL_SYSCW_OM_OFFSET)	///< [NSV600] �f�[�^���O�O���[�v�ԍ�

#define PANEL_SYSCW_RET_DBLKCTRL (38+PANEL_SYSCW_OM_OFFSET)	///< [NSV650] �ް���ۯ����䌋��
#define PANEL_SYSCW_LOGIN 	  (39+PANEL_SYSCW_OM_OFFSET)	///< [NSV660] ۸޲ݏ��
#define PANEL_SYSCW_ALARM_OP  (40+PANEL_SYSCW_OM_OFFSET)	///< [NSV700] �װѵ�߼�ݏ��

/* PROJECT_FILE��OEM���f�[�^�̈ʒu�ƍ��� */
#define OEM_NSD_VER1		2807							///< NS-Designer Ҽެ��ް�ޮ�

#define OEM_NSD_VER2		2806							///< NS-Designer ϲŰ�ް�ޮ�

#define OEM_STARTLANG		2982							///< �N�������ԍ�(short)
#define OEM_VIDEOCAP		2984							///< $SB24�̃r�f�I�L���v�`��(short)

/* �r�f�I�L���v�`����@ */
#define VDO_CAPSTOP			0								///< �r�f�I�L���v�`���ۑ���@�i��~�j

#define VDO_CAPUPDATE		1								///< �r�f�I�L���v�`���ۑ���@�i�X�V�j

#define VDO_NOCAPTURE		-1								///< �r�f�I�L���v�`���ۑ���@�i���{���Ȃ��j

/* �r�f�I�L���v�`����� */
#define VDO_CAPNONE			0								///< �r�f�I�L���v�`�������s

#define VDO_CAPDOING		1								///< �r�f�I�L���v�`�����s��
#define VDO_CAPEND			2								///< �r�f�I�L���v�`���I��


/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ�*/
#define USEMEM_SYSMENU (700*1024)	/* �V�X�e����ʓ���̂���700K�]�T�������Ă��� */
#define USEMEM_AGS (32*1024)	    /* ���b�Z�[�W�{�b�N�X�\���p�̃������T�C�Y     */

/* ̧�ٓǍ��ݏ�� */
#define PSTAT_NON			0				///< ������

#define PSTAT_NOFILE		1				///< ̧�ٖ���

#define PSTAT_SUMERROR		2				///< �ђlNG
#define PSTAT_SUMOK			10				///< �ђlOK
#define PSTAT_ONMEMORY		11				///< ��ؓǍ��ݍς�(���ݖ��g�p)

/* ��؊Ǘ���� */
#define IMG_MEM_COLOR		0x8000			///< MemColor:�摜���ێ��̈�
#define LOG_MEM_COLOR		0x8001			///< MemColor:�f�[�^���O���ێ��̈�
#define IMG_SHADE_ID		0x8000			///< MemShade:�摜���p

/* ��ض��ޓd��OFF���ݒl */
#define CF_POWEROFF_SUCCESS		0			///< �d��OFF����
#define CF_POWEROFF_ERROR		-1			///< �d��OFF�װ
#define CF_POWEROFF_ALREADY		-2			///< ��ɓd��OFF���


/* ��ض��ޏ�� */
#define CF_PULLSTATE_ENABLE		0			///< ��ض��ނ𔲂��Ă悢���

#define CF_PULLSTATE_NOUSE		-1			///< �d��OFF���(�}��㖢�A�N�Z�X)
#define CF_PULLSTATE_DISABLE	-2			///< ��ض��ނ𔲂��Ă͂����Ȃ����

#define CF_PULLSTATE_NOCF		246			///< ���}��

/* $L�ް��ێ���� */
#define SAVEDATATYPE_DLOG		0			///< �ް�۸ނ̏펞۸��ް�
#define SAVEDATATYPE_LGRAPH		1			///< �܂����̗̂����ް�

/* [NSV700] VER7�Œǉ� */
#define ALARM_ALL_CLEAR			0		///< �װ�/������ް����ׂĸر
#define ALARM_CLEAR_OP1			1		///< �װ�/����ĉ����ް��Ŋm�F�ς��ް��ر
#define ALARM_CLEAR_OP2			2		///< �װ�/����ĉ����ް���ر
#define ALARM_CLEAR_OP3			3		///< �װ�/����Ċm�F�ς��ް��ر

/********************************************************************************/
/*   �I��������p�i�����܂Łj													*/
/********************************************************************************/

#define OLD_SBSW_SIZE			256			///< ��VLINKS��SB,SB�_��
#define PANEL_DEF_SBSIZE		2048		///< PANEL�̎g�p����SB�_��(default)
#define PANEL_DEF_SWSIZE		2048		///< PANEL�̎g�p����SW�_��(default)

#ifdef _OS9000 /* 00/10/21 (S) */
#define PANEL_OM_DEF_SBSIZE		112			///< [NSV6]96->112�Ɋg��OMRON��PANEL�̎g�p����SB�_��(default)
#define PANEL_OM_DEF_SWSIZE		128			///< 00/10/27 OMRON��PANEL�̎g�p����SW�_��(default)
#define PANEL_INDEX_HEAD		 90			///< �O��l�ۊǗpINDEX registor�擪(SW)
#define PANEL_INDEX_HEAD_OM		 27			///< OMRON��pINDEX registor�擪(SW)
#else /* _OS9000 */
#define PANEL_INDEX_HEAD		256			///< INDEX registor�擪(SW)
#endif /* _OS9000 00/10/21 (E) */

#define PANEL_INDEX_SIZE		10			///< INDEX size
#define MAX_DLL	10							///<	DLL�ő吔
#define MAX_ACT_IN_DLL 100					///<	DLL���ő啔�i��
#define MAX_CMID 16							///<	CM ID�̍ő吔(1����MAX_CMID)
#define MAX_COMM_LOCAL 6500					///< �P��ʂ̃��[�J���f�o�C�X�ő� 
											///< 2003.08.28 NSV5 �װѓ_��500��1000�_�Ɋg����������,2000��2500�Ɋg��
											///< [NSV6]�װѓ_��1000��5000�_�Ɋg����������,2500��6500�Ɋg��
#define STATIC_SSIZE	(512+2)				///<  �����ϐ�S�̂P�_������̃o�C�g�� 
#define MAX_U32_F_1 4294967296.0
#define MAX_U32_F 4294967295.0
#define MAX_S32_F 2147483647.0
#define MIN_S32_F -2147483648.0
#define MAX_U32_I 4294967295UL
#define MAX_S32_I 2147483647UL
#define MIN_S32_I -2147483648UL
#define MAX_SHEET_NO 32						///< �V�[�g�ő喇��32��(Ver660���_�ł̍ő吔)
#define PEEK_EVENT_TIMES 4

#define MAX_CHILDWIN	32					///< Popup window�̍ő吔
#define MAX_POPUP_CNT	3					///< 00.10.16 K.Konomi ���[�U�|�b�v�A�b�v��ʂ̍ő哯���I�[�v����

#ifdef	_LINUX
#define WM_USER_KEY			(WM_USER+0x01000000) 	///<	�_�C�A���O�o�R�L�[��͏���

#define WM_USER_PAGE		(WM_USER+0x02000000) 	///<	��ʐؑ�
#define WM_USER_HWND 		(WM_USER+0x03000000) 	///<  Keyboard dialog��Window handle�o�^
#define WM_PROJ_MACRO		(WM_USER+0x04000000)	///< Project ����}�N�����s

#define WM_PAGE_MACRO		(WM_USER+0x05000000)	///< Page ����}�N�����s

#define WM_USER_MSGBOX		(WM_USER+0x06000000)	///< 2002.01.15 S.Nakata  ү����BOX�ĕ\���v��

#define WM_USER_NEXTCELL	(WM_USER+0x07000000)	///< 2002.10.01 T.Shimizu �\�̃Z���ړ��p
#define WM_USER_ONDELAY		(WM_USER+0x08000000)	///< 2006.10.16 ON�f�B���C�v��

#define WM_USER_OFFDELAY	(WM_USER+0x09000000)	///< 2006.10.16 OFF�f�B���C�v��

#else //_LINUX
#define WM_USER_KEY (WM_USER+100)		///<	�_�C�A���O�o�R�L�[��͏���

#define WM_USER_PAGE (WM_USER+101)		///<	��ʐؑ�
#define WM_USER_HWND (WM_USER+102)		///<  Keyboard dialog��Window handle�o�^

#define WM_PROJ_MACRO (WM_USER+103)		///< Project ����}�N�����s

#define WM_PAGE_MACRO (WM_USER+104)		///< Page ����}�N�����s

#endif//_LINUX

#ifdef _OS9000
#define RUNDLL_DIR TEXT("/h0")		///<	RUN�pUSERDLL�̃f�B���N�g��
#else /* _OS9000*/
#define RUNDLL_DIR TEXT("RUNDLL")		///<	RUN�pUSERDLL�̃f�B���N�g��
#endif /* _OS9000*/

#define RUNPARTS_DIR TEXT("RUNPARTS")	///<	RUN�pPARTSDLL�̃f�B���N�g�� 

#define USER_FUNC_QUIT 0
#define USER_FUNC_INIT 1
#define USER_FUNC_TIMER 2
#define MOUSE_ON_EVENT  1				///<	�}�E�X���{�^��ON
#define MOUSE_OFF_EVENT 0				///<	�}�E�X���{�^��OFF
#define MOUSE_DBL_EVENT 2				///<	�}�E�X���_�u���N���b�N
#define MOUSE_ON_DELAY	3				///<	�}�E�X���{�^��ON�f�B���C
#define MOUSE_OFF_DELAY	4				///<	�}�E�X���{�^��OFF�f�B���C
#define KEY_ON_EVENT 11					///<	�L�[
#define WRITE_EVENT 20					///<	������ȂǏ������݃C�x���g

#define NEXT_EVENT 30					///<	�������C�x���g

#define CURSOR_EVENT 40					///<	�J�[�\���ړ��C�x���g

#define RADIO_OFF_EVENT 90				///<  ���W�I�{�^��OFF�C�x���g

#define PRECHECK_EVENT 91				///<  ���i���\��t���Ă��邩�̃`�F�b�N
#define PRECHECK_OFF_EVENT 92			///<  ���i���\��t���Ă��邩�̃`�F�b�N(MOUSE OFF�̂Ƃ�)
#define PRECHECK_EVENT_ON_DELAY 93		///<	ON�f�B���C�Ώۂ̕��i���`�F�b�N
#define PRECHECK_EVENT_OFF_DELAY 94		///<	OFF�f�B���C�Ώۂ̕��i���`�F�b�N(MOUSE OFF�̂Ƃ�)
#define CANCEL_EVENT 100				///<	������ȂǏ������݃L�����Z��
#define CANCEL_EVENT1 101				///<	������ȂǏ������݃L�����Z��(��͒��ȊO�̃G���A��د�)
#define CANCEL_EVENT2 102				///<	������ȂǏ������݃L�����Z��(check�L��)(��͒��ȊO�̃G���A��د�)(Base window�؊���)
#define CANCEL_EVENT3 103				///<	������ȂǏ������݃L�����Z��(check����)(��͒��ȊO�̃G���A��د�)(Base window�؊���)
#define CANCEL_EVENT4 104				///<	������ȂǏ������݃L�����Z��(check�L��)(��͒��ȊO�̃G���A��د�)(Base window�؊���)
										///<	PNLStringEnter����̖߂�l���}�C�i�X�̎��͓�͂��p������

#define DRAW_OTHERS 3
#define DRAW_FORCE 2					///<	�d�Ȃ镔�i�`��
#define DRAW_ALL 1						///<	�S�ĕ`��
#define DRAW_CHANGED 0					///<	�ω��ĕ`��
/*KIMURA 2001/12/18 �ʐM�P�T�C�N���҂� start */
#define DRAW_PARTS_ONLY 104				///<	���i�̂ݑS�`��@PNLDispAllPage()�̂ݑΉ�

/*KIMURA 2001/12/18 �ʐM�P�T�C�N���҂� end */
#define DRAW_PITCHX 8					///<	�`��E�B���h�E�X�N���[��
#define DRAW_PITCHY 8					///<	�`��E�B���h�E�X�N���[��
#define DRAW_PAGE_PITCHX 6				///<	�`��E�B���h�E�X�N���[���y�[�W
#define DRAW_PAGE_PITCHY 6				///<	�`��E�B���h�E�X�N���[���y�[�W

#define IPPI_COMMAND_GET_PARTS_INFO 0			///<���i���擾�v��

#define IPPI_COMMAND_GET_PARTS_NAME 1			///<���i���ʖ��̎擾�v��

#define IPPI_COMMAND_READ_PARTS 2				///<���i�f�[�^�̃t�@�C���Ǎ��ݗv��

#define IPPI_COMMAND_INIT_PARTS 3				///<���i����v��

#define IPPI_COMMAND_QUIT_PARTS 4				///<���i�I�������v��

#define IPPI_COMMAND_SET_DEVICE_DEFAULT 5		///<���i�g�p�f�o�C�X�������v��

#define IPPI_COMMAND_SET_DEVICE_LOCAL 6			///<���i�g�p���[�J���f�o�C�X�������v��

#define IPPI_COMMAND_SET_DEVICE_DATA 7			///<���i�g�p�f�o�C�X���j�^�l�擾����

#define IPPI_COMMAND_GET_CAPTION 8				///<���ݕ\������Ă����������擾�v��

#define IPPI_COMMAND_GET_INPUTNO 50				///<NSV5:���i�̓�̓t�H�[�J�X�ړ������擾�v��

#define IPPI_COMMAND_IS_TEMPIN 51				///<NSV6:�e���|������͍��ڂ̊m�F

#define IPPI_COMMAND_START_TEMPIN 52			///<NSV6:�e���|������͑Ώە��i�ɐݒ�

#define IPPI_COMMAND_IS_CYCLIC 60				///<NSV6:���s�}�N���m�F�v��

#define IPPI_COMMAND_DO_CYCLIC 61				///<NSV6:���s�}�N�����s�v��

#define IPPI_COMMAND_CHECK_MOMENTARY 70			///[����PDP�Ή�] ���[�����^���`�F�b�N�v�� 2005.04.26
#define IPPI_COMMNAD_CHECK_INPUTTYPE 71			///[APT05-048]��͕�@�`�F�b�N 2005.10.25
#define IPPI_COMMAND_SET_ALMHISTINFO 72			///[NS700M]����PDP�Ή����_�[���j�^�[�N����P


#define IPPI_REFRESH_CHANGED 0					///<�l�ω��ɂ�镔�i�ĕ`��v��

#define IPPI_REFRESH_DRAW 1						///<���i�ĕ`�揈���v��

#define IPPI_REFRESH_OVERLAP 2					///<�d�˂��킹�ɂ��̈�ĕ`�揈��

#define IPPI_REFRESH_FLICKER_ON 3				///<���i�t���b�JON�`�揈���v��

#define IPPI_REFRESH_FLICKER_OFF 4				///<���i�t���b�JOFF�ɂ��`�揈���v��

#define IPPI_REFRESH_DRAW_DEVICE 5				///<[NSV700]���i�f�o�C�X�`�揈���v��(SAP�̂�)

#define IPPI_EVENT_MOUSE_ON 0					///<���i�}�E�X�I���C�x���g�����v��

#define IPPI_EVENT_MOUSE_OFF 1					///<���i�}�E�X�I�t�C�x���g�����v��

#define IPPI_EVENT_HOT_KEY 2					///<���i�z�b�g�L�[�C�x���g�����v��

#define IPPI_EVENT_INPUT_CANCEL 3				///<���i�t�H�[�J�X�L�����Z���C�x���g�����v��

#define IPPI_EVENT_INPUT_END 4					///<���i�t�H�[�J�X�I���C�x���g�����v��

#define IPPI_EVENT_KEY_INPUT 5					///<���i������͏����v��

#define IPPI_EVENT_RADIO_OFF 6					///<���i���W�I�O���[�v�I�t�C�x���g�����v��

#define IPPI_EVENT_PRECHECK  7					///<���i��͗L��E����m�F�v��

#define IPPI_EVENT_NEXTCELL	 8					///< �\�̎��Z���I��

#define IPPI_EVENT_CURSOR	 9					///< �\�̎��Z���I��

#define IPPI_EVENT_FRAMECHANGE 10				///<�t���[���؊��C�x���g

#define IPPI_EVENT_PAGECHANGE 11				///<�y�[�W�؊��C�x���g

#define IPPI_EVENT_SENDCMD	 12					// SENDCMD�ɂ�閽�ߑ��M
#define IPPI_EVENT_PRECHECK_ON_DELAY  13		// ���i��͗L��E����m�F�v��(�f�B���CON��p)
#define IPPI_EVENT_PRECHECK_OFF_DELAY 14		// ���i��͗L��E����m�F�v��(�f�B���CON��p)
#define IPPI_EVENT_CHECK_WITHTOUCHOUT 15		// ���������֎~�m�F�v��


#define IPPI_EVENT_COMPULSIVEOFF		90		///<�����n�e�e�C�x���g

#define IPPI_EVENT_COMPULSION_RELEASE	91		///<[NSV700] MF�ɑ΂��ċ����n�e�e�C�x���g


#define IPPI_DLL_INIT		0					///< ���[�U�c�k�k�̏���֐��Ăяo��

#define IPPI_DLL_QUIT		1					///< ���[�U�c�k�k�̏I���֐��Ăяo��

#define IPPI_DLL_ON_EVENT	2					///< ���[�U�c�k�k��MOUSE ON�֐��Ăяo��

#define IPPI_DLL_OFF_EVENT	3					///< ���[�U�c�k�k��MOUSE OFF�֐��Ăяo��

#define IPPI_DLL_REFRESH	4					///< ���[�U�c�k�k��Refresh�֐��Ăяo��

#define IPPI_DLL_CONFIRM	5					///< ���[�U�c�k�k�̊m�F���b�Z�[�W�֐��Ăяo��

#define IPPI_DLL_KEY_EVENT  6					///< ���[�U�c�k�k��HOT KEY�֐��Ăяo��

#define IPPI_DLL_FLICKER_ON  7					///< ���[�U�c�k�k��Flicker On�֐��Ăяo��

#define IPPI_DLL_FLICKER_OFF 8					///< ���[�U�c�k�k��Flicker Off�֐��Ăяo��

#define IPPI_DLL_LISTBAR	 9					///< ���[�U�c�k�k��List bar�֐��Ăяo��

#define IPPI_DLL_SETDATA	10					///< ���[�U�c�k�k��List bar�֐��Ăяo��

#define IPPI_DLL_REFRESHBACK 11					///< ���[�U�c�k�k��List bar�֐��Ăяo��

#define IPPI_DLL_ENTRY 12					///< ���[�U�c�k�k��Flicker Off�֐��Ăяo��

#define IPPI_DLL_DEFAULT 13					///< ���[�U�c�k�k��Flicker Off�֐��Ăяo��


#define MASTER_PAGE_MAX			10				///< Ver660�ȑO�}�X�^�y�[�W�̍ő吔

#define HOST_ID_LEN 20
#define PNL_DEBUG_LINES 256
#define PNL_DEBUG_LINES_MAX 10000
#define PNL_DEBUG_COLUMN 100
#define THIS_FOPEN_MODE TEXT("rb")

//	���[�U�֐����s���b�Z�[�WID
#define USERPROC_GETDLLINFONAME 1
#define USERPROC_GETPARTSINFONAME 2
#define USERPROC_INITNAME 3
#define USERPROC_QUITNAME 4
#define USERPROC_REFLESHNAME 5
#define USERPROC_ONEVENTNAME 6
#define USERPROC_OFFEVENTNAME 7
#define USERPROC_FLICKERONNAME 8
#define USERPROC_FLICKEROFFNAME 9
#define USERPROC_CONFIRMNAME 10
#define USERPROC_LISTBARNAME 11
#define USERPROC_NEXTCELLNAME 12
#define USERPROC_POSTQUERYFUNCNAME 13
#define USERPROC_TIMERNAME 14
#define USERPROC_DIALOGNAME 15
#define USERPROC_DRAWNAME 16
#define USERPROC_BITMAPNAME 17
#define USERPROC_ENTRY 18
#define USERPROC_DEFAULT 19
#define USERPROC_SETDATA 20
#define USERPROC_REFRESHBACK 21


//	VLINKS�ʐM�G���[�̏ꏊ
#define PLACE_OPEN    1000				///<	�I�[�v����

#define PLACE_START   1010				///<	���L�������_���ǂݏo����
#define PLACE_RSBSWCB 1100				///<	SB�ESW�ECB�ǂݏo����
#define PLACE_RCW     1110				///<	CW�ǂݏo����
#define PLACE_WSB     1120				///<	SB�����ݎ�

#define PLACE_WSW     1130				///<	SW�����ݎ�

#define PLACE_WCB     1140				///<	CB�����ݎ�

#define PLACE_WCW     1150				///<	CW�����ݎ�

#define PLACE_CNCT_SEND   1200			///<	CM�ڑ����b�Z�[�W���M��

#define PLACE_DCNCT_SEND  1210			///<	CM�ڑ��������b�Z�[�W���M��

#define PLACE_READ_SEND   1220			///<	�ǂݏo�����b�Z�[�W���M��

#define PLACE_WRITE_SEND  1230			///<	�����݂����b�Z�[�W���M��

#define PLACE_MON_SEND    1240			///<	�o�^���b�Z�[�W���M��

#define PLACE_DMON_SEND   1250			///<	�o�^�������b�Z�[�W���M��

#define PLACE_START_SEND  1260			///<	���j�^�J�n���b�Z�[�W���M��

#define PLACE_STOP_SEND   1270			///<	���j�^��~���b�Z�[�W���M��

#define PLACE_CNCT_RECV1  1300			///<	CM�ڑ����b�Z�[�W��M��

#define PLACE_CNCT_RECV2  1301			///<	CM�ڑ����b�Z�[�W��M�����e
#define PLACE_DCNCT_RECV1 1310			///<	CM�ڑ��������b�Z�[�W��M��

#define PLACE_DCNCT_RECV2 1311			///<	CM�ڑ��������b�Z�[�W��M�����e
#define PLACE_READ_RECV1  1320			///<	�ǂݏo�����b�Z�[�W��M��

#define PLACE_READ_RECV2  1321			///<	�ǂݏo�����b�Z�[�W��M�����e

#define PLACE_MEM_RECV    1322			///<	ReadCmem�v������M���e�擾

#define PLACE_FINS_RECV   1323			///<	Finsϸۗv������M���e�擾


#define PLACE_WRITE_RECV1 1330			///<	�����݃��b�Z�[�W��M��

#define PLACE_WRITE_RECV2 1331			///<	�����݃��b�Z�[�W��M�����e
#define PLACE_MON_RECV1   1340			///<	�o�^���b�Z�[�W��M��

#define PLACE_MON_RECV2   1341			///<	�o�^���b�Z�[�W��M�����e
#define PLACE_DMON_RECV1  1350			///<	�o�^�������b�Z�[�W��M��

#define PLACE_DMON_RECV2  1351			///<	�o�^�������b�Z�[�W��M�����e
#define PLACE_START_RECV1 1360			///<	���j�^�J�n���b�Z�[�W��M��

#define PLACE_START_RECV2 1361			///<	���j�^�J�n���b�Z�[�W��M�����e
#define PLACE_STOP_RECV1  1370			///<	���j�^��~���b�Z�[�W��M��

#define PLACE_STOP_RECV2  1371			///<	���j�^��~���b�Z�[�W��M�����e

//	�������s���������ӏ�
#define PLACE_WINDOW_GLOBAL 2000		///<	�E�B���h�E�p�������m�ێ�
#define PLACE_COMV          2100		///<	�ʐM�f�[�^�l�ۊǃ������m�ێ�
#define PLACE_VLINKS_BUF    2110		///<	���L�������ǂݏo���o�b�t�@�m�ێ�
#define PLACE_DISP_ACT      2200		///<	�`��p�������m�ێ�
#define PLACE_USRDLL_BUF    2300		///<	���[�UDLL���p�������m�ێ�
#define PLACE_USRACT_BUF    2310		///<	���[�U���i���p�������m�ێ�
#define PLACE_PAGELIST_BUF  2400		///<	�y�[�W���X�g�������m�ێ�

//	���[�UDLL�����ӏ�
#define PLACE_DLLIFO_ERR      3000		///<	DLLIFO�擾�֐��G���[
#define PLACE_DLLIFO_TYPEERR  3001		///<	DLLIFO��ރG���[
#define PLACE_DLLIFO_OVERERR  3002		///<	���i�����I�[�o�[�G���[
#define PLACE_GETPATS_NOFUNC  3010		///<	���i�擾�֐��Ȃ�

#define PLACE_GETPATS_ERR     3011		///<	���i�擾�֐��G���[

// 00/10/20 add (S) : �v���W�F�N�g���[�h���G���[�����ӏ�
#ifdef _OS9000
#define PLACE_PROJECT_ERR 	4000		///<	�v���W�F�N�g�t�@�C�����[�h��
#define PLACE_PAGE_ERR      4100		///<	��ʃt�@�C�����[�h��
#define PLACE_HOST_ERR      4200		///<	�z�X�g�ݒ�t�@�C�����[�h��
#define PLACE_NSJ_ERR		4300		///<	NSJ�v���W�F�N�g�s����

#endif
// 00/10/20 add (E)
// �V�X�e�����ꕡ���Ή� 2001.12.18 T.Shimizu
#define PLACE_BACK_NORMAL   4900		///<	���[�U��ʂɖ߂鎞
// [NSV7] �R���e���c�@�\
#define RECENT_OPEN_FILE_MAX_NUM	7 	//	�ŋߊJ�����V�[�g�̃R���e���c�t�@�C���̍ő�ێ���
#define MAX_OPEN_POPUP_NUM			3	//	�����ɊJ����|�b�v�A�b�v�̍ő�l
#define PAGE_ATTRIBUTE_BASE			0	//	�x�[�X��ʁisetContents��p�j

#define PAGE_ATTRIBUTE_POPUP		1	//	�|�b�v�A�b�v��ʁisetContents��p�j

#define PAGE_ATTRIBUTE_SHEET		2	//	�V�[�g��ʁisetContents��p�j



//	DLL
#define DRAWDLL TEXT("PNLDRAW.DLL")		///<	�`��DLL
#define RCDLL TEXT("RC.DLL")			///<	���\�[�XDLL
#define RCGETMODE "RCDLLGetMode"		///<	OEM���[�h�擾�֐�
#define RKDLL TEXT("RK.DLL")			///<	���z�L�[�{�[�hDLL
#define RKDLLKEYBOARD "RKDLLKeyboard"	///<	���z�L�[�{�[�h�\���֐�
#define RTKDLL TEXT("RTK.DLL")			///<	���z�e���L�[DLL
#define RTKDLLTENKEY "RTKDLLTenKey"		///<	���z�e���L�[�\���֐�
#define EXTVSMMNG TEXT("ESMMng")		///<	
#define OEMHALDLL TEXT("OEMHAL.DLL")
#define OEMHALPADONEVENT TEXT("pad_on_event")
#define OEMHALGETRESUMESTATE TEXT("get_resume_state")
#define OEMHALRESETRESUMESTATE TEXT("reset_resume_state")
#define MACRODLL TEXT("MacroRun.Dll")	///<  Macro DLL
#define MACRORUN "RunMacro"				///<  Macro���s�֐�
#define ALARMDLL TEXT("AlarmRun.Dll")	///<  Alarm DLL
#define ALARMINIT "AlmInit"				///<  Alarm Init���s�֐�
#define ALARMQUIT "AlmQuit"				///<  Alarm Quit���s�֐�
#define ALARMCHECK "AlmCheck"			///<  Alarm Check���s�֐�
#define ALARMSAVE "AlmSave"				///<  Alarm Save���s�֐�
#define ALARMSET "AlmSetAddress"		///<  Alarm Set���s�֐�
#define ALARMMSG "AlmGetMessage"		///<  Alarm Get message���s�֐�
#define ALARMCLEAR "AlmClear"			///<  Alarm Clear���s�֐�

#define TRENDDLL TEXT("TrendRun.Dll")	///<  Trend DLL
#define TRENDINIT "TrendInit"			///<  Trend Init���s�֐�
#define TRENDQUIT "TrendQuit"			///<  Trend Quit���s�֐�
#define TRENDSET "TrendSetAddress"		///<  Trend Set���s�֐�
#define TRENDCHECK "TrendCheck"			///<  Trend Check���s�֐�
#define TRENDACCESS "TrendDataAccess"	///<  Trend data access���s�֐�

#define OPELOGDLL TEXT("OpeLogRun.Dll")	///<  [NSV720]Opelog DLL
#define OPELOGINIT "OpelogInit"			///<  [NSV720](Trend)Opelog Init���s�֐�
#define OPELOGSET "OpelogSetAddress"	///<  [NSV720](Trend)Opelog Set���s�֐�
#define OPELOGCHECK "OpelogCheck"		///<  [NSV720](Trend)Opelog Check���s�֐�
#define OPELOGQUIT "OpelogQuit"			///<  [NSV720](Trend)Opelog Quit���s�֐�

#define DBLOCKDLL TEXT("DblkRun.Dll")	///<  Data block DLL
#define DBLOCKINIT "DBlockInit"			///<  Data block Init���s�֐�
#define DBLOCKQUIT "DBlockQuit"			///<  Data block Quit���s�֐�
#define DBLOCKSET "DBlockSetAddress"	///<  Data block Set���s�֐�
#define DBLOCKCHECK "DBlockCheck"		///<  Data block Check���s�֐�
#define DBLOCKACCESS "DBlockAccess"		///<  Data block data access���s�֐�
// PARTSDLL
#define IPPINEWPARTS		"IPPINewParts"
#define IPPIDELETEPARTS		"IPPIDeleteParts"
#define IPPIONCOMMAND		"IPPIOnCommand"
#define IPPIONREFRESH		"IPPIOnRefresh"
#define IPPIONEVENT			"IPPIOnEvent"

//////////////////////////////////////////////////////////////////////////////////////////////////
// 			NS�@��ԍ��͈�																		//
//////////////////////////////////////////////////////////////////////////////////////////////////
#define NS_TYPE_NORMAL_MIN	(0)				// �ʏ��NS�V���[�Y
#define NS_TYPE_NORMAL_MAX	(99)
#define NS_TYPE_WIN_MIN		(100)			// NSP�V���[�Y�iWindowsRuntime�j

#define NS_TYPE_WIN_MAX		(199)
#define NS_TYPE_NSJ_MIN		(200)			// NSJ�V���[�Y
#define NS_TYPE_NSJ_MAX		(299)
#define NS_TYPE_HANDY_MIN	(300)			// �n���f�B�V���[�Y
#define NS_TYPE_HANDY_MAX	(399)

//////////////////////////////////////////////////////////////////////////////////////////////////
// 			��ʊ֘A��`																		//
//////////////////////////////////////////////////////////////////////////////////////////////////
#define USER_PAGE_COUNT		(4000)			// հ�މ��4000��:0����3999
#define PAGE_USER_MIN		(0)
#define PAGE_USER_MAX		(PAGE_USER_MIN+USER_PAGE_COUNT-1)

#define SHEET_PAGE_COUNT	(10)			// ��ĉ��10��:4086����4095
#define PAGE_SHEET_MIN		(4086)
#define PAGE_SHEET_MAX		(PAGE_SHEET_MIN+SHEET_PAGE_COUNT-1)

#define EXTSHEET_COUNT		(32)			// �g����ĉ��32��:4096����4127
#define PAGE_EXTSHEET_MIN	(4096)
#define PAGE_EXTSHEET_MAX	(PAGE_EXTSHEET_MIN+EXTSHEET_COUNT-1)

#define SYSMENU_COUNT		(86)			// ���щ��86��:4000����4085
#define PAGE_SYSMENU_MIN	(4000)			
#define PAGE_SYSMENU_MAX	(PAGE_SYSMENU_MIN+SYSMENU_COUNT-1)

#define EXTSYSMENU_COUT		(300)			// �g�����щ��300��:4400����4699
#define PAGE_EXTSYSMENU_MIN	(4400)
#define PAGE_EXTSYSMENU_MAX	(PAGE_EXTSYSMENU_MIN+EXTSYSMENU_COUT-1)

#define SYSMENU_TR_ADDR		(1901)			// �����ƭ��\�����׸�$TR1901���ڽ
#define SYSMENU_TR_OFFSET	(14)			// �����ƭ��\�����׸�$TR1901���ڽ��14�r�b�g��

/* �V�X�e����ʂւ̐؂芷����@ */
#define CHG_SYSMENU_SYSTEM	(0)				// �V�X�e�����j���[��

#define CHG_SYSMENU_2TOUCH	(1)				// ���[�U��ʂłS���Q�_����

#define CHG_SYSMENU_SW0		(2)				// $SW0
#define CHG_SYSMENU_CMDBTN	(3)				// �R�}���h�{�^��

#ifndef _OS9000
// 00/06/07 Add (S)
#define SBSW_PRIORTY	256			/*	SB/SW�����ײ��è		*/
// 00/06/07 Add (E)

// �V�X�e����ʔԍ���`
#define SYS_SCREEN_SAVER_PAGE		4050				/* �X�N���[���Z�[�o�i�V�X�e����ʁj	*/
#define SYS_MENU_PAGE				4002				/* �V�X�e�����j���[���	*/
#define SYS_MENU_POPUP_PAGE_TOP		4046				/* �|�b�v�A�b�v�擪�y�[�W 4046���� */
#define SYS_MENU_POP_CNT			40					/* �|�b�v�A�b�v��ʐ� */
#define SYS_MENU_POPUP_PAGE_TMP		4046				/* �e���|�����L�[�擪 */
#define SYS_MENU_POPUP_PAGE			4050				/* �|�b�v�A�b�v�p�y�[�W 4050���� */
// �p�X���[�h�ݒ�̉�ʔԍ����` 2000.10.16
#define SYS_MENU_PASSWORDSET		4005				/* �p�X���[�h�ݒ��� */
// ��ʃf�[�^�\���p�̉�ʔԍ����` 2000.09.05
#define SYS_MENU_SAMPLE				4007				/* ��ʃf�[�^�\����� */
#define SYS_MENU_SPECIAL			4008				/* ������ */

#define SYS_MENU_OPELOG1			4013				/* [NSV720]���샍�O��ʁi�������j*/
#define SYS_MENU_OPELOG2			4014				/* [NSV720]���샍�O��ʁi�p�x���j*/
// Ethernet IP�^�O�ƍ��p���
#define SYS_MENU_EIP_TAG_CHECK		4505				/* �^�O�ƍ���� */
#define SYS_MENU_EIP_TAG_RESULT		4506				/* �^�O�ƍ����ʉ�� */

#define SYS_LADDERMON				4036				/* ���_�[���j�^ */
#define SYS_PROCON_CS				4037				/* �v���R��(CS�ذ�ޗp) */
#define SYS_PROCON_C				4038				/* �v���R��(C�ذ�ޗp) */
#define SYS_DATATRACE				4501				/* PLC�f�[�^�g���[�X */

// 00/07/31 add by Naka (S)
#define SYS_TENKY_MIN_PAGE1			4051				/* �e���L�[�{�[�h�p�y�[�W 4051���� 		*/
#define SYS_TENKY_MAX_PAGE1			4059				/* �e���L�[�{�[�h�p�y�[�W �ő�4059 		*/ /* 00.9.9 K.Konomi for password */
#define SYS_TENKY_MIN_PAGE2			4060				/* �e���L�[�{�[�h�p�y�[�W 4070���� 		*/
#define SYS_TENKY_MAX_PAGE2			4071				/* �e���L�[�{�[�h�p�y�[�W�ő� 4081 		*/
#define SYS_DLG_PAGE				4072				/* �_�C�A���O�p�y�[�W 4063 				*/
#define SYS_POPUP_PAGE				4077				/* �V�X�e�����j���[�����p�y�[�W 4077	*/
// 00/07/31 add by Naka (E)
#define SYS_TENSO_PAGE				4026				/* �]����� 							*/
#define SYS_TENSOKAN_PAGE			4027				/* �]���������							*/
// 00/08/22 add by naka (S)
#define SYS_TENSO_DWNLD_PAGE 		4026				///< �_�E�����[�h��
#define SYS_TENSO_UPLD_PAGE 		4028				///< �A�b�v���[�h��
#define SYS_TENSO_IDOL_PAGE 		4025				///< �A�C�h�����O���i�������j

#define SYS_TENSO_FINISH_PAGE 		4027				///< �]��������
// 00/08/22 add by naka (E)
// @@@@@@@@@@@@@@ �ŏI�����[�X���ɏC���K�v�I�I�I�I(E)

#define SYS_KEY_FULL				SYS_MENU_POPUP_PAGE+5
#define SYS_KEY1_DEC				SYS_MENU_POPUP_PAGE+9
#define SYS_KEY1_HEX				SYS_MENU_POPUP_PAGE+10
#define SYS_KEY2_DEC				SYS_MENU_POPUP_PAGE+11
#define SYS_KEY2_HEX				SYS_MENU_POPUP_PAGE+12
#define SYS_KEY3_DEC				SYS_MENU_POPUP_PAGE+13
#define SYS_KEY3_HEX				SYS_MENU_POPUP_PAGE+14
#define SYS_KEY_FULL_LARGE			SYS_MENU_POPUP_PAGE+7
#define SYS_KEY1_DEC_LARGE			SYS_MENU_POPUP_PAGE+15
#define SYS_KEY1_HEX_LARGE			SYS_MENU_POPUP_PAGE+16
#define SYS_KEY2_DEC_LARGE			SYS_MENU_POPUP_PAGE+17
#define SYS_KEY2_HEX_LARGE			SYS_MENU_POPUP_PAGE+18
#define SYS_KEY3_DEC_LARGE			SYS_MENU_POPUP_PAGE+19
#define SYS_KEY3_HEX_LARGE			SYS_MENU_POPUP_PAGE+20
#define SYS_TENKEY_DEC				SYS_MENU_POPUP_PAGE+1
#define SYS_TENKEY_HEX				SYS_MENU_POPUP_PAGE+2
#define SYS_TENKEY_DEC_LARGE		SYS_MENU_POPUP_PAGE+3
#define SYS_TENKEY_HEX_LARGE		SYS_MENU_POPUP_PAGE+4
#define SYS_KEY_FULL_PASSWORD		SYS_MENU_POPUP_PAGE+21		///< 00.9.9 K.Konomi Password�p

#define SYS_TMP_TENKEY_DEC			SYS_MENU_POPUP_PAGE_TMP+0	///< �e���|������͉�ʔԍ�
#define SYS_TMP_TENKEY_HEX			SYS_MENU_POPUP_PAGE_TMP+1
#define SYS_TMP_TENKEY_DEC_LARGE	SYS_MENU_POPUP_PAGE_TMP+2
#define SYS_TMP_TENKEY_HEX_LARGE	SYS_MENU_POPUP_PAGE_TMP+3

// 00/08/19 add by naka (S)
#define SYS_DATETIME_PAGE			SYS_MENU_POPUP_PAGE+23	///< ��t�E�����p��ʔԍ�
#define SYS_PASSWORD_PAGE			SYS_MENU_POPUP_PAGE+22	///< �߽ܰ�ޗp��ʔԍ�
// 00/08/19 add by naka (E)

/* �V�X�e���̃|�b�v�A�b�v��ʂ̓�p�؂芷���΍��LoadString�Ń^�C�g�����擾���� 2001.12.15 T.Shimizu */
#define SYS_POP_OFFSET				16300
#define SYSMENU_POP_START			4077
#define SYSMENU_POP_END				4085

/* SwitchBox��ʔԍ� */
#define SYS_SWITCHBOX				4035		// SwitchBox���

/* �L���v�`���f�[�^�\����ʔԍ� */
#define SYS_CAPTUREDISP				4029		// �L���v�`���f�[�^�\�����

/* �g���u���V���[�^�\����ʔԍ� */
#define SYS_TROUBLESHOOT			4402		// �g���u���V���[�^���

/* �������J�[�h�]���\����ʔԍ� */
#define SYS_MEMORY_CARD_TRANSFER	4042		// �������J�[�h�]���}��m�F���[NSV660]
#define SYS_SPECIAL_SCREEN_NO		4008		// �����ʔԍ�

#define SYS_LADDERMONITOR			4036		// [NSV700]���_�[���j�^�@�
#define SYS_PROCON_CS				4037		// [NSV700]�v���R���@�\(CS)
#define SYS_PROCON_C				4038		// [NSV700]�v���R���@�\(C)
#define SYS_DATATRACE				4501		// [NSV700]�f�[�^�g���[�X�@�

#define SYS_OPELOG_1				4013		// [NSV720]���샍�O�@������

#define SYS_OPELOG_2				4014		// [NSV720]���샍�O�@�p�x��


/* NSV5:�e���L�[�T�C�Y�ύX�p��� */
#define SYS_TEKEY_NUM_TN1			4046		// TEMP�L�[10�i
#define SYS_TEKEY_NUM_TN2			4047		// TEMP�L�[16�i
#define SYS_TEKEY_NUM_TB1			4048		// TEMP�L�[10�i (��)
#define SYS_TEKEY_NUM_TB2			4049		// TEMP�L�[16�i (��)
#define SYS_TEKEY_NUM_NN1			4051		// �W���L�[10�i
#define SYS_TEKEY_NUM_NN2			4052		// �W���L�[16�i
#define SYS_TEKEY_NUM_NB1			4053		// �W���L�[10�i (��)
#define SYS_TEKEY_NUM_NB2			4054		// �W���L�[16�i (��)
#define SYS_TEKEY_STR_N1			4059		// �����W���L�[
#define SYS_TEKEY_STR_N2			4064		// �����W���L�[
#define SYS_TEKEY_STR_B1			4065		// �����W���L�[ (��)
#define SYS_TEKEY_STR_B2			4070		// �����W���L�[ (��)
#define CHG_TENKEY_SIZEN			38			// ���ʂ̃L�[�{�[�h�̕ύX�T�C�Y
#define CHG_TENKEY_SIZEB			42			// �傫���L�[�{�[�h�̕ύX�T�C�Y
#define CHG_TENKEY_NS5				25			// NS5�p�̃L�[�{�[�h�̕ύX�T�C�Y


#ifndef	_TIMESTAMP
#define	_TIMESTAMP
/// OS-9��FILETIME�̕ς��Ɏg�p����
typedef struct tagTIMESTAMP {
	time_t		time;		///< ���Ư�ޕW����1970�N1��1���̕b��
	u_int32		tick;		///< è���l
} TIMESTAMP;
#endif//_TIMESTAMP

/* [APT06-064] 2006.12.24 �����ݎ�ʏ�� */
/// PANEL_RUN_GLOBAL��nWriteType,nAddrIndexType�Ɏg�p
enum _WRITE_TYPE{
	WRITE_TYPE_NON = 0,		// 0:�������ݖ���

	xx,						// 1:�\��

	xxx,					// 2:�\��

	WRITE_TYPE_SYNC			// 3:WRITECMEM
};

///////////////////////////////////////////////////////////////////////////////
typedef void*(__stdcall *IPPINEWPARTSPROC)(void*);
#ifndef _OS9000
typedef void*(__stdcall *IPPIDELETEPARTSPROC)(void*);	///< Bugfix
#else //_OS9000
typedef void(__stdcall *IPPIDELETEPARTSPROC)(void*);
#endif //_OS9000
typedef BOOL(__stdcall *IPPIONCOMMANDPROC)(void*,int,void*,void*);
typedef BOOL(__stdcall *IPPIONREFRESHPROC)(void*,int,void*,void*);
typedef BOOL(__stdcall *IPPIONEVENTPROC)(void*,int,void*,void*);

//	���z�L�[�{�[�h�֐��Ăяo���^
typedef ULONG(__stdcall *VIRTUALKEYPROC)(HWND,HINSTANCE,WORD, RECT*);
//typedef ULONG(__stdcall *VIRTUALTKEYPROC)(HWND,HINSTANCE,WORD, RECT*,
//										_TCHAR *pszMin, _TCHAR *pszMax);
typedef ULONG(__stdcall *VIRTUALTKEYPROC)(HWND,HINSTANCE,WORD, RECT*,
										_TCHAR *pszMin, _TCHAR *pszMax,_TCHAR *pszVal,void *pPara);

typedef void(__stdcall *ESMMNGINITPROC)(HWND, HINSTANCE, void* );
typedef void(__stdcall *ESMMNGPROC)(HWND, HINSTANCE, void* );
typedef void(__stdcall *ESMMNGQUITPROC)();

typedef int(__stdcall *OEMHALPADONEVENTPROC)(void);
typedef int(__stdcall *OEMHALGETRESUMESTATEPROC)(void);
typedef int(__stdcall *OEMHALRESETRESUMESTATEPROC)(void);
//  �}�N�����s�֐��Ăяo��

typedef int(__stdcall *MACRORUNPROC)(void*,int,void*,int,void *);
//  �A���[���֐��Ăяo��

typedef void*(__stdcall *ALARMINITPROC)(void*,WORD,int *,int *,short);
typedef void(__stdcall *ALARMQUITPROC)(void*);
#ifdef FILETIME_VERSION
typedef void(__stdcall *ALARMCHECKPROC)(void*,FILETIME *,WORD,short);
#else
typedef void(__stdcall *ALARMCHECKPROC)(void*,time_t *,WORD,short);
#endif
typedef int(__stdcall *ALARMSAVEPROC)(void*,short nType);
typedef void(__stdcall *ALARMSETPROC)(void*,short,short);
typedef int(__stdcall *ALARMMSGPROC)(void*,WORD,WORD,TCHAR*);
typedef void(__stdcall *ALARMCLEARPROC)(void*,short);
//  �g�����h�֐��Ăяo��

typedef void*(__stdcall *TRENDINITPROC)(void*,int *,int);
typedef void(__stdcall *TRENDQUITPROC)(void*);
#ifdef FILETIME_VERSION
typedef void(__stdcall *TRENDCHECKPROC)(void*,FILETIME *);
#else
typedef void(__stdcall *TRENDCHECKPROC)(void*,TIMESTAMP *, int);
#endif
typedef void(__stdcall *TRENDSETPROC)(void*,short);
typedef int(__stdcall *TRENDACCESSPROC)(void*,short,short);
//  �f�[�^�u���b�N�֐��Ăяo��

typedef void*(__stdcall *DBLOCKINITPROC)(void*,int *);
typedef void(__stdcall *DBLOCKQUITPROC)(void*);
typedef void(__stdcall *DBLOCKCHECKPROC)(void*);
typedef void(__stdcall *DBLOCKSETPROC)(void*,short);
typedef int(__stdcall *DBLOCKACCESSPROC)(void*,short,short);
//  �܂��O���t�O���[�v�֐��Ăяo��[NSV640]
typedef BOOL(__stdcall *LGRAPHCMDPROC)(void*,short,void*,void*);

//  [NSV720]���샍�O�֐��Ăяo�� 2008.2.18
typedef void*(__stdcall *OPELOGINITPROC)(void*,int *,int);
typedef void(__stdcall *OPELOGCHECKPROC)(void*);
typedef void(__stdcall *OPELOGSETPROC)(void*,short);
typedef void(__stdcall *OPELOGQUITPROC)(void*);

#ifdef _WIN32_WCE
#define WS_MINIMIZE 0
#define WS_MAXIMIZE 0
#define WS_THICKFRAME 0
#endif

//	Windows ��ގ擾�}�N��
#ifdef WIN32
	#define IS_WIN32 TRUE
#else
	#define IS_WIN32 FALSE
#endif
#define IS_NT      IS_WIN32 && (BOOL)(GetVersion() < 0x80000000)
#define IS_WIN32S  IS_WIN32 && (BOOL)(!(IS_NT) && (LOBYTE(LOWORD(GetVersion()))<4))
#define IS_WIN95 (BOOL)(!(IS_NT) && !(IS_WIN32S)) && IS_WIN32



///	�o�^���j�^�p�\����

typedef struct _ENT_MON_HOST{
	char szHost[HOST_ID_LEN];			///<	�z�X�gID
	short nLen;							///<	�f�[�^��(2=short 4=long)
	short nPopupAttr;					///<	Popup��ʑ���(0:�ް�/1:�߯�߱���)
} ENT_MON_HOST, *PENT_MON_HOST;


///	���j�^�f�[�^�\����

typedef union _DATA10{
    char cData;                     ///<  char�^ 
    BYTE bData;                     ///<  byte(unsigned char)�^ 
    short sData;                    ///<  short�^

    WORD wData;                     ///<  WORD(unsigned short)�^

    long lData;                     ///<  long�^

    unsigned long ulData;           ///<  unsigned long�^

    float fData;                    ///<  float�^

} DATA10;

/// ���j�^�p�f�[�^�\����

typedef struct _RECV_MON{
	unsigned short nType : 6;			///<	���l�^�C�v

	unsigned short nValid : 1;			///<	��M�ς�
	unsigned short nXmit : 1;			///<	�������ݗv��

	unsigned short nSend: 1;			///<	�������ݑ��M�ς�
	unsigned short nSetReady : 1;		///<	[NSV6]����M�ް�����p�׸�

	unsigned short nLow : 1;			///<	[NSV700E] 2���[�h�A�h���X ���ʃ��[�h���Q�ƁB

	unsigned short nHigh : 1;			///<	[NSV700E] 2���[�h�A�h���X ��ʃ��[�h���Q�ƁB

	unsigned short xxx : 4;				///<	�\��

	PADDRESS_NUM paddressV;				///<	�����ݗp�f�o�C�X�A�h���X
    DATA10 dataRx;						///<	�ǂ݂����f�[�^
    DATA10 dataTx;						///<	�������݃f�[�^
} RECV_MON, *PRECV_MON;


///	INTAPANEL���\����(VLINKS�ڑ��p)
typedef struct _PANEL_INFO{
	char xxx[512];
}PANEL_INFO, *PPANEL_INFO;


///	��t�E������̓_�C�A���O�p�\����

typedef struct _PANEL_DATETIME{
	WORD wDate;							///<	0:���� 1:��t

	RECT rErea;							///<	�^�[�Q�b�g��`
	SYSTEMTIME stInput;					///<	��͎���
}PANEL_DATETIME, *PPANEL_DATETIME;


///	�p�X���[�h��̓_�C�A���O�p�f�[�^�\����

typedef struct _PANEL_PASSWORD_DATA{
	_TCHAR *pszPassword;				///<	�`�F�b�N����p�X���[�h

	WORD wInputNum;						///<	�p�X���[�h��͎��s��
	RECT rErea;							///<	���Y���i�G���A
}PANEL_PASSWORD_DATA, *PPANEL_PASSWORD_DATA;

///	���O�C�����p�f�[�^�\����[NSV660]
typedef struct _PANEL_LOGIN_DATA{
	short	nLoginOption;				///< ۸޲ݐݒ�L���i0:�Ȃ�/1:����j

	short	nLogoutTime;				///< ��ѱ�Ď��ԁi0-60���j

	short	nLogoutChangeScreen;		///< ۸ޱ�Ď���ʐؑ֗L���i0�F�Ȃ�/1:����j

	short	nLogoutChangeScreenNo;		///< ۸ޱ�Ď���ʐؑ֔ԍ�(0-3999)
	short	nLoginLevel;				///< ۸޲�����(0-5)
	TIMESTAMP tsLastEvent;				///< �Ō�ɑ��삵������
}PANEL_LOGIN_DATA, *PPANEL_LOGIN_DATA;

///	��ʑI���_�C�A���O�p
typedef struct _PANEL_COMMENTLIST{
#ifdef _UNICODE
	_TCHAR szPageList[PAGE_COMMENT_SIZE+10];
#else
	_TCHAR szPageList[(PAGE_COMMENT_SIZE+10)*2];
#endif
}PANEL_COMMENTLIST, *PPANEL_COMMENTLIST;
typedef struct _PANEL_PASGESEL_DATA{
	PPANEL_COMMENTLIST ppcList;				///<	�y�[�W���X�g������
	WORD wSelPage;							///<	�I���y�[�W
}PANEL_PASGESEL_DATA, *PPANEL_PASGESEL_DATA;


///	���b�Z�[�W�ʐM�p�f�[�^�\����

typedef struct _PANEL_VLK_MSG{
	BYTE bConnectCM[MAX_NETPC][MAX_CMID];	///<	CM�ڑ����

	ULONG ulSequence[MAX_NETPC][MAX_CMID];	///<	CM�ʐM�V�[�P���V����
	WORD wLocal[MAX_NETPC][MAX_CMID];		///<	�o�^�p���[�J���f�o�C�X��
	PRECV_MON prmVal[MAX_NETPC][MAX_CMID];	///<	��M�f�[�^�l�ۊ�
	char acRxTxCM[MAX_MESSAGE_COM];			///<	�ʐM�o�b�t�@
	ULONG ulRcvSize[MAX_NETPC][MAX_CMID];	///<	��M�T�C�Y
	HANDLE hRxTxCM;							///<	�ʐM�o�b�t�@�g�p�r��

	HANDLE hVal;							///<	��M�f�[�^�ۊǃo�b�t�@�g�p�r��

//	HANDLE hVal2;							///<	
#ifdef	_OS9000
	TIMESTAMP tsLastSend;					///<	���b�Z�[�W���M����
#else //_OS9000
	FILETIME ftLastSend;					///<	���b�Z�[�W���M����
#endif//_OS9000
}PANEL_VLK_MSG, *PPANEL_VLK_MSG;


///	DLL�����i���\����

typedef struct _PANEL_DLL_ACTINFO{
#ifdef _UNICODE
	_TCHAR szActName[DLLPARTS_NAME_MAX+1];	///<	���i��
#else
	_TCHAR szActName[(DLLPARTS_NAME_MAX+1)*2];	///<	���i��
#endif
	unsigned short nProcInit:1;				///<	1:����֐������

	unsigned short nProcQuit:1;				///<	1:�I���֐����{��

	unsigned short xxx:14;					///<	�\��

	
	XXXINITPROC procInit;					///<	����֐��|�C���^
	XXXQUITPROC procQuit;					///<	�I���֐��|�C���^
	XXXREFLESHPROC procReflesh;				///<	�`��֐��|�C���^
	XXXONEVENTPROC procOnEvent;				///<	on�C�x���g�֐��|�C���^
	XXXOFFEVENTPROC procOffEvent;			///<	off�C�x���g�֐��|�C���^
	XXXFLICKERONPROC procFlickerOn;			///<	�t���b�Jon�֐��|�C���^
	XXXFLICKEROFFPROC procFlickerOff;		///<	�t���b�Joff�֐��|�C���^
	XXXCONFIRMPROC procConfirm;				///<	�m�F�֐��|�C���^
	XXXLISTBARPROC procListBar;				///<	���X�g�o�[�\���֐��|�C���^
	XXXNEXTCELLPROC procNextCell;			///<	���Z���I���֐��|�C���^
	XXXTIMERPROC procTimer;					///<	�^�C�}���֐��|�C���^
	XXXENTRYPROC procEntry;					///<	���[�J���f�o�C�X�o�^�֐��|�C���^
	XXXDEFAULTPROC procDefault;				///<	���[�J���f�o�C�X�o�^�֐��|�C���^
	XXXSETDATAPROC procSetData;				///<	���[�J���f�o�C�X�o�^�֐��|�C���^
	XXXREFLESHBACKPROC procRefleshBack;		///<	�`��֐��|�C���^
	DWORD dwDataSize;						///<	�f�[�^�T�C�Y
}PANEL_DLL_ACTINFO, *PPANEL_DLL_ACTINFO;

///	DLL���\����

typedef struct _PANEL_DLL_INFO{
#ifdef _UNICODE
	_TCHAR szFile[DLL_NAME_MAX+1];				///<	DLL�t�@�C����

#else
	_TCHAR szFile[(DLL_NAME_MAX+1)*2];				///<	DLL�t�@�C����

#endif
	HINSTANCE hInstanceDll;						///<	�C���X�^���X�n���h��
	GETDLLINFOPROC procGetDllInfoproc;			///<	DLL���擾�֐�
	GETPARTSINFOPROC procGetPartsInfo;			///<	DLL�����i���擾�֐�
	POSTQUERYFUNCPROC procPostQueryFunc;		///<	���i�A�h���X�擾�֐�
	ULONG ulActNum;								///<	���i��
	PPANEL_DLL_ACTINFO ppdaAction;				///<	���i���ւ̍\����

}PANEL_DLL_INFO, *PPANEL_DLL_INFO;	

typedef struct _PANEL_PARTSDLL_INFO{
#ifdef _UNICODE
	_TCHAR szFile[DLL_NAME_MAX+1];				///<	DLL�t�@�C����

#else
	_TCHAR szFile[(DLL_NAME_MAX+1)*2];				///<	DLL�t�@�C����

#endif
	HINSTANCE hInstanceDll;						///<	�C���X�^���X�n���h��
#ifdef _UNICODE
	_TCHAR szIDString[MAX_PARTSDLL_NAME+1];		///<	DLL���ʎq

#else
	_TCHAR szIDString[(MAX_PARTSDLL_NAME+1)*2];		///<	DLL���ʎq

#endif
	IPPINEWPARTSPROC procIppiNewParts;
	IPPIDELETEPARTSPROC procIppiDeleteParts;
	IPPIONCOMMANDPROC procIppiOnCommand;
	IPPIONREFRESHPROC procIppiOnRefresh;
	IPPIONEVENTPROC procIppiOnEvent;
}PANEL_PARTSDLL_INFO, *PPANEL_PARTSDLL_INFO;

typedef struct _PANEL_PARTS_INFO{
	WORD wID;
    unsigned short wGroupIndex:8;               ///<  ���W�I�O���[�v�ԍ� 
    unsigned short zzz        :8;               ///<  �\��(0�Œ�)
    WORD wFlickerIndex;                         ///<  �t���b�J�ԍ� 
    unsigned short nPassword:5;                 ///<  �p�X���[�h�ԍ�
    unsigned short nSelected:1;                 ///<  1:�I��
    unsigned short nCursor:1;                   ///<  1:�J�[�\���\����(����)
    unsigned short nInput:1;                    ///<  1:��͒�(����)
    unsigned short nChanged:1;                  ///<  1:�ω��t���O(����)
    unsigned short nDisped:1;                   ///<  1:�\����(����)
    unsigned short nBlink:1;                    ///<  1:�t���b�JON
    unsigned short nTabled:1;                   ///<  1:�\�������i

    unsigned short nChangedBlink:1;             ///<  1:�t���b�J�ω�(����)
    unsigned short nChangedBar:1;               ///<  1:���X�g�o�[�ω�(����)
}PANEL_PARTS_INFO, *PPANEL_PARTS_INFO;

//	T.Sota	�ǉ�
typedef struct _PANEL_RSTFONT{
	HINSTANCE hInstanceDll;						///<	�C���X�^���X�n���h��
#ifdef _OS9000
	BOOL (__stdcall *IOEM_GetRasterFontName)(int i, LPSTR *pszFontName);
	BOOL (__stdcall *IOEM_GetRasterFontSize)(int i, LPSTR *pszFontName, int& XSize, int& YSize);
	BOOL (__stdcall *IOEM_GetRasterFontPatternSize)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize);
	BOOL (__stdcall *IOEM_GetRasterFontPattern)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint);
#else
	BOOL (_stdcall *IOEM_GetRasterFontName)(int i, LPSTR *pszFontName);
	BOOL (_stdcall *IOEM_GetRasterFontSize)(int i, LPSTR *pszFontName, int& XSize, int& YSize);
	BOOL (_stdcall *IOEM_GetRasterFontPatternSize)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize);
	BOOL (_stdcall *IOEM_GetRasterFontPattern)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint);
#endif /*OS9000*/
}PANEL_RSTFONT;
#define RSTFONT TEXT("o_rstfnt.dll")


/*KIMURA 2001/12/19 �x�N�g���f�[�^����������ɕێ����� start */
#define VECTNAMEMAX 43
#define VECTMAX 100
#define VECTMAXALLSIZE (100*1024)
#define VECTMAXONESIZE (20*1024)
/// VEC�t�@�C�����
typedef struct _VECTTABLE_FACTOR {
	char filenames[VECTNAMEMAX+1];	///<�t�@�C����

	int filesize;					///<�t�@�C���T�C�Y
	rect rBounds;					///<VEC�f�[�^�̊O�ڋ�`
	disp_item *pdata;				///<VEC�f�[�^�ւ̃|�C���^
} VECTTABLE_FACTOR;

/// VEC�t�@�C���e�[�u��
typedef struct _VECTTABLE {
	VECTTABLE_FACTOR vecdata[VECTMAX];	///<�f�[�^
	int allsize;					///<�S�t�@�C���T�C�Y
	int addidx;						///<�ǉ��p�C���f�b�N�X 0����99
	int delidx;						///<�폜�p�C���f�b�N�X 0����99
	int numentry;					///<�o�^�� 0-100
} VECTTABLE;
/*KIMURA 2001/12/19 �x�N�g���f�[�^����������ɕێ����� end */

/// [NSV6]���}�N���o�^�p���X�g

typedef struct _CYCLIC_LIST {
	int	nWinID;						///< ���}�N�����i�̃E�B���h�EID
	int	nCycleExecute;				///< =1 ���A=2 1����

	PPANEL_DATA ppdMacroData;		///< ���}�N�����i�̃|�C���^
} CYCLIC_LIST,*PCYCLIC_LIST;

// todo1 [NSV70] �R���e���c�@�\
typedef struct _CONTENTS_INFO {
	FILE*	fpContents;		//	�t�@�C���|�C���^
	WORD	wPageNo;		//	�y�[�W�ԍ�
}CONTENTS_INFO, *PCONTENTS_INFO;

typedef struct _CONTENTS_PARAMETER {
	CONTENTS_INFO	BaseContents;								//	�x�[�X��ʂ̃R���e���c�t�@�C���|�C���^���
	CONTENTS_INFO	PopupContents[MAX_OPEN_POPUP_NUM];		//	�|�b�v�A�b�v��ʂ̃R���e���c�t�@�C���|�C���^���
	CONTENTS_INFO	MasterContents[RECENT_OPEN_FILE_MAX_NUM];	//	�V�[�g�̃R���e���c�t�@�C���|�C���^���
}CONTENTS_PARAMETER, *PCONTENTS_PARAMETER;
//

#define LGRAPH_RUN
#include "LGraph.h"
#endif

#include "SetTime.h"
#include "run_global_win.h"
#include "run_window_win.h"

typedef struct _CM_LD_INFO{
	int nPC;
	int nCM;
	PRECV_MON prmVal;
	ULONG *pulCount;
	ULONG *pulSize;
	PENT_MON_HOST pemhLocal;
}CM_LD_INFO,*PCM_LD_INFO;
/*
typedef struct _IPPI_DRAW_PARTS {
	HWND hWnd;
	HINSTANCE hInst;
	RECT r;		///<(i)�ĕ`���`
	long lDispIndex;
} IPPI_DRAW_PARTS,*PIPPI_DRAW_PARTS;
*/

#include "run_dll.h"

#ifdef	_LINUX
#define DllImport
#define DllExport
#else //_OS9000
#define DllImport    __declspec( dllimport )
#define DllExport    __declspec( dllexport )
#endif //_OS9000

//	�֐��v���g�^�C�v

int PNLWMCreate(HWND hwnd, UINT message, WPARAM uParam, LPARAM lParam,PPANEL_RUN_WINDOW pprwGlobal);
void PNLChildWndProc (const WIN_MSG *message,void *user_data);
DllExport void WINAPI PNLFrameContinID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport void WINAPI PNLChildContinID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg);
DllExport void WINAPI PNLFrameContinStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr);
DllExport void WINAPI PNLChildContinStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr);
DllExport int WINAPI PNLFrameYesNoID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport int WINAPI PNLFrameYesNoID2(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport int WINAPI PNLChildYesNoID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg);
DllExport int WINAPI PNLFrameYesNoStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr);
DllExport int WINAPI PNLChildYesNoStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr);
DllExport int WINAPI PNLFrameMessageID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, 
										UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLChildMessageID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg, 
										UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLFrameMessageStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr, 
										UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLChildMessageStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr, 
										UINT uiStyle, UINT uiBeep);
void PNLDialogAbout(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadStringGlobal(PPANEL_RUN_GLOBAL pprgGlobal, 
											DWORD dwID, _TCHAR *pszStr);
DllExport int WINAPI PNLLoadStringWindow(PPANEL_RUN_WINDOW pprwGlobal, 
											DWORD dwID, _TCHAR *pszStr);
DllExport void WINAPI PNLSetCursorMode(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode);
DllExport void WINAPI PNLChangeCursorMode(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLSelectPage(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
									PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport void WINAPI PNLSetWindowStyle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLSetTitle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, 
											WORD wDo);
DllExport void WINAPI PNLChangeTitle(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLSetMenu(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo);
DllExport void WINAPI PNLChangeMenu(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLSetFullScreen(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, 
																WORD wDo);
DllExport void WINAPI PNLChangeFullScreen(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLLeftMouseDble(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport void WINAPI PNLCreateCommand(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLInputPassword(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, 
						WORD pszPassword, rect *psBounds, rect *prectFrame);
ATOM MyRegisterClass(CONST WNDCLASSW *lpwc);
DllExport void WINAPI PNLProjToGlobal(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport ULONG WINAPI PNLOpenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, 
										int nMode, int nPC, int nPlace);
DllExport void WINAPI PNLCloseVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport int WINAPI PNLReadVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport WORD WINAPI PNLGetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport WORD WINAPI PNLGetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport short WINAPI PNLGetIndex(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport short WINAPI PNLGetIndexDirect(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DLLExport int WINAPI PNLGetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen);
DLLExport int WINAPI PNLSetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen);
DLLExport short WINAPI PNLWriteLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset);
DLLExport short WINAPI PNLWriteTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset);
DLLExport short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset);
DLLExport short WINAPI PNLReadTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset);
DllExport long WINAPI PNLGetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport WORD WINAPI PNLGetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport void WINAPI PNLGetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								unsigned long ulSize, void *pData, int nPC);
DllExport WORD WINAPI PNLGetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport short WINAPI PNLGetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport long WINAPI PNLGetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport unsigned long WINAPI PNLGetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport float WINAPI PNLGetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport void WINAPI PNLGetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								long lLen, _TCHAR *pszData, int nPC);
DllExport void WINAPI PNLGetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								long lLen, char *pszData, int nPC);
DllExport int WINAPI PNLSetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int WINAPI PNLSetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int WINAPI PNLSetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lData, int nPC);
DllExport int WINAPI PNLSetSWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int WINAPI PNLSetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int WINAPI PNLSetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								unsigned long ulSize, void *pData, int nPC);
DllExport int WINAPI PNLSetCWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								WORD wData, int nPC);
DllExport int WINAPI PNLSetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								WORD wData, int nPC);
DllExport int WINAPI PNLSetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								short sData, int nPC);
DllExport int WINAPI PNLSetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								long lData, int nPC);
DllExport int WINAPI PNLSetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs,
								unsigned long ulData, int nPC);
DllExport int WINAPI PNLSetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								float fData, int nPC);
DllExport int WINAPI PNLSetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
							unsigned long ulLen, _TCHAR *pszData, int nPC);
DllExport int WINAPI PNLSetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
							unsigned long lLen, char *pszData, int nPC);
DllExport int WINAPI PNLReopenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nPlace);
DllExport int WINAPI PNLRetryConfirm(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, 
													ULONG rc, int nPlace);
DllExport int WINAPI PNLRetryConfirm2(PPANEL_RUN_GLOBAL pprgGlobal, 
							int nPC, ULONG rc, int nPlace, DWORD dwID);
DllExport void WINAPI PNLGetOpenProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, 
													_TCHAR *ptcProj);
DllExport void WINAPI PNLDebug(void);
DllExport int WINAPI PNLCloseProjConfirm(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport void WINAPI PNLReleaseProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLGetAndResetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrsm, int nPC);
DllExport int WINAPI PNLReverseCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrsm, int nPC);
DllExport ULONG WINAPI  PNLGetVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport void WINAPI PNLReleaseVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport void WINAPI PNLCommTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLUserTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport unsigned long WINAPI PNLTimeMinus(TIMESTAMP *ptsOne1, TIMESTAMP *ptsOne2);

DllExport int WINAPI PNLVLA_SendMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG ulCg, 
		ULONG ulFunc, ULONG ulSeq, ULONG ulSize, PCHAR pcData,
		ULONG ulTime, HANDLE hVlk, int nPlace, int nPC, ULONG ulCmdNum);
DllExport int WINAPI PNLVLA_RecvMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG *pulRet, 
		ULONG *pulSeq, ULONG *pulSize, PCHAR pcData, ULONG ulTime, 
		HANDLE hVlk, int nPlace, int nPC);
DllExport int WINAPI PNLEntmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLDisentmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLConnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLDisconnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLStartMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC,int nMode);
DllExport int WINAPI PNLStopMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport void WINAPI PNLFrameContinIDUlong(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, ULONG ulCode);
DllExport int WINAPI PNLRetryConfirmMes(PPANEL_RUN_WINDOW pprwGlobal, 
								int nPC, int nCM, ULONG rc, int nPlace);
DllExport int WINAPI PNLRetryConfirmMes2(PPANEL_RUN_WINDOW pprwGlobal, 
						int nPC, int nCM, ULONG rc, int nPlace, DWORD dwID);
DllExport void WINAPI PNLMessTimerProc(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,short nType);
DllExport int WINAPI PNLRequestMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLReceiveMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, 
								rect *prBounds, rect *prectFrame);
DllExport int WINAPI PNLTenKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType,
		rect *prBounds, rect *prectFrame, _TCHAR *pszUpper, _TCHAR *pszLower);
DllExport void WINAPI PNLSplitProjectPath( LPTSTR prjpath, LPTSTR prjname, LPCTSTR fpath );
DllExport void WINAPI PNLSplitProjectPath( LPSTR prjpath, LPSTR prjname, LPSTR fpath );

DllExport int WINAPI PNLKeyDown(HWND hWnd, WPARAM uParam, LPARAM lParam, 
											PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLChar(HWND hWnd, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam,
											PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLStringEnter(PPANEL_RUN_WINDOW pprwGlobal, int nMode);
DllExport void WINAPI PNLHotkey(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulHotkey);
DllExport void WINAPI PNLDispInputString(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short nStatus);
DllExport void WINAPI PNLSetInputMode(PPANEL_RUN_WINDOW pprwGlobal);
// Y.Tsuji 95�Ή� >>
#ifdef _UNICODE
DllExport void WINAPI PNLInputString(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey);
#else
DllExport void WINAPI PNLInputString(PPANEL_RUN_WINDOW pprwGlobal, WORD tcKey);
#endif
// << Y.Tsuji 95�Ή�

/// APT02-007(2) PNLPageEnd�Ƀp�����[�^��ǉ�����(�ʐM�ݒ�̈���L��) 
DllExport void WINAPI PNLPageEnd(PPANEL_RUN_WINDOW pprwGlobal, long lStopMon);
DllExport void WINAPI PNLFrameEnd(PPANEL_RUN_WINDOW pprwGlobal);
void WINAPI PNLCommEnd(PPANEL_RUN_WINDOW pprwGlobal);
//DllExport int WINAPI PNLPageStart(PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLPageStart(PPANEL_RUN_WINDOW pprwGlobal,BOOL bProjFirst);
DllExport int WINAPI PNLFrameStart(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLFrameContinIDUlong2(PPANEL_RUN_GLOBAL pprgGlobal, 
									ULONG dwMsg, ULONG ulCode, ULONG ulCOde2);
DllExport WORD WINAPI PNLIsNumValid(PNUM_NUM pnumV);
DllExport short WINAPI PNLGetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, 
													WORD wNum, WORD *pwData);
DllExport short WINAPI PNLGetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, 
													WORD wNum, long *plData);
DllExport short WINAPI PNLGetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, 
													WORD wNum, float *pfData);
DllExport WORD WINAPI PNLIsNumValid(PNUM_NUM_RUN pnumrV);
DllExport WORD WINAPI PNLIsNumDisp(PNUM_NUM_RUN pnumrV);
DllExport short WINAPI PNLIsNumData(PNUM_NUM pnumV, void *pvData);
DllExport short WINAPI PNLIsNumrData(PNUM_NUM_RUN pnumrV, void *pvData);
DllExport short WINAPI PNLSetNumData(PADDRESS_NUM paddressV, PNUM_NUM_RUN pnumrV, 
							PPANEL_RUN_WINDOW pprwGlobal, WORD wType);
DllExport int WINAPI PNLSetDataAllPage(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLSetDataAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLSetData(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal,
							PPANEL_RUN_WINDOW pprwGlobal,rect *prectFrame);
DllExport void WINAPI PNLDispAllPage(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, int nType, 
												RECT *prectClip);
DllExport void WINAPI PNLDispAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nType);
DllExport void WINAPI PNLSetCaption(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode);
DllExport void WINAPI PNLChangeCaptionMode(HWND hWnd, UINT message, WPARAM uParam, 
								LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLDispBak(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, 
							PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame);
DllExport void WINAPI PNLSetPanelTest(PPANEL_RUN_GLOBAL pprgGlobal, 
											PPANEL_RUN_WINDOW pprwGlobal);
DllExport long WINAPI PNLDisp(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_GLOBAL pprgGlobal, int nType, 
			rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int lDispIndex);
DllExport int WINAPI PNLLoadUserDll(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLReleaseUserDll(ULONG *pulDllNum, PPANEL_DLL_INFO *pppdiDll);
DllExport void WINAPI PNLOffsetRect(rect *Org, rect *Dest, rect *Frame);
DllExport void WINAPI PNLUserDllErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, 
						_TCHAR *ptcName, _TCHAR *pszFunc, short sErr);
DllExport void WINAPI PNLFrameContinIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, _TCHAR *ptcStr);
void *PNLQueryProc(WORD *wType, WORD *wNum);
void *PNLSetUserFuncProc(HINSTANCE hInstanceDll, _TCHAR *pszActName, 
														_TCHAR *pszAct);
DllExport void WINAPI PNLFrameContinIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, _TCHAR *ptcStr);
DllExport void WINAPI PNLUserDllParts(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
		WORD wType, rect *prectFrame, PPANEL_DATA ppdTable, 
		WORD wCellX, WORD wCellY, TIMESTAMP *pftNow);
DllExport void WINAPI PNLUserDllPartsInit(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLUserDllPartsQuit(PPANEL_RUN_WINDOW pprwGlobal);
DllExport short WINAPI PNLUserPartsInit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			_TCHAR *pszDll, rect *prectFrame, PPANEL_DATA ppdTable,
			WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
DllExport short WINAPI PNLUserPartsQuit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable,
			WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
DllExport void WINAPI PNLFrameContinIDTchar2(PPANEL_RUN_GLOBAL pprgGlobal, 
							ULONG dwMsg, _TCHAR *ptcStr1, _TCHAR *ptcStr2);
DllExport void WINAPI PNLUserDllActErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, 
				_TCHAR *ptcName, _TCHAR *ptcAct, short sErr);
DllExport void WINAPI PNLUserDllActErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, 
			PPANEL_DLL_INFO ppdiDll, char *pcLib, _TCHAR *pszFunc, short sErr);
DllExport int WINAPI PNLMouseLeft(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
						PPANEL_RUN_WINDOW pprwGlobal, WORD wType);
DllExport void WINAPI PNLAdrCopy2NumDefault(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,
														WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLAdrCopy2NumDefaultLocal(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,
														WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLAdrCopy2NumDefaultTagDevice(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,
														WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLSetDataAllPageDefault(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,
											PPANEL_RUN_WINDOW pprwGlobal);
void WINAPI PNLRecalcLocalDev(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLSetDataDefault(HWND hWnd, PPANEL_DATA ppdOrg, 
							PPANEL_RUN_GLOBAL pprgGlobal,
							PPANEL_RUN_WINDOW pprwGlobal,
							short nDataValid);
DllExport short WINAPI PNLChangeEventCode(WORD wInternal);
DllExport int WINAPI PNLWriteAddress(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, 
												ULONG ulData, WORD wNum);
DllExport int WINAPI PNLWriteTag(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, 
												ULONG ulData, WORD wNum, int nDataType );
DllExport void WINAPI PNLCommandLine(PPANEL_RUN_GLOBAL prgGlobal, LPTSTR pszCmd);
DllExport long WINAPI PNLGetPanelScreenComment(_TCHAR *pszPath, short nNumber, _TCHAR *comment);
DllExport void WINAPI PNLLoadList(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLLoadUserList(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadString(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserString(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadTime(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserTime(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadDate(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserDate(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLGenRect2Rect(rect *Org, RECT *Dest);
DllExport void WINAPI PNLSetDlgPos(HWND hwnd, RECT *prTg);
DllExport int WINAPI PNLFrameYesNoIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, 
												ULONG dwMsg, _TCHAR *ptcStr);
DllExport double WINAPI  PNLIsNumrDouble(PNUM_NUM_RUN pnumrV);
DllExport double WINAPI PNLIsNumDouble(PNUM_NUM pnumV);
DllExport int WINAPI PNLIsNumrSet(PNUM_NUM_RUN pnumrV);
DllExport int WINAPI PNLWriteAddressNum(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, 
												PNUM_NUM pnumV, WORD wNum);
DllExport int WINAPI PNLWriteAddressNumTag(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, 
												PNUM_NUM pnumV, WORD wNum, int nDataType );
DllExport int WINAPI PNLNumNumberFromString( PPANEL_DATA ppdOrg,	_TCHAR *pszStringInp, 
							PPANEL_UNIT ppuUnit, PNUM_NUM numInp);
DllExport int WINAPI PNLNumStringFromNumber(int nSelect,	PPANEL_DATA ppdOrg,	
		_TCHAR *pszStringDisp, PPANEL_UNIT ppuUnit, PNUM_NUM_RUN pnnrThis);
DllExport int WINAPI PNLGetFileText(void *pvBuf, _TCHAR *ptcPath, _TCHAR *ptcTextFile, 
					WORD wPage, WORD wLines, WORD wLength, WORD wType);
DllExport void WINAPI PNLRect2GenRect(RECT *Org, rect *Dest);
DllExport void WINAPI PNLPaswordDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam,
						PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID);
DllExport int WINAPI PNLInputTime(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType,
				SYSTEMTIME *stNew, rect *prBounds, rect *prectFrame);
DllExport void WINAPI PNLPasswordKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType,
								RECT *prErea, DWORD dwID);
DllExport void WINAPI PNLSetHistory(PPANEL_RUN_WINDOW pprwGlobal, WORD wNewPage);
DllExport int WINAPI PNLGetLastHistory(PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLGetNextHistory(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLGetLimitText(PPANEL_RUN_GLOBAL pprgGlobal, WORD nMode, 
			PPANEL_DATA ppdOrg, WORD nAdrType, WORD nNumType, WORD nSign, 
			WORD nCardinal, _TCHAR *pszStr);
DllExport void WINAPI PNLContinID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg);
DllExport int WINAPI PNLMessageID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg,
										UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLMessageStr(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, 
							_TCHAR *pszStr, UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLCheckInputTime(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, 
											_TCHAR *pszStr);
DllExport int WINAPI PNLCheckInputDate(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, 
											_TCHAR *pszStr);
DllExport short WINAPI PNLLoadUserDef(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, 
																int nMode);
DllExport void WINAPI PNLUserDllPartsQuitTimer(PPANEL_RUN_WINDOW pprwGlobal, TIMESTAMP *pftNow);
DllExport void WINAPI PNLRadioAllCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
									PPANEL_DATA ppdOrg, WORD nRadio);
DllExport void WINAPI PNLBlinkDeviceCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, TIMESTAMP *pftNow);
DllExport short WINAPI PNLUserPartsFlickerOnOff(PPANEL_RUN_WINDOW pprwGlobal, 
			PPANEL_DATA ppdOrg,
			char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable, 
			WORD wCellX, WORD wCellY, WORD wMode, void *pvGenifa,int nMessageType,void *lParam);
DllExport void WINAPI PNLDrawSetCursor(PPANEL_RUN_WINDOW pprwGlobal, HWND hWnd, 
									PPANEL_DATA ppdOrg, WORD nMode);
DllExport int WINAPI PNLMouseRight(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
						PPANEL_RUN_WINDOW pprwGlobal, WORD wType);
DllExport void WINAPI PNLCursorKeyDown(ULONG ulKey, PPANEL_RUN_WINDOW pprwGlobal, int nType);
DllExport WORD WINAPI PNLGetFramePage(PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, short nUpdate);
DllExport int WINAPI PNLQueryFramePageInputAll(PPANEL_RUN_WINDOW pprwGlobal, 
											PPANEL_DATA ppdOrg, int nMode);
DllExport void WINAPI PNLChangeWaitFramePageAll(PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLUserNextCell(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			WORD *pwNewCellX, WORD *pwNewCellY,int nMessageType, void *lPrame);
DllExport void WINAPI PNLCursorDisp(PPANEL_RUN_WINDOW pprwGlobal);
int WINAPI PNLSearchInputPos(PPANEL_RUN_WINDOW pprwGlobal,short nType);
DllExport int PNLSetFirstFocus( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, WORD wID );
DllExport int WINAPI PNLLoadCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM);
DllExport void WINAPI PNLCloseCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM);
DllExport int WINAPI PNLDispUserListBar(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			short nRow, short nOldRow, 
			void *pvGenifa, WORD wDrawType,int nMessageType, void *lPrame);
DllExport int WINAPI PNLDebugWindow(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLDebugWindowText(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString);
DllExport int WINAPI PNLDebugWindowTextTime(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString);
DllExport int WINAPI PNLDebugWindowTextID(PPANEL_RUN_GLOBAL pprgGlobal, int nMode, int iRet, 
	_TCHAR *pszProc, char *pcLib, SYSTEMTIME *pstNow, SYSTEMTIME *pstOld,
	ULONG ulSequence);
DllExport int WINAPI PNLTraceSetting(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLTraceStart(PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport int WINAPI PNLSetLocalDeviceAll(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, 
				PRECV_MON prmVal, ULONG *pulSize, PENT_MON_HOST pemhLocal,int nMode);
DllExport short WINAPI PNLSetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, 
							PADDRESS_NUM paddressV, WORD wNum, WORD *pwData);
DllExport short WINAPI PNLSetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM,
							PADDRESS_NUM paddressV, WORD wNum, long *plData);
DllExport short WINAPI PNLSetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM,
							PADDRESS_NUM paddressV, WORD wNum, float *pfData);
DllExport int WINAPI PNLReadSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, 
									int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLReadReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
		PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLReadReceiveOnly(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
		PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, 
									int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
		PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteSendMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC, 
											PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg);
/// 2002.12.05 add by S.Nakata
DllExport int WINAPI PNLMemWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLReadReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,
											PPANEL_VLK_MSG ppvmMsg,void *pVal,int nRecvLen);
DllExport void WINAPI PNLSetWindowTitle(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLDispClip(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, 
							PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame);
DllExport int WINAPI PNLSetListSelString(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DATA ppdOrg, 
			ULONG ulSelNum);
DllExport BOOL WINAPI  PNLSetWindowOrgEx(HDC hdc, int x, int y, LPPOINT lppt);
DllExport void WINAPI PNLSetSign(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey);
DllExport int WINAPI PNLCheckPriod(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLDispAllPageRect(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
				AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prFrameRect,long lDispIndex);
DllExport void WINAPI PNLReadAndDraw(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLGetAgs(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLReleaseAgs(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLAdr2Local(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal, int nDataType );
DllExport void WINAPI PNLAdr2LocalEx(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset, int nDataType );			///< 00.7.1 �ǉ�
DllExport void WINAPI PNLAdr2LocalAddress(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal);
DllExport void WINAPI PNLAdr2LocalAddressEx(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset);			///< 00.7.1 �ǉ�
DllExport void WINAPI PNLAdr2TagDevice(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset);			///< 00.7.1 �ǉ�

DllExport int WINAPI PNLLoadPartsDll( PPANEL_RUN_GLOBAL pprgGlobal, int nPlace );
DllExport int WINAPI PNLReceiveMonSmem(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLReadReceiveSmem(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
					PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
//void WINAPI PNLPartsInit( PPANEL_RUN_WINDOW pprwGlobal );
int WINAPI PNLPartsInit( PPANEL_RUN_WINDOW pprwGlobal );
void WINAPI PNLPartsQuit( PPANEL_RUN_WINDOW pprwGlobal );
long WINAPI PNLLoadScreenData( PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszPath, short nNumber,
						PAGE_FILE_HEAD **ppPageHead, PANEL_DATA ***pppPanelData, int nMode,int nOnlyHead);

short WINAPI PNLEvent(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, 
			int nType, point *ptMouse, WORD wKey, rect *prectFrame, 
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
// 2000.3.28 �ǉ�
short WINAPI PNLEventFrame(HWND hWnd, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
short WINAPI PNLEventTable(HWND hWnd, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
//
int WINAPI PNLDispSetCaption(PPANEL_RUN_GLOBAL pprgGlobal, 
				PADDRESS_NUM padnumData,  _TCHAR *pszBuf, int szAddString); // �A�h���X������̃T�C�Y�����ǉ� 2008.01.28 kajikawa
int WINAPI PNLEventUser(HWND hWnd, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY);
int WINAPI PNLDispUserReflesh(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType, void *lPrame);
int WINAPI PNLDispUserOnEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLDispUserOffEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLDispUserConfirm(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLInitDatalog(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLEndDatalog(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLAddDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType,short nPara0,short nPara1,short nPara2,short nPara3);
int WINAPI PNLSaveDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType);
void WINAPI PNLSaveAlarmData(PPANEL_RUN_GLOBAL pprgGlobal,void *pAlarmData);
int WINAPI PNLLoadAlarm(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLRleaseAlarm(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLAlarmDeviceCheck(PPANEL_RUN_WINDOW pprwGlobal,TIMESTAMP *fTime);
void WINAPI PNLResetLocalIndexFlag(void);
int WINAPI PNLGetLocalIndexFlag(void);
int WINAPI PNLDispUserEntry(PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*,
																PPANEL_DATA,WORD,WORD,PANEL_USER_DLL*);
int WINAPI PNLDispUserDefault(PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*,
																PPANEL_DATA,WORD,WORD,PANEL_USER_DLL*);
long WINAPI PNLLoadMasterData( PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszPath, short nNumber, PAGE_FILE_HEAD **ppPageHead, PANEL_DATA ***pppPanelData,int nMode);
void WINAPI PNLSetDataAllPageDefaultReset(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
int WINAPI PNLDispUserSetData(PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*,
																PPANEL_DATA,WORD,WORD,int nMessageType, void *lPrame);
void PNLDoCyclicPageMacro(void *param);
void PNLDoCyclicProjectMacro(void *param);
void PNLDoTimeEventProjectMacro(void *param);
long PNLDoPartsOperation(PPANEL_DATA *pppdPage,short nType,short nID,PPANEL_RUN_WINDOW pprwGlobal,void *pPara1,void *pPara2);
int WINAPI PNLGetAndResetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);

// T.Sota ����Ēǉ�
void WINAPI PNLChangePageEvent( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, int nType,
									rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY );
void WINAPI	PNLChangePage( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *ppnlData, int nMaxParts, int nType );
int WINAPI PNLDispUserRefleshBack(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType,void *lParam);

// 2000.2.25 �g�����b�Z�[�W�֐��ǉ�
int WINAPI PNLMessageBox(HWND hwnd,HINSTANCE hInst,_TCHAR *pszMessage,_TCHAR *pszTitle,UINT uiStyle,short nButtonType);

// 2003.06.05 ��֐����������ߐ錾�ǉ�
void PNLClearAllWinSelectFlag(PPANEL_RUN_GLOBAL pprgGlobal,HWND hWnd);

short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, int nDataType );
short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType, bool nForcedCheck );

/*****************************************************************************/
/* �n�m�n�e�e�{�^��(PB)                                                      */
/*****************************************************************************/
void* PB_IPPINewParts(void* pHandle);
void PB_IPPIDeleteParts(void* pHandle);
BOOL PB_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PB_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PB_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �v�n�q�c�{�^��(PBW)                                                       */
/*****************************************************************************/
void* PBW_IPPINewParts(void* pHandle);
void PBW_IPPIDeleteParts(void* pHandle);
BOOL PBW_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBW_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBW_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �R�}���h�{�^��(PBC)                                                       */
/*****************************************************************************/
void* PBC_IPPINewParts(void* pHandle);
void PBC_IPPIDeleteParts(void* pHandle);
BOOL PBC_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBC_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBC_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �a���������v(PL)                                                          */
/*****************************************************************************/
void* PL_IPPINewParts(void* pHandle);
void PL_IPPIDeleteParts(void* pHandle);
BOOL PL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �v�n�q�c�����v(PLW)                                                       */
/*****************************************************************************/
void* PLW_IPPINewParts(void* pHandle);
void PLW_IPPIDeleteParts(void* pHandle);
BOOL PLW_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PLW_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PLW_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���l�\�������(NUM)                                                       */
/*****************************************************************************/
void* NUM_IPPINewParts(void* pHandle);
void NUM_IPPIDeleteParts(void* pHandle);
BOOL NUM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL NUM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL NUM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ������\�������(STR)                                                     */
/*****************************************************************************/
void* STR_IPPINewParts(void* pHandle);
void STR_IPPIDeleteParts(void* pHandle);
BOOL STR_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL STR_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL STR_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���x���\��(LBL)                                                           */
/*****************************************************************************/
void* LBL_IPPINewParts(void* pHandle);
void LBL_IPPIDeleteParts(void* pHandle);
BOOL LBL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LBL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LBL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���X�g�\��(LST)                                                           */
/*****************************************************************************/
void* LST_IPPINewParts(void* pHandle);
void LST_IPPIDeleteParts(void* pHandle);
BOOL LST_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LST_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LST_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���x���\��(LEV)                                                           */
/*****************************************************************************/
void* LEV_IPPINewParts(void* pHandle);
void LEV_IPPIDeleteParts(void* pHandle);
BOOL LEV_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LEV_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LEV_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �r�b�g�}�b�v�\��(BMP)                                                     */
/*****************************************************************************/
void* BMP_IPPINewParts(void* pHandle);
void BMP_IPPIDeleteParts(void* pHandle);
BOOL BMP_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL BMP_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL BMP_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �A���[���\��(ALM)                                                         */
/*****************************************************************************/
void* ALM_IPPINewParts(void* pHandle);
void ALM_IPPIDeleteParts(void* pHandle);
BOOL ALM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �A���[���T�}��(ALS)                                                       */
/*****************************************************************************/
void* ALS_IPPINewParts(void* pHandle);
void ALS_IPPIDeleteParts(void* pHandle);
BOOL ALS_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALS_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALS_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ��t�\��(DAT)                                                             */
/*****************************************************************************/
void* DAT_IPPINewParts(void* pHandle);
void DAT_IPPIDeleteParts(void* pHandle);
BOOL DAT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DAT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DAT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���ԕ\��(TIM)                                                             */
/*****************************************************************************/
void* TIM_IPPINewParts(void* pHandle);
void TIM_IPPIDeleteParts(void* pHandle);
BOOL TIM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TIM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TIM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);


/* �ȉ�Ver3 */

/*****************************************************************************/
/* �A���[������(ALH)                                                         */
/*****************************************************************************/
void* ALH_IPPINewParts(void* pHandle);
void ALH_IPPIDeleteParts(void* pHandle);
BOOL ALH_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALH_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALH_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �A�i���O���[�^(ANA)                                                       */
/*****************************************************************************/
void* ANA_IPPINewParts(void* pHandle);
void ANA_IPPIDeleteParts(void* pHandle);
BOOL ANA_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ANA_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ANA_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �܂��O���t(LIG)                                                         */
/*****************************************************************************/
void* LIG_IPPINewParts(void* pHandle);
void LIG_IPPIDeleteParts(void* pHandle);
BOOL LIG_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LIG_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LIG_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �T�����[�^���r�v(SUM)                                              */
/*****************************************************************************/
void* SUM_IPPINewParts(void* pHandle);
void SUM_IPPIDeleteParts(void* pHandle);
BOOL SUM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL SUM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL SUM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ���엚��(HST)                                                             */
/*****************************************************************************/
void* HST_IPPINewParts(void* pHandle);
void HST_IPPIDeleteParts(void* pHandle);
BOOL HST_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL HST_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL HST_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�[�^���O�\��(DTL)                                                       */
/*****************************************************************************/
void* DTL_IPPINewParts(void* pHandle);
void DTL_IPPIDeleteParts(void* pHandle);
BOOL DTL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DTL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DTL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�[�^�u���b�N�e�[�u��                                                    */
/*****************************************************************************/
void* DBT_IPPINewParts(void* pHandle);
void DBT_IPPIDeleteParts(void* pHandle);
BOOL DBT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�[�^�u���b�N�t�B�[���h                                                  */
/*****************************************************************************/
void* DBF_IPPINewParts(void* pHandle);
void DBF_IPPIDeleteParts(void* pHandle);
BOOL DBF_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBF_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBF_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�[�^�u���b�N�R�}���h                                                    */
/*****************************************************************************/
void* DBC_IPPINewParts(void* pHandle);
void DBC_IPPIDeleteParts(void* pHandle);
BOOL DBC_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBC_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBC_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�[�^�u���b�N�I��                                                        */
/*****************************************************************************/
void* DBS_IPPINewParts(void* pHandle);
void DBS_IPPIDeleteParts(void* pHandle);
BOOL DBS_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBS_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBS_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �r�f�I�\�� (Ver2.0�Œǉ�)                                                 */
/*****************************************************************************/
void* VDO_IPPINewParts(void* pHandle);
void VDO_IPPIDeleteParts(void* pHandle);
BOOL VDO_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL VDO_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL VDO_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �f�o�C�X���C�u�������i (Ver3.0�Œǉ�)                                     */
/*****************************************************************************/
void* DEV_IPPINewParts(void* pHandle);
void DEV_IPPIDeleteParts(void* pHandle);
BOOL DEV_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DEV_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DEV_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �e���|������͕��i (Ver6.0�Œǉ�)                                         */
/*****************************************************************************/
void* TMP_IPPINewParts(void* pHandle);
void TMP_IPPIDeleteParts(void* pHandle);
BOOL TMP_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TMP_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TMP_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �A����`�敔�i (Ver6.3�Œǉ�)                                             */
/*****************************************************************************/
void* LDR_IPPINewParts(void* pHandle);
void LDR_IPPIDeleteParts(void* pHandle);
BOOL LDR_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LDR_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LDR_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �}���`�t�@���N�V�������i (Ver7.0�Œǉ�)                                             */
/*****************************************************************************/
void* MBL_IPPINewParts(void* pHandle);
void MBL_IPPIDeleteParts(void* pHandle);
BOOL MBL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL MBL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL MBL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �R���e���c���i(CNT)                                                          */
/*****************************************************************************/
void* CNT_IPPINewParts(void* pHandle);
void CNT_IPPIDeleteParts(void* pHandle);
BOOL CNT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL CNT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL CNT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* �}�N�����s�֐��Ăяo��                                                    */
/*****************************************************************************/
int RunMacro(void*,int,void*,int,void *);

/*****************************************************************************/
/*  �A���[���֐��Ăяo��													 */
/*****************************************************************************/
void *AlmInit(void*,WORD,int *,int *, short);
void  AlmQuit(void*);
#ifdef FILETIME_VERSION
void  AlmCheck(void*,FILETIME *,WORD,short);
#else
void  AlmCheck(void*,time_t *,WORD,short);
#endif
int   AlmSave(void*,short nType);
void  AlmSetAddress(void*,short,short);
int   AlmGetMessage(void*,WORD,WORD,TCHAR*);
void  AlmClear(void*,short);

/*****************************************************************************/
/*  �g�����h�֐��Ăяo��													 */
/*****************************************************************************/
void *TrendInit(void*,int *, int);
void  TrendQuit(void*);
#ifdef FILETIME_VERSION
void  TrendCheck(void*,FILETIME *);
#else
void  TrendCheck(void *pHandle,TIMESTAMP *fTime, int nType);
#endif
void  TrendSetAddress(void*,short);
int   TrendDataAccess(void*,short,short);

/*****************************************************************************/
/*  �f�[�^�u���b�N�֐��Ăяo��												 */
/*****************************************************************************/
void *DBlockInit(void*,int *);
void  DBlockQuit(void*);
void  DBlockCheck(void*);
void  DBlockSetAddress(void*,short);
int   DBlockAccess(void*,short,short);

/*****************************************************************************/
/*  �܂��O���t�O���[�v�֘A�֐��Ăяo��												 */
/*****************************************************************************/
BOOL LGraphCmd( void*, short, void*, void* );

/*****************************************************************************/
/*  [NSV720]�g�����h�֐��Ăяo�� 2008.2.18											 */
/*****************************************************************************/
void *OpelogInit(void*,int *, int);
void  OpelogCheck(void*);
void  OpelogSetAddress(void*,short);
void  OpelogQuit(void*);
void *OpelogInitForRun(void*,int *, int);
void  OpelogCheckForRun(void*);
void  OpelogSetAddressForRun(void*,short);
void  OpelogQuitForRun(void*);

/*****************************************************************************/
/*	OMRON��p�ʐM���J�o�[����												 */
/*****************************************************************************/
//	00/08/02 add by Jiang(S) 2002.01.15 mod by S.Nakata ���Ұ���`�ԈႢ

int WINAPI PNLRetryConfirmOM(char*,short);						
//	00/08/02 add by Jiang(E)

/*****************************************************************************/
/*	NS-Designer�ƃA�h���X�\�������킹�鏈��		2000.11.01					 */
/*****************************************************************************/
short PNLHostNoToNameOM( TCHAR * );

#endif 											///<	#ifdef _PNLRUN_INC

// 00/08/08 add by Naka (S)
/*****************************************************************************/
/*	FGW�Ƃ̓�����Ƃ邽�߂̊֐���` 					 					*/
/*****************************************************************************/
// @@@@@@@@@@@@@@ �ŏI�����[�X���ɏC���K�v�I�I�I�I

#define IDOL_PANEL_NO		4001	///< �N������ʔԍ�

#define IDOL_RUN_FLAG		1		///< �N������ʕ\�����t���O
#define ERR_RUN_FLAG		2		///< �G���[�_�C�A���O�\�����t���O
#define SYS_RUN_FLAG		3		///< �V�X�e�����j���[�\�����t���O
#define TEN_RUN_FLAG		4		///< �]������ʕ\�����t���O
#define RUN_RUN_FLAG		0		///< �ʏ��ʕ\�����t���O
#define MAC_ERR_RUN_FLAG	0x80	///< 00/11/10 �}�N���G���[�_�C�A���O�\�����t���O
#define MAC_RUN_FLAG	    0x40	///< 2001/01/10 �}�N�����s���t���O

#define NO_TENSO_FLAG 		0		///< �]�������{��

#define DOWNLOAD_FLAG 		1		///< �_�E�����[�h��
#define UPLOAD_FLAG 		2		///< �A�b�v���[�h��
#define TENSO_IDOL_FLAG 	3		///< �A�C�h�����O���i�������j

#define TENSO_FINISH_FLAG 	4		///< �]��������
// 00/08/22 add by naka (S)
#define APT_RESET_FLAG 		5		///< �ċN��

// 00/08/22 add by naka (E)

SHORT StartRunInit( HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal );
SHORT StartRunCheck( PPANEL_RUN_GLOBAL pprgGlobal );
// 00/08/08 add by Naka (E)
// 00/08/09 add by Naka (S)
LPARAM SystemMenuPageCheck( PPANEL_RUN_GLOBAL pprgGlobal,LPARAM lParam );
short IPSSGetPanelStatus( void *pHandle );
// 00/08/09 add by Naka (E)
// 00/08/15 add (S)
short  	ForOmronRunInitProcs (PPANEL_RUN_GLOBAL pprgGlobal);
// 00/08/31 mod by naka(S)
VOID ForOmronRunInitWait (PPANEL_RUN_GLOBAL pprgGlobal);
//VOID 	ForOmronRunInitWait (void);
// 00/08/31 mod by naka(E)
int		ForOmronSystemCheck(short nmode, PPANEL_RUN_GLOBAL pprgGlobal);
int		ForOmronTensoCheck(PPANEL_RUN_GLOBAL pprgGlobal);
// 00/10/19 s.nakamura 
int	CheckScreenSaver(PPANEL_RUN_GLOBAL pprgGlobal);
BOOL GetStat_fOnOffBright(void);
WORD GetVal_wBrightMode(void);

// 00/08/15 add (E)

/* 00.12.08 ��������߲�čŏ��߸�ْl */
//====================================================
// [NSV3 Porting] increased the area for two point touch detection
//====================================================
#ifndef _LINUX
#define NS12_TOUCH_PIC 21
#else  /* _LINUX */
#define NS12_TOUCH_PIC 40	
#endif /* _LINUX */

BOOL PNLClearSelectSysMenu( int  	nDialogNo, HWND	hwnd,point 	ptMouse);
short PNLReadConfig(PPANEL_RUN_GLOBAL pprgGlobal);

/*****************************************************************************/
/*	�ȍ~�ANS Ver2.00�p�ɒǉ�							 					 */
/*****************************************************************************/
int PNLVideoCapture( int nArea, short nFileMode, TCHAR *pFileName, int nCnt, int nStat );
int PNLVideoError(PPANEL_RUN_GLOBAL pprgGlobal, short nErrCode, short nCtrl);

/*****************************************************************************/
/*	�ȍ~�ANS Ver3.00�p�ɒǉ�							 					 */
/*****************************************************************************/
int PNLGetCaptureFile( PPANEL_RUN_GLOBAL, TCHAR *, TCHAR *, TCHAR *, TCHAR * );
int PNLSysVideoCap( PPANEL_RUN_GLOBAL );

/*****************************************************************************/
/*	�ȍ~�ANS Ver4.00�p�ɒǉ�							 					 */
/*****************************************************************************/
long CheckSum_SaveMem(void* pHandle,short nNumber, unsigned char *CheckPageStatus, char **file_dmy );

int DrawBmp_SaveMem( AGSWINDOW_SYS *, char*, rect *, WORD );
int DrawJpg_SaveMem( AGSWINDOW_SYS *, char*,  rect *, WORD );
int EntryImgMem( char *, GFX_DMAP *, BOOL, rect *, GFX_RGB );
short GetImgMem( AGSWINDOW_SYS *, char *, GFX_DMAP **, BOOL, rect *, GFX_RGB * );
void SetImageCache(unsigned long size);

/*****************************************************************************/
/*	�ȍ~�ANS Ver5.00�p�ɒǉ�							 					 */
/*****************************************************************************/
short WINAPI PNLGetInputID(PPANEL_RUN_WINDOW pprwGlobal,short nPos);
short PNLGetInputNo(PPANEL_RUN_WINDOW pprwGlobal,PPANEL_DATA ppdData);
int WINAPI PNLSerchInputParts(PPANEL_RUN_WINDOW pprwGlobal,short nType,short nNowNo);

///[APT05-048]
WORD WINAPI PNLCheckFocusParts( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *pppdPage, WORD wID, WORD* pType, WORD* pTemp );

int WINAPI PNLGetBarcodeInputMode(PPANEL_RUN_WINDOW pprwGlobal);

long GetImgMemSize( GFX_DMAP *dmap, GFX_DIMEN *w, GFX_DIMEN *h );

/*****************************************************************************/
/*	�ȍ~�ANS Ver6.00�p�ɒǉ�							 					 */
/*****************************************************************************/
void PNLVideoInit( PPANEL_RUN_GLOBAL pprgGlobal );		/* NSV51 */
short PNLGetVideoBoard( PPANEL_RUN_GLOBAL pprgGlobal ); /* NSV51 */
void PNLReDispVideo( PPANEL_RUN_GLOBAL pprgGlobal );	/* NSV51 */
int WINAPI PNLCheckBarcodeSetting( void );
int RunTerm( void );				// 2003.10.24 NSV6:�����I�������ǉ�
BOOL PNLStartSysMenu(const WIN_MSG *message,PPANEL_RUN_GLOBAL pprgGlobal);
int WINAPI PNLOFFEventCheck(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2, PPANEL_RUN_GLOBAL pprgGlobal);
int WINAPI PNLEventClearCheck(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, int mode );
SHORT WINAPI PNLGetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue);
SHORT WINAPI PNLSetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend);
SHORT WINAPI PNLInfoSRAM_L(void *pHandle,ULONG ulType, ULONG *pulTop, ULONG *pulMax, ULONG ulMode);
WORD WINAPI PNLCountDlogLocalDev( void *pHandle, short nType );

int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

void PNLCheckCFRemain( PPANEL_RUN_GLOBAL pprgGlobal );		///< ��ض��ގc�e������
short PNLComErrorCheck(  PPANEL_RUN_GLOBAL pprgGlobal );	///< [NSV6]�ʐM�ُ�`�F�b�N�p
short PNLPTMemClear(  PPANEL_RUN_GLOBAL pprgGlobal, int nType );	///< [V6.03]$HB/$HW����p

/*****************************************************************************/
/*	�ȍ~�ANS Ver6.10�p�ɒǉ�							 					 */
/*****************************************************************************/
int PNLInitProjectMacro(FILE *file,	PROJECT_FILE *pProjHead);
void PNLTermProjectMacro(PROJECT_FILE *pProjHead);
void PNLSetProjectMacro(void *pHandle, short nType);
int PNLCheckProjectMacro(PPANEL_RUN_GLOBAL pprgGlobal);
long WINAPI PNLGetDatalogInterval(PPANEL_RUN_GLOBAL pprgGlobal);	// [NSV620]�ʐM���\��P�p
/*****************************************************************************/
/*	�ȍ~�ANS Ver6.243A�p�ɒǉ�							 					 */
/*****************************************************************************/
short PNLIsSystemMenu( PPANEL_RUN_GLOBAL pprgGlobal, int nPage );
short PNLIsPopupPage( PROJECT_FILE *pProj, int nPage );
short PNLChkChgSysPage( PPANEL_RUN_GLOBAL pprgGlobal, short nPage, short nCallType );
int   PNLPrepareSysPage( PPANEL_RUN_GLOBAL pprgGlobal, short nPage, short nCallType);
int   PNLSaveUserPage( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLLoadUserPage( void *pHandle,WORD wStartPage );
int   PNLLauncherEvent( int32 nEventNo );

/*****************************************************************************/
/*	�ȍ~�ANS Ver6.26�p�ɒǉ�							 					 */
/*****************************************************************************/
int PNLGetPrivateProfileString( const char*, const char*, const char*, char *, int, const char* );


/*****************************************************************************/
/*	�ȍ~�ANS Ver6.5�p�ɒǉ�							 					 */
/*****************************************************************************/
BOOL PNLAllocPlcAreaList (PPANEL_RUN_GLOBAL pprgGlobal);
void PNLFreePlcAreaList(PPANEL_RUN_GLOBAL pprgGlobal);
int PNLGetBackGroundMonitor(PPANEL_RUN_GLOBAL pprgGlobal, WORD wPage);
SHORT WINAPI PNLSetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend);
SHORT WINAPI PNLGetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue);
short PNLGetNsType( void *pGlobal );

/*****************************************************************************/
/*	�ȍ~�ANS Ver6.6�p�ɒǉ�							 					 */
/*****************************************************************************/
int PNLLogoutCheck(PPANEL_RUN_GLOBAL pprgGlobal);
int PNLLogout(PPANEL_RUN_GLOBAL pprgGlobal);

/*****************************************************************************/
/*	�ȍ~�ANS Ver6.60C�p�ɒǉ�							 					 */
/*****************************************************************************/
short PNLGetConfigSetTime( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLSetDefaultSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid );
short PNLSetDeviceSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal );
short PNLSetTime( PPANEL_RUN_GLOBAL pprgGlobal );

/*****************************************************************************/
/*	�ȍ~�ANS Ver7.0�p�ɒǉ�							 					 */
/*****************************************************************************/
int WINAPI PNLGetRcLang(void *pprg);
short PNLGetSysLangNum(void);
HINSTANCE WINAPI PNLGetInstanceRC(void *pprg);
short PNLSetLangResource( PPANEL_RUN_GLOBAL pprgGlobal, int nLangType );
void WINAPI PNLDispDevInofo( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
				rect *prBounds, rect *prectFrame, WORD wCellX, WORD wCellY , int nGroupID );

/*****************************************************************************/
/*	�ȍ~�ANS Ver7.0 NT�݊��p�ɒǉ�						 					 */
/*****************************************************************************/
#define PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION   (12 + PANEL_SYSMEM_OM_OFFSET)		///OMRON ��p��ʐ؊��ʒm(RUN��PLC)�����ւ�OFFSET

/*****************************************************************************/
/*	�ȍ~�ANS Ver7.00A�p�ɒǉ�							 					 */
/*****************************************************************************/
#define SIZE_OF_MAX_HOSTNAME	32		/* �z�X�g���ő咷 	*/
#define SIZE_OF_MAX_ADDRESSNAME	32		/* �f�o�C�X���ő咷 */
int PNLLDAddressDataIsConvertString( void *pHandle, ADDRESS_NUM* pAddr_num,char *pszHost_String, char *pszAddr_String);
short PNLGetScreenSaverTimeConfig( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLSetDefaultScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid );
short PNLSetDeviceScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,LPWORD lpwScreenSavrTime  );
short PNLScreenSaverStateUpdate( PPANEL_RUN_GLOBAL pprgGlobal );

/*****************************************************************************/
/*	�ȍ~�ANS Ver7.10�p�ɒǉ�							 					 */
/*****************************************************************************/
short PNLGetTouchCtrlConfig(PPANEL_RUN_GLOBAL pprgGlobal);
short PNLSetDefaultTouchCtrl(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid);
short PNLSetDeviceTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, LPWORD pwTouchCtrl);
short PNLGetTouchCtrlFlg(PPANEL_RUN_GLOBAL pprgGlobal);

/*****************************************************************************/
/*	�ȍ~�ANS Ver8.0�p�ɒǉ�							 					 */
/*****************************************************************************/
//IPSSLaddrMonitor.cpp
short PNLSetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short PNLGetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short PNLSetLaddrMonitorOption( PPANEL_RUN_GLOBAL pprgGlobal, ADDRESS_NUM *pAddressAlarm);
short PNLSetAlarmInfoAllAlmHist(
								PPANEL_RUN_GLOBAL	pprgGlobal,
								PPANEL_DATA*		pppdPage,
								PPANEL_RUN_WINDOW	pprwGlobal,
								WORD				wSrcPageNo,
								WORD				wSrcPartsID
								);
short PNLSetAlarmInfoAlmHist(
							PPANEL_RUN_GLOBAL	pprgGlobal,
							PPANEL_DATA*		pppdPage,
							PPANEL_RUN_WINDOW	pprwGlobal
							);
BOOL PNLIsIndicateParts(
						PPANEL_RUN_GLOBAL	pprgGlobal,
						PPANEL_DATA*		pppdPage,
						PPANEL_RUN_WINDOW	pprwGlobal,
						WORD				wPartsID
						);
//ChgSysPage.cpp
short PNLSetLaddrMonitorSearchOption(PPANEL_RUN_GLOBAL pprgGlobal);
//IPSSPageUtil.cpp
PPANEL_RUN_WINDOW PNLGetActivePage(PPANEL_RUN_GLOBAL pprgGlobal);

bool IPSSCipMsgSend( void*, BYTE*, BYTE *, short , BYTE* , short& , long&, long  );
bool isNSHWtypeCipAvailable();
bool PNLGetAutoRecoveryMode();

bool PNLIsWordAddressNum( PADDRESS_NUM paddressV );
bool PNLIsLongAddressNum( PADDRESS_NUM paddressV );

/// PLC��CPU���r�b�O�G���f�B�A���ł��邩�ǂ����Ԃ�
BOOL PNLIsCPUBigEnd( PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum );

//====================================================
// [NSV3 Porting] sets the mouse move touch flag
//====================================================
#ifdef _LINUX
void PnlSetTouchFlags(PPANEL_DATA pData, bool bState); 
#endif/*_LINUX*/

/*****************************************************************************/
// �t�H�[�J�X�ݒ�p
/*****************************************************************************/
#define FOCUS_CTRL_OFFSET			10				///< ��ʐؑփt�H�[�J�X�ݒ�p(��đ҂����)
#define FOCUS_CTRL_END				99				///< ��ʐؑփt�H�[�J�X�ݒ�p(��čςݏ��)

/*****************************************************************************/
// $L�i�[���p
/*****************************************************************************/
/*
	(0:�װсA1:����A2:ϸ۴װ�A3:�ް�۸ށA4:���޲����, 5:���޵���, 6:�܂�����)
*/
#define		LALARM_LOG_NO		0
#define		LOPRE_LOG_NO		1
#define		LERROR_LOG_NO		2
#define		LDATA_LOG_NO		3
#define		LDEVMON_NO			4
#define		LVIDEO_INFO_NO		5
#define		LLGRAPH_LOG_NO		6

#define		MAKE_DATAMOD_ERROR		101			// [NSV6.02]�ް�Ӽޭ�ٍ쐬�װ

