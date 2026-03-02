#include <gscreen.h>
#include <gframeanimationpanel.h>
#include <gframeanimationscreen.h>

/*
	以下の関数群はWindows版GPIにメニューをつけるため補助的な処理を行う関数である。
	このため、Windows版以外では動作しないよう#ifdef WIN32 ～ #endifでくくる。
*/
#ifdef WIN32

/* サポート関数群 */
/* パネル切換 */
short GPIMSShowPanel( unsigned short usPanelNo )
{
	return GWGetVmt( GScreen_VMT, GWGetScreen() )->ShowPanel( GWGetScreen(), usPanelNo );
}

void GPIMSCreateGWindow( unsigned short usWindowNo )
{
	GWGetVmt( GScreen_VMT, GWGetScreen() )->CreateGWindow( GWGetScreen(), usWindowNo );
}

signed short GPIMSCloseGWindow( unsigned short usWindowNo )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GPanel *pPanel = NULL;

	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetFrame( GWGetScreen() );
	if( !pFrame ){
		/* 指定のウィンドウが見つかりませんでした */
		return FALSE;
	}
	pWindow = (GWindow*)GWGetVmt( GFrame_VMT, pFrame )->GetChild( pFrame, (unsigned short)(usWindowNo+1) );
	if( !pWindow ){
		/* 指定のウィンドウが見つかりませんでした */
		return FALSE;
	}
	
	pPanel = (GPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
	GWGetVmt( GPanel_VMT, pPanel )->Close( pPanel );
	
	return TRUE;
}

signed short GPIMSIsShowPanel( unsigned short usPageNo )
{
	GPanel *pPanel = NULL;

	/* 現在表示中のパネルかどうか確認 */
	pPanel = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetPanel( GWGetScreen() );
	if( !pPanel ){
		return FALSE;
	}
	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) == ( usPageNo+1 ) ){
		return TRUE;
	}
	return FALSE;
}

signed short GPIMSIsShowWindow( unsigned short usPageNo )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	
	/* 現在表示中のウィンドウかどうか確認 */
	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetFrame( GWGetScreen() );
	if( !pFrame ){
		/* 指定のウィンドウが見つかりませんでした */
		return FALSE;
	}
	if( GWGetVmt( GFrame_VMT, pFrame )->GetChild( pFrame, (unsigned short)(usPageNo + 1) ) ){
		return TRUE;
	}
	return FALSE;
}

signed short GPIMSSelectAnimation( unsigned short usPageNo, unsigned short usAnimationNo )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GFrameAnimationPanel *pPanel = NULL;
	
	pPanel = (GFrameAnimationPanel*)GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( !pPanel ){
		return FALSE;
	}

	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) != ( usPageNo + 1) ){
		/* ウィンドウ */
		
		/* ウィンドウ管理クラスの取得 */
		pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );

		/* ウィンドウの取得 */
		pWindow = (GWindow*)GWGetVmt( GFrame_VMT, pFrame )->GetChild( pFrame, (unsigned short)(usPageNo + 1) );
		if( pWindow != NULL ){
			pPanel = (GFrameAnimationPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
		}else{
			pPanel = NULL;
		}
	}
	
	if( pPanel == NULL){
		return FALSE;
	}
	
	GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );
	GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->ResetFrameAnimation( pPanel );
	GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->SelectFrameAnimation( pPanel, usAnimationNo );
	return TRUE;
}

signed short GPIMSStartAnimation( void )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GFrameAnimationPanel *pPanel = NULL;
	GBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;
	
	pPanel = (GFrameAnimationPanel*)GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( pPanel ){
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StartFrameAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );

	/* ウィンドウリストの取得 */
	pChildList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( pChildList )) == NULL ){
		return FALSE;
	}

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( pChildList, pvItem, (GBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GFrameAnimationPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
		if( pPanel ){
			GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StartFrameAnimation( pPanel );
		}
	}

	return TRUE;
}

