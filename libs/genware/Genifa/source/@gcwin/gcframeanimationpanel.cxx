#include <stdlib.h>
#include <string.h>
#include <gcframeanimationpanel.hpp>
#include <gcscreen.hpp>
#include <gcframeanimationscreen.hpp>
#include <gcshape.hpp>
#include <gclineshape.hpp>
#include <gprivate.h>

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定を行う。
 */
GCFrameAnimationPanel::GCFrameAnimationPanel()
{
	m_pFrameAnimation=NULL;
	m_pFrameAnimationSet = NULL;
	m_usAnimationID = 0;
	m_ucAnimationStatus = GFA_STATUS_STOP;

	m_ucIsEnd = FALSE;
	m_ucIsRepeat = FALSE;
	m_ulFrameNo = 0;
	m_ulRepeatNum = 0;
	m_ucIsAsync = FALSE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCFrameAnimationPanel::~GCFrameAnimationPanel()
{
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの追加
 *
 *	<parameter>		:	(i)GCFrameAnimation *pAddFrameAnimation;	:追加するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストに
 *						指定のフレームアニメーションを追加する。
 */
void GCFrameAnimationPanel::AddFrameAnimation( GCFrameAnimation* pAddFrameAnimation )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimation *pNext;

#ifdef CHECK_PARAMETER
	if (pAddFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrameAnimation = GCFrameAnimationPanel::m_pFrameAnimation;
	if( pFrameAnimation == NULL ){
		GCFrameAnimationPanel::m_pFrameAnimation = pAddFrameAnimation;
		pAddFrameAnimation->SetPrevFrameAnimation( NULL );
		pAddFrameAnimation->SetNextFrameAnimation( NULL );
		pAddFrameAnimation->SetLongestStatus( TRUE );
		return;
	}

	while( pFrameAnimation != NULL ){
		if( pFrameAnimation == pAddFrameAnimation ){
			return;
		}
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext == NULL ){
			pFrameAnimation->SetNextFrameAnimation( pAddFrameAnimation );
			pAddFrameAnimation->SetPrevFrameAnimation( pFrameAnimation );
			pAddFrameAnimation->SetNextFrameAnimation( NULL );
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの削除
 *
 *	<parameter>		:	(i)GCFrameAnimation *pRemoveFrameAnimation;	:削除するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストから
 *						指定のフレームアニメーションを削除する。
 */
void GCFrameAnimationPanel::RemoveFrameAnimation( GCFrameAnimation* pRemoveFrameAnimation )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimation *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pRemoveFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrameAnimation = GCFrameAnimationPanel::m_pFrameAnimation;
	if( pFrameAnimation == NULL ){
		return;
	}

	if( pFrameAnimation == pRemoveFrameAnimation ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext ){
			pNext->SetPrevFrameAnimation( NULL);
		}
		GCFrameAnimationPanel::m_pFrameAnimation = pNext;
		return;
	}

	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveFrameAnimation ){
			pPrev = pRemoveFrameAnimation->GetPrevFrameAnimation();
			pNext = pRemoveFrameAnimation->GetNextFrameAnimation();
			if( pNext )
			{
				pNext->SetPrevFrameAnimation( pPrev);
			}
			if( pPrev ){
				pPrev->SetNextFrameAnimation( pNext);
			}
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 */
short GCFrameAnimationPanel::Create( GCBaseWindow *pParent )
{
	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCPanel::Create( pParent ) == FALSE ){
		return FALSE;
	}

	StartAutoPlayFrameAnimation();

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 */
void GCFrameAnimationPanel::DeleteAllChildren()
{
	GCFrameAnimation *pFrameAnimation,*pNext;
	unsigned char ucType,ucPlane;

	pFrameAnimation = GCFrameAnimationPanel::m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pFrameAnimation->Delete();
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}

	GCPanel::DeleteAllChildren();
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	子オブジェクト削除処理。
 *
 *	<parameter>		:	(i)GCBaseWindow *pDeleteChild: ;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimationPanel::DeleteChild( GCBaseWindow *pDeleteChild )
{
	unsigned short usID;
	GCFrameAnimation *pFrameAnimation;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	
	usID = pDeleteChild->GetID();
	pFrameAnimation = FindFrameAnimation( usID );
	if( NULL != pFrameAnimation ){
		RemoveFrameAnimation( pFrameAnimation );
		pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pFrameAnimation->Delete();
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
	}

	GCPanel::DeleteChild( pDeleteChild );
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *
 */
void GCFrameAnimationPanel::Timer( unsigned short usTimerID )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrame *pfafFrame;
	int nIsRun = FALSE;
	int nIsKeyFrame = FALSE;
	short nUpdate = 0;

	switch( usTimerID ){
		case GSCREEN_FA_TIMER_ID:
			if( !m_ucIsAsync ){
				if(m_ucAnimationStatus != GFA_STATUS_RUN) {
					return;
				}

				pfafFrame = GCWGetScreen()->GetFrame();


				/* 前回の実行結果の判定 */
				if(( m_ucIsEnd == TRUE ) && ( m_ucIsRepeat == FALSE )) {
					m_ucAnimationStatus = GFA_STATUS_END;

					/* 動作アニメーションの数を１減少 */
					((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum--;

					CallBackMessageProcedure( GM_CB_ONSTOPFRAME, m_usAnimationID, m_ulFrameNo, m_ulRepeatNum );
					m_ucIsEnd = FALSE;
				}

				/* 繰り返し処理 */
				if( m_ucIsRepeat == TRUE) {
					m_ucIsEnd = TRUE;
					/* 全てのアニメーションに対して繰り返し処理を実行 */
					pFrameAnimation = m_pFrameAnimation;
					while( pFrameAnimation != NULL ){
						if( pFrameAnimation->Repeat() == TRUE ) {
							m_ucIsEnd = FALSE;
						}
						if( pFrameAnimation->GetStatus( ) == GFA_STATUS_RUN ) {
							pFrameAnimation->UpdateFrame( ((GCFrameAnimation*)pFrameAnimation)->m_ulFrameNo );
						}

						pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
					}

					pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
					while( pFrameAnimation != NULL ){
						if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
							if( pFrameAnimation->Repeat(  ) == TRUE ) {
								m_ucIsEnd = FALSE;
							}
							if( pFrameAnimation->GetStatus(  ) == GFA_STATUS_RUN ){
								pFrameAnimation->UpdateFrame( ((GCFrameAnimation*)pFrameAnimation)->m_ulFrameNo );
							}
						}
						pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
					}

					if(m_ucIsEnd == TRUE) {
						m_ulRepeatNum = 0;
						m_ucAnimationStatus = GFA_STATUS_END;

						/* 動作アニメーションの数を１減少 */
						((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum--;
					}

					CallBackMessageProcedure( GM_CB_ONSTOPFRAME, m_usAnimationID, m_ulFrameNo, m_ulRepeatNum );

					m_ucIsRepeat = FALSE;
				}

				/* アニメーションの更新処理 */
				m_ucIsEnd = FALSE;
				pFrameAnimation = m_pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( pFrameAnimation->GetStatus( ) == GFA_STATUS_RUN ){
						nIsRun = TRUE;

						nUpdate = pFrameAnimation->Next(  );
						if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
							m_ulRepeatNum = ((GCFrameAnimation*)pFrameAnimation)->m_ulRepeatCount;
							m_ucIsRepeat = TRUE;
						}
						if(( nUpdate & GFA_UPDATE_END ) != 0) {
							m_ucIsEnd = TRUE;
						}
						if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
							nIsKeyFrame = TRUE;
						}

						if( pFrameAnimation->GetLongestStatus(  ) == TRUE ){
							m_ulFrameNo = ((GCFrameAnimation*)pFrameAnimation)->m_ulFrameNo;
						}
					}

					pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
				}

				/* Frameが保持しているアニメーション(ウィンドウ)があれば開始する */
				pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
					if( pFrameAnimation->GetStatus(  ) == GFA_STATUS_RUN ){
							nIsRun = TRUE;

							nUpdate = pFrameAnimation->Next(  );
							if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
								m_ulRepeatNum = ((GCFrameAnimation*)pFrameAnimation)->m_ulRepeatCount;
								m_ucIsRepeat = TRUE;
							}
							if(( nUpdate & GFA_UPDATE_END ) != 0) {
								m_ucIsEnd = TRUE;
							}
							if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
								nIsKeyFrame = TRUE;
					}
						}
						if( pFrameAnimation->GetLongestStatus(  ) == TRUE ){
							m_ulFrameNo = ((GCFrameAnimation*)pFrameAnimation)->m_ulFrameNo;
						}
					}

					pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
				}
				
				if((nIsRun == TRUE) && (m_ucAnimationStatus != GFA_STATUS_END)) {
					CallBackMessageProcedure( GM_CB_ONNEXTFRAME, m_usAnimationID, m_ulFrameNo, nIsKeyFrame );
				}
			}else{
				pFrameAnimation = m_pFrameAnimation;
				while( pFrameAnimation != NULL ){
					if( pFrameAnimation->GetStatus(  ) != GFA_STATUS_RUN ){
						pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
						continue;
					}

					/* 前回の実行結果の判定 */
					if(( pFrameAnimation->m_ucIsEnd == TRUE ) && ( pFrameAnimation->m_ucIsRepeat == FALSE )) {
						pFrameAnimation->SetStatus( GFA_STATUS_END );

						/* 動作アニメーションの数を１減少 */
						((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum--;

						CallBackMessageProcedure( GM_CB_ONSTOPFRAME, m_usAnimationID, m_ulFrameNo, m_ulRepeatNum );
						m_ucIsEnd = FALSE;
					}

					/* 繰り返し処理 */
					if( pFrameAnimation->m_ucIsRepeat == TRUE) {
						pFrameAnimation->m_ucIsEnd = TRUE;
						if( pFrameAnimation->Repeat(  ) == TRUE ) {
							pFrameAnimation->m_ucIsEnd = FALSE;
						}
						if( pFrameAnimation->GetStatus(  ) == GFA_STATUS_RUN ) {
							pFrameAnimation->UpdateFrame( ((GCFrameAnimation*)pFrameAnimation)->m_ulFrameNo );
						}
						if(pFrameAnimation->m_ucIsEnd == TRUE) {
							pFrameAnimation->m_ulRepeatCount = 0;
							pFrameAnimation->SetStatus( GFA_STATUS_END );

							/* 動作アニメーションの数を１減少 */
							((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum--;
						}

						CallBackMessageProcedure( GM_CB_ONSTOPFRAME, m_usAnimationID, pFrameAnimation->m_ulFrameNo, pFrameAnimation->m_ulRepeatCount );
						pFrameAnimation->m_ucIsRepeat = FALSE;
					}

					/* アニメーションの更新処理 */
					pFrameAnimation->m_ucIsEnd = FALSE;

					nUpdate = pFrameAnimation->Next(  );
					if(( nUpdate & GFA_UPDATE_REPEAT) != 0 ) {
						pFrameAnimation->m_ucIsRepeat = TRUE;
					}
					if(( nUpdate & GFA_UPDATE_END ) != 0) {
						pFrameAnimation->m_ucIsEnd = TRUE;
					}
					if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
						nIsKeyFrame = TRUE;
					}

					if(pFrameAnimation->GetStatus( ) != GFA_STATUS_END) {
						CallBackMessageProcedure( GM_CB_ONNEXTFRAME, m_usAnimationID, pFrameAnimation->m_ulFrameNo, nIsKeyFrame );
					}

					pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
				}
			}

			break;
	}
	GCPanel::Timer( usTimerID );
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	自動再生開始処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	自動再生が設定されているフレームアニメーションを再生開始する。
 *
 */
void GCFrameAnimationPanel::StartAutoPlayFrameAnimation()
{
	GCFrameAnimation *pFrameAnimation;

	pFrameAnimation = GCFrameAnimationPanel::m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetAutoPlayStatus() == TRUE ){
			pFrameAnimation->Start();
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション選択処理
 *
 *	<parameter>		:	(i)unsigned short usID:	アニメーションID
 *
 *	<return>		:	処理結果
 *
 *	<description>	:	usIDで指定されるアニメーションを選択する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GCFrameAnimationPanel::SetFrameAnimationSet( const GFrameAnimationSetProperty *pAnimeSet )
{

	m_pFrameAnimationSet = (GFrameAnimationSetProperty *)pAnimeSet;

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
short GCFrameAnimationPanel::SelectFrameAnimation( unsigned short usID )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimation *pNext;
	GCFrameAnimationFrame *pfafFrame;
	GFrameAnimationProperty *pfapAnimation;
	unsigned long ulLastFrameNo = 0;
	unsigned long ulFrameNo = 0;
	GCFrameAnimation *pLastAnimation = NULL;
	unsigned char ucType,ucPlane;
	unsigned char ucAsync = 0;
	int i;

	if(m_ucAnimationStatus == GFA_STATUS_RUN) {
		return GFA_RESULT_PLAY;
	}

    /* 選択対象アニメーションのプロパティがデータを持たない場合は、 */
    /* 選択失敗として、戻り値をFALSEとする。 */
	pfapAnimation = (GFrameAnimationProperty *)(m_pFrameAnimationSet[usID].pgfaProperty);
	if( pfapAnimation[1].usID == 0xffff) {
	    return FALSE;
	}

	/* 既に選択済みの場合、既存のアニメーションを全て削除する */
	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation(  );
		pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pFrameAnimation->Delete(  );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}
	/* 削除したアニメーションをNULLクリアする */
	m_pFrameAnimation = NULL;

	/* Frameが保持しているアニメーション(ウィンドウ)があれば削除する */
	pfafFrame = (GCFrameAnimationFrame*)GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation(  );
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			pfafFrame->RemoveFrameAnimation( pFrameAnimation );
			pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
			GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
			pFrameAnimation->Delete(  );
			GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		}
		pFrameAnimation = pNext;
	}

	/* アニメーションの登録処理 */
	pfafFrame = (GCFrameAnimationFrame*)GCWGetScreen()->GetFrame();
	((GCFrameAnimationScreen*)GCWGetScreen())->SetPriority( m_pFrameAnimationSet[usID].ucPriority );
	i = 1;
	while( pfapAnimation[i].usID != 0xffff) {
		pFrameAnimation = (GCFrameAnimation*)((GCFrameAnimationScreen*)GCWGetScreen())->CreateFrameAnimationInstance( GFRAMEANIMATION, (GCFrameAnimation*)&pfapAnimation[i], 0, NULL, m_ucMemorySpaceType, m_ucMemorySpacePlane  );
		if(pfapAnimation[i].ucObjectType == GFA_OBJECT_TYPE_CONTROL) {
			AddFrameAnimation( pFrameAnimation );
			pFrameAnimation->Create( GetChild( pfapAnimation[i].usID ) );
		} else {
			pfafFrame->AddFrameAnimation( pFrameAnimation );
			pFrameAnimation->Create( m_pParent );
		}

		/* 最終フレームを持つアニメーションの判定*/
		ulFrameNo = pFrameAnimation->GetLastFrameNo( );
		if( ulFrameNo >= ulLastFrameNo ) {
			/* 追加アニメーションの方が長い */
			pFrameAnimation->SetLongestStatus( TRUE );
			if(pLastAnimation != NULL) {
				pLastAnimation->SetLongestStatus( FALSE );
			}
			ulLastFrameNo = ulFrameNo;
			pLastAnimation = pFrameAnimation;
		}
		
		i++;
	}

	/* いったん同期状態を保持し同期に設定 */
	ucAsync = GetAsyncAnimationStatus(  );
	SetAsyncAnimationStatus( FALSE );

	ResetFrameAnimation(  );
	
	/* 元に戻す */
	SetAsyncAnimationStatus( ucAsync );

	m_usAnimationID = usID;

	m_ucAnimationStatus = GFA_STATUS_STOP;

	return TRUE;
}


/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	再生開始処理
 *
 *	<parameter>		:	(i)unsigned short usID:	再生開始するコントロール・図形ID
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 */
short GCFrameAnimationPanel::StartFrameAnimation()
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimationFrame *pfafFrame;
	short nUpdate = FALSE;
	int nIsKeyFrame = FALSE;
	int nIsRun = FALSE;
	GSystemTime pNowTime;
	
	if( GetAsyncAnimationStatus() == TRUE ){
		return GFA_RESULT_ASYNC;	
	}

	switch(m_ucAnimationStatus) {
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
	m_ucIsEnd = FALSE;
	m_ucIsRepeat = FALSE;
	m_ulFrameNo = 0;
	m_ulRepeatNum = 0;

	/* 動作アニメーションの数を１増加 */
	((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum++;

    /* 現在時刻の取得とScreenへの設定 */

	if( ((GCFrameAnimationScreen*)GCWGetScreen())->GetPriority( ) == GFA_PRIORITY_TIME ) {
    	GEGetSystemTime( &pNowTime );
    	((GCFrameAnimationScreen *)GCWGetScreen())->m_stPrevUpdateTime = pNowTime;
    }

	/* Panelが保持しているアニメーション(コントロール)を全て開始する */
	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		nIsRun = TRUE;
		nUpdate = pFrameAnimation->Start();

		if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
			nIsKeyFrame = TRUE;
		}
		
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
	}

	/* Frameが保持しているアニメーション(ウィンドウ)があれば開始する */
	pfafFrame = (GCFrameAnimationFrame*)GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			nIsRun = TRUE;
			nUpdate = pFrameAnimation->Start();
			if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
				nIsKeyFrame = TRUE;
			}
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
	}

	if( nIsRun == TRUE ) {
		CallBackMessageProcedure( GM_CB_ONNEXTFRAME, m_usAnimationID, 1, nIsKeyFrame );
		m_ucAnimationStatus = GFA_STATUS_RUN;
		return TRUE;
	}


	return FALSE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	(i)unsigned short usID:	初期フレームに戻すコントロール・図形ID
 *
 *	<return>		:	FALSE:リセット失敗
 *						TRUE:リセット成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 */
