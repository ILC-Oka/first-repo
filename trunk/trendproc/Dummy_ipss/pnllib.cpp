// ============================================================================
// @(h) PNLLIB.cpp

//==========================================================================
// INTAPANEL
// Copyright(C) 1998 INTERNATIONAL LABORATORY CORPORATION 
// All Rights Reserved.
// Created by ILC/S.Nakamura (Sep, 1998)
//--------------------------------------------------------------------------
// INTAPANEL �v���W�F�N�g�t�@�C���A�N�Z�X���C�u���� --- �������J��(BLD)  
//==========================================================================
// �C������: 02/07/29 Ishihara	 ���k���̧�ٓW�J��������(Comp_Fread.h��ǉ�)

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "PNLFILE.h"
#include "comp_fread.h"
#include "Omron_OEM.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL�v���W�F�N�g�w�b�_���J������  
// RETURN   : �Ȃ�
// ARGUMENT : PROJECT_FILE *pProjHead=�J������w�b�_ [i] 
// 
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
/*
 * @todo 1. 2004.08.02 NSV6.1 ��ۼު���ض�ϸےǉ��Ή�
*/
void WINAPI FreePanelProjectHeader(PROJECT_FILE *pProjHead)
{
	if (pProjHead == NULL) {
		return;
	}
	short i,j;
	BOOL bCheck;
	for(i=0;i<6;i++){
		switch(i){
		case 0:
			bCheck = pProjHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pProjHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pProjHead->dMacro.nCyclic;
			break;
		case 3:
			bCheck = pProjHead->dMacro.nTimeEvent;
			break;
		case 4:
			bCheck = pProjHead->dMacro.nAlarmOn;
			break;
		case 5:
			bCheck = pProjHead->dMacro.nAlarmOff;
			break;
		}
		for(j=0;j<2;j++){
			if(pProjHead->dMacro.data[i][j].ulByteSize && pProjHead->dMacro.data[i][j].pBuf){
				free(pProjHead->dMacro.data[i][j].pBuf);
				pProjHead->dMacro.data[i][j].pBuf = NULL;
				pProjHead->dMacro.data[i][j].ulByteSize = 0;
			}
		}
	}
	
	// [NSV6.1] 2004.08.02 ��ۼު���ض�ϸۗp�̈�J��
	PNLTermProjectMacro(pProjHead);

	free(pProjHead);

	return;
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL��ʃw�b�_���J������  
// RETURN   : �Ȃ�
// ARGUMENT : PAGE_FILE_HEAD *pPageHead=�J������w�b�_ [i] 
// 
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
void WINAPI FreePanelScreenHeader(PAGE_FILE_HEAD *pPageHead)
{
	if (pPageHead == NULL) {
		return;
	}

	short i,j;
	BOOL bCheck;
	for(i=0;i<3;i++){
		switch(i){
		case 0:
			bCheck = pPageHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pPageHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pPageHead->dMacro.nCyclic;
			break;
		}
		for(j=0;j<2;j++){
			if(pPageHead->dMacro.data[i][j].ulByteSize && pPageHead->dMacro.data[i][j].pBuf){
				free(pPageHead->dMacro.data[i][j].pBuf);
				pPageHead->dMacro.data[i][j].pBuf = NULL;
				pPageHead->dMacro.data[i][j].ulByteSize = 0;
			}
		}
	}

	/// [NSV700] 2007.05.10 ‰æ–ÊÍ¯ÀÞµÌß¼®ÝŠJ•ú
	if (pPageHead->nOption == 1) {
		IPSS_MEM_FREE( pPageHead->pOption );
		// todo 1. RUN—p‰æ–Êƒwƒbƒ_ƒIƒvƒVƒ‡ƒ“ŠJ•ú
		if( pPageHead->pOptionRun ){
			IPSS_MEM_FREE( pPageHead->pOptionRun->pPageFileParts );
		}
		IPSS_MEM_FREE( pPageHead->pOptionRun );
	}
	/// ‰æ–ÊÍ¯ÀÞŠJ•ú
	IPSS_MEM_FREE( pPageHead );
	return;
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL�v���W�F�N�g�t�@�C�������[�h����  
// RETURN   : 0=����I�� 
// RETURN   : -1=�w�肵���v���W�F�N�g�t�@�C���͌�����Ȃ�  
// RETURN   : -2=�w�肵���v���W�F�N�g�t�@�C���̃I�[�v���ŃG���[  
// RETURN   : -10=�������s�� (�v���W�F�N�g�w�b�_)  
// RETURN   : -20=�t�@�C���Ǎ��ŃG���[ (�v���W�F�N�g�w�b�_)  
// RETURN   : -21=�t�@�C���Ǎ��ŃG���[ (Macro data)  
// RETURN   : -30=ID�G���[  
// RETURN   : -40=VER�G���[  
// ARGUMENT : _TCHAR *pszPath=�Ǐo�v���W�F�N�g�ւ̃p�X �Ō��\�͊܂߂Ȃ����� [i] 
// ARGUMENT : _TCHAR *pszName=�v���W�F�N�g�� [i] 
// ARGUMENT : PROJECT_FILE **ppProjHead=�w�b�_��� [i/o] 
// ARGUMENT : int nMode=0�Ȃ�Ver���Ⴄ���ƂŃ��^�[�� 1�Ȃ炻�̂܂ܓǂݏo��
// 
//-- DESCRIPTION ----------------------------------------------------
// 1.pszPath�Ŏ������t�H���_�̃v���W�F�N�g��pszName�̃v���W�F�N�g�t�@�C�������[�h���܂��B  
// 2.PROJECT_HEAD�\���̗̈�͖{�֐����Ŋl������A�l�������������̃|�C���^��  
//   ppProjHead�ɕԂ���܂��B  
//-------------------------------------------------------------------
/* XXX */
/**
* @todo 1. [NSV610] 2004.08.02 YKK�Ή��F��ۼު���ض�ϸۂ̐ݒ�Ǐo�������ǉ�
* @todo 2. [NSV611] 2004.10.26 YKK�Ή��F��ۼު���ض�ϸ�5��10�ݒ�ǉ��Ή�
*/
long WINAPI LoadPanelProjectDataRun(_TCHAR *pszPath, _TCHAR *pszName, PROJECT_FILE **ppProjHead, int nMode)
{
	long		lRetThis = 0;
	PROJECT_FILE	*pProjHead = NULL;
	FILE		*file = NULL;
	size_t		ret;
	CHAR sztxtbuf[256];
	CHAR sztxtpath[256];
	CHAR *ptxtfile;

	//	FUKE	'98.10.10
    DWORD dwProjectID;                              //  �t�@�C��ID=0x08270943 
    WORD wProjectVer;                               //  �t�@�C���o�[�W���� 
	ULONG ulHeaderSize;								//	�w�b�_�\���̃T�C�Y 

	// Macro data�̓ǂݏo��
	BOOL bCheck;
	ULONG ulByteSize;
	char *pMem;
	int i,j;
//KIMURA 2000/07/26 �}�N���p���������J������ start
	int cnt_alloc = 0;
//KIMURA 2000/07/26 �}�N���p���������J������ end

	// ��ʃt�@�C���̃I�[�v��  
//	ptxtfile = SearchIPP( sztxtpath );
	ptxtfile = SearchPrjFile( sztxtpath );
//KIMURA 2000/07/27 �t�@�C����������Ȃ��ꍇ�̓G���[�ɂ��� start
	if( ptxtfile == NULL ){
		return(-1);
	}
//KIMURA 2000/07/27 �t�@�C����������Ȃ��ꍇ�̓G���[�ɂ��� end
	sprintf(sztxtbuf, MAKE_PROJ_PATH_FNAME, sztxtpath, ptxtfile);
//@@@@@@@
#ifndef _LINUX 
	if (access(sztxtbuf, 00) != 0) 
		return(-1);
#endif //_LINUX
	file = fopen(sztxtbuf, THIS_FOPEN_MODE);
	if (file == NULL) {
		return(-2);
	}

	//	FUKE	'98.10.10
	//	�܂��A�t�@�C��ID�ǂ݂���
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&dwProjectID );
#endif /* CPU_BIGEND */
	// ID ������  
	if (dwProjectID != PROJECT_ID) {
		lRetThis = -30;
		goto EXIT;
	}
	
	//	���ɁA�t�@�C��Ver�ǂ݂���
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wProjectVer );
#endif /* CPU_BIGEND */
	//  Ver �̌���  
	if ( nMode == 0 ){
		if (wProjectVer != PROJECT_VER) {
			lRetThis = -40;
			goto EXIT;
		}
	}

	// CheckSum  00/02/13 
	if(wProjectVer > PROJECT_VER_0)
	{
		if(CheckCheckSum(sztxtbuf) < 0)	//CheckSum
		{
			lRetThis = -50;
			goto EXIT;
		}
	}
	
	//	���ɁA�t�@�C���w�b�_�T�C�Y�ǂ݂���
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&ulHeaderSize );
#endif /* CPU_BIGEND */

#if SH_4
{
	char	*pProjHead_dmy;
	pProjHead_dmy = (char *)calloc(1, max(ulHeaderSize, sizeof(PROJECT_FILE)));
	pProjHead = (PROJECT_FILE *)calloc(1, max(ulHeaderSize, sizeof(PROJECT_FILE)));
	if ( pProjHead_dmy == NULL || pProjHead == NULL ) {
//KIMURA 2000/07/26 pProjHead_dmy��Free���� start
		//��Ɨp�Ȃ̂ŕK���J��
		if (pProjHead_dmy != NULL) {
			free( pProjHead_dmy );
		}
//KIMURA 2000/07/26 pProjHead_dmy��Free���� end
		lRetThis = -10;
		goto EXIT;
	}
#ifndef NB_V1 //暫定 ：6.6のツールチェイン対応 fseekが動かない
	//	�t�@�C���̐擪��
	fseek(file, 0, FILE_BEGIN);
	// ��ʃw�b�_��ǂݍ���  
	ret = IPSSfread(pProjHead_dmy, ulHeaderSize, 1, file);
#else
	((PROJECT_FILE *)pProjHead_dmy)->dwProjectID = dwProjectID;
	((PROJECT_FILE *)pProjHead_dmy)->wProjectVer = wProjectVer;
	((PROJECT_FILE *)pProjHead_dmy)->ulHeaderSize = ulHeaderSize;

	// ��ʃw�b�_��ǂݍ���  
	ret = IPSSfread(&(((PROJECT_FILE *)pProjHead_dmy)->szComment), ulHeaderSize - (sizeof(dwProjectID) + sizeof(wProjectVer) + sizeof(ulHeaderSize)), 1, file);
#endif
	cpy_PROJECT_FILE( (void *)pProjHead, (void *)pProjHead_dmy );
	free( pProjHead_dmy );
}
#else

	pProjHead = (PROJECT_FILE *)malloc( ulHeaderSize );

	if (pProjHead == NULL) {
		lRetThis = -10;
		goto EXIT;
	}
	memset(pProjHead,0,ulHeaderSize);
	//	�t�@�C���̐擪��
	fseek(file, 0, FILE_BEGIN);

	// �v���W�F�N�g�w�b�_��ǂݍ���  
	//	FUKE	'98.10.10
	ret = fread(pProjHead, ulHeaderSize, 1, file);

#endif

	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
	///NSV610 ��ۼު���ض�ϸۏ��i�[�̈�擾
	/// todo 1. [NSV611]�Ǐo���̈�*2���m�ۂ���
#ifndef _LINUX
	PPROJECT_TRIGER_INFO* ppProjTrigerInfo;
	ppProjTrigerInfo = ( PPROJECT_TRIGER_INFO* )&pProjHead->pProjTriggerInfo;
	*ppProjTrigerInfo = ( PPROJECT_TRIGER_INFO )calloc( 2, sizeof( PROJECT_TRIGER_INFO ) );
	if( *ppProjTrigerInfo == NULL ){
		lRetThis = -10;
		goto EXIT;
	}
#else
	pProjHead->pProjTriggerInfo = ( PPROJECT_TRIGER_INFO )calloc( 2, sizeof( PROJECT_TRIGER_INFO ) );
	if( pProjHead->pProjTriggerInfo == NULL ){
		lRetThis = -10;
		goto EXIT;
	}
#endif //_LINUX

#ifdef CPU_BIGEND
	IPSSChgEndianPrj( pProjHead );
#endif /* CPU_BIGEND */

	// ID ������  
	if (pProjHead->dwProjectID != PROJECT_ID) {
		lRetThis = -30;
		goto EXIT;
	}

	for(i=0;i<6;i++){
		switch(i){
		case 0:
			bCheck = pProjHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pProjHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pProjHead->dMacro.nCyclic;
			break;
		case 3:
			bCheck = pProjHead->dMacro.nTimeEvent;
			break;
		case 4:
			bCheck = pProjHead->dMacro.nAlarmOn;
			break;
		case 5:
			bCheck = pProjHead->dMacro.nAlarmOff;
			break;
		}
		for(j=0;j<2;j++){
			ulByteSize = pProjHead->dMacro.data[i][j].ulByteSize;
			if(ulByteSize > 0){
				pMem = (char *)malloc(ulByteSize);
				if(pMem == NULL){
					lRetThis = -11;
					goto EXIT;
				}
				ret = fread(pMem,ulByteSize, 1, file);
				if (ret != 1) {
					lRetThis = -21;
					goto EXIT;
				}
				if(j==0 || !bCheck){		/* text data �� Check����Ă��Ȃ��f�[�^�͊J�� */
					free(pMem);
					pMem = NULL;
				}
//	2000.5.26
#ifdef CPU_BIGEND
				if(pMem != NULL)
  					chg_MACRO_OBJ( ulByteSize, pMem );
#endif
//	2000.5.26
				pProjHead->dMacro.data[i][j].pBuf = pMem;
//KIMURA 2000/07/26 �}�N���p���������J������ start
				pMem = NULL;
//KIMURA 2000/07/26 �}�N���p���������J������ end
			} else {
				pProjHead->dMacro.data[i][j].pBuf = NULL;
			}
//KIMURA 2000/07/26 �}�N���p���������J������ start
			cnt_alloc++;
//KIMURA 2000/07/26 �}�N���p���������J������ end
		}
	}
//IPSS�@�\�����ɂ�鏜�O
//TBD
#if 0
	// todo 1. NSV6.1 ��ۼު���ض�ϸے�`�Ǐo��
	lRetThis=PNLInitProjectMacro( file, pProjHead ); //TBD depend on ProjMacro.cpp
	if( lRetThis != 0 ) {
		PNLTermProjectMacro(pProjHead); //TBD depend on ProjMacro.cpp
	}
#endif //_LINUX

EXIT:
	TRACE0(("ERROR EXIT lRetThis=%d\n", lRetThis));
	// ��ʃt�@�C���̃N���[�Y  
	if (file != NULL) {
		fclose(file);
	}


	// ���������J��(���ʂ�NG�̏ꍇ)  
	if (lRetThis != 0) {
		
//IPSS�@�\�����ɂ�鏜�O
#ifndef _LINUX
		PNLTermProjectMacro(pProjHead); //TBD depend on ProjMacro.cpp
#endif //_LINUX		
		
//KIMURA 2000/07/26 �}�N���p���������J������ start
		if (pMem != NULL) {
			free( pMem );
			pMem = NULL;
		}
		//���������Ƃ���܂�
		//���[�v�񐔂͏�ɍ�����
		for(i=0;i<6;i++){
			if( cnt_alloc <= 0 ) break;
			for(j=0;j<2;j++){
				cnt_alloc--;//�������`�F�b�N
				if( cnt_alloc == 0 ) break;
// 00/08/17 mod by naka (S) : �����тŴװ�̏ꍇ�́ApProjHead������
				if (pProjHead != NULL) {
// 00/08/17 mod by naka (E)
					if (pProjHead->dMacro.data[i][j].pBuf != NULL) {
						free( pProjHead->dMacro.data[i][j].pBuf );
					}
// 00/08/17 mod by naka (S) : �����тŴװ�̏ꍇ�́ApProjHead������
				}
// 00/08/17 mod by naka (E) : �����тŴװ�̏ꍇ�́ApProjHead������
			}
		}
//KIMURA 2000/07/26 �}�N���p���������J������ end
		
		if (pProjHead != NULL) {
			printf("ERROR EXIT FreePanelProjectHeader Call\n");
			FreePanelProjectHeader(pProjHead);
		}
	}

	// ���ʂ�Ԃ�  
	if (lRetThis == 0) {
		ASSERT(ppProjHead != NULL);
		*ppProjHead = pProjHead;
	}
	TRACE0(("ERROR EXIT END lRetThis=%d\n", lRetThis));
	return(lRetThis);
}
