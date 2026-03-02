/** @file
	@brief �|�[�g�g�p���E�֎~����N���X�E������
*/
#include "CprocCommonInclude.h"

#include "CNSPortPermit.h"
#include "CNSError.h"

#include "../../cproc_linux/port/CFinsPort.h"

/**
�O���ϐ��錾
*/
semaphore * CNSPortPermit::sem = NULL;
semaphore * CNSPortPermit::ev_sem = NULL;

/** 
	@brief �r�����䂪�K�v�ȃz�X�g���ǂ���(SerialA/B)�`�F�b�N����
	@param  host [in] �z�X�gID
*/
inline bool checkHostNo(short host)
{
//	return (1 == host || 2 == host) ? true : false;
	//�z�X�gID�ɂ͈ˑ����Ȃ��I
	return true;
}

/** 
	@brief �R���X�g���N�^
*/
CNSPortPermit::CNSPortPermit()
{
	if (NULL != sem && NULL != ev_sem) return;

	u_int32 *mod_exec = NULL;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT,1);			// ����ޭ��/��޼ޮݗp
	u_int16 tylang = mktypelang(MT_DATA,ML_ANY);	// ����/������w��y�ъi�[�p
	char* name = CNS_PORT_PERMIT;
	char* name1 = CNS_EV_PORT_PERMIT;
// [NSV3 Porting]: 367
//	_os_sema_init(sem);
//	_os_sema_init(ev_sem);
	if(_os_link(&name, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0 ){
		sem = (semaphore *)mod_exec;
	}else{
		exit(-1);
	}
	if(_os_link(&name1, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0 ){
		ev_sem = (semaphore *)mod_exec;
	}else{
		exit(-1);
	}

}
/** 
	@brief �|�[�g�g�p�֎~�ɂ���(���b�N����)
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
*/
#ifdef NSV600
bool CNSPortPermit::lock()
#else
bool CNSPortPermit::lock(short host)
#endif
{
	error_code err1;

	/// todo 1. ����ݸ�̂Ƃ���A/B�Ŕr������
	short nHostWork = 0;
//	PLCConfig  hostInfo(host);
	ConfigData cfg;
	if(cfg.getSerialInclusive() == 1){
		if(cfg.getIsHLK() != 1){
			;
		}else{
			nHostWork = host;
		}
	}

	do{
		/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
//		err1 = _os_sema_p(&sem[0]);		///< V6�Ή��B�V���A��A/B�����ʐM��F�߂Ȃ�
		err1 = _os_sema_p(&sem[nHostWork]);  ///< V6�Ή��B�V���A��A/B�����ʐM��F�߂�
//printf("loc err=%d,host=%d\n",err1,host);

	} while(EOS_BSIG == err1);
	if (0 != err1){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x24,0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
		return false;
	}
	return true;
}
/** 
	@brief �|�[�g�g�p�\�ɂ���(�A�����b�N����)
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
*/
#ifdef NSV600
bool CNSPortPermit::unLock()
#else
bool CNSPortPermit::unLock(short host)
#endif
{
	/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
//	PLCConfig  hostInfo(host);
	ConfigData cfg;
	short nHostWork = 0;
	if(cfg.getSerialInclusive() == 1){
		if(cfg.getIsHLK() != 1){
			;
		}else{
			nHostWork = host;
		}
	}
//	if(0 != _os_sema_v(&sem[0])){		///< V6�Ή��B�V���A��A/B�����ʐM��F�߂Ȃ�
	if(0 != _os_sema_v(&sem[nHostWork])){  	///< V6�Ή��B�V���A��A/B�����ʐM��F�߂�

#if 0
		CNSError err;
		const BYTE res[4] = {0,0,0x26,0x25};
		err.set(0, res, 0);
		return false;
#endif
//printf("unloc error host=%d\n",host);
	}
//printf("unloc OK host=%d\n",host);
	return true;
}

/** 
	@brief �|�[�g�g�p�֎~�ɂ���(���b�N����)
	@param  host [in] �z�X�gID
	@see  VLA_ExSendMsg()
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
	//RUN��p(FINSϸێ��s��)
*/
bool CNSPortPermit::prohibit(short host)
{
	if (false == checkHostNo(host)) return false;
	/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
#ifdef NSV600
	return lock();
#else
	return lock(host);
#endif
}

/** 
	@brief �|�[�g�g�p���ɂ���(���b�N��������)
	@param  host [in] �z�X�gID
	@see  VLA_ExSendMsg()
	//RUN��p(FINSϸێ��s��)
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
*/
bool CNSPortPermit::permit(short host)
{
	if (false == checkHostNo(host)) return false;
	/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
#ifdef NSV600
	return unLock();
#else
	return unLock(host);
#endif
}

/** 
	@brief �|�[�g���g�p�\���ǂ����`�F�b�N����
	@param  host [in] �z�X�gID
*/
bool CNSPortPermit::check(short host)
{
	if (false == prohibit(host)){
		return false;
	}
	return permit(host);
}

/** 
	@brief �|�[�g�g�p�֎~�ɂ���(���b�N����)
	@param  host [in] �z�X�gID
	@param  serialFlg[in] �V���A���z�X�g�t���O
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
	//Cproc��p
*/
bool CNSPortPermit::prohibit(short host, short serialFlg)
{
	if( serialFlg == 0 ) return false;
	/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
#ifdef NSV600
	return lock();
#else
	return lock(host);
#endif
}
/** 
	@brief �|�[�g�g�p���ɂ���(���b�N��������)
	@param  host [in] �z�X�gID
	@param  serialFlg[in] �V���A���z�X�g�t���O
	@todo 1. 2006.09.06 [NSV670] �ر�A,B�߰Ĕr������Ȃ�
	//Cproc��p
**/
bool CNSPortPermit::permit(short host, short serialFlg)
{
	if( serialFlg == 0 ) return false;
	/// todo 1. [NSV670] �ر�A,B�߰Ĕr������Ȃ�
#ifdef NSV600
	return unLock();
#else
	return unLock(host);
#endif
}

/**
	@brief ���\�[�X�̔j��
*/
void CNSPortPermit::destroy()
{
	char* name = CNS_PORT_PERMIT;
	char* name1 = CNS_EV_PORT_PERMIT;
	u_int32 tylang = 0;
	_os_unload(name, tylang);
	_os_unload(name1, tylang);
}

bool CNSPortPermit::ev_prohibit()
{
	error_code err1;
	do{
		err1 = _os_sema_p(ev_sem);
	} while(EOS_BSIG == err1);
	if (0 != err1){
		return false;
	}
	return true;
}

bool CNSPortPermit::ev_permit()
{
	_os_sema_v(ev_sem);
	return true;
}

