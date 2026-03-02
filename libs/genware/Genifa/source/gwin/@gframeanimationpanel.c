#include <stdlib.h>
#include <string.h>
#include <gframeanimationpanel.h>
#include <gscreen.h>
#include <gframeanimationscreen.h>
#include <gshape.h>
#include <glineshape.h>
#include <gprivate.h>

/* #define __EVENT_DEBUG__ */

#ifdef __EVENT_DEBUG__
static short nWrite = 0;
GSystemTime gsst[500];
GSystemTime gest[500];
#endif /* __EVENT_DEBUG__ */

static unsigned short GetPenSize(GBaseWindow *pObject);
void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize);

/*
 *	<summary>		:	GFrameAnimationPanel用関数テーブル
 *
 *	<description>	:	GFrameAnimationPanelおよびその親クラスで定義している関数
 *						テーブル構造体である。GFrameAnimationPanelおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GFrameAnimationPanel_VMT vmt=
{
	/* GPanel	>> */
	/* GBaseWindow	>> */
	GFrameAnimationPanel_MessageProcedure,
	GFrameAnimationPanel_CallBackMessageProcedure,
	GFrameAnimationPanel_GetType,
	GFrameAnimationPanel_GetID,
	GFrameAnimationPanel_GetXPosition,
	GFrameAnimationPanel_GetYPosition,
	GFrameAnimationPanel_GetPosition,
	GFrameAnimationPanel_GetWidth,
	GFrameAnimationPanel_GetHeight,
	GFrameAnimationPanel_GetSize,
	GFrameAnimationPanel_SetBounds,
	GFrameAnimationPanel_GetBounds,
	GFrameAnimationPanel_CalcClientRect,
	GFrameAnimationPanel_GetClientRect,
	GFrameAnimationPanel_ClientToScreen,
	GFrameAnimationPanel_GetStyle,
	GFrameAnimationPanel_SetVisibleStatus,
	GFrameAnimationPanel_GetVisibleStatus,
	GFrameAnimationPanel_SetEnableStatus,
	GFrameAnimationPanel_GetEnableStatus,
	GFrameAnimationPanel_SetConsumableStatus,
	GFrameAnimationPanel_GetConsumableStatus,
	GFrameAnimationPanel_SetCaptionStatus,
	GFrameAnimationPanel_GetCaptionStatus,
	GFrameAnimationPanel_SetFocusStatus,
	GFrameAnimationPanel_GetFocusStatus,
	GFrameAnimationPanel_SetStyleStatus,
	GFrameAnimationPanel_GetStyleStatus,
	GFrameAnimationPanel_SetParent,
	GFrameAnimationPanel_GetParent,
	GFrameAnimationPanel_SetFocusInformation,
	GFrameAnimationPanel_GetFocusInformation,
	GFrameAnimationPanel_Create,
	GFrameAnimationPanel_Delete,
	GFrameAnimationPanel_ImportProperty,
	GFrameAnimationPanel_ExportProperty,
	GFrameAnimationPanel_Paint,
	GFrameAnimationPanel_OnDraw,
	GFrameAnimationPanel_OnNcDraw,
	GFrameAnimationPanel_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GFrameAnimationPanel_MouseMove,
	GFrameAnimationPanel_OnMouseMove,
	GFrameAnimationPanel_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GFrameAnimationPanel_LButtonPress,
	GFrameAnimationPanel_OnLButtonPress,
	GFrameAnimationPanel_OnNcLButtonPress,
	GFrameAnimationPanel_LButtonRelease,
	GFrameAnimationPanel_OnLButtonRelease,
	GFrameAnimationPanel_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GFrameAnimationPanel_RButtonPress,
	GFrameAnimationPanel_OnRButtonPress,
	GFrameAnimationPanel_OnNcRButtonPress,
	GFrameAnimationPanel_RButtonRelease,
	GFrameAnimationPanel_OnRButtonRelease,
	GFrameAnimationPanel_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrameAnimationPanel_KeyPress,
	GFrameAnimationPanel_KeyRelease,
	GFrameAnimationPanel_SetFocus,
	GFrameAnimationPanel_KillFocus,
	GFrameAnimationPanel_Timer,
	GFrameAnimationPanel_User,
	GFrameAnimationPanel_Char,
	GFrameAnimationPanel_Close,
	GFrameAnimationPanel_DeleteChild,
	GFrameAnimationPanel_SetMemorySpace,
	GFrameAnimationPanel_GetMemorySpace,
	GFrameAnimationPanel_SetDrawForceStatus,
	GFrameAnimationPanel_GetDrawForceStatus,
	GFrameAnimationPanel_SetRedrawStatus,
	GFrameAnimationPanel_GetRedrawStatus,
	GFrameAnimationPanel_ClearDrawStatus,
	GFrameAnimationPanel_AddDirtyRect,
	GFrameAnimationPanel_SetPrevTimerObject,
	GFrameAnimationPanel_GetPrevTimerObject,
	GFrameAnimationPanel_SetNextTimerObject,
	GFrameAnimationPanel_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GFrameAnimationPanel_AddDirtyRectLayer,
	GFrameAnimationPanel_SetDrawForceStatusLayer,
	GFrameAnimationPanel_GetDrawForceStatusLayer,
	GFrameAnimationPanel_SetRedrawStatusLayer,
	GFrameAnimationPanel_GetRedrawStatusLayer,
	GFrameAnimationPanel_SetLayerID,
	GFrameAnimationPanel_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GFrameAnimationPanel_HoldImageData,
	GFrameAnimationPanel_GetImageData,
	GFrameAnimationPanel_CleanImageData,
	GFrameAnimationPanel_Active,
	GFrameAnimationPanel_OnActive,
	GFrameAnimationPanel_SetActiveStatus,
	GFrameAnimationPanel_GetActiveStatus,

	GFrameAnimationPanel_OnCreate,
	GFrameAnimationPanel_PreDelete,
	GFrameAnimationPanel_PreKeyPress,
	GFrameAnimationPanel_PreKeyRelease,
	GFrameAnimationPanel_OnUser,
	GFrameAnimationPanel_PrePress,
	GFrameAnimationPanel_PreRelease,
	GFrameAnimationPanel_PrePaint,
	GFrameAnimationPanel_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GFrameAnimationPanel_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GFrameAnimationPanel_OnUpdateDB,	/* GUIデータベース対応 */
	GFrameAnimationPanel_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GFrameAnimationPanel_SetBackGroundDesign,
	GFrameAnimationPanel_GetBackGroundDesign,
	GFrameAnimationPanel_CreateChildren,
	GFrameAnimationPanel_AddChild,
	GFrameAnimationPanel_DeleteAllChildren,
	GFrameAnimationPanel_GetChild,
	GFrameAnimationPanel_GetChildList,
	GFrameAnimationPanel_DrawChildren,
	GFrameAnimationPanel_DrawBackGround,
	GFrameAnimationPanel_SetActiveChild,
	GFrameAnimationPanel_GetActiveChild,

	GFrameAnimationPanel_EndModal,
	GFrameAnimationPanel_AddBlinkControl,
	GFrameAnimationPanel_RemoveBlinkControl,
	GFrameAnimationPanel_AddScrollControl,
	GFrameAnimationPanel_RemoveScrollControl,
	GFrameAnimationPanel_SetPictureData,
	GFrameAnimationPanel_GetPictureData,
	GFrameAnimationPanel_GetPositionChild,
	GFrameAnimationPanel_SetNoResponseBaseArea,
	GFrameAnimationPanel_GetNoResponseBaseArea,
	GFrameAnimationPanel_SetReleaseType,
	GFrameAnimationPanel_GetReleaseType,
	GFrameAnimationPanel_GetChildAt,
	/* GPanel	<< */

	GFrameAnimationPanel_AddFrameAnimation,
	GFrameAnimationPanel_RemoveFrameAnimation,
	GFrameAnimationPanel_StartAutoPlayFrameAnimation,
	GFrameAnimationPanel_StartFrameAnimation,
	GFrameAnimationPanel_ResetFrameAnimation,
	GFrameAnimationPanel_StopFrameAnimation,
	GFrameAnimationPanel_ResumeFrameAnimation,
	GFrameAnimationPanel_FindFrameAnimation,
	GFrameAnimationPanel_SetFrameAnimationSet,
	GFrameAnimationPanel_SelectFrameAnimation,
	GFrameAnimationPanel_SetAsyncAnimationStatus,
	GFrameAnimationPanel_GetAsyncAnimationStatus,
	GFrameAnimationPanel_StartAsyncFrameAnimation,
	GFrameAnimationPanel_ResetAsyncFrameAnimation,
	GFrameAnimationPanel_StopAsyncFrameAnimation,
	GFrameAnimationPanel_ResumeAsyncFrameAnimation,
	GFrameAnimationPanel_RestartAsyncFrameAnimation,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GFrameAnimationPanel関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GFrameAnimationPanelオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GFrameAnimationPanel_VMT *GWGetGFrameAnimationPanelVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GFrameAnimationPanelオブジェクトのメモリを確保し、初期化を実施する。
 */
