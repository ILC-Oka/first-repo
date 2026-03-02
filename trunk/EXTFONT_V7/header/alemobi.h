///	@file
///	@brief	Arphic Layout Engine を使用するために不足している関数のプロトタイプ宣言を補完します
///	@author	TAKAHASHI Daisuke (OMRON HMI)

#ifndef ALEMOBILE_INCLUDED_
#define ALEMOBILE_INCLUDED_

#ifdef __cplusplus
extern "C"
 {
#endif


AleFontDriverInterface *GetMobileFontAleInterface (void);
ALE_INT32 AleUseOldBengali (ALE_UINT16 s, char *WorkBuf);


#ifdef __cplusplus
}
#endif


#endif