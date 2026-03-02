#include <gcscreen.hpp>
#include <gcframeanimationpanel.hpp>
#include <GCFrameAnimationScreen.hpp>
/*
	以下の関数群はWindows版GPIにメニューをつけるため補助的な処理を行う関数である。
	このため、Windows版以外では動作しないよう#ifdef WIN32 ～ #endifでくくる。
*/
#ifdef WIN32

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

/* サポート関数群 */

/* [ILCD][FB-354] T.Sota 2008/01/02 >> */
/* パネル切換 */
short GPIMSShowPanel( unsigned short usPanelNo )
{
	return GCWGetScreen()->ShowPanel( usPanelNo );
}
/* [ILCD][FB-354] T.Sota 2008/01/02 << */
/* ウィンドウオープン */
void GPIMSCreateGWindow( unsigned short usWindowNo )
{
	GCWGetScreen()->CreateGWindow( usWindowNo );
}

/* ウィンドウクローズ */
signed short GPIMSCloseGWindow( unsigned short usWindowNo )
{
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;

	pFrame = GCWGetScreen()->GetFrame();
	if( !pFrame ){
		/* 指定のウィンドウが見つかりませんでした */
		return FALSE;
	}
	pWindow = (GCWindow*)pFrame->GetChild( usWindowNo+1 );
	if( !pWindow ){
		/* 指定のウィンドウが見つかりませんでした */
		return FALSE;
	}
	pWindow->GetPanel()->Close();

	return TRUE;
}

/* 表示中のパネルか確認 */
signed short GPIMSIsShowPanel( unsigned short usPageNo )
{
	/* 現在表示中のパネルかどうか確認 */
	// [ILCD] [その他-006] Hanbo 2007.12.04 >>
	if( !GCWGetScreen() || !GCWGetScreen()->GetPanel() ){
		return FALSE;
	}
	// [ILCD] [その他-006] Hanbo 2007.12.04 <<
	if( GCWGetScreen()->GetPanel()->GetID() == ( usPageNo + 1 ) ){
		return TRUE;
	}
	return FALSE;
}

/* 表示中のウィンドウか確認 */
signed short GPIMSIsShowWindow( unsigned short usPageNo )
{
	GCFrame *pFrame = NULL;
	
	/* ウィンドウ管理クラスの取得 */
	pFrame = GCWGetScreen()->GetFrame();
	if( (GCWindow*)pFrame->GetChild( usPageNo+1 ) ){
		return TRUE;
	}
	return FALSE;
}

/* アニメーション選択 */
signed short GPIMSSelectAnimation( unsigned short usPageNo, unsigned short usAnimationNo )
{
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationPanel *pPanel = NULL;
	
	pPanel = (GCFrameAnimationPanel*)GCWGetScreen()->GetPanel();
	// [ILCD] [その他-006] Hanbo 2007.12.04 >>
	if( !pPanel ){
		return FALSE;
	}
	// [ILCD] [その他-006] Hanbo 2007.12.04 <<
	if( pPanel->GetID() != (usPageNo + 1) ){
		/* ウィンドウ管理クラスの取得 */
		pFrame = GCWGetScreen()->GetFrame();
		
		pWindow = (GCWindow*)pFrame->GetChild( usPageNo + 1 );
		if( pWindow != NULL ){
			pPanel = (GCFrameAnimationPanel*)pWindow->GetPanel();
		}else{
			pPanel = NULL;
		}
	}
	
	if( pPanel == NULL ){
		return FALSE;
	}
	
	pPanel->StopFrameAnimation();
	pPanel->ResetFrameAnimation();
	pPanel->SelectFrameAnimation( usAnimationNo );
	return TRUE;
}

/* アニメーション開始 */
signed short GPIMSStartAnimation( void )
{
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationPanel *pPanel = NULL;
	GCBaseWindowList *pWindowList = NULL;
	
	pPanel = (GCFrameAnimationPanel*)GCWGetScreen()->GetPanel();
	if( pPanel ){
		pPanel->StartFrameAnimation();
	}

	/* ウィンドウリスト取得 */
	pWindowList = GCWGetScreen()->GetFrame()->GetChildList();

	/* リストの検索位置を初期化 */
	if( pWindowList->FindLastItem() == FALSE ){
		return TRUE;
	}
	
	/* リストの検索処理 */
	if( pWindowList->FindPrevItem( (GCBaseWindow**)&pWindow ) == TRUE ){
		pPanel = (GCFrameAnimationPanel*)pWindow->GetPanel();
		if( pPanel ){
			pPanel->StartFrameAnimation();
		}
	}


	return TRUE;
}