GFrameAnimationPanel* GWNewGFrameAnimationPanel( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GFrameAnimationPanel *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GFrameAnimationPanel*)GMMemoryAlloc( ucType, ucPlane, sizeof(GFrameAnimationPanel));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GFrameAnimationPanel) );
	GWInitGFrameAnimationPanel( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GFrameAnimationPanel* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GFrameAnimationPanelオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGFrameAnimationPanel( GFrameAnimationPanel* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGPanel( (GPanel*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GFrameAnimationPanel*)pSelf)->pFrameAnimation = NULL;
	((GFrameAnimationPanel*)pSelf)->pFrameAnimationSet = NULL;
	((GFrameAnimationPanel*)pSelf)->usAnimationID = 0;
	((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_STOP;

	((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
	((GFrameAnimationPanel*)pSelf)->ucIsRepeat = FALSE;
	((GFrameAnimationPanel*)pSelf)->ulFrameNo = 0;
	((GFrameAnimationPanel*)pSelf)->ulRepeatNum = 0;

	return TRUE;
}



/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレームアニメーションの追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GFrameAnimation *pAddFrameAnimation;	:追加するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストに
 *						指定のフレームアニメーションを追加する。
 */
void GFrameAnimationPanel_AddFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation )
{
	GFrameAnimation *pFrameAnimation;
	GFrameAnimation *pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pAddFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	if( pFrameAnimation == NULL ){
		((GFrameAnimationPanel*)pSelf)->pFrameAnimation = pAddFrameAnimation;
		GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetPrevFrameAnimation( pAddFrameAnimation, NULL );
		GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetNextFrameAnimation( pAddFrameAnimation, NULL );
		GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetLongestStatus( pAddFrameAnimation, TRUE );
		return;
	}

	while( pFrameAnimation != NULL ){
		if( pFrameAnimation == pAddFrameAnimation ){
			return;
		}
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext == NULL ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetNextFrameAnimation( pFrameAnimation, pAddFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetPrevFrameAnimation( pAddFrameAnimation, pFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetNextFrameAnimation( pAddFrameAnimation, NULL );
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレームアニメーションの削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GFrameAnimation *pRemoveFrameAnimation;	:削除するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストから
 *						指定のフレームアニメーションを削除する。
 */
void GFrameAnimationPanel_RemoveFrameAnimation( void *pSelf, GFrameAnimation* pRemoveFrameAnimation )
{
	GFrameAnimation *pFrameAnimation;
	GFrameAnimation *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRemoveFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	if( pFrameAnimation == NULL ){
		return;
	}

	if( pFrameAnimation == pRemoveFrameAnimation ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext ){
			GWGetVmt( GFrameAnimation_VMT, pNext )->SetPrevFrameAnimation( pNext, NULL);
		}
		((GFrameAnimationPanel*)pSelf)->pFrameAnimation = pNext;
		return;
	}

	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveFrameAnimation ){
			pPrev = GWGetVmt( GFrameAnimation_VMT, pRemoveFrameAnimation )->GetPrevFrameAnimation(pRemoveFrameAnimation);
			pNext = GWGetVmt( GFrameAnimation_VMT, pRemoveFrameAnimation )->GetNextFrameAnimation(pRemoveFrameAnimation);
			if( pNext )
			{
				GWGetVmt( GFrameAnimation_VMT, pNext )->SetPrevFrameAnimation(pNext, pPrev);
			}
			if( pPrev ){
				GWGetVmt( GFrameAnimation_VMT, pPrev )->SetNextFrameAnimation(pPrev, pNext);
			}
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_Create( void *pSelf, GBaseWindow *pParent )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GWGetGPanelVMT()->Create((GPanel*)pSelf, pParent ) == FALSE ){
		return FALSE;
	}

	GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->StartAutoPlayFrameAnimation( pSelf );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationPanel_DeleteAllChildren( void *pSelf )
{
	GFrameAnimation *pFrameAnimation,*pNext;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}

	GWGetGPanelVMT()->DeleteAllChildren( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCBaseWindow *pDeleteChild: ;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationPanel_DeleteChild( void * pSelf, GBaseWindow *pDeleteChild )
{
	unsigned short usID;
	GFrameAnimation *pFrameAnimation;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	
	usID = GWGetVmt( GBaseWindow_VMT, pDeleteChild )->GetID( pDeleteChild );
	pFrameAnimation = GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->FindFrameAnimation( pSelf, usID );
	if( NULL != pFrameAnimation ){
		GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->RemoveFrameAnimation( pSelf, pFrameAnimation );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
	}

	GWGetGPanelVMT()->DeleteChild( pSelf, pDeleteChild );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationPanel_Timer(  void * pSelf, unsigned short usTimerID )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;
	int nIsRun = FALSE;
	int nIsKeyFrame = FALSE;
	short nUpdate = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	switch( usTimerID ){
		case GSCREEN_FA_TIMER_ID:
			if( !((GFrameAnimationPanel*)pSelf)->ucIsAsync ){
				if(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus != GFA_STATUS_RUN) {
					return;
				}

				pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());


				/* 前回の実行結果の判定 */
				if(( ((GFrameAnimationPanel*)pSelf)->ucIsEnd == TRUE ) && ( ((GFrameAnimationPanel*)pSelf)->ucIsRepeat == FALSE )) {
					((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_END;

					/* 動作アニメーションの数を１減少 */
					((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum--;

					GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONSTOPFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, ((GFrameAnimationPanel*)pSelf)->ulFrameNo, ((GFrameAnimationPanel*)pSelf)->ulRepeatNum );
					((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
				}

				/* 繰り返し処理 */
				if( ((GFrameAnimationPanel*)pSelf)->ucIsRepeat == TRUE) {
					((GFrameAnimationPanel*)pSelf)->ucIsEnd = TRUE;
					/* 全てのアニメーションに対して繰り返し処理を実行 */
					pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
					while( pFrameAnimation != NULL ){
						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Repeat( pFrameAnimation ) == TRUE ) {
							((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
						}
						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ) {
							GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->UpdateFrame( pFrameAnimation, ((GFrameAnimation*)pFrameAnimation)->ulFrameNo );
						}

						pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
					}

					pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
					while( pFrameAnimation != NULL ){
						if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
							if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Repeat( pFrameAnimation ) == TRUE ) {
								((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
							}
							if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ){
								GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->UpdateFrame( pFrameAnimation, ((GFrameAnimation*)pFrameAnimation)->ulFrameNo );
							}
						}
						pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
					}

					if(((GFrameAnimationPanel*)pSelf)->ucIsEnd == TRUE) {
						((GFrameAnimationPanel*)pSelf)->ulRepeatNum = 0;
						((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_END;

						/* 動作アニメーションの数を１減少 */
						((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum--;
					}

					GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONSTOPFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, ((GFrameAnimationPanel*)pSelf)->ulFrameNo, ((GFrameAnimationPanel*)pSelf)->ulRepeatNum );

					((GFrameAnimationPanel*)pSelf)->ucIsRepeat = FALSE;
				}

				/* アニメーションの更新処理 */
				((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
				pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ){
						nIsRun = TRUE;

						nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Next( pFrameAnimation );
						if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
							((GFrameAnimationPanel*)pSelf)->ulRepeatNum = ((GFrameAnimation*)pFrameAnimation)->ulRepeatCount;
							((GFrameAnimationPanel*)pSelf)->ucIsRepeat = TRUE;
						}
						if(( nUpdate & GFA_UPDATE_END ) != 0) {
							((GFrameAnimationPanel*)pSelf)->ucIsEnd = TRUE;
						}
						if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
							nIsKeyFrame = TRUE;
						}

						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetLongestStatus( pFrameAnimation ) == TRUE ){
							((GFrameAnimationPanel*)pSelf)->ulFrameNo = ((GFrameAnimation*)pFrameAnimation)->ulFrameNo;
						}
					}

					pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
				}

				/* Frameが保持しているアニメーション(ウィンドウ)があれば開始する */
				pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
					if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ){
							nIsRun = TRUE;

							nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Next( pFrameAnimation );
							if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
								((GFrameAnimationPanel*)pSelf)->ulRepeatNum = ((GFrameAnimation*)pFrameAnimation)->ulRepeatCount;
								((GFrameAnimationPanel*)pSelf)->ucIsRepeat = TRUE;
							}
							if(( nUpdate & GFA_UPDATE_END ) != 0) {
								((GFrameAnimationPanel*)pSelf)->ucIsEnd = TRUE;
							}
							if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
								nIsKeyFrame = TRUE;
					}
						}
						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetLongestStatus( pFrameAnimation ) == TRUE ){
							((GFrameAnimationPanel*)pSelf)->ulFrameNo = ((GFrameAnimation*)pFrameAnimation)->ulFrameNo;
						}
					}

					pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
				}
				
				if((nIsRun == TRUE) && (((GFrameAnimationPanel*)pSelf)->ucAnimationStatus != GFA_STATUS_END)) {
					GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONNEXTFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, ((GFrameAnimationPanel*)pSelf)->ulFrameNo, nIsKeyFrame );
				}
			}else{
				pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) != GFA_STATUS_RUN ){
						pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
						continue;
					}

					/* 前回の実行結果の判定 */
					if(( pFrameAnimation->ucIsEnd == TRUE ) && ( pFrameAnimation->ucIsRepeat == FALSE )) {
						GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetStatus( pFrameAnimation, GFA_STATUS_END );

						/* 動作アニメーションの数を１減少 */
						((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum--;

						GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONSTOPFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, ((GFrameAnimationPanel*)pSelf)->ulFrameNo, ((GFrameAnimationPanel*)pSelf)->ulRepeatNum );
						((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
					}

					/* 繰り返し処理 */
					if( pFrameAnimation->ucIsRepeat == TRUE) {
						pFrameAnimation->ucIsEnd = TRUE;
						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Repeat( pFrameAnimation ) == TRUE ) {
							pFrameAnimation->ucIsEnd = FALSE;
						}
						if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ) {
							GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->UpdateFrame( pFrameAnimation, ((GFrameAnimation*)pFrameAnimation)->ulFrameNo );
						}
						if(pFrameAnimation->ucIsEnd == TRUE) {
							pFrameAnimation->ulRepeatCount = 0;
							GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetStatus( pFrameAnimation, GFA_STATUS_END );

							/* 動作アニメーションの数を１減少 */
							((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum--;
						}

						GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONSTOPFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, pFrameAnimation->ulFrameNo, pFrameAnimation->ulRepeatCount );
						pFrameAnimation->ucIsRepeat = FALSE;
					}

					/* アニメーションの更新処理 */
					pFrameAnimation->ucIsEnd = FALSE;

					nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Next( pFrameAnimation );
					if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
						pFrameAnimation->ucIsRepeat = TRUE;
					}
					if(( nUpdate & GFA_UPDATE_END ) != 0) {
						pFrameAnimation->ucIsEnd = TRUE;
					}
					if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
						nIsKeyFrame = TRUE;
					}

					if(GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) != GFA_STATUS_END) {
						GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONNEXTFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, pFrameAnimation->ulFrameNo, nIsKeyFrame );
					}

					pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
				}
			}

			break;
	}
	GWGetGPanelVMT()->Timer( pSelf, usTimerID );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	自動再生開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	自動再生が設定されているフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimationPanel_StartAutoPlayFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	
	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetAutoPlayStatus( pFrameAnimation ) == TRUE ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション選択処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	アニメーションID
 *
 *	<return>		:	処理結果
 *
 *	<description>	:	usIDで指定されるアニメーションを選択する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimationPanel_SetFrameAnimationSet( void *pSelf, const GFrameAnimationSetProperty *pAnimeSet )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	((GFrameAnimationPanel*)pSelf)->pFrameAnimationSet = (GFrameAnimationSetProperty *)pAnimeSet;

	return;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション選択処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	アニメーションID
 *
 *	<return>		:	処理結果
 *
 *	<description>	:	usIDで指定されるアニメーションを選択する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_SelectFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	GFrameAnimation *pNext;
	GFrame *pfafFrame;
	GFrameAnimationProperty *pfapAnimation;
	unsigned long ulLastFrameNo = 0;
	unsigned long ulFrameNo = 0;
	GFrameAnimation *pLastAnimation = NULL;
	unsigned char ucType,ucPlane;
	unsigned char ucAsync = 0;
	int i;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus == GFA_STATUS_RUN) {
		return GFA_RESULT_PLAY;
	}

    /* 選択対象アニメーションのプロパティがデータを持たない場合は、 */
    /* 選択失敗として、戻り値をFALSEとする。 */
	pfapAnimation = (GFrameAnimationProperty *)(((GFrameAnimationPanel*)pSelf)->pFrameAnimationSet[usID].pgfaProperty);
	if( pfapAnimation[1].usID == 0xffff) {
	    return FALSE;
	}

	/* 既に選択済みの場合、既存のアニメーションを全て削除する */
	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}
	/* 削除したアニメーションをNULLクリアする */
	((GFrameAnimationPanel*)pSelf)->pFrameAnimation = NULL;

	/* Frameが保持しているアニメーション(ウィンドウ)があれば削除する */
	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			GWGetVmt( GFrameAnimationFrame_VMT, pfafFrame )->RemoveFrameAnimation( pfafFrame, pFrameAnimation );
 			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
 			GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
 			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation ); 
 			GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		}
		pFrameAnimation = pNext;
	}

	/* アニメーションの登録処理 */
	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->SetPriority( GWGetScreen(), ((GFrameAnimationPanel*)pSelf)->pFrameAnimationSet[usID].ucPriority );
	i = 1;
	while( pfapAnimation[i].usID != 0xffff) {
		pFrameAnimation = (GFrameAnimation*)GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->CreateFrameAnimationInstance( GWGetScreen(), GFRAMEANIMATION, (GFrameAnimation*)&pfapAnimation[i], 0, NULL, ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane  );
		if(pfapAnimation[i].ucObjectType == GFA_OBJECT_TYPE_CONTROL) {
			GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->AddFrameAnimation( pSelf, pFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT,pFrameAnimation )->Create( pFrameAnimation, GWGetVmt( GFrameAnimationPanel_VMT,pSelf )->GetChild( pSelf, pfapAnimation[i].usID ) );
		} else {
			GWGetVmt( GFrameAnimationFrame_VMT, pfafFrame )->AddFrameAnimation( pfafFrame, pFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT,pFrameAnimation )->Create( pFrameAnimation, ((GBaseWindow *)pSelf)->pParent );
		}

		/* 最終フレームを持つアニメーションの判定*/
		ulFrameNo = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetLastFrameNo( pFrameAnimation );
		if( ulFrameNo >= ulLastFrameNo ) {
			/* 追加アニメーションの方が長い */
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetLongestStatus( pFrameAnimation, TRUE );
			if(pLastAnimation != NULL) {
				GWGetVmt( GFrameAnimation_VMT, pLastAnimation )->SetLongestStatus( pLastAnimation, FALSE );
			}
			ulLastFrameNo = ulFrameNo;
			pLastAnimation = pFrameAnimation;
		}
		
		i++;
	}

	/* いったん同期状態を保持し同期に設定 */
	ucAsync = GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf );
	GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->SetAsyncAnimationStatus( pSelf, FALSE );

	GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->ResetFrameAnimation( pSelf );
	
	/* 元に戻す */
	GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->SetAsyncAnimationStatus( pSelf, ucAsync );

	((GFrameAnimationPanel*)pSelf)->usAnimationID = usID;

	((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_STOP;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	再生開始するコントロール・図形ID
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_StartFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;
	short nUpdate = FALSE;
	int nIsKeyFrame = FALSE;
	int nIsRun = FALSE;
	GSystemTime pNowTime;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}

	switch(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus) {
		case GFA_STATUS_RUN:
			return GFA_RESULT_PLAY;
			break;
		case GFA_STATUS_PAUSE:
			return GFA_RESULT_STOP;
			break;
		case GFA_STATUS_END:
			return GFA_RESULT_END;
			break;
		default:
			break;
	}

	/* 終了判定の変数を初期化 */
	((GFrameAnimationPanel*)pSelf)->ucIsEnd = FALSE;
	((GFrameAnimationPanel*)pSelf)->ucIsRepeat = FALSE;
	((GFrameAnimationPanel*)pSelf)->ulFrameNo = 0;
	((GFrameAnimationPanel*)pSelf)->ulRepeatNum = 0;

	/* 動作アニメーションの数を１増加 */
	((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum++;

    /* 現在時刻の取得とScreenへの設定 */

	if( GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetPriority( GWGetScreen() ) == GFA_PRIORITY_TIME ) {
    	GEGetSystemTime( &pNowTime );
    	((GFrameAnimationScreen *)GWGetScreen())->stPrevUpdateTime = pNowTime;
    }

	/* Panelが保持しているアニメーション(コントロール)を全て開始する */
	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		nIsRun = TRUE;
		nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );

		if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
			nIsKeyFrame = TRUE;
		}
		
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	/* Frameが保持しているアニメーション(ウィンドウ)があれば開始する */
	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			nIsRun = TRUE;
			nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );
			if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
				nIsKeyFrame = TRUE;
			}
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	if( nIsRun == TRUE ) {
		GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONNEXTFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, 1, nIsKeyFrame );
		((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_RUN;
		return TRUE;
	}


	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	初期フレームに戻すコントロール・図形ID
 *
 *	<return>		:	FALSE:リセット失敗
 *						TRUE:リセット成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_ResetFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus) {
		case GFA_STATUS_STOP:
			return GFA_RESULT_INIT;
			break;
		case GFA_STATUS_RUN:
			return GFA_RESULT_PLAY;
			break;
		default:
			break;
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Reset( pFrameAnimation );
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Reset( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_STOP;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生停止
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_StopFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	return FALSE;
	}
#endif
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus) {
		case GFA_STATUS_STOP:
			return GFA_RESULT_INIT;
			break;
		case GFA_STATUS_PAUSE:
			return GFA_RESULT_STOP;
			break;
		case GFA_STATUS_END:
			return GFA_RESULT_END;
			break;
		default:
			break;
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Stop( pFrameAnimation );
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Stop( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_PAUSE;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生再開処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_ResumeFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(((GFrameAnimationPanel*)pSelf)->ucAnimationStatus) {
		case GFA_STATUS_STOP:
			return GFA_RESULT_INIT;
			break;
		case GFA_STATUS_RUN:
			return GFA_RESULT_PLAY;
			break;
		case GFA_STATUS_END:
			return GFA_RESULT_END;
			break;
		default:
			break;
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Resume( pFrameAnimation );
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Resume( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	((GFrameAnimationPanel*)pSelf)->ucAnimationStatus = GFA_STATUS_RUN;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	指定のIDを持つコントロール・図形のフレームアニメーションを取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:再生するコントロール・図形ID
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	指定のIDを持つコントロール・図形のフレームアニメーションを取得する。
 *
 */
GFrameAnimation* GFrameAnimationPanel_FindFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			return pFrameAnimation;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
	return NULL;
}

/* #define VVRAM_MARGIN 10 */
#define VVRAM_MARGIN 0
/*
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *						2005.03.03	K. Hara
 *						- エフェクト時に外周線の幅が考慮されていなかったので対策を実施
 *						- grRefreshRectが初期化されておらず不具合になる可能性があった
 *						  ので初期化を実施
 *
 *						2005.03.09	K. Hara
 *						- 外周線の幅分、座標系をオフセットさせる位置が不正で、αプレーン
 *						  がオフセットされていなかった不具合を対策
 *
 *						2005.07.25	K. Hara
 *						- アニメーション用イメージキャッシュバッファがロケール切換の際
 *						  にフラッシュ(更新)されていなかったため、表示上ロケールが切換わ
 *						- らなかった不具合を対策
 *
 */
void GFrameAnimationPanel_DrawChildren( void *pSelf, GWDC *pDC )
{
	/* プラットフォーム側ハンドル情報				*/
	HGDRAW	hDraw;
	/* アニメーション用描画バッファ側ハンドル情報	*/
	GWDC *	pVDC = NULL;
	HGDRAW	hVDraw = NULL;
	HGVRAM	hVVram;

	void *pvItem,*pvBackup;
	GBaseWindow* pChild;
	GBaseWindow* pOverlapChild;
	GRect grBounds;
	GRect grOverlapBounds;
	GRect grClip;
	GRect grInceptRect;
	GFrameAnimation* pgfaFrameAnimation;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GRect grSrc;

	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	short nWidth;
	int nPlotPosition;
	int nPlotPositionPast;
	int nScreenWidth = 0;
	int nScreenHeight = 0;
	unsigned short *pFbRGB;
	unsigned char *pFbAlpha;
	int nIsBitBlt = TRUE;
	unsigned short	usPenSize;
	unsigned char ucUseColorMask;
	GColor gcRedMask,gcGreenMask,gcBlueMask;
	short	fChangeLocale =FALSE;		/* ロケール変更あり/なし	*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* プラットフォーム側ハンドル情報				*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);
	/* アニメーション用描画バッファ側ハンドル情報	*/
	hVVram = ((GFrameAnimationScreen *)GWGetScreen())->hVVram;

	/* アニメーション用描画バッファの幅・高さを取得	*/
	if( hVVram ){
		pVDC   = ((GFrameAnimationScreen *)GWGetScreen())->pVDC;
		hVDraw = GWGetVmt(GWDC_VMT, pVDC)->GetHGDRAW(pVDC);
		nScreenWidth  = hVVram->nWidth;
		nScreenHeight = hVVram->nHeight;
	}

	/* リストの検索位置を初期化		*/
	pvItem = FindFirstItemGBaseWindowList(&((GPanel *)pSelf)->pChildList);
	if(pvItem == NULL) {
		return;
	}

	/* クリッピング領域を取得 */
	GDGetClipRect(hDraw, &grClip);

	/* GPanel/GWindowからロケール変更の有り無しを取得する	*/
	if(((GBaseWindow *)pSelf)->usType == GPANEL) {
		fChangeLocale = ((GPanel *)pSelf)->fChangeLocale;
		if(fChangeLocale) {
			((GPanel *)pSelf)->fChangeLocale = FALSE;
		}
	}
	else if(((GBaseWindow *)pSelf)->usType == GWINDOW) {
		fChangeLocale = ((GWindow *)pSelf)->fChangeLocale;
		if(fChangeLocale) {
			((GWindow *)pSelf)->fChangeLocale = FALSE;
		}
	}

	/* リストの検索処理			*/
	while((pvItem = FindNextItemGBaseWindowList(&((GPanel *)pSelf)->pChildList, pvItem, &pChild)) != NULL) {

		/* ロケール変更が発生していれば、アニメーション用イメージキャッシュを	*/
		/* 強制的にフラッシュする												*/
		if(fChangeLocale) {
			GWGetVmt(GBaseWindow_VMT, pChild)->CleanImageData(pChild);
		}

		/* 非表示ならば次のコントロール・図形へ		*/
		if(GWGetVmt(GBaseWindow_VMT, pChild)->GetVisibleStatus(pChild) == FALSE) {
			continue;
		}

#ifndef	_DISABLE_GLAYER_
		/* コントロール・図形が存在するレイヤーが描画対象でなければ次のコントロール・図形へ	*/
		if(GWGetVmt(GScreen_VMT, GWGetScreen())->GetLayerStatus(GWGetScreen()) == TRUE) {
			if(GWGetVmt(GWDC_VMT, pDC)->GetLayer(pDC) != GWGetVmt(GBaseWindow_VMT, pChild)->GetLayerID(pChild)) {
				continue;
			}
		}
#endif/*_DISABLE_GLAYER_*/


		GWGetVmt(GBaseWindow_VMT, pChild)->GetBounds(pChild, &grBounds);
/* 2005.6.38> */
{
		short wx;
		wx = (short)max(hDraw->gptPenSize.nX , hDraw->gptPenSize.nY);
		wx /= 2;
		grBounds.nXmin = (short)(grBounds.nXmin - wx);  /* Grow rect */
		grBounds.nYmin = (short)(grBounds.nYmin - wx);
		grBounds.nXmax = (short)(grBounds.nXmax + wx);
		grBounds.nYmax = (short)(grBounds.nYmax + wx);
}
/* 2005.6.38< */

		/* アニメーション情報取得			*/
		pgfaFrameAnimation = GWGetVmt(GFrameAnimationPanel_VMT, pSelf)->FindFrameAnimation(pSelf, GWGetVmt(GBaseWindow_VMT, pChild)->GetID(pChild));
        if( pgfaFrameAnimation != NULL ) {
            /* アニメーションあり */
            if( GWGetVmt( GFrameAnimation_VMT, pgfaFrameAnimation )->GetAdvancedAnimationStatus( pgfaFrameAnimation ) != FALSE ) {
                /* 高度なアニメーションあり */
                /* 描画対象図形を囲む矩形座標値を取得	*/
                if(GWGetVmt(GBaseWindow_VMT, pChild)->MessageProcedure(pChild, GM_GETTRANSFORMBOUNDS, (long)&grBounds, 0) == FALSE) {
                    GWGetVmt(GBaseWindow_VMT, pChild)->GetBounds(pChild, &grBounds);
/* 2005.6.38> */
{
                    short wx;
                    wx = (short)max(hDraw->gptPenSize.nX , hDraw->gptPenSize.nY);
                    wx /= 2;
                    grBounds.nXmin = (short)(grBounds.nXmin - wx);  /* Grow rect */
                    grBounds.nYmin = (short)(grBounds.nYmin - wx);
                    grBounds.nXmax = (short)(grBounds.nXmax + wx);
                    grBounds.nYmax = (short)(grBounds.nYmax + wx);
}
/* 2005.6.38< */
        		}
        	}
        }

		/* 描画領域範囲内か確認					*/
		if(GRInceptRect(&grBounds, &grClip, &grInceptRect) == FALSE) {
			continue;
		}

		/**/
#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			if( GWGetVmt( GPanel_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetDrawForceStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE &&
						GWGetVmt( GBaseWindow_VMT, pChild)->GetRedrawStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
					continue;
				}
			}else{
				GWGetVmt( GBaseWindow_VMT, pChild)->SetDrawForceStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
			}
		}else{
#endif/*_DISABLE_GLAYER_*/
			if( GWGetVmt( GPanel_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE ) == FALSE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_DRAWFORCE ) == FALSE &&
						GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_REDRAW ) == FALSE ){
					continue;
				}
			}else{
				GWGetVmt( GBaseWindow_VMT, pChild)->SetStyleStatus( pChild, GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif/*_DISABLE_GLAYER_*/

#ifdef __EVENT_DEBUG__
		GEGetSystemTime( &gsst[nWrite] );
#endif /* __EVENT_DEBUG__ */

		/* オブジェクトの左上を原点とする	*/
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin(pDC, (short)-GWGetVmt(GBaseWindow_VMT, pChild)->GetXPosition(pChild),
													(short)-GWGetVmt(GBaseWindow_VMT, pChild)->GetYPosition(pChild));

		/*------------------------------------------*/
		/* 通常のコントロール･図形の場合			*/
		if( pgfaFrameAnimation == NULL ) {
			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);
		/*------------------------------------------*/
		/* 通常のアニメーションを使用するコントロール・図形の場合			*/
		} else if( GWGetVmt( GFrameAnimation_VMT, pgfaFrameAnimation )->GetAdvancedAnimationStatus( pgfaFrameAnimation ) == FALSE ) {
			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール・図形だが		*/
		/* サイズが描画バッファより大きい場合		*/
		} else if((pgfaFrameAnimation != NULL) &&
			((pChild->nWidth > nScreenWidth) || (pChild->nHeight > nScreenHeight))) {

			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール・図形の場合	*/
		} else {
			if (pVDC == NULL) {
				return;
			}
			if (hVDraw == NULL) {
				return;
			}
			/* エフェクト状態管理用変数初期化	*/
			GDMZeroClear(&gbSrc, sizeof(GBitBltSrc ));
			GDMZeroClear(&gbDest, sizeof(GBitBltDest));

			/* 外周線の幅を取得					*/
			usPenSize = GetPenSize(pChild);

			/* オブジェクト座標を取得			*/
			GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grSrc );
			gbSrc.nX = 0;
			gbSrc.nY = 0;
			gbSrc.nWidth  = (short)(grSrc.nXmax - grSrc.nXmin + 1);
			gbSrc.nHeight = (short)(grSrc.nYmax - grSrc.nYmin + 1);

			/* 外周線の幅をパラメータに反映		*/
			ReflectPenSizeToSrcParam(&gbSrc, usPenSize);

			gbDest.geDrawMode.ucDrawingMode = GRASTER_OPERATION_COPY;
			nIsBitBlt = TRUE;

			/* 仮想VRAM内の使用する範囲を算出	*/
			nXmax = (short)min((grSrc.nXmax - grSrc.nXmin + usPenSize), (nScreenWidth  - 1));
			nYmax = (short)min((grSrc.nYmax - grSrc.nYmin + usPenSize), (nScreenHeight - 1));
			nX = nXmin = 0;
			nY = nYmin = 0;
			nWidth  = (short)(nXmax - nXmin + 1);

			/* 仮想VRAM内の使用範囲をゼロクリアする	*/
			nPlotPosition = nYmin * nScreenWidth + nXmin;
			pFbRGB   = (unsigned short*)hVVram->pcFrameBuffer;
			pFbAlpha = (unsigned char *)hVVram->pcAlphaFrameBuffer;
			for(nY = nYmin; nY <= nYmax; nY++) {
				GDMZeroClear(&pFbRGB  [nPlotPosition], sizeof(unsigned short) * nWidth);
				GDMZeroClear(&pFbAlpha[nPlotPosition], sizeof(unsigned char ) * nWidth);
				nPlotPosition += nScreenWidth;
			}

			/* 文字透明度有無フラグ初期化		*/
			hVDraw->ucHasTextAlpha = 0;
			hVDraw->ucHasTextShade = 0;

#ifndef	_DISABLE_GLAYER_
			pVDC->usLayer = 0xFFFF;
#endif/*_DISABLE_GLAYER_*/

			/* プラットフォーム側のカラーマスクをアニメーション用バッファ側に反映	*/
			GDGetColorMask(hDraw , &ucUseColorMask, &gcRedMask, &gcGreenMask, &gcBlueMask );
			GDSetColorMask(hVDraw,  ucUseColorMask,  gcRedMask,  gcGreenMask,  gcBlueMask );

			/* フレームアニメーション用描画コンテキストに対して、外周線の幅	*/
			/* 分のオフセット値を設定する									*/
			GWGetVmt(GWDC_VMT, pVDC)->OffsetOrigin(pVDC, (short)-(usPenSize/2), (short)-(usPenSize/2));

			/* フレームアニメーション描画前処理 */
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->BeforePaint(
								pgfaFrameAnimation, pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* アニメーション用イメージキャッシュバッファを一旦破棄する	*/
			/* 必要があるか否かをGFrameAnimationに問い合わせる			*/
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->IsCacheFlush(pgfaFrameAnimation)) {
				GWGetVmt(GBaseWindow_VMT, pChild)->CleanImageData(pChild);
			}

			/* 子オブジェクト描画				*/
			if(GWGetVmt(GBaseWindow_VMT, pChild)->GetImageData(pChild, hVVram, gbSrc) == NULL) {	/* キャッシュチェック	*/
				GRect grClient;
				GWGetVmt(GBaseWindow_VMT, pChild)->GetClientRect(pChild, &grClient);
				GDSetClipRect( hVDraw, &grClient );
				GWGetVmt(GBaseWindow_VMT, pChild)->Paint(pChild, pVDC);								/* 描画					*/
				GWGetVmt(GBaseWindow_VMT, pChild)->HoldImageData(pChild, hVVram, gbSrc);			/* キャッシュトライ		*/
			}

			/* 子オブジェクトのクライアント領域を取得し、転送先パラメータに設定 */
			{
			GRect	grClientRect;
			GWGetVmt(GControl_VMT, pChild)->GetClientRect(pChild, &grClientRect);
			GRMapToScreenRect(hDraw, &grClientRect);
			gbDest.nX      = grClientRect.nXmin;
			gbDest.nY      = grClientRect.nYmin;
			gbDest.nWidth  = (short)(grClientRect.nXmax - grClientRect.nXmin + 1);
			gbDest.nHeight = (short)(grClientRect.nYmax - grClientRect.nYmin + 1);
			}

			/* フレームアニメーション描画後処理 */
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation )->AfterPaint(
								pgfaFrameAnimation, pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* オフセット値を元に戻す			*/
			GWGetVmt(GWDC_VMT, pVDC)->OffsetOrigin(pVDC, (short)(usPenSize/2), (short)(usPenSize/2));

			/* 文字透明度有無フラグ判定			*/
			/* 文字列描画部分のα値は最上位bitがOnになっているため、bitblt処理前にクリアしておく */
			if(hVDraw->ucHasTextAlpha != 0) {
				nPlotPosition = nPlotPositionPast = nYmin * nScreenWidth + nXmin;
				for(nY = nYmin; nY <= nYmax; nY++) {
					for(nX = nXmin; nX <= nXmax; nX++) {
						pFbAlpha[nPlotPosition] = (unsigned char)(pFbAlpha[nPlotPosition] & 0x7f);
						nPlotPosition++;
					}
					nPlotPositionPast += nScreenWidth;
					nPlotPosition = nPlotPositionPast;
				}
			}

			/* クリッピング座標値再設定			*/
			gbDest.grClip = hDraw->grClipRect;
			if((gbDest.grClip.nXmax + 1) > hDraw->hSystemVram->nWidth) {
				gbDest.grClip.nXmax = (short)(hDraw->hSystemVram->nWidth - 1);
			}
			if((gbDest.grClip.nYmax + 1) > hDraw->hSystemVram->nHeight) {
				gbDest.grClip.nYmax = (short)(hDraw->hSystemVram->nHeight - 1);
			}

			/* BitBlt処理						*/
			if(nIsBitBlt == TRUE) {
				GDBitBltTransform(hVDraw, gbSrc, hDraw, gbDest);
			}
		}

		/* オフセット原点を元に戻す				*/
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin(pDC, GWGetVmt(GBaseWindow_VMT, pChild)->GetXPosition(pChild),
													GWGetVmt(GBaseWindow_VMT, pChild)->GetYPosition(pChild));

		pvBackup = pvItem;
		while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pOverlapChild )) != NULL ){
			if( GWGetVmt( GBaseWindow_VMT, pOverlapChild )->MessageProcedure( pOverlapChild, GM_GETTRANSFORMBOUNDS, (long)&grOverlapBounds, 0 ) == FALSE ){
				GWGetVmt( GBaseWindow_VMT, pOverlapChild)->GetBounds( pOverlapChild, &grOverlapBounds );
			}
			if( GRInceptRect( &grBounds, &grOverlapBounds, &grInceptRect ) ){
#ifndef	_DISABLE_GLAYER_
				if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
					GWGetVmt( GBaseWindow_VMT, pOverlapChild)->SetDrawForceStatusLayer( pOverlapChild,  GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
				}else{
#endif/*_DISABLE_GLAYER_*/
					GWGetVmt( GBaseWindow_VMT, pOverlapChild)->SetStyleStatus( pOverlapChild, GW_STYLE_DRAWFORCE, TRUE );
#ifndef	_DISABLE_GLAYER_
				}
#endif/*_DISABLE_GLAYER_*/
			}
		}
		pvItem = pvBackup;