short GCFrameAnimationPanel::ResetFrameAnimation()
{
	GCFrameAnimation *pFrameAnimation;
	GCFrame *pfafFrame;
	
	if( GetAsyncAnimationStatus( ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(m_ucAnimationStatus) {
		case GFA_STATUS_STOP:
			return GFA_RESULT_INIT;
			break;
		case GFA_STATUS_RUN:
			return GFA_RESULT_PLAY;
			break;
		default:
			break;
	}

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pFrameAnimation->Reset(  );
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	pfafFrame = GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			pFrameAnimation->Reset(  );
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	m_ucAnimationStatus = GFA_STATUS_STOP;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生停止
 *
 *	<parameter>		:	なし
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
short GCFrameAnimationPanel::StopFrameAnimation()
{
	GCFrameAnimation *pFrameAnimation;
	GCFrame *pfafFrame;

	if( GetAsyncAnimationStatus( ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(m_ucAnimationStatus) {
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

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pFrameAnimation->Stop(  );
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	pfafFrame = GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			pFrameAnimation->Stop(  );
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	m_ucAnimationStatus = GFA_STATUS_PAUSE;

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
short GCFrameAnimationPanel::ResumeFrameAnimation()
{
	GCFrameAnimation *pFrameAnimation;
	GCFrame *pfafFrame;

	if( GetAsyncAnimationStatus( ) == TRUE ){
		return GFA_RESULT_ASYNC;	
	}
	switch(m_ucAnimationStatus) {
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

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pFrameAnimation->Resume(  );
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	pfafFrame = GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			pFrameAnimation->Resume(  );
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	m_ucAnimationStatus = GFA_STATUS_RUN;

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	指定のIDを持つコントロール・図形のフレームアニメーションを取得
 *
 *	<parameter>		:	(i)unsigned short usID;					:再生するコントロール・図形ID
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	指定のIDを持つコントロール・図形のフレームアニメーションを取得する。
 *
 */
GCFrameAnimation* GCFrameAnimationPanel::FindFrameAnimation( unsigned short usID )
{
	GCFrameAnimation *pFrameAnimation;

	pFrameAnimation = GCFrameAnimationPanel::m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID() == usID ){
			return pFrameAnimation;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
	}
	return NULL;
}

#define VVRAM_MARGIN 0
/*
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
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
void GCFrameAnimationPanel::DrawChildren( GCWDC *pDC )
{
	/* プラットフォーム側ハンドル情報				*/
	HGDRAW	hDraw;
	/* アニメーション用描画バッファ側ハンドル情報	*/
	GCWDC *	pVDC = NULL;
	HGDRAW	hVDraw = NULL;
	HGVRAM	hVVram;

	GCBaseWindow* pChild;
	GCBaseWindow* pOverlapChild;
	GRect grBounds;
	GRect grOverlapBounds;
	GRect grClip;
	GRect grInceptRect;
	GCFrameAnimation* pFrameAnimation;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GRect grSrc;
	void *m_pvBackup;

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
	unsigned short	usType;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* プラットフォーム側ハンドル情報				*/
	hDraw = pDC->GetHGDRAW();
	/* アニメーション用描画バッファ側ハンドル情報	*/
	hVVram = ((GCFrameAnimationScreen *)GCWGetScreen())->m_hVVram;

	/* アニメーション用描画バッファの幅・高さを取得	*/
	if( hVVram ){
		pVDC   = ((GCFrameAnimationScreen *)GCWGetScreen())->m_pVDC;
		hVDraw = pVDC->GetHGDRAW();
		nScreenWidth  = hVVram->nWidth;
		nScreenHeight = hVVram->nHeight;
	}

	/* リストの検索位置を初期化		*/
	if(!m_pChildList.FindFirstItem()) {
		return;
	}

	/* クリッピング領域を取得		*/
	GDGetClipRect(hDraw, &grClip);

	/* GPanel/GWindowからロケール変更の有り無しを取得する	*/
	usType = this->GetType();
	if(usType == GPANEL) {			/* GPanelの場合		*/
		fChangeLocale = ((GCPanel *)this)->GetLocaleChangeStatus();
	}
	else if(usType == GWINDOW) {	/* GWindowの場合	*/
		fChangeLocale = ((GCWindow *)this)->GetLocaleChangeStatus();
	}

	/* リストの検索処理				*/
	while(m_pChildList.FindNextItem(&pChild)) {

		/* ロケール変更が発生していれば、アニメーション用イメージキャッシュを	*/
		/* 強制的にフラッシュする												*/
		if(fChangeLocale) {
			pChild->CleanImageData();
		}

		/* 非表示ならば次のコントロール・図形へ		*/
		if(pChild->GetVisibleStatus() == FALSE) {
			continue;
		}

#ifndef	_DISABLE_GLAYER_
		/* コントロール・図形が存在するレイヤーが描画対象でなければ次のコントロール・図形へ	*/
		if((GCWGetScreen()->GetLayerStatus() == TRUE)  && (pDC->GetLayer() != pChild->GetLayerID())) {
			continue;		
		}
#endif/*_DISABLE_GLAYER_*/

		pChild->GetBounds(&grBounds);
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
		pFrameAnimation = FindFrameAnimation(pChild->GetID());

        if( pFrameAnimation != NULL ) {
            /* アニメーションあり */
            if( pFrameAnimation->GetAdvancedAnimationStatus() != FALSE ) {
                /* 高度なアニメーションあり */
                /* 描画対象図形を囲む矩形座標値を取得	*/
	    		if(pChild->MessageProcedure(GM_GETTRANSFORMBOUNDS, (long)&grBounds, 0) == FALSE) {
			 		pChild->GetBounds(&grBounds);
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
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			if( GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE ){
				if( pChild->GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE &&
						pChild->GetRedrawStatusLayer( pDC->GetLayer() ) == FALSE ){
					continue;
				}
			}else{
				pChild->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
			}
		}else{
#endif/*_DISABLE_GLAYER_*/
			if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
				if(pChild->GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE &&
						pChild->GetStyleStatus( GW_STYLE_REDRAW ) == FALSE ){
					continue;
				}
			}else{
				pChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif/*_DISABLE_GLAYER_*/

		/* オブジェクトの左上を原点とする		*/
		pDC->OffsetOrigin((short)-pChild->GetXPosition(), (short)-pChild->GetYPosition());

		/*------------------------------------------*/
		/* 通常のコントロール･図形の場合			*/
		if(pFrameAnimation == NULL) {

			/* 子オブジェクト描画	*/
			pChild->Paint(pDC);

		/*------------------------------------------*/
		/* 通常のアニメーションを使用するコントロール・図形の場合			*/
		} else if( pFrameAnimation->GetAdvancedAnimationStatus() == FALSE ) {
			/* 子オブジェクト描画 */
			pChild->Paint(pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール･図形だが		*/
		/* サイズが描画バッファより大きい場合		*/
		} else if((pFrameAnimation != NULL) &&
			((pChild->GetWidth() > nScreenWidth) || (pChild->GetHeight() > nScreenHeight))) {

			/* 子オブジェクト描画 */
			pChild->Paint(pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール･図形の場合	*/
		} else {
			if (pVDC == NULL) {
				return;
			}
			if (hVDraw == NULL) {
				return;
			}

			/* エフェクト状態管理用変数初期化	*/
			GDMZeroClear(&gbSrc , sizeof(GBitBltSrc ));
			GDMZeroClear(&gbDest, sizeof(GBitBltDest));

			/* 外周線の幅を取得					*/
			usPenSize = GetPenSize(pChild);

			/* オブジェクト座標を取得			*/
			pChild->GetBounds(&grSrc);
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
			pFbRGB   = (unsigned short *)hVVram->pcFrameBuffer;
			pFbAlpha = (unsigned char  *)hVVram->pcAlphaFrameBuffer;
			for(nY = nYmin ; nY<=nYmax; nY++) {
				GDMZeroClear(&pFbRGB  [nPlotPosition], sizeof(unsigned short) * nWidth);
				GDMZeroClear(&pFbAlpha[nPlotPosition], sizeof(unsigned char ) * nWidth);
				nPlotPosition += nScreenWidth;
			}

			/* 文字透明度有無フラグ初期化		*/
			hVDraw->ucHasTextAlpha = 0;
			hVDraw->ucHasTextShade = 0;

#ifndef	_DISABLE_GLAYER_
			pVDC->m_usLayer = 0xFFFF;
#endif/*_DISABLE_GLAYER_*/

			/* プラットフォーム側のカラーマスクをアニメーション用バッファ側に反映	*/
			GDGetColorMask(hDraw , &ucUseColorMask, &gcRedMask, &gcGreenMask, &gcBlueMask);
			GDSetColorMask(hVDraw,  ucUseColorMask,  gcRedMask,  gcGreenMask,  gcBlueMask);

			/* フレームアニメーション用描画コンテキストに対して、外周線の	*/
			/* 幅分のオフセット値を設定する									*/
			pVDC->OffsetOrigin((short)-(usPenSize/2), (short)-(usPenSize/2));

			/* フレームアニメーション描画前処理 */
			if(pFrameAnimation->BeforePaint(pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* アニメーション用イメージキャッシュバッファを一旦破棄する	*/
			/* 必要があるか否かをGCFrameAnimationに問い合わせる			*/
			if(pFrameAnimation->IsCacheFlush()) {
				pChild->CleanImageData();
			}

			/* 子オブジェクト描画				*/
			if(pChild->GetImageData(hVVram, gbSrc) == NULL) {	/* キャッシュチェック	*/
				GRect grClient;
				pChild->GetClientRect(&grClient);
				GDSetClipRect( hVDraw, &grClient );
				pChild->Paint(pVDC);							/* 描画					*/
				pChild->HoldImageData(hVVram, gbSrc);			/* キャッシュトライ		*/
			}

			/* 子オブジェクトのクライアント領域を取得し、転送先パラメータに設定 */
			{
			GRect	grClientRect;
			pChild->GetClientRect(&grClientRect);
			GRMapToScreenRect(hDraw, &grClientRect);
			gbDest.nX      = grClientRect.nXmin;
			gbDest.nY      = grClientRect.nYmin;
			gbDest.nWidth  = (short)(grClientRect.nXmax-grClientRect.nXmin+1);
			gbDest.nHeight = (short)(grClientRect.nYmax-grClientRect.nYmin+1);
			}

			/* フレームアニメーション描画後処理	*/
			if(pFrameAnimation->AfterPaint(pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* オフセット値を元に戻す			*/
			pVDC->OffsetOrigin((short)(usPenSize/2), (short)(usPenSize/2));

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
		pDC->OffsetOrigin(pChild->GetXPosition(), pChild->GetYPosition());

		m_pvBackup = m_pChildList.GetItemPosition();
		while( m_pChildList.FindNextItem( &pOverlapChild ) ){
			if( pOverlapChild->MessageProcedure( GM_GETTRANSFORMBOUNDS, (long)&grOverlapBounds, 0 ) == FALSE ){
				pOverlapChild->GetBounds( &grOverlapBounds );
			}
			if( GRInceptRect( &grBounds, &grOverlapBounds, &grInceptRect ) ){
#ifndef	_DISABLE_GLAYER_
				if( GCWGetScreen()->GetLayerStatus() == TRUE ){
					pOverlapChild->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
				}else{
#endif/*_DISABLE_GLAYER_*/
					pOverlapChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
#ifndef	_DISABLE_GLAYER_
				}
#endif/*_DISABLE_GLAYER_*/
			}
		}
		m_pChildList.SetItemPosition(m_pvBackup);
	}
}
	
#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GPanelでは、座標位置に
 * 						ある子オブジェクトに対し、LButtonPress処理を行う。
 *
 */
long GCFrameAnimationPanel::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GCBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

	/* リストの検索位置を初期化 */
	if( !( m_pChildList.FindLastItem()))
		return FALSE;

	/* リストの検索処理 */
	while( m_pChildList.FindPrevItem( &pChild ) ){
		if( pChild->MessageProcedure( GM_GETTRANSFORMBOUNDS, (long)&grChild, 0 ) == FALSE ){
			pChild->GetBounds( &grChild );
		}
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		if( GCWGetScreen()->GetPrevLButtonPressObject()  
			&& GCWGetScreen()->GetPrevLButtonPressObject() != pChild ){
			continue;
		}
		/* オブジェクトが有効化確認 */
		if( pChild->GetEnableStatus() == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-grChild.nXmin, (short)-grChild.nYmin ); 

			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( pChild->PrePress( ulStatus, gptChild, &lReturnValue ) == TRUE ){
				if( pChild->LButtonPress( ulStatus, gptChild ) == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					GCPanel::m_pOnLBPChild = pChild;
					GCPanel::m_pActiveChild = pChild;
					GCWGetScreen()->ChangeFocus( pChild );
					return TRUE;
				}
			}else{
				if( lReturnValue == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					m_pOnLBPChild = pChild;
					/* アクティブコントロールとしフォーカスを設定する */
					m_pActiveChild = pChild;
					GCWGetScreen()->ChangeFocus( pChild );
					return TRUE;
				}else if( lReturnValue == PREPRESS_NORESPONSE ){
					/* 不感領域 */
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( pChild->GetConsumableStatus() == TRUE ){
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GPanelオブジェクトで
 *						は、LButtonPressを行った子オブジェクトに対し、
 *						LButtonReleaseの処理を行う。
 *
 */
void GCFrameAnimationPanel::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;

	if( GCFrameAnimationPanel::m_pOnLBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	if( GCFrameAnimationPanel::m_pOnLBPChild->MessageProcedure( GM_GETTRANSFORMBOUNDS, (long)&grChild, 0 ) == TRUE ){
		/* 子オブジェクトの左上を原点として変換 */
		GPTOffsetPoint( &gptPoint, (short)-grChild.nXmin, (short)-grChild.nYmin ); 
	}else{
		/* 子オブジェクトの左上を原点として変換 */
		GPTOffsetPoint( &gptPoint, (short)-GCFrameAnimationPanel::m_pOnLBPChild->GetXPosition(), (short)-GCFrameAnimationPanel::m_pOnLBPChild->GetYPosition() ); 
	}
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	GCFrameAnimationPanel::m_pOnLBPChild->LButtonRelease( ulStatus, gptPoint );

	GCFrameAnimationPanel::m_pOnLBPChild = NULL;
}
#endif /*_DISABLE_POINTING_DEVICE_*/

void GCFrameAnimationPanel::SetAsyncAnimationStatus( unsigned char ucStatus )
{
	unsigned long ulFrameNo = 0;
	unsigned long ulLastFrameNo = 0;
	GCFrameAnimation *pFrameAnimation = NULL;
	GCFrameAnimation *pLastAnimation = NULL;

	/* Panelが保持しているアニメーション(コントロール)を全て停止する */
	if( m_ucIsAsync == TRUE && ucStatus == FALSE ){
		pFrameAnimation = m_pFrameAnimation;
		while( pFrameAnimation != NULL ){
			pFrameAnimation->Stop(  );
			pFrameAnimation->Reset(  );

			/* 最終フレームを持つアニメーションの判定*/
			ulFrameNo = pFrameAnimation->GetLastFrameNo(  );
			if( ulFrameNo >= ulLastFrameNo ) {
				/* 追加アニメーションの方が長い */
				pFrameAnimation->SetLongestStatus( TRUE );
				if(pLastAnimation != NULL) {
					pLastAnimation->SetLongestStatus( FALSE );
				}
				ulLastFrameNo = ulFrameNo;
				pLastAnimation = pFrameAnimation;
			}

			pFrameAnimation = pFrameAnimation->GetNextFrameAnimation( );
		}
	}else if( m_ucIsAsync == FALSE && ucStatus == TRUE ){
		StopFrameAnimation( );
		ResetFrameAnimation( );

		pFrameAnimation = m_pFrameAnimation;
		while( pFrameAnimation != NULL ){
			pFrameAnimation->SetLongestStatus( TRUE );
			pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
		}
	}

	m_ucIsAsync = ucStatus;
}

unsigned char GCFrameAnimationPanel::GetAsyncAnimationStatus()
{
	return m_ucIsAsync;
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
short GCFrameAnimationPanel::StartAsyncFrameAnimation( unsigned short usID )
{
	GCFrameAnimation *pFrameAnimation;
	short nUpdate = FALSE;
	int nIsKeyFrame = FALSE;
	int nIsRun = FALSE;
	GSystemTime pNowTime;
	
	if( GetAsyncAnimationStatus(  ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	/* Panelが保持しているアニメーション(コントロール)を全て開始する */
	pFrameAnimation = m_pFrameAnimation;
		
	/* 現在時刻の取得とScreenへの設定 */
	if( pFrameAnimation != NULL ) {
		if( ((GCFrameAnimationScreen*)GCWGetScreen())->GetPriority() == GFA_PRIORITY_TIME ) {
    			GEGetSystemTime( &pNowTime );
    			((GCFrameAnimationScreen *)GCWGetScreen())->m_stPrevUpdateTime = pNowTime;
			}
	}

	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID(  ) == usID ){
			switch(pFrameAnimation->m_ucStatus) {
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
			((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum++;

			nIsRun = TRUE;
			nUpdate = pFrameAnimation->Start(  );

			if(( nUpdate & GFA_UPDATE_KEYFRAME ) != 0) {
				nIsKeyFrame = TRUE;
			}

			CallBackMessageProcedure( GM_CB_ONNEXTFRAME, m_usAnimationID, 1, nIsKeyFrame );
			pFrameAnimation->m_ucStatus = GFA_STATUS_RUN;

			return TRUE;
		}
		
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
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
short GCFrameAnimationPanel::ResetAsyncFrameAnimation( unsigned short usID  )
{
	GCFrameAnimation *pFrameAnimation;
	
	if( GetAsyncAnimationStatus(  ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID( ) == usID ){
			switch( pFrameAnimation->m_ucStatus ) {
				case GFA_STATUS_STOP:
					return GFA_RESULT_INIT;
					break;
				case GFA_STATUS_RUN:
					return GFA_RESULT_PLAY;
					break;
				default:
					break;
			}

			pFrameAnimation->Reset(  );
			return TRUE;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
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
short GCFrameAnimationPanel::StopAsyncFrameAnimation( unsigned short usID  )
{
	GCFrameAnimation *pFrameAnimation;

	if( GetAsyncAnimationStatus(  ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID(  ) == usID ){
			switch(pFrameAnimation->m_ucStatus) {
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

			pFrameAnimation->Stop(  );
			return TRUE;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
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
short GCFrameAnimationPanel::ResumeAsyncFrameAnimation( unsigned short usID  )
{
	GCFrameAnimation *pFrameAnimation;

	if( GetAsyncAnimationStatus(  ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID(  ) == usID ){
			switch(pFrameAnimation->m_ucStatus) {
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

			pFrameAnimation->Resume(  );
			return TRUE;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを指定フレームから開始する。
 *
 *	<parameter>		:	(i)GCFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:再生するコントロール・図形ID
 *						(i)unsigned long ulKeyFrame;			:開始キーフレーム
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定したキーフレームから開始する。
 *
 */
short GCFrameAnimationPanel::RestartAsyncFrameAnimation( unsigned short usID, unsigned long ulKeyFrame )
{
	GCFrameAnimation *pFrameAnimation;
	GSystemTime pNowTime;
	
	if( GetAsyncAnimationStatus(  ) == FALSE ){
		return GFA_RESULT_SYNC;	
	}

	((GCFrameAnimationScreen *)GCWGetScreen())->m_ulFrameAnimationNum++;

	/* 現在時刻の取得とScreenへの設定 */
	if( ((GCFrameAnimationScreen*)GCWGetScreen())->GetPriority(  ) == GFA_PRIORITY_TIME ) {
		GEGetSystemTime( &pNowTime );
		((GCFrameAnimationScreen *)GCWGetScreen())->m_stPrevUpdateTime = pNowTime;
    }

	pFrameAnimation = m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID() == usID ){
			pFrameAnimation->Restart( ulKeyFrame );
			return TRUE;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation(  );
	}

	return FALSE;
}


/*
 *	<summary>		:	図形の外周線の幅を取得する
 *
 *	<parameter>		:	(i) GCBaseWindow *pObject;	- 対象オブジェクト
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
unsigned short GCFrameAnimationPanel::GetPenSize(GCBaseWindow *pObject)
{
	unsigned short	usType;
	GColor			gcPenColor;		/* 外周線の色	*/
	unsigned short	usPenSize = 0;	/* 外周線の幅	*/

	/* 外周線の幅を取得 */
	usType = (unsigned short)(pObject->GetType() & 0xF000);	/* 最上位バイトのみ使用 */
	if(usType == GSHAPE_BASE) {
		/* 図形オブジェクトの場合 */
		gcPenColor = ((GCShape *)pObject)->GetPenColor();		/* 外周線の色取得	*/
		if(gcPenColor != NO_DRAW) {	/* 外周線の色がNO_DRAWの場合は外周線なし		*/
			usPenSize = ((GCShape *)pObject)->GetPenSize();
		}
	}
	else if(usType == GLINESHAPE_BASE) {
		/* 線図形オブジェクトの場合 */
		gcPenColor = ((GCLineShape *)pObject)->GetPenColor();	/* 外周線の色取得	*/
		if(gcPenColor != NO_DRAW) {	/* 外周線の色がNO_DRAWの場合は外周線なし		*/
			usPenSize = ((GCLineShape *)pObject)->GetPenSize();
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
void GCFrameAnimationPanel::ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize)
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
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 */
void GCFrameAnimationPanel::Delete()
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimationFrame *pfafFrame;
	GCFrameAnimation *pNext;
	unsigned char ucType,ucPlane;

	/* Frameが保持しているアニメーション(ウィンドウ)があれば削除する */
	pfafFrame = (GCFrameAnimationFrame*)GCWGetScreen()->GetFrame();
	pFrameAnimation = ((GCFrameAnimationFrame*)pfafFrame)->m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation(  );
		if( pFrameAnimation->m_pBaseWindow == m_pParent ) {
			pfafFrame->RemoveFrameAnimation( pFrameAnimation );
			pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
			GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
			pFrameAnimation->Delete(  );
			GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		}
		pFrameAnimation = pNext;
	}

	GCPanel::Delete();
}