/* アニメーション終了 */
signed short GPIMSStopAnimation( void )
{
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationPanel *pPanel = NULL;
	GCBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;

	pPanel = (GCFrameAnimationPanel*)GCWGetScreen()->GetPanel();
	if( pPanel ){
		pPanel->StopFrameAnimation();
		pPanel->ResetFrameAnimation();
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GCWGetScreen()->GetFrame();

	/* ウィンドウリストの取得 */
	pChildList = pFrame->GetChildList();

	/* リストの検索位置を初期化 */
	if( (pChildList->FindLastItem()) == NULL ){
		return FALSE;
	}
	
	/* リストの検索処理 */
	while( (pChildList->FindPrevItem( (GCBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GCFrameAnimationPanel*)pWindow->GetPanel();
		if( pPanel ){
		pPanel->StopFrameAnimation();
		pPanel->ResetFrameAnimation();
		}
	}
	
	return TRUE;

}

// [ILCD] [FB(2)-020] Hanbo 2007.1.9 >>
unsigned short GPIMPlaySingleFrameAnimation( void* pPanel )
{
	GCBaseWindow *pObject = NULL;
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationScreen* pScreen = NULL;
	unsigned char ucOldPriority = GFA_PRIORITY_TIME;
	if( !pPanel ){
		return 0;
	}
	pScreen = (GCFrameAnimationScreen*)GCWGetScreen();
	
	if( ((GCFrameAnimationPanel*)pPanel)->GetAnimationStatus() == GFA_STATUS_PAUSE ){

		//save the old priority
		ucOldPriority = pScreen->GetPriority( );		
		
		//set frame as new priority
		pScreen->SetPriority( GFA_PRIORITY_FRAME );
		
		//restart panel animation
		((GCFrameAnimationPanel*)pPanel)->ResumeFrameAnimation();
		
		
/* [ILCD][FB-179] T.Sota 2008/01/02 >> */
		/* 全コマ描画する */
		pObject = GCWGetScreen()->GetTimerObject();
		while( pObject != NULL ){
			pObject->Timer(GSCREEN_FA_TIMER_ID );
			pObject = pObject->GetNextTimerObject();
		}
/* [ILCD][FB-179] T.Sota 2008/01/02 >> */
		
		//resume priority
		pScreen->SetPriority( ucOldPriority );

		//pause the animation again
		((GCFrameAnimationPanel*)pPanel)->StopFrameAnimation();
		
		return 1;
	}else if( ((GCFrameAnimationPanel*)pPanel)->GetAnimationStatus() == GFA_STATUS_STOP ){
		((GCFrameAnimationPanel*)pPanel)->StartFrameAnimation();
		
		//pause the animation
		((GCFrameAnimationPanel*)pPanel)->StopFrameAnimation();
		
		return 1;		
	}
	return 0;	
}

signed short GPIMPauseAnimation( void* pPanel )
{
	GCWindow *pWindow = NULL;
	unsigned char ucOldPriority = GFA_PRIORITY_TIME;
	GCFrameAnimationScreen* pScreen = NULL;
	pScreen = (GCFrameAnimationScreen*)GCWGetScreen();

	if( !pPanel ){
		return 0;
	}
	
	//if status is run, pause the animation
	if( ((GCFrameAnimationPanel*)pPanel)->GetAnimationStatus() == GFA_STATUS_RUN ){
		//animation in panel be stopped
		((GCFrameAnimationPanel*)pPanel)->StopFrameAnimation();
		return 1;
	}

	//if status is pause, restart animation
	if( ((GCFrameAnimationPanel*)pPanel)->GetAnimationStatus() == GFA_STATUS_PAUSE ){

		//save the old priority
		ucOldPriority = pScreen->GetPriority( );

		//set frame as new priority
		pScreen->SetPriority( GFA_PRIORITY_FRAME );
		
		//restart panel animation
		((GCFrameAnimationPanel*)pPanel)->ResumeFrameAnimation();
	
		//restart timer
		pScreen->Timer( GSCREEN_BASE_TIMER_ID );
		
		//resume priority
		pScreen->SetPriority( ucOldPriority );
	}	
	return 1;

}
// [ILCD] [FB(2)-020] Hanbo 2007.1.9 <<

// [ILCD] pause animation hanbo 20071011 >>
signed short GPIMSPauseAnimation( void )
{
	// [ILCD] [FB(2)-020] Hanbo 2007.1.9 >>
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationPanel *pPanel = NULL;
	GCBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;
	
	pPanel = (GCFrameAnimationPanel*)GCWGetScreen()->GetPanel(); 
	if( pPanel ){
		GPIMPauseAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
		pFrame = GCWGetScreen()->GetFrame();
		
	/* ウィンドウリストの取得 */
	pChildList = pFrame->GetChildList();
		
	/* リストの検索位置を初期化 */
	if( (pChildList->FindLastItem()) == NULL ){
		return FALSE;
		}
		
		/* リストの検索処理 */
		while( (pChildList->FindPrevItem( (GCBaseWindow**)&pWindow )) != NULL ){
			pPanel = ( GCFrameAnimationPanel* )pWindow->GetPanel();
			if( pPanel ){
			GPIMPauseAnimation( pPanel );
			}
		}
	return TRUE;
	// [ILCD] [FB(2)-020] Hanbo 2007.1.9 <<
}
// [ILCD]  pause animation hanbo 20071011 <<

// [ILCD] コマ送り animation hanbo 20071012 >>
signed short GPIMSSingleFramePlayAnimation( void )
{
	//[ILCD] [FB(2)-020] Hanbo 2007.1.9 >>
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCFrameAnimationPanel *pPanel = NULL;
	GCBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;

	pPanel = (GCFrameAnimationPanel*)GCWGetScreen()->GetPanel();
	if( pPanel ){
		GPIMPlaySingleFrameAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GCWGetScreen()->GetFrame();

	/* ウィンドウリストの取得 */
	pChildList = pFrame->GetChildList();

	/* リストの検索位置を初期化 */
	if( (pChildList->FindLastItem()) == NULL ){
		return FALSE;
	}
	
	/* リストの検索処理 */
	while( (pChildList->FindPrevItem( (GCBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GCFrameAnimationPanel*)pWindow->GetPanel();
		if( pPanel ){
			GPIMPlaySingleFrameAnimation( pPanel );
		}
	}	
	return TRUE;	
	//[ILCD] [FB(2)-020] Hanbo 2007.1.9 <<
}
// [ILCD] コマ送り animation hanbo 20071012 <<

// [ILCD] implement scenario hanbo 20071016 >>
signed short GPIMImplementGUIScenario( unsigned short usPageNo, unsigned short usScenarioNo, short bDependPanel )
{
	GCFrame *pFrame = NULL;
	GCWindow *pWindow = NULL;
	GCPanel *pPanel = NULL;
	GCFrameAnimationScreen* pScreen = NULL;
	//[ILCD] [FB-317] [FB-406]hanbo 2007.1.4 >>
	GCBaseWindowList *pChildList = NULL;

	if( bDependPanel ){
		GESetEvent( GECreateEventMessage( GM_SHOWPANEL, NULL, usPageNo, 0 ) , FALSE );
	}

	pScreen = (GCFrameAnimationScreen*)GCWGetScreen();
	if( !pScreen ){
		return FALSE;
	}

	pPanel = GCWGetScreen()->GetPanel();
	if( pPanel == NULL ){
		return FALSE;
	}
	
	if( pPanel->GetID() != (usPageNo + 1) ){
		
		/* ウィンドウ管理クラスの取得 */
		pFrame = GCWGetScreen()->GetFrame();
		
		/* ウィンドウリストの取得 */
		if( pFrame ){
			pChildList = pFrame->GetChildList();
		}
		
		/* リストの検索位置を初期化 */
		if( pChildList->FindLastItem() == FALSE ){
			return 1;
		}
		
		/* リストの検索処理 */
		while( pChildList->FindPrevItem( (GCBaseWindow**)&pWindow ) == TRUE ){
			pPanel = ( GCFrameAnimationPanel* )pWindow->GetPanel();

			if( pPanel->GetID() == (usPageNo + 1) ){
				break;
			}
			
		}
	}
	//[ILCD] [FB-317] [FB-406]hanbo 2007.1.4 <<
	//send message for implement scenario
	if( bDependPanel ){
		GESetEvent( GECreateEventMessage( GM_SCENARIO_EXEC, NULL, (long)pPanel, usScenarioNo ) , FALSE );
	}else{
		GESetEvent( GECreateEventMessage( GM_SCENARIO_EXEC, NULL, NULL, usScenarioNo ) , FALSE );		
	}
	
	return TRUE;
}
// [ILCD] implement scenario hanbo 20071016 <<

// [ILCD] set and refresh locale hanbo 20071022 >>
signed short GPIMUpdate( unsigned char ucNewLocale )
{
	if( !GRCSetLocale( ucNewLocale ) ){
		return FALSE;
	}
	GCBaseWindow* pScreen = (GCBaseWindow *)GCWGetScreen();
	if( !pScreen ){
		return FALSE;
	}
	pScreen->AddRefreshRect(  NULL, FALSE );
	return TRUE;
}
// [ILCD] set and refresh locale hanbo 20071022 <<

//[ILCD][FB-365]liulili 2007/12/29>>
unsigned short GPIMGetCurrentLocale()
{
	return GRCGetLocale();
}


//[ILCD][FB-365]liulili 2007/12/29<<
#ifdef	__cplusplus
};
#endif//__cplusplus

#endif  /* WIN32 */