#ifdef	__EVENT_DEBUG__
		GEGetSystemTime( &gest[nWrite] );
		if( ++nWrite == 500 ) nWrite = 0;
#endif/*__EVENT_DEBUG__*/
	}
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GPanelでは、座標位置に
 * 						ある子オブジェクトに対し、LButtonPress処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationPanel_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		if( GWGetVmt( GBaseWindow_VMT, pChild )->MessageProcedure( pChild, GM_GETTRANSFORMBOUNDS, (long)&grChild, 0 ) == FALSE ){
			GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		}
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetPrevLButtonPressObject(GWGetScreen())  
			&& GWGetVmt( GScreen_VMT, GWGetScreen() )->GetPrevLButtonPressObject(GWGetScreen()) != pChild ){
			continue;
		}
		/* オブジェクトが有効化確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-grChild.nXmin, (short)-grChild.nYmin ); 

			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( GWGetVmt( GBaseWindow_VMT, pChild)->PrePress( pChild, ulStatus, gptChild, &lReturnValue ) == TRUE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->LButtonPress( pChild, ulStatus, gptChild ) == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnLBPChild = pChild;
					((GPanel*)pSelf)->pActiveChild = pChild;
					GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
					return TRUE;
				}
			}else{
				if( lReturnValue == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnLBPChild = pChild;
					((GPanel*)pSelf)->pActiveChild = pChild;
					GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
					return TRUE;
				}else if( lReturnValue == PREPRESS_NORESPONSE ){
					/* 不感領域 */
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetConsumableStatus( pChild ) == TRUE ){
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GPanelオブジェクトで
 *						は、LButtonPressを行った子オブジェクトに対し、
 *						LButtonReleaseの処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationPanel_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GPanel*)pSelf)->pOnLBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	if( GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild )->MessageProcedure( ((GPanel*)pSelf)->pOnLBPChild, GM_GETTRANSFORMBOUNDS, (long)&grChild, 0 ) == TRUE ){
		/* 子オブジェクトの左上を原点として変換 */
		GPTOffsetPoint( &gptPoint, (short)-grChild.nXmin, (short)-grChild.nYmin ); 
	}else{
		/* 子オブジェクトの左上を原点として変換 */
		GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild )->GetXPosition(((GPanel*)pSelf)->pOnLBPChild), (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild )->GetYPosition( ((GPanel*)pSelf)->pOnLBPChild ) ); 
	}
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild)->LButtonRelease( ((GPanel*)pSelf)->pOnLBPChild,ulStatus, gptPoint );

	((GPanel*)pSelf)->pOnLBPChild = NULL;
}