signed short GPIMSStopAnimation( void )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GFrameAnimationPanel *pPanel = NULL;
	GBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;
	
	pPanel = (GFrameAnimationPanel*)GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( pPanel ){
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->ResetFrameAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );

	/* ウィンドウリストの取得 */
	pChildList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( pChildList )) == NULL ){
		return FALSE;
	}

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( pChildList, pvItem, (GBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GFrameAnimationPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
		if( pPanel ){
			GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );
			GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->ResetFrameAnimation( pPanel );
		}
	}

	return TRUE;

}
unsigned short GPIMPlaySingleFrameAnimation( void* pPanel )
{
	GBaseWindow *pObject = NULL;
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GBaseWindowList *pChildList = NULL;
	GBaseWindowList *pWindowList = NULL;
	GFrameAnimationScreen* pScreen = NULL;
	void* pvItem = NULL;
	unsigned char ucOldPriority = GFA_PRIORITY_TIME;
		
	if( !pPanel ){
		return 0;
	}
	
	if(  ((GFrameAnimationPanel*)pPanel)->ucAnimationStatus == GFA_STATUS_PAUSE ){

		//save the old priority
		ucOldPriority = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetPriority( GWGetScreen() );
		
		//set frame as new priority
		GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->SetPriority( GWGetScreen(), GFA_PRIORITY_FRAME );
		
		//restart panel animation
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->ResumeFrameAnimation( pPanel );
		pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );
	
		/* 全コマ描画する */
		pObject = ((GScreen*)GWGetScreen())->pTimerObject;
		while( pObject != NULL ){
			GWGetVmt( GBaseWindow_VMT, pObject)->Timer( pObject, GSCREEN_FA_TIMER_ID );
			pObject = GWGetVmt( GBaseWindow_VMT, pObject)->GetNextTimerObject(pObject);
		}
		
		//resume priority
		GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->SetPriority( GWGetScreen(), ucOldPriority );

		//animation in panel be stopped
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );		
		return 1;
	}else if( ((GFrameAnimationPanel*)pPanel)->ucAnimationStatus == GFA_STATUS_STOP ){
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StartFrameAnimation( pPanel );
		//animation in panel be stopped
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );		
		return 1;		
	}	
	return 0;
}
signed short GPIMPauseAnimation( void* pPanel )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GBaseWindowList *pChildList = NULL;
	GBaseWindowList *pWindowList = NULL;
	void *pvItem = NULL;
	GFrameAnimationScreen* pScreen = NULL;
	unsigned char ucOldPriority = GFA_PRIORITY_TIME;
	
	if( !pPanel ){
		return 0;
	}
	//if status is run, pause the animation
	if( ((GFrameAnimationPanel*)pPanel)->ucAnimationStatus == GFA_STATUS_RUN ){
		//animation in panel be stopped
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->StopFrameAnimation( pPanel );
		return 1;
	}
	
	//if status is pause, restart animation
	if( ((GFrameAnimationPanel*)pPanel)->ucAnimationStatus == GFA_STATUS_PAUSE ){
		
		//save the old priority
		ucOldPriority = GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->GetPriority( GWGetScreen() );
		
		//set frame as new priority
		GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->SetPriority( GWGetScreen(), GFA_PRIORITY_FRAME );
		
		//restart panel animation
		GWGetVmt( GFrameAnimationPanel_VMT, pPanel )->ResumeFrameAnimation( pPanel );
				
		//restart timer
		GFrameAnimationScreen_Timer(  GWGetScreen(), GSCREEN_BASE_TIMER_ID );
		
		//resume priority
		GWGetVmt(GFrameAnimationScreen_VMT,GWGetScreen())->SetPriority( GWGetScreen(), ucOldPriority );
		return 1;
	}
	return 0;
}


signed short GPIMSPauseAnimation( void )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GFrameAnimationPanel *pPanel = NULL;
	GBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;
	
	pPanel = (GFrameAnimationPanel*)GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( pPanel ){
		GPIMPauseAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );

	/* ウィンドウリストの取得 */
	pChildList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( pChildList )) == NULL ){
		return FALSE;
	}

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( pChildList, pvItem, (GBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GFrameAnimationPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
		if( pPanel ){
			GPIMPauseAnimation( pPanel );
		}
	}

	return TRUE;
}

signed short GPIMSSingleFramePlayAnimation( void )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GFrameAnimationPanel *pPanel = NULL;
	GBaseWindowList *pChildList = NULL;
	void *pvItem = NULL;
	
	pPanel = (GFrameAnimationPanel*)GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( pPanel ){
		GPIMPlaySingleFrameAnimation( pPanel );
	}
	/* ウィンドウ管理クラスの取得 */
	pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );

	/* ウィンドウリストの取得 */
	pChildList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( pChildList )) == NULL ){
		return FALSE;
	}

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( pChildList, pvItem, (GBaseWindow**)&pWindow )) != NULL ){
		pPanel = (GFrameAnimationPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
		if( pPanel ){
			GPIMPlaySingleFrameAnimation( pPanel );
		}
	}

	return TRUE;
}


signed short GPIMImplementGUIScenario( unsigned short usPageNo, unsigned short usScenarioNo, short bDependPanel )
{
	GFrame *pFrame = NULL;
	GWindow *pWindow = NULL;
	GPanel *pPanel = NULL;
	GFrameAnimationScreen* pScreen = NULL;
	GBaseWindowList *pChildList = NULL;
	void* pvItem = NULL;

	pScreen = (GFrameAnimationScreen*)GWGetScreen();


	pPanel = GWGetVmt( GScreen_VMT, GWGetScreen())->GetPanel( GWGetScreen() );
	if( pPanel == NULL ){
		return FALSE;
	}
	
	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) != ( usPageNo + 1) ){
		
		/* ウィンドウ管理クラスの取得 */
		pFrame = GWGetVmt( GScreen_VMT, GWGetScreen())->GetFrame( GWGetScreen() );
		if( pFrame == NULL ){
			return FALSE;
		}

		pChildList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );
		
		/* リストの検索位置を初期化 */
		if( (pvItem = FindLastItemGBaseWindowList( pChildList )) == NULL ){
			return FALSE;
		}
		
		/* リストの検索処理 */
		while( (pvItem = FindPrevItemGBaseWindowList( pChildList, pvItem, (GBaseWindow**)&pWindow )) != NULL ){
			pPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
			if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) == ( usPageNo + 1) ){
				break;
			}
		}
				
		
	}
	
	//send message for implement scenario
	if( bDependPanel ){
		GESetEvent( GECreateEventMessage( GM_SCENARIO_EXEC, NULL, (long)pPanel, usScenarioNo ) , FALSE );
	}else{
		GESetEvent( GECreateEventMessage( GM_SCENARIO_EXEC, NULL, NULL, usScenarioNo ) , FALSE );		
	}
	
	return TRUE;
}

signed short GPIMUpdate( unsigned char ucNewLocale )
{
	if( !GRCSetLocale( ucNewLocale ) ){
		return FALSE;
	}
	GScreen_AddRefreshRect( GWGetScreen(), NULL, FALSE );
	return TRUE;
}

unsigned short GPIMGetCurrentLocale()
{
	return GRCGetLocale();
}


#endif /* WIN32 */