void GFrameAnimationPanel_SetAsyncAnimationStatus( void *pSelf, unsigned char ucStatus )
{
	unsigned long ulFrameNo = 0;
	unsigned long ulLastFrameNo = 0;
	GFrameAnimation *pFrameAnimation = NULL;
	GFrameAnimation *pLastAnimation = NULL;

	/* Panelが保持しているアニメーション(コントロール)を全て停止する */
	if( ((GFrameAnimationPanel*)pSelf)->ucIsAsync == TRUE && ucStatus == FALSE ){
		pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
		while( pFrameAnimation != NULL ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Stop( pFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Reset( pFrameAnimation );

			/* 最終フレームを持つアニメーションの判定*/
			ulFrameNo = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetLastFrameNo( pFrameAnimation );
			if( ulFrameNo >= ulLastFrameNo ) {
				/* 追加アニメーションの方が長い */
				GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetLongestStatus( pFrameAnimation, TRUE );
				if(pLastAnimation != NULL) {
					GWGetVmt( GFrameAnimation_VMT, pLastAnimation )->SetLongestStatus( pLastAnimation, FALSE );
				}
				ulLastFrameNo = ulFrameNo;
				pLastAnimation = pFrameAnimation;
			}

			pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		}
	}else if( ((GFrameAnimationPanel*)pSelf)->ucIsAsync == FALSE && ucStatus == TRUE ){
		GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->StopFrameAnimation( pSelf );
		GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->ResetFrameAnimation( pSelf );

		pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
		while( pFrameAnimation != NULL ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetLongestStatus( pFrameAnimation, TRUE );
			pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		}
	}

	((GFrameAnimationPanel*)pSelf)->ucIsAsync = ucStatus;
}

unsigned char GFrameAnimationPanel_GetAsyncAnimationStatus( void *pSelf )
{
	return ((GFrameAnimationPanel*)pSelf)->ucIsAsync;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	再生開始するコントロール・図形ID
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_StartAsyncFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	short nUpdate = FALSE;
	int nIsKeyFrame = FALSE;
	int nIsRun = FALSE;
	GSystemTime pNowTime;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	/* Panelが保持しているアニメーション(コントロール)を全て開始する */
	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
		
	/* 現在時刻の取得とScreenへの設定 */
	if( pFrameAnimation != NULL ) {
		if( GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetPriority( GWGetScreen() ) == GFA_PRIORITY_TIME ) {
    			GEGetSystemTime( &pNowTime );
    			((GFrameAnimationScreen *)GWGetScreen())->stPrevUpdateTime = pNowTime;
			}
	}

	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			switch(pFrameAnimation->ucStatus) {
				case GFA_STATUS_RUN:
					return GFA_RESULT_PLAY;
					break;
				case GFA_STATUS_PAUSE:
					return GFA_RESULT_STOP;
					break;
				case GFA_STATUS_END:
					return GFA_RESULT_END;
					break;
				default:
					break;
			}

			/* 動作アニメーションの数を１増加 */
			((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum++;

			nIsRun = TRUE;
			nUpdate = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );

			if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
				nIsKeyFrame = TRUE;
			}

			GWGetVmt( GBaseWindow_VMT, pSelf )->CallBackMessageProcedure( pSelf, GM_CB_ONNEXTFRAME, ((GFrameAnimationPanel*)pSelf)->usAnimationID, 1, nIsKeyFrame );
			pFrameAnimation->ucStatus = GFA_STATUS_RUN;

			return TRUE;
		}
		
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	初期フレームに戻すコントロール・図形ID
 *
 *	<return>		:	FALSE:リセット失敗
 *						TRUE:リセット成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_ResetAsyncFrameAnimation( void *pSelf, unsigned short usID  )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			switch( pFrameAnimation->ucStatus ) {
				case GFA_STATUS_STOP:
					return GFA_RESULT_INIT;
					break;
				case GFA_STATUS_RUN:
					return GFA_RESULT_PLAY;
					break;
				default:
					break;
			}

			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Reset( pFrameAnimation );
			return TRUE;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生停止
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_StopAsyncFrameAnimation( void *pSelf, unsigned short usID  )
{
	GFrameAnimation *pFrameAnimation;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	return FALSE;
	}
#endif
	
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			switch(pFrameAnimation->ucStatus) {
				case GFA_STATUS_STOP:
					return GFA_RESULT_INIT;
					break;
				case GFA_STATUS_PAUSE:
					return GFA_RESULT_STOP;
					break;
				case GFA_STATUS_END:
					return GFA_RESULT_END;
					break;
				default:
					break;
			}

			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Stop( pFrameAnimation );
			return TRUE;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生再開処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationPanel_ResumeAsyncFrameAnimation( void *pSelf, unsigned short usID  )
{
	GFrameAnimation *pFrameAnimation;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	
	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			switch(pFrameAnimation->ucStatus) {
				case GFA_STATUS_STOP:
					return GFA_RESULT_INIT;
					break;
				case GFA_STATUS_RUN:
					return GFA_RESULT_PLAY;
					break;
				case GFA_STATUS_END:
					return GFA_RESULT_END;
					break;
				default:
					break;
			}

			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Resume( pFrameAnimation );
			return TRUE;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを指定フレームから開始する。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:再生するコントロール・図形ID
 *						(i)unsigned long ulKeyFrame;			:開始キーフレーム
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定したキーフレームから開始する。
 *
 */
short GFrameAnimationPanel_RestartAsyncFrameAnimation( void *pSelf, unsigned short usID, unsigned long ulKeyFrame )
{
	GFrameAnimation *pFrameAnimation;
	GSystemTime pNowTime;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GFrameAnimationPanel_VMT, pSelf )->GetAsyncAnimationStatus( pSelf ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	((GFrameAnimationScreen *)GWGetScreen())->ulFrameAnimationNum++;

	/* 現在時刻の取得とScreenへの設定 */
	if( GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetPriority( GWGetScreen() ) == GFA_PRIORITY_TIME ) {
		GEGetSystemTime( &pNowTime );
		((GFrameAnimationScreen *)GWGetScreen())->stPrevUpdateTime = pNowTime;
    }

	pFrameAnimation = ((GFrameAnimationPanel*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Restart( pFrameAnimation,  ulKeyFrame );
			return TRUE;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}

	return FALSE;
}

/*
 *	<summary>		:	図形の外周線の幅を取得する
 *
 *	<parameter>		:	(i) GBaseWindow *pObject;	- 対象オブジェクト
 *
 *	<return>		:	外周線の幅[ピクセル]
 *
 *	<description>	:	オブジェクトのタイプを判定し、図形(GSHAPE_BASE/GLINESHAPE_BASE)だった
 *						場合には外周線の幅をオブジェクトから取得して戻り値として返す
 *						図形でない場合には外周線がないので必ず0を戻り値として返す
 *
 *	<histroy>		:  	2005.03.02	K. Hara
 *						- 新規作成
 *
 */
static unsigned short GetPenSize(GBaseWindow *pObject)
{
	unsigned short	usType;
	GColor			gcPenColor;		/* 外周線の色	*/
	unsigned short	usPenSize = 0;	/* 外周線の幅	*/

	/* 外周線の幅を取得 */
	usType = (unsigned short)(GWGetVmt(GBaseWindow_VMT, pObject)->GetType(pObject) & 0xF000);
															/* 最上位バイトのみ使用 */
	if(usType == GSHAPE_BASE) {
		/* 図形オブジェクトの場合 */
		gcPenColor = GWGetVmt(GShape_VMT, pObject)->GetPenColor(pObject);
															/* 外周線の色取得		*/
		if(gcPenColor != NO_DRAW) {	/* 外周線の色がNO_DRAWの場合は外周線なし		*/
			usPenSize = GWGetVmt(GShape_VMT, pObject)->GetPenSize(pObject);
		}
	}
	else if(usType == GLINESHAPE_BASE) {
		/* 線図形オブジェクトの場合 */
		gcPenColor = GWGetVmt(GLineShape_VMT, pObject)->GetPenColor(pObject);
															/* 外周線の色取得		*/
		if(gcPenColor != NO_DRAW) {	/* 外周線の色がNO_DRAWの場合は外周線なし		*/
			usPenSize = GWGetVmt(GLineShape_VMT, pObject)->GetPenSize(pObject);
		}
	}

	return usPenSize;
}

/*
 *	<summary>		:	外周線の幅をGBitBltSrcに反映
 *
 *	<parameter>		:	(i/o) GBitBltSrc *ptSrcParam;	- GBitBltSrc構造体
 *						(i)   unsigned short usPenSize;	- 外周線の幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定されたGBitBltSrc構造体内の座標値要素にに
 *						外周線の幅を反映する
 *
 *						【外周線に関する注意点】
 *						1.外周線の幅が奇数の場合は内/外均等に外周線が引かれる
 *						2.外周線の幅が偶数の場合には外側が1ピクセル太く引かれる
 *						3.polygon描画のロジックの問題(最終ラスタが描画されない)
 *						  で天地が1ピクセル足りなくなる
 *
 *	<histroy>		:  	2005.03.03	K. Hara
 *						- 新規作成
 *
 *						2005.03.24	K. Hara
 *						- 問題点3.を考慮した為にアニメーション時の表示サイズが
 *						  若干小さくなってしまっていた不具合を対策
 *
 */
void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize)
{
	short	sHalfSize;

	sHalfSize = (short)(usPenSize/2);

	ptSrcParam->nOriginX = (short)sHalfSize;
	ptSrcParam->nDrawWidth  = (short)(ptSrcParam->nWidth +(sHalfSize*2));

	ptSrcParam->nOriginY = (short)sHalfSize;
	ptSrcParam->nDrawHeight = (short)(ptSrcParam->nHeight+(sHalfSize*2));

	return;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationPanel_Delete( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;
	GFrame *pfafFrame;
	GFrameAnimation *pNext;
	unsigned char ucType,ucPlane;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* Frameが保持しているアニメーション(ウィンドウ)があれば削除する */
	pfafFrame = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetFrame(GWGetScreen());
	pFrameAnimation = ((GFrameAnimationFrame*)pfafFrame)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		if( pFrameAnimation->pBaseWindow == ((GBaseWindow *)pSelf)->pParent ) {
			GWGetVmt( GFrameAnimationFrame_VMT, pfafFrame )->RemoveFrameAnimation( pfafFrame, pFrameAnimation );
 			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
 			GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
 			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
 			GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		}
		pFrameAnimation = pNext;
	}

	GWGetGPanelVMT()->Delete( (GBaseWindow*)pSelf );
}
