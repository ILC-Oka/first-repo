// ============================================================================
// @(h) IPSSAPI.cpp 2000/10/31 KIMURA 縁取りが点線になる場合がある
// @(h) IPSSAPI.cpp 00.10.24 s.nakamura ポップアップ移動時のスクリーンセーバー解除を実装
// @(h) IPSSAPI.cpp 00.10.11 s.nakamura IPSSControlBuzzerでブザー制御処理を実装
// @(h) IPSSAPI.cpp 2000.10.9 s.nakamura 画面切替え禁止とポップアップ禁止を機能カット(IPSSPnlCommandButton())
// @(h) IPSSAPI.cpp '00.10.06 s.nakamura ポップアップ位置通知でBCD変換を追加
// @(h) IPSSAPI.cpp '00.10.06 s.nakamura IPSSChkScreenExist() を追加
// @(h) IPSSAPI.cpp  SAKAUE_2000_10_05 NULL挿入位置を調整 マクロエラー時[]を付けるよう修正
// @(h) IPSSAPI.cpp '00.10.04 s.nakamura SWのBCD変換処理を追加
// @(h) IPSSAPI.cpp	 s.nakamura 2000.10.4 SW用BCD/BIN変換関数を追加
// @(h) IPSSAPI.cpp	 SAKAUE_2000_09_10 フリッカ修正のためOS-9の場合,色数を255に変更可能とした
// @(h) IPSSAPI.cpp

/// IPSS関数を実装している
/**
* @file IpssAPI.cpp
*/

/* KIMURA 2000/09/22 メモリ使用量対応 */
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない*/
// 修正履歴: 00/10/02 s.nakamura SW用BCD/BIN変換関数を追加
// 修正履歴: 00/10/26 T.Shimizu  ﾎﾟｯﾌﾟｱｯﾌﾟからｼｽﾃﾑﾒﾆｭｰを表示する場合はPostで自分を閉じる (他はSned)
// 修正履歴: 00/11/27 T.Shimizu  部品重なりフラグのチェックを行わなくした
// 修正履歴: 00/11/29 T.Shimizu  VECファイルが無い場合にクリップを戻さない件修正
// 修正履歴: 00/12/01 S.Nakata   ＄SW０での画面切り替えチェック関数で／ｆｒ２も確認するように修正
// 修正履歴: 00/12/05 T.Shimizu  テストモード中はモニタ登録しない通信も行わなくした
// 修正履歴: 00/12/14 S.Nakata   値変化時ﾏｸﾛでのMSGBOX最大表示数は、１個だけとした。12/15間接指定でのｼｽﾃﾑﾒﾆｭ移行制限追加
// 修正履歴: 00/12/15 T.Shimizu  ID指定で自分のウィンドウがInputModeで無ければキーコード送信できないように修正
// 修正履歴: 00/12/20 S.Nakata   他のｳｨﾝﾄﾞｳにﾌｫｰｶｽがあってもﾊﾟｽﾜｰﾄﾞ/日付は入力可能とするように修正
// 修正履歴: 01/07/23 t.baba  	 アドレス表示関数と文字列の行数計算関数を追加
// 修正履歴: 01/08/01 t.baba  	 仮想キーボードの画面ID取得関数追加
// 修正履歴: 01/08/02 t.baba  	 テンポラリ入力画面への文字列書込み関数を追加
// 修正履歴: 02/01/06 T.Shimizu  ビデオ表示のメッセージボックス表示時一時停止処理追加
// 修正履歴: 02/07/29 Ishihara	 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
// 修正履歴: 08/01/28 Kajikawa	 IPSSChangeDeviceString関数に通信アドレス文字列の文字長の引数を追加


/* XXX */

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "PnlDlog.h"
#include "EndChg.h"
#include "comp_fread.h"		// 圧縮画面ﾌｧｲﾙ展開改良(Comp_Fread)用
#include "t_buzzer.h"
#include "AptComDef.h"
#include "COLOR.h"
#include "SbSwExclusion.h"
#include "page_list_utilities.h"
#include "TagUtl.h"
#include "ProtUserFuncRun.h"/*[NSV720]2008.3.11*/
#include "font.h"
#include "CodeUtility.h"
#include "RCDLLH.h"
#include <unistd.h>
#include "CprocCommonInclude.h"


#ifdef DMALLOC
#include "dmalloc.h"
#endif
extern bool utf8_flag;
/* 線パターン変換テーブル */
static u_int32 lLinTbl[] = {
			0xFFFFFFFF,
			0xFFFFFF00, 0xCCCCCCCC, 0xFFC01E00, 0xFFF0F0F0,
			0xCCCCCCCC, 0xCCCCCCCC, 0xFFF0F0F0, 0xFFF00F00};
#define POLYLINE_VERTEX_NUM 8
#define POLYGON_VERTEX_NUM 6
#ifndef	 UNICODE
#undef	_istdigit
#define	_istdigit(x)	isdigit(x)
#endif//!UNICODE
#define CHK_MSGBOX_DISP		4		/* MSGBOX表示確認 */
#define EOS_MAUI_BASE 0xa0000
#define EOS_MAUI_TOOCOMPLEX     (EOS_MAUI_BASE+49) // / Too complex /” NSV3 Porting

extern COMMON_DATA *wincmn;
extern short WINAPI IPSSIsDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );
extern short WINAPI IPSSGetDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );


int CheckSystemDialog( short nmode );
short FinsRetryConfirm( SHORT sStn,BYTE ucCmd1,BYTE ucCmd2,SHORT nErr1,SHORT nErr2,PCHAR pcAddr,SHORT nMode);
short EipRetryConfirm( SHORT sStn, BYTE* pErr,PCHAR pcAddr, SHORT nMode);


#ifdef _LINUX
static int StartInputModeSub(PPANEL_RUN_GLOBAL pprgGlobal,PPANEL_DATA *pppdPage,int nFunc,PPANEL_RUN_WINDOW pprwGlobal);	// 00.10.7 K.Konomi
static int nMsgBoxCnt=0;
#endif

#define COL1 0x2C
#define COL2 0x56
#define COL3 0x87
#define COL4 0xC0

/* __NBR__ -- */
#ifdef _WIN32_WCE
#define IPS_POPUPMENU_BASE_PROPERTY TPM_LEFTALIGN | TPM_RETURNCMD
#else
#define IPS_POPUPMENU_BASE_PROPERTY TPM_LEFTALIGN | TPM_RETURNCMD | TPM_LEFTBUTTON
#endif
/* -- __NBR__ */
//==============================
// [NSV3 Porting] <swap macro>
//==============================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
void IPSSFastDrawBox( AGSWINDOW_SYS *agsGS, rect &rBounds, rect &rInside,
	                        short nType, short nMainColor, short nSubColor, short nFrameSize, short nFrameSizeForDriver, short nUpperLeftColor, short nLowerRightColor, short nEdgeColor );
void IPSSDrawBox_Clip( AGSWINDOW_SYS *agsGS, rect &rBounds, rect &rInside,
	                        short nType, short nMainColor, short nSubColor, short nFrameSize, short nUpperLeftColor, short nLowerRightColor, short nEdgeColor );

//////////////////////////////////////////////////////////////////////////////////
/**
* IPSSDrawBoxの説明（矩形の描画処理）\n
* 指定された描画種別、サイズ、色にもとづき矩形を描画する\n
* 立体枠、影の描画も行なう
*
* @param void 			*pHandle			I:部品ハンドル
* @param HWND 			hWnd				I:ウィンドウハンドル
* @param AGSWINDOW_SYS	*agsGS				I:Genifaハンドル
* @param RECT			*r					I:描画外接矩形
* @param RECT			*Inside				I:描画内部矩形
* @param short 			nType				I:描画種別 \n
* 						IPSS_RECT_GROUP 0x0100 				: 矩形
* 						IPSS_OVAL_GROUP 0x0200 				: 丸形
* 						IPSS_INSIDE_ONLY 0x8000				: 内側のみ描くフラグ
* 						IPSS_RECT1 (IPSS_RECT_GROUP | 0x00) : 標準矩形
* 						IPSS_RECT2 (IPSS_RECT_GROUP | 0x01) : 矩形内部2色
* 						IPSS_RECT3 (IPSS_RECT_GROUP | 0x02) : 矩形内部2色(左上円形)
* 						IPSS_OVAL1 (IPSS_OVAL_GROUP | 0x00) : 標準丸形
* @param short 			nMainColor			I:メインカラー (-1:描画なし)
* @param short 			nSubColor			I:サブカラー (-1:描画なし)
* @param short 			nFrameSize			I:枠の幅(0-)
* @param short 			nUpperLeftColor		I:左上描画色 (-1:描画なし)
* @param short 			nLowerRightColor	I:右下描画色 (-1:描画なし)
* @param short 			nEdgeColor			I:縁描画色 (-1:描画なし)
*
* @return NONE
* @note
*
*/
void WINAPI IPSSDrawBox(
			void *pHandle, // 部品ハンドル
			HWND hWnd, // ウィンドウハンドル
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r, // 描画矩形領域
			RECT *Inside, // 内部矩形エリア格納用
			short nType, // 描画タイプ
			short nMainColor, // メインカラー (-1:描画なし)
			short nSubColor, // サブカラー (-1:描画なし)
			short nFrameSize, // 枠の幅
			short nUpperLeftColor, // 左上描画色 (-1:描画なし)
			short nLowerRightColor, // 右下描画色 (-1:描画なし)
			short nEdgeColor ) // 縁描画色 (-1:描画なし)
{
	rect rBounds, rInside;
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for rectangle object>
//===========================================================================
#ifdef _LINUX
	rect rTemp;
#endif/*_LINUX*/
	point pt[8];
	poly p;
	int group;
	rect rClip, rClipNew;
	short nFrameSizeForDriver;
	ASSERT(pHandle != NULL);

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	if( agsGS != NULL && pprwGlobal->getclipframe() != NULL )
	{
		set_rect( &rClip, (short)agsGS->agsUser.rectClip.left, (short)agsGS->agsUser.rectClip.top,
				(short)agsGS->agsUser.rectClip.right, (short)agsGS->agsUser.rectClip.bottom );
		rClip.Xmax--;		// 00.12.7 K.Konomi 1�h�b�g�E���ɑ傫���̂ŕ␳(Clip������Ă��܂�����)
		rClip.Ymax--;		// 00.12.7 K.Konomi 1�h�b�g�E���ɑ傫���̂ŕ␳(Clip������Ă��܂�����)
		rect rFrame;
		memcpy(&rFrame,pprwGlobal->getclipframe(),sizeof(rect));
		rFrame.Xmax--;		// 00.10.20 K.Konomi 1�h�b�g�E���ɑ傫���̂ŕ␳
		rFrame.Ymax--;		// 00.10.20 K.Konomi 1�h�b�g�E���ɑ傫���̂ŕ␳
		if( incept_rect( &rClip, &rFrame, &rClipNew ) == 0 )
			return;
		clip_rect(agsGS, &rClipNew);
	}

	ASSERT(r != NULL);

	/*KIMURA 2000/10/19 �f�[�^���O�O���t��\������Ǝ~�܂� start*/
	/* min max ���t�]���Ă���ꍇ������̂Œ��� */
	rBounds.Xmin = min( (short)r->left, (short)r->right );
	rBounds.Ymin = min( (short)r->top, (short)r->bottom );
	rBounds.Xmax = max( (short)r->left, (short)r->right ) - 1;
	rBounds.Ymax = max( (short)r->top, (short)r->bottom ) - 1;
	/*KIMURA 2000/10/19 �f�[�^���O�O���t��\������Ǝ~�܂� end*/
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for rectangle object>
//===========================================================================
	#ifdef _LINUX
		rTemp.Xmin = min( (short)r->left, (short)r->right );
		rTemp.Ymin = min( (short)r->top, (short)r->bottom );
		rTemp.Xmax = max( (short)r->left, (short)r->right );
		rTemp.Ymax = max( (short)r->top, (short)r->bottom );
	#endif/*_LINUX*/

	group = (nType & IPSS_GROUP_MASK);

	//	�g�̕`��
	/* �������̎��̓t���[���T�C�Y��ς��Ȃ� 2002.02.25 T.Shimizu */
	nFrameSizeForDriver = nFrameSize;
	if(nFrameSize>0 && nEdgeColor!=-1){
		nFrameSize++;
	}

	//	T.Sota	'99.03.10	�r���_�Ə�������
	if( agsGS != NULL && (nType & IPSS_INSIDE_ONLY)==0 && nFrameSize>0)
	{
		/*KIMURA 2000/10/31 ����肪�_��ɂȂ�ꍇ������ start */
		pen_dash(agsGS, 0);
		/*KIMURA 2000/10/31 ����肪�_��ɂȂ�ꍇ������ end */
		pen_size(agsGS, 1, 1 );
		if( group == IPSS_RECT_GROUP)
		{
			if(nEdgeColor != -1)
			{
				if( nMainColor != -1 )
				{
					p.pts = &pt[0];
					p.num_pts = 8;

					/* NSV4 HW�`���SW�`������׸ޑ΍�Ƃ��Ď΂ߐ�͕K�����p�`�̌�ɕ`�� */
					draw_rect( agsGS, &rBounds, nEdgeColor,  nUpperLeftColor, nUpperLeftColor, 1, agsREP );
					// �E���`��
					pt[0].X = rBounds.Xmax;
					pt[0].Y = rBounds.Ymax;
					pt[1].X = rBounds.Xmax;
					pt[1].Y = rBounds.Ymin;
					pt[2].X = rBounds.Xmax - nFrameSize;
					pt[2].Y = rBounds.Ymin + nFrameSize;
					pt[3].X = rBounds.Xmax - nFrameSize;
					pt[3].Y = rBounds.Ymax - nFrameSize;
					pt[4].X = rBounds.Xmin + nFrameSize;
					pt[4].Y = rBounds.Ymax - nFrameSize;
					pt[5].X = rBounds.Xmin;
					pt[5].Y = rBounds.Ymax;
					pt[6].X = rBounds.Xmax;
					pt[6].Y = rBounds.Ymax;
					pt[7].X = rBounds.Xmax - nFrameSize;
					pt[7].Y = rBounds.Ymax - nFrameSize;

					if( nLowerRightColor != -1)
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, -1, agsREP );
					}

					if( nEdgeColor != -1 )
					{
						pen_color( agsGS, nEdgeColor );
						move_to( agsGS, rBounds.Xmin, rBounds.Ymin );
						line_to( agsGS, rBounds.Xmin + nFrameSize, rBounds.Ymin + nFrameSize );
					}
				}
				else
				{
					p.pts = &pt[0];
					p.num_pts = 8;

					// ����`��
					pt[0].X = rBounds.Xmin;
					pt[0].Y = rBounds.Ymin;
					pt[1].X = rBounds.Xmin;
					pt[1].Y = rBounds.Ymax;
					pt[2].X = rBounds.Xmin + nFrameSize;
					pt[2].Y = rBounds.Ymax - nFrameSize;
					pt[3].X = rBounds.Xmin + nFrameSize;
					pt[3].Y = rBounds.Ymin + nFrameSize;
					pt[4].X = rBounds.Xmax - nFrameSize;
					pt[4].Y = rBounds.Ymin + nFrameSize;
					pt[5].X = rBounds.Xmax;
					pt[5].Y = rBounds.Ymin;
					pt[6].X = rBounds.Xmin;
					pt[6].Y = rBounds.Ymin;
					pt[7].X = rBounds.Xmin + nFrameSize;
					pt[7].Y = rBounds.Ymin + nFrameSize;

					if( nUpperLeftColor != -1 )
					{
						draw_poly(agsGS, &p, nEdgeColor, nUpperLeftColor, nUpperLeftColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nUpperLeftColor, nUpperLeftColor, -1, agsREP );
					}

					/* NSV5:NS5�ŉ����̒�����錏�̑΍� */
					pen_size( agsGS, 1, 1 );
					pen_color( agsGS, nUpperLeftColor );
					move_to( agsGS, pt[3].X, pt[3].Y );
					line_to( agsGS, pt[4].X, pt[4].Y );

					// �E���`��
					pt[0].X = rBounds.Xmax;
					pt[0].Y = rBounds.Ymax;
					pt[1].X = rBounds.Xmax;
					pt[1].Y = rBounds.Ymin;
					pt[2].X = rBounds.Xmax - nFrameSize;
					pt[2].Y = rBounds.Ymin + nFrameSize;
					pt[3].X = rBounds.Xmax - nFrameSize;
					pt[3].Y = rBounds.Ymax - nFrameSize;
					pt[4].X = rBounds.Xmin + nFrameSize;
					pt[4].Y = rBounds.Ymax - nFrameSize;
					pt[5].X = rBounds.Xmin;
					pt[5].Y = rBounds.Ymax;
					pt[6].X = rBounds.Xmax;
					pt[6].Y = rBounds.Ymax;
					pt[7].X = rBounds.Xmax - nFrameSize;
					pt[7].Y = rBounds.Ymax - nFrameSize;

					if( nLowerRightColor != -1)
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, -1, agsREP );
					}
				}
			}
			else{
				if( nMainColor != -1 )
				{
					p.pts = &pt[0];
					p.num_pts = 8;

					draw_rect( agsGS, &rBounds, nEdgeColor,  nUpperLeftColor, nUpperLeftColor, 1, agsREP );
					//===============================================================
					//[NSV3 Porting]:: Defect 10875
					//===============================================================
//NSV3 Porting :: 10875 scenario 9 (245 planio)
#ifndef _LINUX
					pt[0].X = rTemp.Xmax;
					pt[0].Y = rTemp.Ymax;
					pt[1].X = rTemp.Xmax;
					pt[1].Y = rTemp.Ymin;
					pt[2].X = rTemp.Xmax - nFrameSize;
					pt[2].Y = rTemp.Ymin + nFrameSize;
					pt[3].X = rTemp.Xmax - nFrameSize;
					pt[3].Y = rTemp.Ymax - nFrameSize;
					pt[4].X = rTemp.Xmin + nFrameSize;
					pt[4].Y = rTemp.Ymax - nFrameSize;
					pt[5].X = rTemp.Xmin;
					pt[5].Y = rTemp.Ymax;
					pt[6].X = rTemp.Xmax;
					pt[6].Y = rTemp.Ymax;
					pt[7].X = rTemp.Xmax - nFrameSize;
					pt[7].Y = rTemp.Ymax - nFrameSize;
#else
					pt[0].X = rTemp.Xmax;
					pt[0].Y = rTemp.Ymax;
					pt[1].X = rTemp.Xmax;
					pt[1].Y = rTemp.Ymin - 1;
				    pt[2].X = rTemp.Xmax - nFrameSize;
					pt[2].Y = rTemp.Ymin + nFrameSize - 1;
					pt[3].X = rTemp.Xmax - nFrameSize;
					pt[3].Y = rTemp.Ymax - nFrameSize;
					pt[4].X = rTemp.Xmin + nFrameSize - 1;
					pt[4].Y = rTemp.Ymax - nFrameSize;
					pt[5].X = rTemp.Xmin - 1;
					pt[5].Y = rTemp.Ymax;
					pt[6].X = rTemp.Xmax;
				    pt[6].Y = rTemp.Ymax;
					pt[7].X = rTemp.Xmax - nFrameSize;
					pt[7].Y = rTemp.Ymax - nFrameSize;
#endif
					if( nLowerRightColor != -1)
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, -1, agsREP );
					}

					if( nEdgeColor != -1 )
					{
						pen_color( agsGS, nEdgeColor );
						move_to( agsGS, rBounds.Xmin, rBounds.Ymin );
						line_to( agsGS, rBounds.Xmin + nFrameSize, rBounds.Ymin + nFrameSize );
					}
				}
				else
				{
					p.pts = &pt[0];
					p.num_pts = 8;


					pt[0].X = rTemp.Xmin;
					pt[0].Y = rTemp.Ymin;
					pt[1].X = rTemp.Xmin;
					pt[1].Y = rTemp.Ymax-1;
					pt[2].X = rTemp.Xmin + nFrameSize;
					pt[2].Y = rTemp.Ymax - nFrameSize;
					pt[3].X = rTemp.Xmin + nFrameSize;
					pt[3].Y = rTemp.Ymin + nFrameSize;
					pt[4].X = rTemp.Xmax - nFrameSize;
					pt[4].Y = rTemp.Ymin + nFrameSize;
					pt[5].X = rTemp.Xmax;// + 1;
					pt[5].Y = rTemp.Ymin;
					pt[6].X = rTemp.Xmin;
					pt[6].Y = rTemp.Ymin;
					pt[7].X = rTemp.Xmin + nFrameSize;
					pt[7].Y = rTemp.Ymin + nFrameSize;

					if( nUpperLeftColor != -1 )
					{
						draw_poly(agsGS, &p, nEdgeColor, nUpperLeftColor, nUpperLeftColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nUpperLeftColor, nUpperLeftColor, -1, agsREP );
					}

#ifndef _LINUX
					pen_size( agsGS, 1, 1 );
					pen_color( agsGS, nUpperLeftColor );
					move_to( agsGS, pt[3].X, pt[3].Y );
					line_to( agsGS, pt[4].X, pt[4].Y );
#endif


					pt[0].X = rTemp.Xmax;
					pt[0].Y = rTemp.Ymax;
					pt[1].X = rTemp.Xmax;
					pt[1].Y = rTemp.Ymin;
					pt[2].X = rTemp.Xmax - nFrameSize;
					pt[2].Y = rTemp.Ymin + nFrameSize ;
					pt[3].X = rTemp.Xmax - nFrameSize;
					pt[3].Y = rTemp.Ymax - nFrameSize;
					pt[4].X = rTemp.Xmin + nFrameSize;
					pt[4].Y = rTemp.Ymax - nFrameSize;
					pt[5].X = rTemp.Xmin;
					pt[5].Y = rTemp.Ymax;
					pt[6].X = rTemp.Xmax;
					pt[6].Y = rTemp.Ymax;
					pt[7].X = rTemp.Xmax - nFrameSize;
					pt[7].Y = rTemp.Ymax - nFrameSize;

					if( nLowerRightColor != -1)
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, 1, agsREP );
					}
					else
					{
						draw_poly(agsGS, &p, nEdgeColor, nLowerRightColor, nLowerRightColor, -1, agsREP );
					}
				}
			}
		}
		else if( group == IPSS_OVAL_GROUP)
		{
			if( nUpperLeftColor != -1 )
			{
				draw_pie( agsGS, &rBounds, 450, 2250, nEdgeColor, nUpperLeftColor, nUpperLeftColor, 1, agsREP );
			}
			else
			{
				draw_pie( agsGS, &rBounds, 450, 2250, nEdgeColor, nUpperLeftColor, nUpperLeftColor, -1, agsREP );
			}

			if( nLowerRightColor != -1)
			{
				draw_pie( agsGS, &rBounds, 2250, 450, nEdgeColor, nLowerRightColor, nLowerRightColor, 1, agsREP );
			}
			else
			{
				draw_pie( agsGS, &rBounds, 2250, 450, nEdgeColor, nLowerRightColor, nLowerRightColor, -1, agsREP );
			}
		}
	}

	set_rect(&rInside, rBounds.Xmin + nFrameSize, rBounds.Ymin + nFrameSize, rBounds.Xmax - nFrameSize, rBounds.Ymax - nFrameSize );

	if( agsGS != NULL )
	{
		/*KIMURA 2000/10/31 ����肪�_��ɂȂ�ꍇ������ start */
		pen_dash(agsGS, 0);
		/*KIMURA 2000/10/31 ����肪�_��ɂȂ�ꍇ������ end */
		pen_size(agsGS, 1, 1 );

		if( group == IPSS_RECT_GROUP && nMainColor != -1)
		{
			if(nType == IPSS_RECT2 && nSubColor != -1)
			{
				rect rr;
				dup_rect(&rInside,&rr);
				rr.Ymax = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 2;
				draw_rect( agsGS, &rr, nEdgeColor, nMainColor, nMainColor, 1, agsREP );
				dup_rect(&rInside,&rr);
				rr.Ymin = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 2;
				draw_rect( agsGS, &rr, nEdgeColor, nSubColor, nSubColor, 1, agsREP );
			}
			else if(nType == IPSS_RECT3 && nSubColor != -1)
			{
				draw_rect( agsGS, &rInside, nEdgeColor, nSubColor, nSubColor, 1, agsREP );
				rect rr;
				dup_rect(&rInside,&rr);
				if((rInside.Xmax - rInside.Xmin) > (rInside.Ymax - rInside.Ymin))
				{
					rr.Xmax = rInside.Xmin + (rInside.Ymax - rInside.Ymin) / 5;
					rr.Ymax = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 5;

					rr.Xmin += (rInside.Ymax - rInside.Ymin) / 10;
					rr.Xmax += (rInside.Ymax - rInside.Ymin) / 10;
					rr.Ymin += (rInside.Ymax - rInside.Ymin) / 10;
					rr.Ymax += (rInside.Ymax - rInside.Ymin) / 10;
				}
				else
				{
					rr.Xmax = rInside.Xmin + (rInside.Xmax - rInside.Xmin) / 5;
					rr.Ymax = rInside.Ymin + (rInside.Xmax - rInside.Xmin) / 5;

					rr.Xmin += (rInside.Xmax - rInside.Xmin) / 10;
					rr.Xmax += (rInside.Xmax - rInside.Xmin) / 10;
					rr.Ymin += (rInside.Xmax - rInside.Xmin) / 10;
					rr.Ymax += (rInside.Xmax - rInside.Xmin) / 10;
				}
				draw_oval( agsGS, &rr, nEdgeColor, nMainColor, nMainColor, 1, agsREP );
			}
			else
			{
				draw_rect( agsGS, &rInside, nEdgeColor, nMainColor, nMainColor, 1, agsREP );
			}
		}
		else if( group == IPSS_RECT_GROUP && nMainColor == -1 )
		{
			draw_rect( agsGS, &rInside, nEdgeColor, nMainColor, nMainColor, -1, agsREP );
		}
		else if( group == IPSS_OVAL_GROUP && nMainColor != -1)
		{
			draw_oval( agsGS, &rInside, nEdgeColor, nMainColor, nMainColor, 1, agsREP );
		}
		else if(  group == IPSS_OVAL_GROUP && nMainColor == -1)
		{
			draw_oval( agsGS, &rInside, nEdgeColor, nMainColor, nMainColor, -1, agsREP );
		}
	}

	ASSERT(Inside != NULL);

	Inside->left = rInside.Xmin;
	Inside->top = rInside.Ymin;
	Inside->right = rInside.Xmax;
	Inside->bottom = rInside.Ymax;
	if( nEdgeColor != -1 )
	{
	}

	if( agsGS != NULL && pprwGlobal->getclipframe() != NULL )
	{
		clip_rect(agsGS, &rClip);
	}

}

/******************************************************************************************/
/**
 * IPSSDrawBox_CheckColor()
 * 色の値が0～255にあるか判定し、範囲外のときは白に設定します
 * @note
 * NSV8.2:画面切換高速化対応
 */
inline short IPSSDrawBox_CheckColor(short CheckColor)
{
	if ( CheckColor > 255 || CheckColor < 0 ){
		return 15;		/* 範囲外の色は全て白に統一 */
	}else{
		return CheckColor;  /* 範囲内の色はそのまま利用 */
	}
}

//Griphic Controll(Orchid)を使用して描画を行う
void IPSSFastDrawBox(
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			rect &rBounds, // 描画矩形領域
			rect &rInside, // 内部矩形エリア格納用
			short nType, // 描画タイプ
			short nMainColor, // メインカラー (-1:描画なし)
			short nSubColor, // サブカラー (-1:描画なし)
			short nFrameSize, // 枠の幅
			short nFrameSizeForDriver,
			short nUpperLeftColor, // 左上描画色 (-1:描画なし)
			short nLowerRightColor, // 右下描画色 (-1:描画なし)
			short nEdgeColor ) // 縁描画色 (-1:描画なし)
{
	error_code ec = SUCCESS;
	switch( nType ){
	case IPSS_RECT1:// 標準矩形
		{
			//-1のときは塗りつぶさない、それ以外のときは色が範囲内か確認する。
			if( nMainColor       != -1 ) 	nMainColor       = IPSSDrawBox_CheckColor(nMainColor);
			if( nUpperLeftColor  != -1 ) 	nUpperLeftColor  = IPSSDrawBox_CheckColor(nUpperLeftColor);
			if( nLowerRightColor != -1 )	nLowerRightColor = IPSSDrawBox_CheckColor(nLowerRightColor);
			if( nEdgeColor       != -1 ) 	nEdgeColor       = IPSSDrawBox_CheckColor(nEdgeColor);

		}
		break;
	case IPSS_OVAL1:// 標準丸形
	case IPSS_RECT2:// 矩形内部2色
	case IPSS_RECT3:// 矩形内部2色(左上円形)

		break;
	default:
		ec = EOS_UNKSVC;
		break;
	}

	if( ec == EOS_MAUI_TOOCOMPLEX || ec == EOS_UNKSVC ){
		//Clipされた状態で描画するときは、Genif - Maui を介して描画を行う。

	}
}

/******************************************************************************************/
/**
 * IPSSDrawBox_UpperLeft_Point()
 * 矩形部品における左上立体枠の座標を計算します
 * @note
 * NSV8.2:画面切換高速化対応
 */
void IPSSDrawBox_UpperLeft_Point(rect &rectangle, short framesize, GFX_POINT point[POLYLINE_VERTEX_NUM])
{
		point[0].x = rectangle.Xmin;
		point[0].y = rectangle.Ymin;
		point[1].x = rectangle.Xmin;
		point[1].y = rectangle.Ymax;
		point[2].x = rectangle.Xmin + framesize;
		point[2].y = rectangle.Ymax - framesize;
		point[3].x = rectangle.Xmin + framesize;
		point[3].y = rectangle.Ymin + framesize;
		point[4].x = rectangle.Xmax - framesize;
		point[4].y = rectangle.Ymin + framesize;
		point[5].x = rectangle.Xmax;
		point[5].y = rectangle.Ymin;
		point[6].x = point[0].x;
		point[6].y = point[0].y;
		point[7].x = point[3].x;
		point[7].y = point[3].y;
}
///////////////////////////////////////////////////
/**
 * IPSSDrawBox_LowerRight_Point()
 * 矩形部品における右下立体枠の座標を計算します
 * @note
 * NSV8.2:画面切換高速化対応
 */
void IPSSDrawBox_LowerRight_Point(rect &rectangle, short framesize, GFX_POINT point[POLYLINE_VERTEX_NUM])
{
		point[0].x = rectangle.Xmax;
		point[0].y = rectangle.Ymax;
		point[1].x = rectangle.Xmax;
		point[1].y = rectangle.Ymin;
		point[2].x = rectangle.Xmax - framesize;
		point[2].y = rectangle.Ymin + framesize;
		point[3].x = rectangle.Xmax - framesize;
		point[3].y = rectangle.Ymax - framesize;
		point[4].x = rectangle.Xmin + framesize;
		point[4].y = rectangle.Ymax - framesize;
		point[5].x = rectangle.Xmin;
		point[5].y = rectangle.Ymax;
		point[6].x = point[0].x;
		point[6].y = point[0].y;
		point[7].x = point[3].x;
		point[7].y = point[3].y;
}
/******************************************************************************************/
/**
 * IPSSDrawBox_Clip_Rect
 * 矩形部品の描画を行います
 * @note
 * NSV8.2:画面切換高速化対応
 */
//void IPSSDrawBox_Clip_Rect(
//	AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
//	rect &rBounds, // 描画矩形領域
//	rect &rInside, // 内部矩形エリア格納用
//	short nType, // 描画タイプ
//	short nMainColor, // メインカラー (-1:描画なし)
//	short nSubColor, // サブカラー (-1:描画なし)
//	short nFrameSize, // 枠の幅
//	short nUpperLeftColor, // 左上描画色 (-1:描画なし)
//	short nLowerRightColor, // 右下描画色 (-1:描画なし)
//	short nEdgeColor ) // 縁描画色 (-1:描画なし)
//{
//	//縁取りが点線になる場合がある 線の太さを1に指定
//	drw_set_context_bold( agsGS->drwctx, 1 );
//	drw_set_context_ls( agsGS->drwctx, DRW_LS_SOLID );
//	drw_set_context_dash( agsGS->drwctx, lLinTbl[0], 1 );
//	//色の値を判定
//	short nEdgeColor_Sub = IPSSDrawBox_CheckColor(nEdgeColor);
//	short nLowerRightColor_Sub = IPSSDrawBox_CheckColor(nLowerRightColor);
//	short nUpperLeftColor_Sub = IPSSDrawBox_CheckColor(nUpperLeftColor);
//	short nMainColor_Sub = IPSSDrawBox_CheckColor(nMainColor);
//	short nSubColor_Sub = IPSSDrawBox_CheckColor(nSubColor);
//
//	if( ( nType & IPSS_INSIDE_ONLY)==0 && nFrameSize > 0 ){
//
//		GFX_POINT UpperLeft_pt[POLYLINE_VERTEX_NUM]; //立体枠の座標を格納
//		GFX_POINT LowerRight_pt[POLYLINE_VERTEX_NUM]; //立体枠の座標を格納
//
//		if( nMainColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);//色の設定
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nUpperLeftColor_Sub] );//外枠を右下枠の色で塗りつぶす
//			drw_rectangle( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, rBounds.Xmax-rBounds.Xmin +1, rBounds.Ymax-rBounds.Ymin +1 );
//
//
//			// 立体枠（右下）の描画
//			IPSSDrawBox_LowerRight_Point(rBounds, nFrameSize, LowerRight_pt);
//
//			if( nLowerRightColor != -1 ){
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nLowerRightColor_Sub] );
//				drw_polygon( agsGS->drwctx, POLYGON_VERTEX_NUM, LowerRight_pt );//右下枠の色で塗りつぶす
//			}
//
//			//縁をまとめて描画
//			if(nEdgeColor != -1) {
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//				//外枠の描画
//				drw_rectangle( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, rBounds.Xmax-rBounds.Xmin +1, rBounds.Ymax-rBounds.Ymin +1 );
//				//立体枠（右下）の描画
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, LowerRight_pt );
//				//立体枠（外枠左上‐内枠左上）の描画
//				drw_line( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, rBounds.Xmin + nFrameSize, rBounds.Ymin + nFrameSize);
//			}
//			else if( ((agsGS->now_cm & 0x3FF) != GFX_CM_RGB565) ){ //縁の色がないとき、nLowerRightColorで立体枠の縁を実線で描く
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nLowerRightColor_Sub] );
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, LowerRight_pt );
//			}
//		}else{
//			// 立体枠（左上）描画
//			IPSSDrawBox_UpperLeft_Point(rBounds, nFrameSize, UpperLeft_pt);
//			if( nUpperLeftColor != -1 ){
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nUpperLeftColor_Sub] );
//				drw_polygon( agsGS->drwctx, POLYGON_VERTEX_NUM, UpperLeft_pt );
//
//				/* NSV5:NS5で下側の直線が欠ける件の対策 */
//				drw_line( agsGS->drwctx, UpperLeft_pt[3].x, UpperLeft_pt[3].y, UpperLeft_pt[4].x, UpperLeft_pt[4].y );
//			}
//
//			// 立体枠（右下）描画
//			IPSSDrawBox_LowerRight_Point(rBounds, nFrameSize, LowerRight_pt);
//			if( nLowerRightColor != -1 ){
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nLowerRightColor_Sub] );
//				drw_polygon( agsGS->drwctx, POLYGON_VERTEX_NUM, LowerRight_pt );
//			}
//			//縁をまとめて描画
//			if(nEdgeColor != -1) {
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//				//立体枠（左上）の描画
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, UpperLeft_pt );
//				//立体枠（右下）の描画
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, LowerRight_pt );
//			}else if( ((agsGS->now_cm & 0x3FF) != GFX_CM_RGB565) ){ //縁の色がないとき、塗りつぶしの色で立体枠の縁を実線で描く
//				drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//				//左上
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nUpperLeftColor_Sub] );
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, UpperLeft_pt );
//				//右下
//				drw_set_context_pix( agsGS->drwctx, agsGS->pix[nLowerRightColor_Sub] );
//				drw_polyline( agsGS->drwctx, POLYLINE_VERTEX_NUM, LowerRight_pt );
//			}
//		}
//	}
//	//矩形型2照光(Type1,2)
//	if(nType == IPSS_RECT2 && nMainColor != -1 && nSubColor != -1){
//		rect rr;
//
//		//上段側
//		memcpy( &rr, &rInside, sizeof(rect));
//		rr.Ymax = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 2;
//		if( nMainColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nMainColor_Sub] );//上段をメインカラーで塗りつぶす
//			drw_rectangle( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin+1, rr.Ymax - rr.Ymin+1 );
//		}
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			drw_rectangle( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin+1, rr.Ymax - rr.Ymin+1 );
//		}
//
//		//下段側
//		memcpy( &rr, &rInside, sizeof(rect));
//		rr.Ymin = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 2;
//
//		drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//
//		drw_set_context_pix( agsGS->drwctx, agsGS->pix[nSubColor_Sub] );//下段をサブカラーで塗りつぶす
//		drw_rectangle( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin+1, rr.Ymax - rr.Ymin+1 );
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			drw_rectangle( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin+1, rr.Ymax - rr.Ymin+1 );
//		}
//	//矩形型2照光(Type3,4)
//	}else if(nType == IPSS_RECT3 && nSubColor != -1){
//
//		drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//		drw_set_context_pix( agsGS->drwctx, agsGS->pix[nSubColor_Sub] );//内側をサブカラーで塗りつぶす
//		drw_rectangle( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin+1, rInside.Ymax - rInside.Ymin+1 );
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			drw_rectangle( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin+1, rInside.Ymax - rInside.Ymin+1 );
//		}
//
//		rect rr;
//		memcpy( &rr, &rInside, sizeof(rect));
//		if((rInside.Xmax - rInside.Xmin) > (rInside.Ymax - rInside.Ymin)){
//			rr.Xmax = rInside.Xmin + (rInside.Ymax - rInside.Ymin) / 5;
//			rr.Ymax = rInside.Ymin + (rInside.Ymax - rInside.Ymin) / 5;
//
//			rr.Xmin += (rInside.Ymax - rInside.Ymin) / 10;
//			rr.Xmax += (rInside.Ymax - rInside.Ymin) / 10;
//			rr.Ymin += (rInside.Ymax - rInside.Ymin) / 10;
//			rr.Ymax += (rInside.Ymax - rInside.Ymin) / 10;
//		}
//		else{
//			rr.Xmax = rInside.Xmin + (rInside.Xmax - rInside.Xmin) / 5;
//			rr.Ymax = rInside.Ymin + (rInside.Xmax - rInside.Xmin) / 5;
//
//			rr.Xmin += (rInside.Xmax - rInside.Xmin) / 10;
//			rr.Xmax += (rInside.Xmax - rInside.Xmin) / 10;
//			rr.Ymin += (rInside.Xmax - rInside.Xmin) / 10;
//			rr.Ymax += (rInside.Xmax - rInside.Xmin) / 10;
//		}
//		//内側にある円
//		if( nMainColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nMainColor_Sub] );
//			drw_oval( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin, rr.Ymax - rr.Ymin );
//		}
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			//矩形型2照光(Type3,4) 内側にある円形の縁
//			drw_oval( agsGS->drwctx, rr.Xmin, rr.Ymin, rr.Xmax - rr.Xmin, rr.Ymax - rr.Ymin );
//		}
//	}else{
//		if( nMainColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nMainColor_Sub] );
//			drw_rectangle( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin+1, rInside.Ymax - rInside.Ymin+1 );
//		}
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			drw_rectangle( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin+1, rInside.Ymax - rInside.Ymin+1 );
//		}
//	}
//}


/******************************************************************************************/
/**
 * IPSSDrawBox_Clip_Oval
 * 丸型部品の描画を行います
 * @note
 * NSV8.2:画面切換高速化対応
 */
//void IPSSDrawBox_Clip_Oval(
//	AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
//	rect &rBounds, // 描画矩形領域
//	rect &rInside, // 内部矩形エリア格納用
//	short nType, // 描画タイプ
//	short nMainColor, // メインカラー (-1:描画なし)
//	short nSubColor, // サブカラー (-1:描画なし)
//	short nFrameSize, // 枠の幅
//	short nUpperLeftColor, // 左上描画色 (-1:描画なし)
//	short nLowerRightColor, // 右下描画色 (-1:描画なし)
//	short nEdgeColor ) // 縁描画色 (-1:描画なし)
//{
//	//縁取りが点線になる場合がある 線の太さを1に指定
//	drw_set_context_bold( agsGS->drwctx, 1 );
//	drw_set_context_ls( agsGS->drwctx, DRW_LS_SOLID );
//	drw_set_context_dash( agsGS->drwctx, lLinTbl[0], 1 );
//
//	//カラーコード確認
//	short nEdgeColor_Sub = IPSSDrawBox_CheckColor(nEdgeColor);
//	short nLowerRightColor_Sub = IPSSDrawBox_CheckColor(nLowerRightColor);
//	short nUpperLeftColor_Sub = IPSSDrawBox_CheckColor(nUpperLeftColor);
//	short nMainColor_Sub = IPSSDrawBox_CheckColor(nMainColor);
//
//	if( ( nType & IPSS_INSIDE_ONLY)==0 && nFrameSize > 0 ){
//		//左上側円弧 1-1
//		if( nUpperLeftColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nUpperLeftColor_Sub] );
//			//左上側半円の描画
//			drw_oval_arc( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, 45*64, 225*64, rBounds.Xmax - rBounds.Xmin, rBounds.Ymax - rBounds.Ymin );
//		}
//
//		//右下側円弧
//		if( nLowerRightColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nLowerRightColor_Sub] );
//			drw_oval_arc( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, 225*64, 45*64, rBounds.Xmax - rBounds.Xmin, rBounds.Ymax - rBounds.Ymin );
//		}
//		//縁をまとめて描画
//		if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			//左上側半円の縁描画
//			drw_oval_arc( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, 45*64, 225*64, rBounds.Xmax - rBounds.Xmin, rBounds.Ymax - rBounds.Ymin );
//			//右下側半円の縁描画
//			drw_oval_arc( agsGS->drwctx, rBounds.Xmin, rBounds.Ymin, 225*64, 45*64, rBounds.Xmax - rBounds.Xmin, rBounds.Ymax - rBounds.Ymin );
//
//			//立体枠の縁＋半円の境界線を描画
//			GFX_POS nStartXPos;
//			GFX_POS nStartYPos;
//			GFX_POS nEndXPos;
//			GFX_POS nEndYPos;
//			double dCos,dSin;
//
//			dCos = ((rBounds.Xmax - rBounds.Xmin) / 2) * COS_45;
//			dSin = ((rBounds.Ymax - rBounds.Ymin-1) / 2) * SIN_45;
//
//			nStartXPos = rBounds.Xmin + ((rBounds.Xmax - rBounds.Xmin) / 2) + (short)dCos;
//			nStartYPos = rBounds.Ymin + ((rBounds.Ymax - rBounds.Ymin-1) / 2) - (short)dSin;
//
//			dCos = ((rBounds.Xmax - rBounds.Xmin) / 2) * COS_225;
//			dSin = ((rBounds.Ymax - rBounds.Ymin-1) / 2) * SIN_225;
//
//			nEndXPos = rBounds.Xmin + ((rBounds.Xmax - rBounds.Xmin) / 2) + (short)dCos;
//			nEndYPos = rBounds.Ymin + ((rBounds.Ymax - rBounds.Ymin-1) / 2) - (short)dSin;
//
//			//中心線
//			drw_line( agsGS->drwctx, nStartXPos, nStartYPos, nEndXPos, nEndYPos);
//		}
//	}
//	//内側の円
//	if( nMainColor != -1 ){
//		drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID);
//		drw_set_context_pix( agsGS->drwctx, agsGS->pix[nMainColor_Sub] );
//		drw_oval( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin, rInside.Ymax - rInside.Ymin );
//	}
//	if( nEdgeColor != -1 ){
//			drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE);
//			drw_set_context_pix( agsGS->drwctx, agsGS->pix[nEdgeColor_Sub] );
//			drw_oval( agsGS->drwctx, rInside.Xmin, rInside.Ymin, rInside.Xmax - rInside.Xmin, rInside.Ymax - rInside.Ymin );
//	}
//}
/******************************************************************************************/
/**
 * IPSSDrawBox_Clip
 * Mauiを介して矩形・丸型部品の描画を行います
 * @note
 * NSV8.2:画面切換高速化対応
 */
//void IPSSDrawBox_Clip(
//	AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
//	rect &rBounds, // 描画矩形領域
//	rect &rInside, // 内部矩形エリア格納用
//	short nType, // 描画タイプ
//	short nMainColor, // メインカラー (-1:描画なし)
//	short nSubColor, // サブカラー (-1:描画なし)
//	short nFrameSize, // 枠の幅
//	short nUpperLeftColor, // 左上描画色 (-1:描画なし)
//	short nLowerRightColor, // 右下描画色 (-1:描画なし)
//	short nEdgeColor ) // 縁描画色 (-1:描画なし)
//{
//	//groupの呼び出し
//	int group = (nType & IPSS_GROUP_MASK);
//
//	win_lock_region(agsGS->win, rBounds.Xmin, rBounds.Ymin, rBounds.Xmax-rBounds.Xmin +1, rBounds.Ymax-rBounds.Ymin +1);
//
//	if( group == IPSS_RECT_GROUP ){
//		IPSSDrawBox_Clip_Rect( agsGS, rBounds, rInside, nType, nMainColor, nSubColor, nFrameSize, nUpperLeftColor, nLowerRightColor, nEdgeColor);
//	}
//	else if( group == IPSS_OVAL_GROUP ){
//		IPSSDrawBox_Clip_Oval( agsGS, rBounds, rInside, nType, nMainColor, nSubColor, nFrameSize, nUpperLeftColor, nLowerRightColor, nEdgeColor );
//	}
//	win_unlock_region(agsGS->win);
//}


//////////////////////////////////////////////////////////////////////////////////
/**
* GetRstFontWidthHeightの説明\n
* ラスターフォントの幅と高さを求める関数です\n
*
* @param void 			*pHandle			I:部品ハンドル
* @param LPCTSTR 		pszFontName			I:フォント名
* @param int 			XSize				I:フォント横サイズ
* @param int 			YSize				I:フォント縦サイズ
* @param WORD 			c					I:文字コード
* @param BOOL 			bSmooth				I:スムージングフラグ
* @param int 			*nXPoint			O:横ピクセル数
* @param int 			*nXPoint			O:縦ピクセル数
*
* @return NONE
* @note
*
*/
BOOL GetRstFontWidthHeight(
			void* pHandle,		//(i)部品ハンドル
			LPCTSTR pszFontName,//(i)フォント名
			int XSize,//(i)フォント横サイズ
			int YSize,//(i)フォント縦サイズ
			WORD c,//(i)文字コード
			BOOL bSmooth,//(i)スムージングフラグ
			int *nXPoint,//(o)横ピクセル数
			int *nYPoint//(o)縦ピクセル数
			)
{
#ifndef _LINUX
	int nxpoint;//(o)横ピクセル数
	int nypoint;//(o)縦ピクセル数

	ASSERT(pHandle != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	char szFontName[33];
	WideCharToMultiByte( CP_ACP, 0, szFontName, -1, pszFontName, 32, NULL, NULL );
	if( pprgGlobal->getrastafont()->IOEM_GetRasterFontWidthHeight(
		(LPSTR)szFontName, XSize, YSize, c, bSmooth,
		nxpoint, nypoint ) ){
		*nXPoint = nxpoint;//(o)横ピクセル数
		*nYPoint = nypoint;//(o)縦ピクセル数
		return TRUE;
	}
#endif /*LINUX*/
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////////
/**
* CreateRstFontBitmapの説明\n
* ラスタフォントビットマップ作成を行う関数です\n
* 指定したフォントをビットマップデータにして返す
* @param void 			*pHandle			I:部品ハンドル
* @param LPCTSTR 		pszFontName			I:フォント名
* @param int 			XSize				I:フォント横サイズ
* @param int 			YSize				I:フォント縦サイズ
* @param WORD 			c					I:文字コード
* @param BOOL 			bSmooth				I:スムージングフラグ
* @param int 			*nXPoint			O:横ピクセル数
* @param int 			*nXPoint			O:縦ピクセル数
* @param BOOL 			bCreate				I:Bitmapを作るかどうか
*
* @return NONE
* @note
*
*/
HBITMAP CreateRstFontBitmap(
			void* pHandle,		//(i)部品ハンドル
			LPCTSTR pszFontName,//(i)フォント名
			int XSize,//(i)フォント横サイズ
			int YSize,//(i)フォント縦サイズ
			WORD c,//(i)文字コード
			BOOL bSmooth,//(i)スムージングフラグ
			int *nXPoint,//(o)横ピクセル数
			int *nYPoint,//(o)縦ピクセル数
			BOOL bCreate	//(i)Bitmapを作るかどうか
			)
{
#ifndef _LINUX /* OS-9ではﾋﾞｯﾄﾏｯﾌﾟでのﾗｽﾀ表示処理無し */
	long lBufSize;
	HBITMAP bitmap;
	int nxpoint;//(o)横ピクセル数
	int nypoint;//(o)縦ピクセル数
	char *rstdata;//フォントデータ

	ASSERT(pHandle != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	char szFontName[33];
	wcstombs(  szFontName, pszFontName, 32 );

	//バッファサイズ取得

	pprgGlobal->getrastafont()->IOEM_GetRasterFontPatternSize( (LPSTR*)szFontName,	XSize, YSize, &lBufSize );

	rstdata = new char[lBufSize*10];
	//フォントデータ取得
	if( pprgGlobal->getrastafont()->IOEM_GetRasterFontPattern(
		(LPSTR*)szFontName, XSize, YSize, c, bSmooth, rstdata,
		nxpoint, nypoint ) ){
		//データを取得できた
		if(bCreate){
			//ワード境界の調整必要
			if( nxpoint%16 == 0){
				//ワード単位なのでそのまま
				bitmap = CreateBitmap( nxpoint, nypoint, 1, 1, rstdata );
			}else{
				//ワード単位でないので1lineに1byte足す
				char *rstdata2 = new char[lBufSize + nypoint];
				int i,j, bytes;
				bytes = nxpoint/8;
				for( i=0; i<nypoint; i++ ){
					for( j=0; j<bytes; j++ ){
						rstdata2[i*(bytes+1) + j] =
							rstdata[i*bytes + j];
					}
					rstdata2[i*(bytes+1) + j] = 0;
				}
				bitmap = CreateBitmap( nxpoint, nypoint, 1, 1, rstdata2 );
				delete [] rstdata2;
			}
		}
		*nXPoint = nxpoint;//(o)横ピクセル数
		*nYPoint = nypoint;//(o)縦ピクセル数
	}else{
		bitmap = 0;
	}

	delete [] rstdata;
	return bitmap;
#else /*!LINUX*/
	return( 0 );
#endif /*!LINUX*/
}
//	機能	: ラスタフォント文字列のビットマップ作成
//
//	返り値	: ビットマップデータ
//
//	機能説明: 指定した文字列をビットマップにして返す
//

//ラスタフォントの場合以下の変数に複数の情報が入る
//pCaption->font.nFontPoint
//bit
//15		0:truetypeフォント 1:ラスタフォント
//14		0:スムージング無し 1:スムージング有り
//13-8		横サイズ
//7-0		縦サイズ

HBITMAP CreateRstStringBitmap(
			void* pHandle,
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString // 文字列
			)
{
#ifndef _LINUX /* OS-9ではﾋﾞｯﾄﾏｯﾌﾟでのﾗｽﾀ表示処理無し */
	HBITMAP bmp_all, bmp_all_org, bmp_tmp, bmp_tmp_org;
	int strw;		/*文字列の幅*/
	int xl,yl;				/*矩形ＸＹ長さ*/
	int max_row;				/*最大表示可能行数*/
	int cbuf_i;		/*元文字列のどこを調査しているか*/
	int past_cbuf_i;		/*元文字列のどこを調査しているか*/
	int i,j;		/*ループカウンタ*/
	int dispbuf_i;		/*元文字列のどこを調査しているか*/
	int x, y;
	typedef struct _strinfo {
		WCHAR *p;
		int column;		//横文字数
		int width;		//横ピクセル数
	} StrInfo;
	StrInfo *ps;		/*各行表示文字列先頭ポインタ*/
	int	row;		/*表示行数*/

	int XSize;//(i)フォント横サイズ
	int YSize;//(i)フォント縦サイズ
	BOOL bSmooth;//(i)スムージングフラグ
	int nXPoint;//(o)横ピクセル数
	int nYPoint;//(o)縦ピクセル数		文字高

/*もし文字長さが０なら処理を中止する*/
	if( _tcslen( pszString ) == 0 ){
		return (HBITMAP)0;
	}

	ASSERT(pCaption != NULL);

	//フォント縦横サイズ算出
	XSize = (pCaption->font.nFontPoint>>8) & 0x003F;
	YSize = pCaption->font.nFontPoint & 0x00FF;
	bSmooth = (pCaption->font.nFontPoint & 0x4000) ? TRUE : FALSE;

	ASSERT(r != NULL);

	//XYの長さ
	yl = r->bottom - r->top;
	xl = r->right - r->left;
	//全体のbitmap作成
	bmp_all = CreateBitmap( xl, yl, 1, 1, NULL );
	if( bmp_all == 0 ){
		return (HBITMAP)0;	//bitmapを取得できない
	}

	//とりあえず１文字作成して高さを取得する
//KIMURA 2000/03/30 OMRONラスタフォント追加 start
	(void)GetRstFontWidthHeight( pHandle,		//(i)部品ハンドル
			pCaption->font.szFontName,//(i)フォント名
			XSize,//(i)フォント横サイズ
			YSize,//(i)フォント縦サイズ
			TEXT(' '),//(i)文字コード
			bSmooth,//(i)スムージングフラグ
			&nXPoint,//(o)横ピクセル数
			&nYPoint//(o)縦ピクセル数
			);
//KIMURA 2000/03/30 OMRONラスタフォント追加 end

/*矩形高さから最大何行表示可能かを得る*/
	if(nYPoint == 0)
		return (HBITMAP)0;	//YPointを取得できない
	else
		max_row = (yl+nYPoint-1) / nYPoint;

/*表示文字列の先頭ポインタを格納する配列をアロケートする*/
	ps = new StrInfo[max_row];
	if( ps == 0){
		return (HBITMAP)0;	//メモリを取得できない
	}


	/*** 各行の先頭文字ポインタをセットする ***/
	strw = 0;
	row = 0;
	past_cbuf_i = 0;/* 縦が少ないと表示できない */
	dispbuf_i = 0;

	//検索文字列が終わるか、最大行になるまでループ
	TCHAR* pString = (TCHAR*)malloc((_tcslen( pszString ) + 1 )* sizeof(TCHAR));

	if (pString == NULL) {
		return (HBITMAP)0;
	}

	memcpy(pString, pszString,(_tcslen( pszString ) + 1 )* sizeof(TCHAR));

	TCHAR *token = NULL;
	token = _tcstok( pString, _T("\n") );
	while ( token ) {
		if (row >= max_row ) {
			break;
		}
		if ( token[_tcslen( token )-1] == '\r' ) {
			token[_tcslen( token )-1] = '\0';
	}
		ps[row].column = _tcslen( token );
		ps[row].width = 0;
		ps[row].p = &token[0];
		ps[row].end = &token[_tcslen( token )-1];
		row++;
		token = _tcstok( NULL, _T("\n") );
	}

	/*** 縦位置調整 ***/
	if( row > max_row ){	/* 高さが表示欄を越えるなら上から表示 */
		// todo 2. 下の座標を指定
		y = nYPoint;
	}else{
		switch( pCaption->nCaptionAttrV ){
		case CAPTION_ATTR_TOP:
			// todo 2. 下の座標を指定
			y = nYPoint;
			break;
		case CAPTION_ATTR_CENTER:
			// todo 2. 下の座標を指定
			y = ( yl - ( row ) * nYPoint ) / 2 + nYPoint;
			break;
		case CAPTION_ATTR_BOTTOM:
			// todo 2. 下の座標を指定
			y = r->bottom-r->top+1 - row * nYPoint + nYPoint;
			break;
		}
//KIMURA 2000/03/18 B-478 オフセット
		y += pCaption->nCaptionOfstV;
	}


	HDC hdc_all, hdc_tmp;

	hdc_all = CreateCompatibleDC( agsGS->hGenifaDC );
	bmp_all_org = (HBITMAP)SelectObject( hdc_all, bmp_all );
	hdc_tmp = CreateCompatibleDC( agsGS->hGenifaDC );


	//各行について横位置を調整しながらBMPセット
	for( i=0; i<row; i++ ){
		//todo 2. 1行の幅、高さを取得
		pStrLine = ( WCHAR* )calloc( _tcslen(ps[i].p) + 1, sizeof( WCHAR ) );
		if( pStrLine == NULL ){
			return ( HBITMAP )0;
			if (pString) {
				free( pString );
			}
		}
		wcsncpy( pStrLine, ps[i].p, _tcslen(ps[i].p) + 1);
		GetSize( pStrLine, pCaption, &rLine );

		/*** 横位置調整 ***/
			switch( pCaption->nCaptionAttrH ){
			case CAPTION_ATTR_LEFT:
				/* todo 1. [APT06-048] NS本体に比べ１ドット表示幅が狭い件の対策 */
				x = 1;
				break;
			case CAPTION_ATTR_CENTER:
				/* todo 1. [APT06-048] NS本体に比べ１ドット表示幅が狭い件の対策 */
				x = ( xl - ( rLine.right - rLine.left ) + 1 ) / 2;
				break;
			case CAPTION_ATTR_RIGHT:
				x = r->right-r->left - ( rLine.right - rLine.left );
				break;
			}
//KIMURA 2000/03/18 B-478 オフセット
		x += pCaption->nCaptionOfstH;

		// todo 2. フォントライブラリを使って1行描画
		IOEM_DrawText( hdc_all,
					   x,
					   y,
			IOEM_GetFont( ( CHAR* )GetFontIndex( pCaption->font.szFontName ) ),
			GetExpansionRate( pCaption->font.nFontPoint, pCaption->font.wFontStyle, pCaption->font.szFontName ),
					   pStrLine,
					   wcslen( pStrLine ),
					   NULL,
					   rLine.right - rLine.left,
					   rLine.bottom - rLine.top );

		//次の行へ
		y += rLine.bottom - rLine.top;		/* next line */

		free( pStrLine );
		pStrLine = NULL;
	}

	SelectObject( hdc_all, bmp_all_org );
	DeleteDC( hdc_all );
	DeleteDC( hdc_tmp );
	delete [] ps;
	free( pString );

	return bmp_all;
#else /*!LINUX*/
	return( 0 );
#endif /*!LINUX*/
}

//KIMURA 2000/03/19 B-989 色がおかしい start
HBITMAP CreateDIB( HDC hDC, int xl, int yl, LPBYTE* lpBuf )
{
#ifndef _LINUX
	BITMAPINFO *pbm;
	HBITMAP hBitmap;

	ASSERT(lpBuf != NULL);

	pbm = (BITMAPINFO*)new char[sizeof(BITMAPINFOHEADER)];

	/*	BITMAP情報構造体にデータをセット		*/
	pbm->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);	//	構造体のサイズ
	pbm->bmiHeader.biWidth = xl;		//	Xのピクセル数
	pbm->bmiHeader.biHeight = yl;		//	Yのピクセル数 縦反転
	pbm->bmiHeader.biPlanes = 1;	//	カラープレーン数
	pbm->bmiHeader.biBitCount	= 24;//	1バイトのピクセル数
	pbm->bmiHeader.biCompression = BI_RGB;//ビットフィールド
	pbm->bmiHeader.biSizeImage = ( xl * 24 / 8 ) * yl;
	pbm->bmiHeader.biXPelsPerMeter = 0;
	pbm->bmiHeader.biYPelsPerMeter = 0;
	pbm->bmiHeader.biClrUsed       = 0;
	pbm->bmiHeader.biClrImportant  = 0;

	hBitmap = CreateDIBSection(
		hDC,/* デバイス コンテキストのハンドル */
		pbm,/*ビットマップのサイズ､ 形式､ およびカラー データを含む構造体のアドレス */
		DIB_RGB_COLORS,/* カラー データの種類 (RGB値またはパレットのインデックス) を示す値 */
		(void**)&(*lpBuf),/* ビットマップのビット値へのポインタを受け取る変数へのポインタ */
		NULL,/* ファイル マッピング オブジェクトのハンドル (省略可能) */
		0);/* ファイル マッピング オブジェクト内のビットマップのビット値へのオフセット */

	delete [] pbm;
	return hBitmap;
#else /*!LINUX*/
	return( 0 );
#endif /*LINUX*/
}
//KIMURA 2000/03/19 B-989 色がおかしい end
//	機能	: ラスタフォント表示
//
//	返り値	:
//
//	機能説明: 指定した文字列を表示する
//
void IPSSDrawRstString(
			void* pHandle,
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString // 文字列
			)
{
#ifndef _LINUX /* OS-9ではﾋﾞｯﾄﾏｯﾌﾟでのﾗｽﾀ表示処理無し */
	HBITMAP bmp_mask, bmp_mask_org;
	HDC hdc_mask;

	//文字列全体のBMPを作成
	bmp_mask = CreateRstStringBitmap( pHandle, agsGS, r,	pCaption, pszString );
	if( bmp_mask == 0 ){
		return;
	}

	hdc_mask = CreateCompatibleDC( agsGS->hGenifaDC );
	bmp_mask_org = (HBITMAP)SelectObject( hdc_mask, bmp_mask );
//KIMURA 2000/03/19 B-989 色がおかしい start
    COLORREF        rgb_c;          // 色
	rgb_c = RGB(ucColorRedSys[pCaption->font.bFontColor],ucColorGreenSys[pCaption->font.bFontColor],ucColorBlueSys[pCaption->font.bFontColor]);
	int xl,yl;				/*矩形ＸＹ長さ*/
	HBITMAP bmp_image, bmp_image_org;
	HDC hdc_image;
	RECT image_r;
	yl = r->bottom - r->top;
	xl = r->right - r->left;
	hdc_image = CreateCompatibleDC( agsGS->hGenifaDC );
	LPBYTE pBuffer;
	bmp_image = CreateDIB( agsGS->hGenifaDC, xl, yl, &pBuffer );


	bmp_image_org = (HBITMAP)SelectObject( hdc_image, bmp_image );

	HBRUSH hBrush = CreateSolidBrush( rgb_c );
	HBRUSH hOldBrush = (HBRUSH)SelectObject( hdc_image, hBrush );
	image_r.top = 0;	image_r.bottom = yl;
	image_r.left = 0;	image_r.right = xl;
	FillRect( hdc_image, &image_r, hBrush );
	SelectObject( hdc_image, hOldBrush );
	DeleteObject( hBrush );
//KIMURA 2000/03/19 B-989 色がおかしい end

	//色設定
	SetBkColor( agsGS->hGenifaDC, RGB(0,0,0) );
	SetTextColor( agsGS->hGenifaDC, RGB(255,255,255) );

	//描画部分を黒にする
	StretchBlt( agsGS->hGenifaDC,
		r->left, r->top, r->right-r->left, r->bottom-r->top,
		hdc_mask, 0, 0, r->right-r->left,r->bottom-r->top, SRCAND );


//KIMURA 2000/03/19 B-989 色がおかしい start
	//イメージをマスクする
	SetBkColor( agsGS->hGenifaDC, RGB(255,255,255) );
	SetTextColor( agsGS->hGenifaDC, RGB(0,0,0) );
	StretchBlt( hdc_image,
		0, 0, r->right-r->left, r->bottom-r->top,
		hdc_mask, 0, 0, r->right-r->left,r->bottom-r->top, SRCAND );

	//イメージを転送する
	StretchBlt( agsGS->hGenifaDC,
		r->left, r->top, r->right-r->left, r->bottom-r->top,
		hdc_image, 0, 0, r->right-r->left,r->bottom-r->top, SRCPAINT );

//KIMURA 2000/03/19 B-989 色がおかしい end
	SelectObject( hdc_mask, bmp_mask_org );
	DeleteDC( hdc_mask );
	DeleteObject( bmp_mask );
//KIMURA 2000/03/19 B-989 色がおかしい start
	SelectObject( hdc_image, bmp_image_org );
	DeleteDC( hdc_image );
	DeleteObject( bmp_image );
//KIMURA 2000/03/19 B-989 色がおかしい end
#endif /*LINUX*/
}

//KIMURA 99/10/20 OMRONラスタフォント対応 end

//	機能	: 文字列描画
//
//	返り値	: なし
//
//	機能説明: 指定矩形領域内に文字列を描画します。
//
void WINAPI IPSSDrawCaption(
			void *pHandle, // 部品ハンドル
			HWND hWnd, // ウィンドウハンドル
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString ) // 文字列
{
	TEXTATTRIBUTE ta;
	rect rBounds;

#ifdef	_LINUX /* 文字列表示時のクリップ対策 2000.03.11 */
	rect rClip;

	ASSERT(agsGS != NULL);
	ASSERT(r != NULL);
	ASSERT(pCaption != NULL);
	// 00.11.1 K.Konomi 1dotづつクリップエリアが広がってしまう
	set_rect( &rClip, agsGS->agsUser.cliprect.Xmin,  agsGS->agsUser.cliprect.Ymin,
					  agsGS->agsUser.cliprect.Xmax, agsGS->agsUser.cliprect.Ymax );
#else /*LINUX ･･･ OS-9版ではdraw_caption内でﾗｽﾀ処理を行う */
	if( pCaption->font.nFontPoint & 0x8000 ){
		IPSSDrawRstString( pHandle, agsGS, r, pCaption, pszString );
		return;
	}
#endif /*LINUX*/

	_tcscpy( ta.szFontName,pCaption->font.szFontName );
	ta.nFontPoint = pCaption->font.nFontPoint;
	ta.wFontStyle = pCaption->font.wFontStyle;
	ta.bFontColor = pCaption->font.bFontColor;
	ta.bBackColor = -1;
	ta.wUnderline = 0;
	ta.wStrikeOut = 0;
	ta.nHPosition = pCaption->nCaptionAttrH;
	ta.nHOffset = pCaption->nCaptionOfstH;
	ta.nVPosition = pCaption->nCaptionAttrV;
	ta.nVOffset = pCaption->nCaptionOfstV;

	rBounds.Xmin = (short)r->left;
	rBounds.Ymin = (short)r->top;
	rBounds.Xmax = (short)r->right-1;
	rBounds.Ymax = (short)r->bottom-1;

	DROW_CAPTION( agsGS, &rBounds, &ta, pszString );

#ifdef	_LINUX /* 文字列表示時のクリップ対策 2000.03.11 */
	clip_rect(agsGS, &rClip);
#endif  /*LINUX*/
}

#ifdef _LINUX
#include "extfont.h"
#endif

/////////////////////////////////////////////////////////////////////////////////////////////////
/**
* IPSSDrawCaptionExの説明 \n
* 文字列描画(高速描画対応版) 指定矩形領域内に文字列を描画します。
* 機能的にはIPSSDrawCaptionと同じですが、フォント情報を一元管理し、高速描画に対応しています。
*
* @param	 void*	pHandle
*						I:部品ハンドル\n
* @param	 HWND	hWnd
*						I:ウィンドウハンドル\n
* @param	 AGSWINDOW_SYS*	agsGS
*						I: GENIFA描画ハンドル\n
* @param	 RECT*	r
*						I:描画矩形\n
* @param	 IPSS_CAPTION*	pCaption
*						I:文字属性\n
* @param	 TCHAR*	pszString
*						I:文字列\n
* @param	 short*	nFont
*						I:フォント番号\n
* @param	 short*	nBackColor
*						I:背景色\n
* @return	void	none
*
* @see		各部品のDrawPartsなど()
*
* @todo 1.	2007.05.08 [NSV700]きれいなフォント対応 背景色を渡すように変更 \n
*/
void WINAPI  IPSSDrawCaptionEx(
			void *pHandle, // 部品ハンドル
			HWND hWnd, // ウィンドウハンドル
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString, // 文字列
			short *nFont, 			// フォント番号
			short nBackColor )		// 背景色
{

#ifdef _LINUX
	// todo 1. 7セグフォントの場合背景色が必要なので、背景色を渡す
	if( EXT_TXT_GUT_7SEG != ext_txt_get_unifont_type( IPSSGetFontHandle( pCaption->font.szFontName ) ) ){
		IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, r, pCaption, pszString, nFont, -1);
	}else{
		IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, r, pCaption, pszString, nFont, nBackColor );
	}
#else
	IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, r, pCaption, pszString, nFont, -1 );
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////
/**
* IPSSDrawCaptionEx2の説明 \n
* 文字列描画(高速描画対応版)
* 指定矩形領域内に文字列を描画します。
* 機能的にはIPSSDrawCaptionと同じですが、フォント情報を一元管理し、高速描画に対応しています。
*
* @param	 void*	pHandle
*						I:部品ハンドル\n
* @param	 HWND	hWnd
*						I:ウィンドウハンドル\n
* @param	 AGSWINDOW_SYS*	agsGS
*						I: GENIFA描画ハンドル\n
* @param	 RECT*	r
*						I:描画矩形\n
* @param	 IPSS_CAPTION*	pCaption
*						I:文字属性\n
* @param	 TCHAR*	pszString
*						I:文字列\n
* @param	 short*	nFont
*						I:フォント番号\n
* @param	 short*	nBackColor
*						I:背景色指定（-1）\n
* @return	void	none
*
* @see		IPSSDrawCaptionEx()
*
* @todo 1.	2007.04.04 [NSV700]きれいなフォント対応\n
* @todo 2.	2008.04.01 [NSV800]画面切り替え性能改善 文字列描画前のSYNCを外す
*/
void WINAPI  IPSSDrawCaptionEx2(
			void *pHandle, // 部品ハンドル
			HWND hWnd, // ウィンドウハンドル
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString, // 文字列
			short *nFont,
			short nBackColor) // フォント番号
{
	short n					 = 0;
	IPSS_CAPTION Caption	 = {0};
	PANEL_FONT Font			 = {0};
	rect rBounds			 = {0};
	LOGFONT lf				 = {0};
	TEXTATTRIBUTE ta		 = {0};
	RECT RClip				 = {0};
	rect rClipNew			 = {0};
	rect rClip				 = {0};

	ASSERT(pHandle != NULL);
	ASSERT(r != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	if(r->left >= r->right || r->top >= r->bottom) return;	// 00.11.1 K.Konomi 表示エリアなし

	/* もし文字長さが０なら処理を中止する */
	if( pszString==NULL || _tcslen( pszString ) == 0 ) {	/* 00/11/09 add by Nakata */
		return ;
	}

	ASSERT(agsGS != NULL);

	/* パスワード表示はユーザー動画の文字列部品のみとする 2000.11.27 */
	if ( agsGS->nPassWord ){
		if ( ((PANEL_USER_DLL*)pHandle)->getpdData()->wType != ACT_STRING_USER ){
			agsGS->nPassWord = 0;
		}
	}

#ifdef	_LINUX /* 文字列表示時のクリップ対策 2000.03.11 */
	// 00.11.1 K.Konomi 1dotづつクリップエリアが広がってしまう
	set_rect( &rClip, agsGS->agsUser.cliprect.Xmin,  agsGS->agsUser.cliprect.Ymin,
					  agsGS->agsUser.cliprect.Xmax, agsGS->agsUser.cliprect.Ymax );
#endif /*LINUX*/

	if( pprwGlobal->getclipframe() != NULL ){
#ifndef _LINUX
		GetClipBox( agsGS->hGenifaDC, &RClip );
		RClip.bottom--;		// 2000.2.17 補正
		RClip.right--;
		PNLRect2GenRect( &RClip, &rClip );
#endif /*!LINUX*/
		if( incept_rect( &rClip, pprwGlobal->getclipframe(), &rClipNew ) == 0 )
			return;
		clip_rect(agsGS, &rClipNew);
	}

#ifndef _LINUX /* OS-9版ではdraw_caption...でﾗｽﾀ対応 */
	ASSERT(pCaption != NULL);

	if( pCaption->font.nFontPoint & 0x8000 ){
		IPSSDrawRstString( pHandle, agsGS, r, pCaption, pszString );
		if( pprwGlobal->getclipframe() != NULL ){
			PNLRect2GenRect( &RClip, &rClip );
			clip_rect(agsGS, &rClip);
		}
		return;
	}
#endif /*LINUX*/

/* ウィンドウごとにフォント情報を持つとメモリを消費するのでBASEウィンドウのみが持つ */
	pprwGlobal = pprgGlobal->getchildrunwindow(0);

	ASSERT(nFont != NULL);

	if( *nFont == 0 ){

		memcpy( &Font, &pCaption->font,sizeof(PANEL_FONT));
		Caption.font.bFontColor = 0;
		for( n = 0; n < pprwGlobal->getfontnum(); n++ ){
			// 2003.10.08 DB5649 ﾌｫﾝﾄ名がない場合、無効な登録になるので処理を中止する
			if( lstrlen( Font.szFontName ) == 0 ){
				return;
			}
			/* フォント名、サイズ、スタイルが違うとcreateしていたが、フォント名が同じなら同じとする */
			if( lstrcmp( pprwGlobal->getfontinfo(n).szFontName, Font.szFontName ) == 0 ){
				*nFont = n+1;
				break;
			}
		}

		if( *nFont == 0 ){
			*nFont = pprwGlobal->getfontnum()+1;
			pprwGlobal->incrementfontnum();
			if( pprwGlobal->getfontnum() == 1 ){
				pprwGlobal->setfontinfobuffer((PPANEL_FONT)malloc(sizeof( PANEL_FONT )*pprwGlobal->getfontnum()));
				pprwGlobal->copyfontinfo(*nFont-1, &pCaption->font);
				pprwGlobal->setfonthandlebuffer((HFONT*)malloc(sizeof(HFONT)*pprwGlobal->getfontnum()));
			}else{
				pprwGlobal->setfontinfobuffer((PPANEL_FONT)realloc(pprwGlobal->getfontinfobuffer(),sizeof(PANEL_FONT)*pprwGlobal->getfontnum()));
				pprwGlobal->copyfontinfo(*nFont-1, &pCaption->font);
				pprwGlobal->setfonthandlebuffer((HFONT*)realloc(pprwGlobal->getfonthandlebuffer(),sizeof( HFONT )*pprwGlobal->getfontnum()));
			}
			lf.lfHeight = pprwGlobal->getfontinfo(*nFont-1).nFontPoint;
			lf.lfWidth = pprwGlobal->getfontinfo(*nFont-1).nFontPoint/2;
			lf.lfEscapement     = 0;
			lf.lfOrientation    = 0;

			switch(pprwGlobal->getfontinfo(*nFont-1).wFontStyle){
				case GS_FONT_STYLE_NORMAL:
					lf.lfWeight = FW_NORMAL;
					lf.lfItalic = FALSE;
					break;
				case GS_FONT_STYLE_ITALIC:
					lf.lfWeight = FW_NORMAL;
					lf.lfItalic = TRUE;
					break;
				case GS_FONT_STYLE_BOLD:
					lf.lfWeight = FW_BOLD;
					lf.lfItalic = FALSE;
					break;
				case GS_FONT_STYLE_BOLDITALIC:
					lf.lfWeight = FW_BOLD;
					lf.lfItalic = TRUE;
			}
			lf.lfUnderline = 0;
			lf.lfStrikeOut = 0;
			lf.lfCharSet		= DEFAULT_CHARSET;
			lf.lfOutPrecision	= OUT_DEFAULT_PRECIS;
			lf.lfClipPrecision	= CLIP_DEFAULT_PRECIS;
			lf.lfQuality		= DEFAULT_QUALITY;
			lf.lfPitchAndFamily = DEFAULT_PITCH;

#ifdef	 _LINUX
			_tcscpy(lf.lfFaceName, (LPCTSTR)pprwGlobal->getfontinfo(*nFont-1).szFontName);
#else  /*_LINUX*/
			lstrcpy(lf.lfFaceName, pprwGlobal->pFont[*nFont-1].szFontName);
#endif  /*_LINUX*/
			pprwGlobal->setfonthandle(*nFont-1, CreateFontIndirect( &lf ));
		}
	}

#ifdef	_LINUX
	lstrcpy( ta.szFontName,(LPCTSTR)pCaption->font.szFontName );
#else //_LINUX
	lstrcpy( ta.szFontName,pCaption->font.szFontName );
#endif//_LINUX
	ta.nFontPoint = pCaption->font.nFontPoint;
	ta.wFontStyle = pCaption->font.wFontStyle;
	ta.bFontColor = pCaption->font.bFontColor;
	ta.bBackColor = nBackColor;
	ta.wUnderline = 0;
	ta.wStrikeOut = 0;
	ta.nHPosition = pCaption->nCaptionAttrH;
	ta.nHOffset = pCaption->nCaptionOfstH;
	ta.nVPosition = pCaption->nCaptionAttrV;
	ta.nVOffset = pCaption->nCaptionOfstV;

	rBounds.Xmin = (short)r->left;
	rBounds.Ymin = (short)r->top;
	rBounds.Xmax = (short)r->right-1;
	rBounds.Ymax = (short)r->bottom-1;

#ifdef	_LINUX
	{
	// todo 2. 2007.04.17 [NSV700]コンテンツ機能
	UNIFONT font = NULL;
	// todo 1. 2007.03.23 [NSV700]ベクタフォント対応
//	check pzstring for utf8 or utf16.

char *ptr = (char *)pszString+1;

utf8_flag = true;
for (int i=0; i < gcslen(pszString);i=i+2) {
	if(*(ptr+i) != 0) {
		utf8_flag = false;
		break;
	}
}

	font = IPSSGetFontHandle( ta.szFontName );

	// 2003.10.08 DB5649 ﾌｫﾝﾄﾊﾝﾄﾞﾙが取得できなければ処理を中止する
	// 2007.04.04 フォントハンドルはpFont->loc.fontをチェックする
	if( font == NULL ) {
		return ;
	}
	/* DB6325 大きい矩形の後に文字列を描画すると表示しない場合があるので追加 */
		// todo 2. 高速化のためSYNCを外す
		//drw_gdc_sync( agsGS->drwctx );
		
		
//=====================================================================================
// NSV3 porting : changes for escaping non printable characters in scalable gothic 
//======================================================================================
/* if non printable character in scalable font is detected then the string buffer start character is escaped 
	by incrementing the pinter by 1;
	This problem was limited to Scalable font only and was handled by Arphic library in NSv2 
	On NSv3 it as not handled by arphic and a space was visible in place of non printable character .
	
	InGothic:ARP_MB_GOTHIC is the font name for scalable gothic which is in wide char and is compared . 
*/

#ifdef _LINUX
	WCHAR InGothic[15] = {0x0041,0x0052,0x0050,0x005F,0x004D,0x0042,0x005F,0x0047,0x004F,0x0054,0x0048,0x0049,0x0043,0};//{"ARP_MB_GOTHIC"};

	if(wcscmp(ta.szFontName,InGothic)==0){

		if(pszString[0]==0x7f || (pszString[0]>=0x00 && pszString[0]<0x20)){
																								// non printable characters
			pszString++;

		}

	}
#endif // LINUX	
	
	draw_caption_unicode_font( agsGS, &rBounds, &ta ,font, pszString );
	}
#else //_LINUX
	draw_caption_unicode_font( agsGS, &rBounds, &ta ,pprwGlobal->getfonthandle(*nFont-1), pszString );
#endif //_LINUX

#ifdef	_LINUX  /* 文字列表示時のクリップ対策 2000.03.11 */
	clip_rect(agsGS, &rClip);
#else  /*LINUX*/
/* ウィンドウごとにフォント情報を持つとメモリを消費するのでBASEウィンドウのみが持つ */
/* 元に戻す */
	pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	if( pprwGlobal->getclipframe() != NULL ){
		PNLRect2GenRect( &RClip, &rClip );
		clip_rect(agsGS, &rClip);
	}
#endif /*LINUX*/
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

/**
 * 指定の画面が存在するかを確認する
 *
 * @param void	*pHandle	部品ハンドル
 * @param int	iPage	現在の画面番号
 * @return BOOL	\n
 *			TRUE : 有り \n
 *			FALSE; 無し \n
 * @note 2006.10.09 [NSV700] 新規作成
 */
BOOL IPSSIsExistPage( void* pHandle, int iPage )
{
	BOOL				bExist		= FALSE;
	TCHAR*				pszPath		= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
#ifdef _LINUX
	;
#else  /* LINUX */
	TCHAR		szFileName[_MAX_PATH];
#endif /* LINUX */

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

#ifdef _LINUX
	if( iPage < PAGE_MAX_IN_PROJECT ) {
		if ( check_the_page_exists(pprgGlobal->getprojectdata()->page_flags, iPage) ){
			bExist = TRUE;
		} else {
			bExist = FALSE;
		}
	} else {
		bExist = FALSE;
	}
#else  /* LINUX */
	pszPath = pprgGlobal->getprojectdatapath();
	if( iPage >= 0x1000 ){	/* [NSV7]画面番号4096(Pnlpg1000.ipw)以上の場合は4桁処理を行う */
		_stprintf(szFileName, MAKE_PAGE_PATH_FNAMEL, pszPath, iPage);
	}else{
		_stprintf(szFileName, MAKE_PAGE_PATH_FNAME, pszPath, iPage);
	}
	bExist = ( _taccess( szFileName, 0 ) == 0 ) ? TRUE : FALSE;
#endif /* LINUX */

	return bExist;
}

/**
 * 次／前ページ画面番号を取得する
 *
 * @param void	*pHandle	部品ハンドル
 * @param short	nPlusMinus  0:次/1:前
 * @param int	iCurPage	現在の画面番号
 * @return int	次／前ページの画面番号
 * @note 2006.10.09 [NSV700] 新規作成
 */
int IPSSGetPagePlusMinus( void* pHandle, short nPlusMinus, int iCurPage )
{
	int iNewPage	= 0;
	int i			= 0;

	iNewPage = iCurPage;

	/* 引数チェック */
	if( !pHandle ){
		return iNewPage;
	}

	/* ポップアップメニューの場合切換不可 */
	if( IPSSIsPopupPage( pHandle, iCurPage ) ){
		return iNewPage;
	}

	/* +1 */
	if( nPlusMinus == 0 ){
		for( i = iCurPage + 1; i < PAGE_MAX_IN_PROJECT; i++ ){
			if( IPSSIsExistPage( pHandle, i ) && !IPSSIsPopupPage( pHandle, i ) ){
				iNewPage = i;
				break;
			}
		}
	/* -1 */
	}else{
		for( i = iCurPage - 1; i >= 0; i-- ){
			if( IPSSIsExistPage( pHandle, i ) && !IPSSIsPopupPage( pHandle, i ) ){
				iNewPage = i;
				break;
			}
		}
	}

	return iNewPage;
}

/**
 IPSSPnlCommandButtonの説明
 コマンドボタンの処理

 @param void	*pHandle	部位ハンハンドル
 @param void	nAction		0=画面切換、1=PANEL終了、2=ｼｽﾃﾑ終了、3=画面戻す、4=画面進む\n
							5=ﾍﾟｰｼﾞ選択、6=ﾎﾟｯﾌﾟｱｯﾌﾟｸﾛｰｽﾞ、7=ｳｨﾝﾄﾞｳ移動、8=画面表示
 @param void	nNewPage	nAction=0or8 : 新しいページの番号\n
							nAction=6    : 閉じるポップアップ画面の場合
 @return int	<0  : コマンドボタン処理失敗 \n
				>=0 : 現在のページ番号
 @todo 1. 2003.11.19 NSV6:ON残り対策 ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動ﾓｰﾄﾞにしたとき、ﾀｯﾁｶｳﾝﾀ初期化しておく
 @todo 2. 2006.10.09 [NSV700] マルチボタンランプ部品 次／前ページ対応
 @todo 3. 2007.04.29 [NSV700] マルチボタンランプ部品 ラダーモニタ／プロコン対応
 @todo 4. 2008.08.19 [NSV810] キャリブレーション設定画面切替対応
 @todo 5. 2010.09.19 [NSV850] NEXトラブルシュータ対応
*/
int WINAPI IPSSPnlCommandButton(
					void *pHandle,  // 部品ハンドル
					int nAction,    // 動作タイプ
					int nNewPage)	// 新しいページ
{
	int iPage,iCurPage,i;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_RUN_WINDOW pprwGlobal;
#ifdef _LINUX
	void *pGlobal;
	int nNewPagew;
#endif

	ASSERT(pHandle != NULL);

	pprwGlobal = (PPANEL_RUN_WINDOW)((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	pprgGlobal = (PPANEL_RUN_GLOBAL)((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if(pprwGlobal == NULL){		// Project cyclic macroからの要求時
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
		if(pprwGlobal == NULL) return -1;
	}
	iCurPage = pprwGlobal->getcrntpage();	// 現在のページ番号
	TRACE0(("IPSSPnlCommandButton "
			"iCurPage=%d,nAction=%d, nNewPage=%d, nSysMenuFlag=%d\n",
			iCurPage, nAction, nNewPage, wincmn->getnSysMenuFlag()));

	///	動作種別による処理実行
	switch(nAction){
		case 0 :         //  ページ換え
			if(nNewPage >= SYSTEM_PAGE_HEADNO){	// 2000.2.19
				if(pprgGlobal->gettestmode()){
#ifndef _LINUX
					PNLFrameContinID( pprgGlobal,IDS_TEST_NOTSUPPORT);
#endif /*!LINUX*/
					return -1;
				}
			}
#ifdef _LINUX
			/* 00.12.15 add by Nakata
			/// ｼｽﾃﾑﾒﾆｭｰ画面の初期画面、SwitchBox、ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示、NSJﾄﾗﾌﾞﾙｼｭｰﾀのみ許可する
			*/
			if ( (wincmn->getnSysMenuFlag() == 0) &&
				 (wincmn->getChild_Dataaddr(TKEY_WIN_NO)->nstatus != WINDISP_ON) &&
				 (nNewPage >= IDOL_PANEL_NO) &&
				 (nNewPage != SYS_MENU_PAGE) &&
				 (nNewPage != SYS_SWITCHBOX) &&					/* SwitchBoxへの切替追加 2002.09.27 T.Shimizu */
				 (nNewPage != SYS_CAPTUREDISP) &&				/* [NSV6]ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示 */
				 (nNewPage != SYS_TROUBLESHOOT) &&				/* [NSV7]ﾄﾗﾌﾞﾙｼｭｰﾀ表示 */
				(nNewPage != SYS_LADDERMONITOR) &&				// [NSV700]ラダーモニタ機能
				(nNewPage != SYS_PROCON_CS) &&					// [NSV700]プロコン機能(CS)
				(nNewPage != SYS_PROCON_C) &&					// [NSV700]プロコン機能(C)
				(nNewPage != SYS_DATATRACE) &&	    			// [NSV700]データトレース機能
				(nNewPage != SYS_CALIBRATION_TOOL) &&	   		// [NSV810]キャリブレーション設定
				(nNewPage != SYS_NEX_TS_USER_ERROR ) &&			// [NSV850]NEXトラブルシュータ
 				(nNewPage != SYS_NEX_TS_USER_LOG) &&				// [NSV850]NEXトラブルシュータ
 				(nNewPage != SYS_NEX_TS_CTRL_ERROR_MODULE) &&		// [NSV850]NEXトラブルシュータ
 				(nNewPage != SYS_NEX_TS_CTRL_LOG) &&				// [NSV850]NEXトラブルシュータ
 				(nNewPage != SYS_NEX_TS_USER_ERROR_NODE) &&			// [NSV850]NEXトラブルシュータ
				 (nNewPage != SYS_OPELOG_1) &&					// [NSV720]操作ログ画面　2008.2.21
				 (nNewPage != SYS_OPELOG_2) ){
					return -1;
			}
 			/* システムメニュー移行処理時のポップアップ消去 2000.08.08 */
 			if( (nNewPage == SYS_MENU_PAGE) ||
 				(nNewPage == SYS_SWITCHBOX) ||		/* SwitchBoxへの切替追加 2002.09.27 T.Shimizu */
				(nNewPage == SYS_CAPTUREDISP) ||	/* [NSV6]ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示 */
				(nNewPage == SYS_TROUBLESHOOT) ||	/* [NSV7]ﾄﾗﾌﾞﾙｼｭｰﾀ表示 */
				(nNewPage == SYS_LADDERMONITOR) ||	// [NSV700]ラダーモニタ機能
				(nNewPage == SYS_PROCON_CS) ||		// [NSV700]プロコン機能(CS)
				(nNewPage == SYS_PROCON_C) ||		// [NSV700]プロコン機能(C)
				(nNewPage == SYS_DATATRACE)	||	    // [NSV700]データトレース機能
				(nNewPage == SYS_CALIBRATION_TOOL)	||	    		// [NSV810]キャリブレーション設定
 				(nNewPage == SYS_NEX_TS_USER_ERROR ) ||			// [NSV850]NEXトラブルシュータ
 				(nNewPage == SYS_NEX_TS_USER_LOG) ||				// [NSV850]NEXトラブルシュータ
 				(nNewPage == SYS_NEX_TS_CTRL_ERROR_MODULE) ||		// [NSV850]NEXトラブルシュータ
 				(nNewPage == SYS_NEX_TS_CTRL_LOG) ||				// [NSV850]NEXトラブルシュータ
 				(nNewPage == SYS_NEX_TS_USER_ERROR_NODE) ||			// [NSV850]NEXトラブルシュータ
 				(nNewPage == SYS_OPELOG_1) ||						// [NSV720]操作ログ画面　2008.2.21
				(nNewPage == SYS_OPELOG_2) ){
				int nWcnt;
				///ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示機能はNS5では未ｻﾎﾟｰﾄ
				if( ( wincmn->getcResolution() == 'Q' ) && ( nNewPage == SYS_CAPTUREDISP ) ){
					return -1;
				}
				/* 画面きり変えフラグをOFFにする 2000.10.31 */
				if(wincmn->getPageChangePostedFlag()) {
					wincmn->setPageChangePostedFlag(FALSE);
				}
				pGlobal = pprgGlobal;	// 00.11.1 K.Konomi Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく
				nNewPagew = nNewPage;

				for(nWcnt = 1; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
					if(pprgGlobal->getchildrunwindow(nWcnt) != NULL){
						//	ここでPopup Windowを閉じる
						/* ポップアップからの呼ばれたら自分だけはポストする 2000.10.26 */
						if ( pprgGlobal->getchildrunwindow(nWcnt)->getcrntpage() == pprwGlobal->getcrntpage() ){
							PostMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,0L);
						} else {
							pprgGlobal->getchildrunwindow(nWcnt)->setonevent(0);
							SendMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,1L);	// 0.11.1 K.Konomi 引数にて通信再開しない様にセット
							pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
						}
					}
				}
				nNewPage = nNewPagew;
				/// todo 3. [NSV700] ﾗﾀﾞｰﾓﾆﾀの場合、RUN終了する
				if( PNLChkChgSysPage( pprgGlobal,	nNewPage, CHG_SYSMENU_CMDBTN ) == 1 ) {
					if( PNLPrepareSysPage( pprgGlobal, nNewPage, CHG_SYSMENU_CMDBTN ) == 0 ){
						//	ラン終了し起動する場合(ﾗﾀﾞｰﾓﾆﾀ、ﾌﾟﾛｺﾝ)、画面ヒストリに登録
						PNLSetHistory(pprwGlobal, nNewPage);
						PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE,0,0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
						return nNewPage;
					}
				} else {
					if(	(nNewPage != SYS_OPELOG_1) &&	    // [NSV720]操作ログ画面　2008.3.4
						(nNewPage != SYS_OPELOG_2) ){
						return -1;
					}
				}
			}
#endif /* _LINUX */
			//	画面ヒストリに登録
			PNLSetHistory(pprwGlobal, nNewPage);
			//	ページ変更メッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)nNewPage);
			iCurPage = nNewPage;
			break;
		case 1 :     //  PANEL終了
			pprgGlobal->setonremote(1);		//	CBによる終了
			PostMessage(pprgGlobal->getframewindow(), WM_CLOSE, 0, 0L);
			break;
		case 2 :       //  システム終了
			pprgGlobal->setonremote(1);		//	CBによる終了
			pprgGlobal->setsystemquit(1);		//	shutdown
			PostMessage(pprgGlobal->getframewindow(), WM_CLOSE, 0, 0L);
			break;
		case 3 :         //  操作画面戻す
			pprwGlobal = pprwGlobal->getrunglobal()->getchildrunwindow(0);	// base windowのtableにｾｯﾄ
			if(pprwGlobal==NULL) break;
			// get current page
			iPage = pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-1);
			if( PNLIsPopupPage(pprgGlobal->getprojectdata(),(short)iPage)>0 ){
				// popup window
				int nWcnt;
				for(nWcnt = 1; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
					if(pprgGlobal->getchildrunwindow(nWcnt)){
						if(pprgGlobal->getchildrunwindow(nWcnt)->getcrntpage()==iPage){
							// close popup
							pprwGlobal->decrementpagehistpos();
							PostMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,0L);
							return -1;
						}
					}
				}
			}
			if(pprwGlobal->getpagehistpos()>=2){		// 00.10.26 K.Konomi popupならskip
				int iPagew;
				iPagew = pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-2);
				if( PNLIsPopupPage(pprgGlobal->getprojectdata(),(short)iPagew)>0 ){
					pprwGlobal->decrementpagehistpos();
				}
			}
			iPage = PNLGetLastHistory(pprwGlobal);
			if ( iPage < 0 )
			{
				//	これ以上ページが無い
				MessageBeep(MB_ICONASTERISK);
				return -1;
			}
			//	ページ変更メッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0,
												(LPARAM)iPage);
			iCurPage = iPage;
			break;
		case 4 :         //  操作画面進める
			//	画面を進める
			iPage = PNLGetNextHistory(pprwGlobal);
			if ( iPage < 0 ){
				//	これ以上ページが無い
				MessageBeep(MB_ICONASTERISK);
				return -1;
			}
			//	ページ変更メッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0,
												(LPARAM)iPage);
			iCurPage = iPage;
			break;
		case 5:			// これは呼ばれない
			//	ページ選択ｺﾏﾝﾄﾞメッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_COMMAND, IDM_PAGE, (LPARAM)0);
			break;
		case 6:			// Close popup window
			// [NSV820.2] パスワードキーボード上でCLOSEPOPW()実行時は全て自画面CLOSEとする
			if( IPSSPnlisUsingPWD_POP() && (nNewPage == pprgGlobal->getnPageNum_PWD_POP()) ){
				nNewPage = -1;
			}
			if( nNewPage == -1 ){
				nNewPage = iCurPage;
			}
			iCurPage = -1;
			for(i = 1; i < pprgGlobal->getmaxopen(); i++){
				if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage() == nNewPage){
					iCurPage = nNewPage;
					PostMessage(pprgGlobal->getchildrunwindow(i)->getwnd(),WM_CLOSE,0,0L);
					break;
				}
			}
			// [NSV820] パスワードキーボード改善：パスワードキーボードをCLOSEした場合、パスワードダイアログ上の文字表示部品の入力中状態を解除する
			if ( IPSSPnlisUsingPWD_POP() && (SYS_KEY_FULL_PASSWORD == nNewPage) ){
				PostMessage( pprwGlobal->getrunglobal()->getframewindow(),WM_USER_KEY,VK_ESCAPE,1);	// ESCキーを送信
			}
			break;
		case 7:			// move popup window
			nNewPage = iCurPage;
			for(i = 1; i < pprgGlobal->getmaxopen(); i++){
				if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage() == nNewPage){
					pprgGlobal->setmovewindow(pprgGlobal->getchildrunwindow(i)->getwnd());
					wincmn->setnCmdTouchCnt( 0 );			/// todo 1.ON残り対策(ｺﾏﾝﾄﾞﾎﾞﾀﾝ移動用ﾀｯﾁｶｳﾝﾄｸﾘｱ)
					break;
				}
			}
			break;
		case 8 :         //  ページ換え (既に指定のﾎﾟｯﾌﾟｱｯﾌﾟが開いていれば無処理)  アラーム発生時のページ切換から呼ばれる
			for(i = 1; i < pprgGlobal->getmaxopen(); i++){
				if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage() == nNewPage){
					return -1;
				}
			}
			if(pprgGlobal->getmessageboxopend()){		// 00.8.1 MsgBoxが開いている時は画面を切り替えない
				return -1;
			}
			if( PNLIsPopupPage(pprgGlobal->getprojectdata(),(short)nNewPage)>0 ){		// 00.8.1
				// popup windowの時これ以上開けなければ止める
				int nWcnt;
				for(nWcnt = 1; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
					if(pprgGlobal->getchildrunwindow(nWcnt)==NULL) break;	// found space
				}
				if(nWcnt >= pprgGlobal->getmaxopen())		// no space
					return -1;
			}
			//	画面ヒストリに登録
			PNLSetHistory(pprwGlobal, nNewPage);
			//	ページ変更メッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)nNewPage);
			iCurPage = nNewPage;
			break;

		// todo 3.
		case 9: // +1画面へ切換
			nNewPage = IPSSGetPagePlusMinus( pHandle, 0, iCurPage );
			if( nNewPage != iCurPage ){
				//	画面ヒストリに登録
				PNLSetHistory( pprwGlobal, nNewPage );
				PostMessage( pprgGlobal->getframewindow(), WM_USER_PAGE, 0, ( LPARAM )nNewPage );
			}
			iCurPage = nNewPage;
			break;
		// todo 4.
		case 10:// -1画面へ切換
			nNewPage = IPSSGetPagePlusMinus( pHandle, 1, iCurPage );
			if( nNewPage != iCurPage ){
				//	画面ヒストリに登録
				PNLSetHistory( pprwGlobal, nNewPage );
				PostMessage( pprgGlobal->getframewindow(), WM_USER_PAGE, 0, ( LPARAM )nNewPage );
			}
			iCurPage = nNewPage;
			break;
	}
	pprwGlobal->setpagechangemacro(1);

	return iCurPage;
}

/////////////////////////////////////////////////////////////////////////////
/**
 * ポップアップ画面を操作する関数です。 \n
 * @param void *pHandle \n
 *         I: 部品ハンドル\n
 * @param int nAction \n
 *         I: 動作タイプ(0:Move up/1:Move down/2:Move left/3:Move right/4:Move to x,y)
 * @param short nID \n
 *         I: 部品ID(０～３２７６７)
 * @param int nNewPage \n
 *         I: 操作画面番号
 * @param void *pPara1 \n
 *         I: パラメータ１のポインタ
 * @param void *pPara2 \n
 *         I: パラメータ２のポインタ
 * @return int 0:成功／－1:失敗
 * @see ExecMovePopw()
 * @todo 1. 2003.11.19 NSV6:ON残り対策 ﾀｯﾁｸﾘｱｰを削除し、SW監視で処理するように変更
 * @note 	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
 */
int WINAPI IPSSPnlCommandButtonNew(
					void *pHandle,  // 部品ハンドル
					int nAction,    // 動作タイプ
					int nNewPage,	// 新しいページ
					int nPara1,		// Parameter 1
					int nPara2)		// Parameter 2
{
	int i;
	PPANEL_RUN_GLOBAL pprgGlobal;
	RECT r,rParent;
	HWND hWnd;
	short x,y;
	WORD wNum;

	ASSERT(pHandle != NULL);

	pprgGlobal = (PPANEL_RUN_GLOBAL)((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	for(i = 1; i < pprgGlobal->getmaxopen(); i++){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage() == nNewPage){
			hWnd = pprgGlobal->getchildrunwindow(i)->getwnd();
			break;
		}
	}
	if(i >= pprgGlobal->getmaxopen()) return -1;
	GetWindowRect(hWnd,&r);

#ifdef _LINUX
	GetWindowRect(GetParent(hWnd),&rParent);
#else
	GetWindowRect(GetWindow(hWnd,GW_OWNER),&rParent);
#endif /*LINUX*/

	switch(nAction){
		case 0 :        //  Move up
			SetWindowPos(hWnd,NULL,r.left,r.top-nPara1,0,0,SWP_NOSIZE | SWP_NOZORDER);
			x = r.left;
			y = r.top - nPara1;

			break;
		case 1 :		//  Move down
			SetWindowPos(hWnd,NULL,r.left,r.top+nPara1,0,0,SWP_NOSIZE | SWP_NOZORDER);
			x = r.left;
			y = r.top + nPara1;
			break;
		case 2 :        //  Move left
			SetWindowPos(hWnd,NULL,r.left-nPara1,r.top,0,0,SWP_NOSIZE | SWP_NOZORDER);
			x = r.left - nPara1;
			y = r.top;
			break;
		case 3 :        //  Move right
			SetWindowPos(hWnd,NULL,r.left+nPara1,r.top,0,0,SWP_NOSIZE | SWP_NOZORDER);
			x = r.left + nPara1;
			y = r.top;
			break;
		case 4 :        //  Move to x,y
			SetWindowPos(hWnd,NULL,nPara1,nPara2,0,0,SWP_NOSIZE | SWP_NOZORDER);
			x = nPara1;
			y = nPara2;
			break;
		default:
			return 0;
	}

/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする(S) */
{
//	WIN_STATUS 	winstat;
//	win_get_win_status(&winstat, hWnd->win);
	xw::Rect winstat;
	hWnd->win.GetRect(winstat);
	if ( x >= 0 ) {
		if( (x+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
			x = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
			if (x < 0 ) x = 0;
		}
	} else {
		x = 0;
	}
	if ( y >= 0 ) {
		if( (y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
			y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
			if (y < 0 ) y = 0;
		}
	} else {
		y = 0;
	}
}

/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする(E) */
#ifdef _LINUX
	/* スクリーンセーバー解除 2000.10.24 */
	if ( wincmn->getfScreenSaver() == 2 ) {
		wincmn->setfScreenSaver(1);
		time(wincmn->getpStartTime());
	}
#endif /*LINUX*/
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	pprgGlobal->SettsLogoutLastTime();

#ifdef _LINUX
	// 座標通知
	if(i==1){
// 2004-04-27	$SWのBCD／バイナリ対応
		wNum = x;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, wNum, 0);
		wNum = y;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, wNum, 0);
	} else if(i==2){
// 2004-04-27	$SWのBCD／バイナリ対応
		wNum = x;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, wNum, 0);
		wNum = y;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, wNum, 0);
	} else if(i==3){
// 2004-04-27	$SWのBCD／バイナリ対応
		wNum = x;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, wNum, 0);
		wNum = y;
		PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, wNum, 0);
	}
#endif /* _LINUX */
	return 0;
}

#ifndef	_LINUX
// 機能		:	Command button hard copy処理
//
// 返り値	:
//				<0 error
//
// 機能説明	:	hard copy処理を行います。
int WINAPI IPSSHardCopy(
					void *pHandle,		// 部品ハンドル
					TCHAR *szTitle,     // title
					TCHAR *szDateTime)	// date & time
{
	PPANEL_RUN_WINDOW pprwGlobal;

	ASSERT(pHandle != NULL);

	pprwGlobal = (PPANEL_RUN_WINDOW)((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	if( pprwGlobal == NULL ){
		pprwGlobal = (PPANEL_RUN_WINDOW)((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getrunwindow();
	}
	return PNLHardCopy(pprwGlobal,szTitle,szDateTime);
}
#endif//!_LINUX


// 機能		:	キャプションモードセット／リセット
//
// 返り値	:	なし
//
// 機能説明	:	現在のキャプションモードを設定します。
//
void WINAPI IPSSPnlSetCaption(
					HWND hWnd, // ウィンドウハンドル
					void *hWindow, // ウィンドウ共通外部変数へのハンドル
					WORD wMode) // 表示モード
								// TRUE:銘板デバイス表示
								// FALSE:銘板文字列表示
{
	PNLSetCaption( hWnd, (PPANEL_RUN_WINDOW)hWindow, wMode);
}

// 機能		:	キャプションモードの読み出し
//
// 返り値	:	なし
//
// 機能説明	:	現在のキャプションモードを返します。
//
int WINAPI IPSSGetCaptionMode(
					void *pHandle) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getcaption();
}

// 機能		:	通信アドレス文字列取り出し
//
// 返り値	:	なし
//
// 機能説明	:	指定の通信アドレスを文字列に変換します。
//
void WINAPI IPSSChangeDeviceString(
					void *pHandle,	// 部品ハンドル
					ADDRESS_NUM *addr,// 通信アドレス
					TCHAR *szDev, // 通信アドレス文字列
					int	size) // 通信アドレス文字列の文字長
{
	ASSERT(pHandle != NULL);

	PNLDispSetCaption(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), addr,szDev, size); // アドレス文字列のサイズ情報引数を追加 2008.01.28
}

#ifndef	_LINUX
// 機能		:	キャプションモード切替え
//
// 返り値	:	なし
//
// 機能説明	:	現在のキャプションモードを切り替えます。
//				銘板文字列表示の場合は銘板デバイス表示に、
//				銘板デバイス表示の場合は銘板文字列表示に切替えます。
//
void WINAPI IPSSPnlChangeCaptionMode(
							HWND hWnd, // ウィンドウハンドル
							void *hWindow) // ウィンドウ共通外部変数へのハンドル
{
	PNLChangeCaptionMode( hWnd, 0, 0, 0, (PPANEL_RUN_WINDOW)hWindow);
}
#endif

#ifndef	_LINUX
// 機能		:	フレームウィンドウタイトル表示／非表示設定
//
// 返り値	:	なし
//
// 機能説明	:	現在のフレームウィンドウタイトルの表示状態を設定します。
//
void WINAPI IPSSPnlSetTitle(
					void *pHandle, // 部品ハンドル
					WORD wMode, // 	タイトル表示状態
								//	1:表示
								//  0:非表示
					WORD wDo) // 再描画処理(0:しない 1:する)
{
	ASSERT(pHandle != NULL);

	PNLSetTitle( ((PANEL_USER_DLL*)pHandle)->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), wMode, wDo);
}
#endif

#ifndef	_LINUX
// 機能		:	フレームウィンドウタイトル表示切替え
//
// 返り値	:	なし
//
// 機能説明	:	現在のフレームウィンドウタイトルが表示状態の場合には
//				非表示状態に切替え、非表示状態の場合には表示状態に
//				切替えます。
//
void WINAPI IPSSPnlChangeTitle(
						void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	PNLChangeTitle( ((PANEL_USER_DLL*)pHandle)->getwnd(), 0, 0, 0, ((PANEL_USER_DLL*)pHandle)->getprgGlobal() );
}
#endif

#ifndef	_LINUX
// 機能		:	フレームウィンドウメニュー表示／非表示設定
//
// 返り値	:	なし
//
// 機能説明	:	現在のフレームウィンドウメニューの表示状態を設定します。
//
void WINAPI IPSSPnlSetMenu(
					void *pHandle, // 部品ハンドル
					WORD wMode, // メニューの表示状態
								//	1:表示
								//  0:非表示
					WORD wDo) // 再描画処理(0:しない 1:する)
{
	ASSERT(pHandle != NULL);

	PNLSetMenu(((PANEL_USER_DLL*)pHandle)->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), wMode, wDo);
}
#endif

#ifndef	_LINUX
// 機能		:	フレームウィンドウメニュー表示切替え
//
// 返り値	:	なし
//
// 機能説明	:	現在のフレームウィンドウメニューが表示状態の場合には
//				非表示状態に切替え、非表示状態の場合には表示状態に
//				切替えます。
//
void WINAPI IPSSPnlChangeMenu(
					void *pHandle) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	PNLChangeMenu( ((PANEL_USER_DLL*)pHandle)->getwnd(), 0, 0, 0, ((PANEL_USER_DLL*)pHandle)->getprgGlobal() );
}
#endif

#ifndef	_LINUX
// 機能		:	フルスクリーン表示／通常表示設定
//
// 返り値	:	なし
//
// 機能説明	:	フルスクリーン表示／通常表示を設定します。
//				フルスクリーン表示の場合はタイトル／メニューが
//				非表示になります。
//
void WINAPI IPSSPnlSetFullScreen(
						void *pHandle, // 部品ハンドル
						WORD wMode, // メニューの表示状態
									//	TRUE:フルスクリーン表示
									//  FALSE:通常表示
						WORD wDo) // 再描画フラグ
								  // 1:再描画あり 1以外:再描画なし
{
	ASSERT(pHandle != NULL);

	PNLSetFullScreen(((PANEL_USER_DLL*)pHandle)->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), wMode, wDo);
}
#endif

#ifndef	_LINUX
// 機能		:	フルスクリーン表示／通常表示切替え
//
// 返り値	:	なし
//
// 機能説明	:	フルスクリーン表示／通常表示を切替えます。
//				現在の表示状態がフルスクリーン表示の場合は通常表示に、
//				通常表示の場合はフルスクリーン表示に切り替わります。
//
void WINAPI IPSSPnlChangeFullScreen(
							void *pHandle) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	PNLChangeFullScreen( ((PANEL_USER_DLL*)pHandle)->getwnd(), 0, 0, 0, ((PANEL_USER_DLL*)pHandle)->getprgGlobal() );
}
#endif

#ifndef	_LINUX
// 機能		:	ウィンドウスタイル切替え
//
// 返り値	:	なし
//
// 機能説明	:	下記順番でウィンドウスタイルを切替えます。
//				0:メニューあり タイトルあり
//				1:メニューあり タイトルなし
//				2:メニューなし タイトルあり
//				3:メニューなし タイトルなし
//				4:フルスクリーン
//
void WINAPI IPSSPnlChangeWindowStyle(
							void *pHandle, // 部品ハンドル
							int nMode) // 予約(0固定)
{
	ASSERT(pHandle != NULL);

	PNLLeftMouseDble(((PANEL_USER_DLL*)pHandle)->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), nMode);
}
#endif

// 機能		:	時間入力処理
//
// 返り値	:	1:入力完了
//				0:キャンセル
//
// 機能説明	:	時間入力の処理を行います。
//
int WINAPI IPSSInputTime(
						void *pHandle, // 部品ハンドル
						WORD wType, // 0:時間 1:日付
						WORD wKeyboard, // 0:標準 1:拡大
						SYSTEMTIME *stNew, // 取得日時格納
						RECT *prBounds, //入力ダイアログ非表示領域
						RECT *prectFrame) // フレーム領域
{
	rect rBounds,rectFrame;

	ASSERT(pHandle != NULL);

	PNLRect2GenRect( prBounds, &rBounds );
	PNLRect2GenRect( prectFrame, &rectFrame );
#ifdef _LINUX
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↓ */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if(pprgGlobal->getmessageboxopend()){
		return 0;
	}
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↑ */

	// 00.9.5 K.Konomi popupから呼ばれる時の位置計算
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_DATA *pppdPage = ((PANEL_USER_DLL*)pHandle)->getpppdPage();

	if(pppdPage){	// 00.11.2 K.Konomi 複数の部品がON状態の時は止める(2点押し防止)
		if(StartInputModeSub(pprgGlobal,pppdPage,0,pprwGlobal) > 1){
			return 0;
		}
	}
	wincmn->setnModalParentID(pprwGlobal->getwindowid());	// 00.9.11 K.Konomi system modal dialogの元のwindow ID
	// popupから呼ばれる時の位置計算 2000.11.23
	//==============================================================
	//  [NSV3 Porting] : rectangle bounds change
	//==============================================================
	if(pprwGlobal->getwindowid() > 0){		// from popup window
		xw::Rect stat;								//[NSV3 Porting]
		pprwGlobal->getwnd()->win.GetRect(stat);	//[NSV3 Porting]
		rBounds.Xmin += (stat.x);					//[NSV3 Porting]
		rBounds.Xmax += (stat.x);					//[NSV3 Porting]
		rBounds.Ymin += (stat.y);					//[NSV3 Porting]
		rBounds.Ymax += (stat.y);					//[NSV3 Porting]
	}

	TRACE0(("%%%%%%%%%%parentid=%d\n", wincmn->getnModalParentID()));
#endif
	return PNLInputTime(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), (wKeyboard << 8) | wType ,
											stNew, &rBounds, &rectFrame);
}

//[NSV820] FB56: パスワードキーボード上の認証レベルエラーではキーボードを閉じない
static inline void IPSSCloseSYSKBD(void){
	/// [NSV700] CB19不具合対策：値変化でPW表示の場合、ﾃﾝｷｰが表示したままPWが表示される
#ifdef _LINUX
	if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd && wincmn->getuiEventChkTbl(3) == (UINT)wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){
		// 00.10.2 K.Konomi 数値・文字ダイアログからのEnter時には書き込み確認ダイアログを考慮してCLOSEをポストしておく
		static void*	pWinCmn;		/* 00.12.1 add by Nakata 	*/
		wincmn->setuiEventChkTbl(0, 0);
		pWinCmn = wincmn;				/* 00.12.1 add by Nakata Sendmessage後にwincmn=NULL防止策 */
		SendMessage(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd,WM_CLOSE,0,0);
		wincmn = (PCOMMON_DATA)pWinCmn;	/* 00.12.1 add by nakata 	*/
	}
#endif
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSInputPasswordの説明\n
 *   パスワード処理を行なう\n
 *   パスワード入力ダイアログの処理を行います。
 *
 * @param void *pHandle			I:部品ハンドル
 * @param WORD nPassword			I:パスワードNo.(1-5)
 * @param RECT *rBounds			I:表示矩形領域
 * @param RECT *prectFrame		I:フレーム矩形領域
 *
 * @return int 	0:キャンセル（もしくは入力3回間違え)\n
 *				1:正しいパスワード入力
 *
 * @see	EventParts()
 * @todo 1. 2006.05.23 [NSV660] ﾕｰｻﾞ認証ﾚﾍﾞﾙ以上のﾊﾟｽﾜｰﾄﾞNoの場合、警告を出すように変更。
 * @note 1. 2005.12.01 [NSV660] ﾊﾟｽﾜｰﾄﾞﾚﾍﾞﾙ設定を行う処理を組み込む。
*/
int WINAPI IPSSInputPassword(
						void *pHandle, // 部品ハンドル
						WORD nPassword, // パスワードNo.
						RECT *rBounds, // 表示領域
						RECT *prectFrame) // フレーム矩形
{
	ASSERT(rBounds != NULL);
	ASSERT(prectFrame != NULL);

	if( (0 == nPassword) || (PASSWORD_MAX < nPassword) ){
		// パスワード設定なし
		return 1;
	}

	/// todo 1.認証ﾚﾍﾞﾙを取得しﾊﾟｽﾜｰﾄﾞNoと比較する
	{
		WORD	nLevel = IPSSGetLoginLevel(pHandle);

		if( nLevel && (nLevel < nPassword) ){
			// 認証レベルより高いパスワードレベルなら、認証レベルエラーを表示
#ifdef _LINUX		// TEST/NSRuntimeは、IPSSMsbContinueID関数内で鳴るようにしている。
			MessageBeep(MB_ICONASTERISK);
			//[NSV820] FB56: パスワードキーボード上の認証レベルエラーではキーボードを閉じない
			if( wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus != WINDISP_ON) {
				IPSSCloseSYSKBD();
			}
#endif
			IPSSMsbContinueID( pHandle, IDS_MSG_LEVEL_ERR );
			return 0;
		}
	}

	//[NSV820] パスワードキーボード改善
	// システムダイアログが既に使用中なら、機能キャンセルで抜ける
	if( wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus == WINDISP_ON) {
		return 0;
	}

	//[NSV820] FB56: パスワードキーボード上の認証レベルエラーではキーボードを閉じない
	IPSSCloseSYSKBD();

	rect	r1,r2;

	PNLRect2GenRect( rBounds, &r1 );
	PNLRect2GenRect( prectFrame, &r2 );

	ASSERT(pHandle != NULL);
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

#ifdef _LINUX
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↓ */
	if(pprgGlobal->getmessageboxopend()){
		return 0;
	}
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↑ */

	// 00.9.5 K.Konomi popupから呼ばれる時の位置計算

/****************************************************************************/
/* APT04-158 (2005.01.28 ｵﾑﾛﾝ殿との打ち合わせにより以下を説明・決定した)    */
/* NSV6でﾀｯﾁｶｳﾝﾄ処理の修正により以下のﾁｪｯｸが正常に動作するようになった。    */
/* このため、部品を押下しながら別の部品のﾊﾟｽﾜｰﾄﾞ入力画面は開けなくなった。  */
/* NSV5までは不具合で開けていたため、客先で問題となっているので、ﾁｪｯｸを     */
/* 行わないように仕様変更することとした                                     */
/****************************************************************************/
//	PPANEL_DATA *pppdPage = ((PANEL_USER_DLL*)pHandle)->getpppdPage();
//	if(pppdPage){	// 00.10.7 K.Konomi 複数の部品がON状態の時は止める(2点押し防止)
//		if(StartInputModeSub(pppdPage,0,pprwGlobal) > 1){
//			return 0;
//		}
//	}
	if(pprwGlobal->getwindowid() > 0){		// from popup window
		xw::Rect stat;											//[NSV3 Porting]
		pprwGlobal->getwnd()->win.GetRect(stat);				//[NSV3 Porting]
		r1.Xmin += (stat.x-GetSystemMetrics(SM_CXFRAME));		//[NSV3 Porting]
		r1.Ymin += (stat.y-GetSystemMetrics(SM_CYFRAME));		//[NSV3 Porting]
		r1.Xmax += (stat.x-GetSystemMetrics(SM_CXFRAME));		//[NSV3 Porting]
		r1.Ymax += (stat.y-GetSystemMetrics(SM_CYFRAME));		//[NSV3 Porting]
	}
	wincmn->setnModalParentID(pprwGlobal->getwindowid());	// 00.9.11 K.Konomi system modal dialogの元のwindow ID
	TRACE0(("%%%%%%%%%%parentid=%d\n", wincmn->getnModalParentID()));
#endif

	//[NSV820] パスワードキーボード改善

	// パスワードキーボード設定を確認し、パスワードキーボードの画面番号を決定する
	PANEL_COMMON_PROJECT*	ppnlcomonprj = &pprgGlobal->getprojectdata()->PnlCommonProject;
	bool	bPWD_POP = false;
	switch( nPassword ){
	case 1:	bPWD_POP = (0 != ppnlcomonprj->PopFlag.bt.bUserKeypadLevel1);	break;
	case 2:	bPWD_POP = (0 != ppnlcomonprj->PopFlag.bt.bUserKeypadLevel2);	break;
	case 3:	bPWD_POP = (0 != ppnlcomonprj->PopFlag.bt.bUserKeypadLevel3);	break;
	case 4:	bPWD_POP = (0 != ppnlcomonprj->PopFlag.bt.bUserKeypadLevel4);	break;
	case 5:	bPWD_POP = (0 != ppnlcomonprj->PopFlag.bt.bUserKeypadLevel5);	break;
	}
	WORD wPagePWD_POP = SYS_KEY_FULL_PASSWORD;
	if ( bPWD_POP && (0 != ppnlcomonprj->nPasswordPopupPage[nPassword-1]) ){
		wPagePWD_POP = ppnlcomonprj->nPasswordPopupPage[nPassword-1];
	}

	TRACE2(("PWD_POP#[%d]=%d\n", nPassword, wPagePWD_POP ));

	// パスワードキーボードの画面番号を設定(システムキーボードの画面番号以外ならフラグONも意味する)
	pprgGlobal->setnPageNum_PWD_POP( wPagePWD_POP );

	// パスワードダイアログの処理を行う
	int rc = PNLInputPassword(pprwGlobal->getwnd(), pprgGlobal, nPassword - 1, &r1, &r2);
	// ダイアログが閉じられるまで、中のイベント待ちを回っていて、ここには返ってこない

	// パスワードキーボードの画面番号を元のシステムキーボードに戻す(フラグOFF)
	pprgGlobal->setnPageNum_PWD_POP( SYS_KEY_FULL_PASSWORD );

	/// [NSV660] ﾊﾟｽﾜｰﾄﾞが正しい場合、ﾛｸﾞｲﾝﾚﾍﾞﾙを設定する関数を呼び出す。
	if( rc ) {
		IPSSSetLoginLevel(pHandle,nPassword) ;
	}
	return rc;
}

//[NSV820] パスワードキーボード改善

// 機能		:	パスワードキーボードはユーザPOPUPで、自部品はパスワードダイアログ上にある
// 返り値	:	bool値
// 説明		:	パスワードダイアログ上の文字列表示&入力部品のリフレッシュイベントで、テンポラリ入力欄へも反映させるための判定に使用
//			:	パスワード入力にシステムキーボードを使う場合はテンポラリ入力欄への反映は行わない
bool WINAPI IPSSPnlisUsingPWD_DLG(void* pHandle){
	return	(SYS_PASSWORD_PAGE     == ((PPANEL_USER_DLL)pHandle)->getprwGlobal()->getcrntpage())
		 && (SYS_KEY_FULL_PASSWORD != ((PPANEL_USER_DLL)pHandle)->getprgGlobal()->getnPageNum_PWD_POP() );
}

// 機能		:	自部品がパスワードダイアログ上にあるかどうか
// 返り値	:	bool値
// 説明		:	パスワードダイアログ上の文字列表示&入力部品は他ウィンドウ入力中でも入力開始可能にするための判定に使用
//			:	機能部品のイベント関数では、RUN.hがインクルードされておらずSYS_PASSWORD_PAGEが参照できないので、ここに関数化
bool WINAPI IPSSPnlisPartsPWD_DLG(void* pHandle){
	return	SYS_PASSWORD_PAGE == ((PPANEL_USER_DLL)pHandle)->getprwGlobal()->getcrntpage();
}

// 機能		:	パスワードキーボードはユーザPOPUPかどうか
// 返り値	:	bool値
// 説明		:	部品ハンドラからpprgGlobalを求める
//			:	機能部品のイベント関数から呼び出す場合などに使用
bool WINAPI IPSSPnlisUsingPWD_POP(void* pHandle){
	return	SYS_KEY_FULL_PASSWORD != ((PPANEL_USER_DLL)pHandle)->getprgGlobal()->getnPageNum_PWD_POP();
}

// 機能		:	パスワードキーボードはユーザPOPUPかどうか
// 返り値	:	bool値
// 説明		:	PANEL_USER_DLLを参照できない(つまりrun_dll.hを#includeしていないファイル上にある)関数、もしくは
//			:	部品ハンドラpHandleを用いていない関数から判定する場合に使用
//			:	pprgGlobalの値は広域変数のpprgGlobalDataから得る
bool WINAPI IPSSPnlisUsingPWD_POP(){
	extern PPANEL_RUN_GLOBAL	pprgGlobalData;

	return	SYS_KEY_FULL_PASSWORD != pprgGlobalData->getnPageNum_PWD_POP();
}

// 機能		:	パスワードキーボード・パスワードダイアログ表示中の判定
// 引数		:	int nWcnt: 子ウィンドウ番号
// 返り値	:	bool値
// 説明		:	パスワードダイアログ表示中にはキー入力イベントをユーザ画面に発行しない様にする判断に使用
bool WINAPI IPSSKeyIgnorePWD_POP(short nWcnt){
	extern PPANEL_RUN_GLOBAL	pprgGlobalData;

	if ( IPSSPnlisUsingPWD_POP() ){
		// パスワード入力中はパスワードダイアログに対してのみキーを通知
		short	nPage = pprgGlobalData->getchildrunwindow(nWcnt)->getcrntpage();
		if( (SYS_PASSWORD_PAGE != nPage) && (SYS_KEY_FULL_PASSWORD != nPage) ){
			return true;
		}
	}
	return false;
}

#ifndef _LINUX
// 機能		:	値の読み出しと再描画処理
//
// 返り値	:	なし
//
// 機能説明	:	値の書込みを行った後にこの関数を呼び出し各部品へ
//				反映を行う。
//
void WINAPI IPSSPnlReadAndDraw(
					void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	PNLReadAndDraw( ((PANEL_USER_DLL*)pHandle)->getprgGlobal() );
}
#endif

// 機能		:	画面の背景描画
//
// 返り値	:	なし
//
// 機能説明	:	画面の指定領域内の背景を描画します。
//
void WINAPI IPSSDispBack(
				void *pHandle, // 部品ハンドル
				RECT *rBounds, // 描画領域 （NULLの場合は画面全体)
				RECT *prectFrame) // フレーム領域
{
	PANEL_DATA ppdDummy;
	rect r1;
	rect r2;

	ASSERT(pHandle 	!= NULL);
	ASSERT((rBounds == NULL) || (prectFrame != NULL));

	if( rBounds != NULL ){
		PNLRect2GenRect( rBounds, &r1 );
		PNLRect2GenRect( prectFrame, &r2 );
	}

	AGSWINDOW_SYS *agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
	if( rBounds == NULL ){
		PNLDispBak( ((PANEL_USER_DLL*)pHandle)->getwnd(), agsGS, NULL, ((PANEL_USER_DLL*)pHandle)->getprwGlobal(), &r2 );
	}else{
		ppdDummy.rBounds = r1;
		PNLDispBak( ((PANEL_USER_DLL*)pHandle)->getwnd(), agsGS, &ppdDummy, ((PANEL_USER_DLL*)pHandle)->getprwGlobal(), &r2 );
	}
}

/**
 * IPSSDispAllPageRectの説明 \n
 * 指定矩形領域内の部品を再描画する関数
* 表やフレーム内部に矩形が存在する場合はフレーム領域を
* 指定する必要があります。
*
 * @param	void *pHandle	 				I : 部品ハンドル
 * @param	rect *prBounds		  			I : 再描画矩形座標
 * @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
 * @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
 * @return	NONE
 * @note
 * @todo 1. [NSV810]NS15画面切換性能改善：重なり部品情報が設定されていればその部品のみ処理する
 */

void WINAPI IPSSDispAllPageRect(
							void *pHandle, // 部品ハンドル
							RECT *rBounds, // 描画領域
							RECT *prectFrame, // フレーム領域
							long lDispIndex)  // 表示アイテム先頭
{
	rect r1, r2;
	PPROJECT_FILE 	pprjfileData=NULL;
	PPANEL_DATA 	ppdOrg = NULL;

	ASSERT(pHandle != NULL);
	ASSERT(rBounds != NULL);
	ASSERT(prectFrame != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();	// 2000.2.24

	pprjfileData = pprgGlobal->getprojectdata();

	PNLRect2GenRect( rBounds, &r1 );
	// todo . 2009/11/06 部品側で補正をやめたのでここで補正しない
	// 辺上重なりは無視する右下のみ
//	r1.Xmax--;
//	r1.Ymax--;
	PNLRect2GenRect( prectFrame, &r2 );

	PNLGetAgs( pprwGlobal );
	AGSWINDOW_SYS *agsGS = pprwGlobal->getgsGlobal();

	/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
	ppdOrg = ((PANEL_USER_DLL*)pHandle)->getpdData();
	
	PNLDispAllPageRect( ((PANEL_USER_DLL*)pHandle)->getwnd(), pprwGlobal, agsGS, &r1, &r2, ppdOrg->pOverLapParts, lDispIndex);

}


// 機能		:	画面の部品描画（描画方式付き)
//
// 返り値	:	なし
//
// 機能説明	:	指定領域内の全部品を描画方式を指定して描画します。
//
void WINAPI IPSSDispAllPage(
						void *pHandle, // 部品ハンドル
						int nType, // 描画方法
						RECT *prectFrame) // 描画領域
{
	int nStopPeekMessage;

	ASSERT(pHandle != NULL);

	nStopPeekMessage = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getstoppeekmessage();
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setstoppeekmessage(1);
	PNLDispAllPage( ((PANEL_USER_DLL*)pHandle)->getwnd(), ((PANEL_USER_DLL*)pHandle)->getprwGlobal(), nType, prectFrame );
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setstoppeekmessage(nStopPeekMessage);
}

// 機能		:	背景画描画しない場合の図形エリアクリップ
//
// 返り値	:	なし
//
// 機能説明	:	部品の領域をクリップします。
//
void WINAPI IPSSDispClip(
						void *pHandle, // 部品ハンドル
						AGSWINDOW_SYS *agsGS, // GENIFAハンドル
 					    RECT *rFrame) // フレーム領域
{
	rect r;

	ASSERT(rFrame != NULL);
	ASSERT(pHandle != NULL);

	PNLRect2GenRect( rFrame, &r );

	PNLDispClip(((PANEL_USER_DLL*)pHandle)->getwnd(),agsGS,
					((PANEL_USER_DLL*)pHandle)->getpdData(),
					((PANEL_USER_DLL*)pHandle)->getprwGlobal(),&r);
}

// 機能		:	部品のラジオボタングループへの登録
//
// 返り値	:	1:登録成功
//				0:登録失敗
//
// 機能説明	:	指定した部品をラジオボタングループとして登録します。
//
void WINAPI IPSSPartsSetRadio(
							void *pHandle, // 部品ハンドル
							WORD wIndex)      // ラジオグループ番号
{
	ASSERT(pHandle != NULL);

	((PANEL_USER_DLL*)pHandle)->getpdData()->wGroupIndex = wIndex;
}

// 機能		:	部品のフリッカへの登録
//
// 返り値	:	1:登録成功
//				0:登録失敗
//
// 機能説明	:	指定した部品をフリッカ部品として登録します。
//
void WINAPI IPSSPartsStartFlicker(
							void *pHandle, // 部品ハンドル
							WORD wType) // フリッカインデックス
{
	ASSERT(pHandle != NULL);

	((PANEL_USER_DLL*)pHandle)->getpdData()->wFlickerIndex = wType;
}

// 機能		:	部品のフリッカへの登録解除
//
// 返り値	:	なし
//
// 機能説明	:	指定した部品をフリッカ部品から登録解除します。
//
void WINAPI IPSSPartsEndFlicker(
							void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	((PANEL_USER_DLL*)pHandle)->getpdData()->wFlickerIndex = 0;
}

/* ======================================================================== */
/**
 * パスワード文字列のチェックする関数 \n
 * 指定したレベルのパスワード文字列が存在するか確認します。\n
 * パスワード指定がされていてもパスワード文字レスが設定さ\n
 * れていない場合、入力ダイアログを表示させないようにする\n
 * にはこの関数でチェックし、0(文字列なし）ならパスワード\n
 * ダイアログを表示させないようにしてください。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param WORD nPassword \n
 *         I: パスワードレベル
 *
 * @return	int -1:パスワードレベルが不正 \n
 *				 0:パスワード文字列なし
 *				 1:パスワード文字列あり
 *
 * @see EventParts()
 * @note	2005.12.02 [NSV660] パスワード文字列検査にログインレベルを検査する処理関数を組み込む。
 *
 */
int WINAPI IPSSPasswordStringCheck(
								void *pHandle, // 部品ハンドル
								WORD nPassword) //パスワードレベル
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	if ( nPassword == 0 ||  nPassword > PASSWORD_MAX )
		return -1;

	/*[NS] 2014.09.16 パスワードの間接指定対応*/
	//間接指定のパスワード処理
	if ((nPassword == pprgGlobal->getIndirectPWInfo()->wLevel)
		&& (1 == pprgGlobal->getIndirectPasswordFlag())) {		//0：間接指定を使用しない;1：間接指定
		PNLGetIndirectPasswordData(pHandle,  pprgGlobal);
	 }

	//	パスワード番号が指定してある
	nPassword--;
	pprjfileData = pprgGlobal->getprojectdata();
	if ( pprjfileData->szPassword[nPassword][0] != '\0' ) {
		/// [NSV660] ﾛｸﾞｲﾝ検査を行い結果をそのまま返す
		return IPSSCheckLoginLevel(pHandle,(nPassword+1)) ;
	}

	return 0;
}


/////////////////////////////////////////////////////////////////////////////
/**
* IPSSDispFlickerの説明（部品のフリッカ処理）\n
* フリッカNoにより設定された範囲を反転表示する
*   NSV5:矩形・円の太線対応に伴い周辺枠のフリッカ処理を見直し
*
* @param void			*pHandle		I:部品ハンドル
* @param AGSWINDOW_SYS	*agsGS			I:描画ハンドル（Genifaハンドル）
* @param RECT			*rBounds		I:部品矩形
* @param RECT			*pInside		I:部品の周辺枠内部矩形
* @param RECT			*prectFrame		I:フレーム領域
* @param int			nType			I:図形タイプ(0:矩形 1:円)
* @param WORD			wFlickerIndex	I:フリッカNo
*
* @return   なし \n
*/
void WINAPI IPSSDispFlicker(
						void *pHandle, // 部品ハンドル
						AGSWINDOW_SYS *agsGS, // GENIFAハンドル
						RECT *rBounds, // 矩形領域
						RECT *pInside, // 矩形内部領域
						RECT *prectFrame, // フレーム領域
						int nType, // 図形タイプ(0:矩形、1:円形)
						WORD wFlickerIndex) // フリッカNo.
{
	rect rBorder,rInside;
	WORD wBlinkType=0;
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	// 2007.01.26 フリッカ機能改善 反転フリッカ以外は処理しない
	if ( IPSSGetFlickerType( pHandle, wFlickerIndex ) != FLICKER_REVERSECOLOR ) {
		return;
	}


#ifdef _LINUX
	/* [SAKAUE_2000_09_10] */
	/* [フリッカ修正のためOS-9の場合,色数を255に変更可能とした] */
	short	nXorNo = 0xFF;
#else
	short	nXorNo = 15;
#endif
	ASSERT(rBounds != NULL);
	ASSERT(pInside != NULL);
	ASSERT(pHandle != NULL);

	PNLRect2GenRect( rBounds, &rBorder );
	// 補正
	rBorder.Xmax--;
	rBorder.Ymax--;
	PNLRect2GenRect( pInside, &rInside );
	if( prectFrame != NULL ){
		if(prectFrame->left==0 && prectFrame->top==0 && prectFrame->right==0 && prectFrame->bottom==0)
			;		// 2000.2.9 Bugfix
		else {
			rBorder.Xmin += (short)prectFrame->left;
			rBorder.Ymin += (short)prectFrame->top;
			rBorder.Xmax += (short)prectFrame->left;
			rBorder.Ymax += (short)prectFrame->top;
			rInside.Xmin += (short)prectFrame->left;
			rInside.Ymin += (short)prectFrame->top;
			rInside.Xmax += (short)prectFrame->left;
			rInside.Ymax += (short)prectFrame->top;
			// 2000.2.7 Frame内のクリップ処理追加
			if(rBorder.Xmin < (short)prectFrame->left) rBorder.Xmin = (short)prectFrame->left;
			if(rBorder.Ymin < (short)prectFrame->top) rBorder.Ymin = (short)prectFrame->top;
			if(rBorder.Xmax > (short)prectFrame->right) rBorder.Xmax = (short)prectFrame->right;
			if(rBorder.Ymax > (short)prectFrame->bottom) rBorder.Ymax = (short)prectFrame->bottom;
		}
	}
	wBlinkType = pprwGlobal->getpfgpage()->pnlBlink[wFlickerIndex-1].wType;

	if( ((PANEL_USER_DLL*)pHandle)->getmessageType() == IPPI_REFRESH_FLICKER_ON || ((PANEL_USER_DLL*)pHandle)->getmessageType() == IPPI_REFRESH_FLICKER_OFF ){
		push_graphics( agsGS );
		clip_rect( agsGS, &rBorder );
	}

#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.06.27
	GsLockDctx( agsGS, 0, rBorder.Xmin, rBorder.Ymin, rBorder.Xmax-rBorder.Xmin, rBorder.Ymax-rBorder.Ymin );
	drw_gdc_sync( agsGS->drwctx );	/* APT03-091 ﾌﾘｯｶ前に待つ */
#endif
	switch( wBlinkType ){
		case BLINK_TYPE_1:
			pen_size(agsGS, 1, 1 );
			if( nType == 0 )
				draw_rect( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			else if( nType == 1 )
				draw_oval( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			break;
		case BLINK_TYPE_3:
			/* NSV5:太線描画対応によりﾃｽﾄﾗﾝと同じでOK */
			pen_size(agsGS, 3, 3 );
			//===============================================================
			//[NSV3 Porting]:: 3 dot flicker changes
			//===============================================================
#ifdef _LINUX						//[NSV3 Porting]: for 3 dot flicker
			//	T.Sota	'99.03.10	フリッカ範囲補正
			rBorder.Xmin += 1;
			rBorder.Ymin += 1;
			rBorder.Xmax -= 1;
			rBorder.Ymax -= 1;
#endif
			if( nType == 0 )
				draw_rect( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			else if( nType == 1 )
				draw_oval( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			/* ペンサイズを戻しておく */
			pen_size(agsGS, 1, 1 );
			break;
		case BLINK_TYPE_5:
			/* NSV5:太線描画対応によりﾃｽﾄﾗﾝと同じでOK */
			pen_size(agsGS, 5, 5 );
			//===============================================================
			//[NSV3 Porting]:: enables recalculatingg Border for rectangle
			//===============================================================
//[NSV3 Porting] : enabled recalculating Border rectangle for five dots frame
#ifdef _LINUX
			//	T.Sota	'99.03.10	フリッカ範囲補正
			rBorder.Xmin += 2;
			rBorder.Ymin += 2;
			rBorder.Xmax -= 2;
			rBorder.Ymax -= 2;
#endif
			if( nType == 0 )
				draw_rect( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			else if( nType == 1 )
				draw_oval( agsGS, &rBorder, nXorNo, 0, 0, -1, agsXOR );
			/* ペンサイズを戻しておく */
			pen_size(agsGS, 1, 1 );
			break;
		case BLINK_TYPE_ALL:
			pen_size(agsGS, 1, 1 );
			if( nType == 0 ){
//================================================
// [NSV3 Porting]: Common change for border issues
//================================================
#ifndef _LINUX
				rBorder.Xmax++;    
				rBorder.Ymax++;
#endif
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
				draw_rect( agsGS, &rBorder, -1, nXorNo, nXorNo, 1, agsXOR );
#else
				draw_rect( agsGS, &rBorder, nXorNo, nXorNo, nXorNo, 1, agsXOR );
#endif
			}
			else if( nType == 1 )
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
				draw_oval( agsGS, &rBorder, -1, nXorNo, nXorNo, 1, agsXOR );
#else
				draw_oval( agsGS, &rBorder, nXorNo, nXorNo, nXorNo, 1, agsXOR );
#endif
			break;
		case BLINK_TYPE_STR:
			pen_size(agsGS, 1, 1 );
			//===============================================================
			//[NSV3 Porting]:: Frame Border
			//===============================================================
#ifdef _LINUX
			//[NSV3 Porting] : added for all frame excluding border
			rInside.Xmax++ ;
			rInside.Ymax++;
#endif
			if( nType == 0 )
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
				draw_rect( agsGS, &rInside, -1, nXorNo, nXorNo, 1, agsXOR );
#else
				draw_rect( agsGS, &rInside, nXorNo, nXorNo, nXorNo, 1, agsXOR );
#endif
			else if( nType == 1 )
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
				draw_oval( agsGS, &rInside, -1, nXorNo, nXorNo, 1, agsXOR );
#else
				draw_oval( agsGS, &rInside, nXorNo, nXorNo, nXorNo, 1, agsXOR );
#endif
			break;
	}
	if( ((PANEL_USER_DLL*)pHandle)->getmessageType() == IPPI_REFRESH_FLICKER_ON || ((PANEL_USER_DLL*)pHandle)->getmessageType() == IPPI_REFRESH_FLICKER_OFF ){
		pop_graphics( agsGS );
	}
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.06.27
	GsUnlockDctx( agsGS );
#endif
}

// 機能		:	はい／いいえ確認ダイアログ表示(文字列・タイトル指定型)
//
// 返り値	:	0:メッセージ作成失敗
//				IDYES:はい
//				IDNO:いいえ
//
// 機能説明	:	指定したタイトル、文字列、アイコンを表示するはい、いいえボタンをもった
//				メッセージボックスを表示します。
//
int WINAPI IPSSMsbConfirmYesNo(
					void *hWindow, // 共通外部変数へのハンドル
					_TCHAR *pszMessage, // 表示メッセージ
					_TCHAR *pszTitle, // ウィンドウタイトル(NULLの場合はデフォルトタイトル表示)
					UINT uiIcon, // アイコンタイプ
					UINT uiDefault, // デフォルトボタン位置
					UINT uiType ) // ダイアログタイプ(0 固定)
{
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04
	UINT uiStyle = 0;

	ASSERT(hWindow != NULL);

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)hWindow)->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)hWindow)->getprgGlobal();

	uiStyle |= MB_YESNO;

	switch(uiIcon){
		case PANEL_ICONASTERISK:
			uiStyle |= MB_ICONASTERISK;
			break;
		case PANEL_ICONEXCLAMATION:
			uiStyle |= MB_ICONEXCLAMATION;
			break;
		case PANEL_ICONSTOP:
			uiStyle |= MB_ICONHAND;
			break;
		case PANEL_ICONQUESTION:
			uiStyle |= MB_ICONQUESTION;
			break;
	}

	switch(uiDefault){
		case 0:
			uiStyle |= MB_DEFBUTTON1;
			break;
		case 1:
			uiStyle |= MB_DEFBUTTON2;
			break;
	}

	int rc;

/* 2001.11.10 add by S.Nakata (S) */
/* MSGBOX表示中は、フラグをクリアしてはいけない */
#ifdef _LINUX
	/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
	if( wincmn->getnInitMsgbox() == 1 ){				// MainのWM_CREATEでON
		wincmn->setnInitMsgbox(2);
	} else if( wincmn->getnInitMsgbox() == 2 ){
		return(IDCANCEL);
	}

	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		rc = IDCANCEL;
	} else{
#endif
/* 2001.11.10 add by S.Nakata (E) */
		pprgGlobal->setlockquit(1);
		pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
#ifdef _LINUX		// 00.9.5 K.Konomi base window handleを親としてメッセージを表示する
		// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
		pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
		if ( pVideoInfo ){
			if( pVideoInfo->display == 1 ){
				video_through( 0 );
			}
		}

		pprgGlobal->setmessageboxopend(TRUE);		// 00.10.3 MsgBoxが開いているフラグON
		rc = MessageBox( pprgGlobal->getchildrunwindow(0)->getwnd(), pszMessage, pszTitle, uiStyle );
		pprgGlobal->setmessageboxopend(FALSE);		// 00.10.3 MsgBoxが開いているフラグOFF

		// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
		PNLReDispVideo( pprgGlobal );
#else
		if(pprgGlobal->getexpandmessagebox() != 0)
			rc = PNLMessageBox(pprwGlobal->getwnd(),pprgGlobal->getresourceinstance(),pszMessage,pszTitle,uiStyle,pprgGlobal->getexpandmessagebox());
		else
			rc = MessageBox( pprwGlobal->getwnd(), pszMessage, pszTitle, uiStyle );
#endif
		pprgGlobal->setlockquit(0);
		pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end
#ifdef _LINUX
	}
#endif
	return rc;
}
// 機能		:	マクロメッセージボックス表示(文字列・タイトル指定型)
//
// 返り値	:	0:メッセージ作成失敗
//				IDYES:はい
//				IDNO:いいえ
//				IDOK:OK
//				IDCANCEL:CANCEL
//
// 機能説明	:	指定したタイトル、文字列、アイコンを表示するメッセージボックスを表示します。
//
int WINAPI IPSSMessageBox(
					void *hWindow,		// 共通外部変数へのハンドル
					_TCHAR *pszMessage, // 表示メッセージ
					_TCHAR *pszTitle,	// ウィンドウタイトル(NULLの場合はデフォルトタイトル表示)
					UINT flag)			// フラグ
{
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04

	ASSERT(hWindow != NULL);

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)hWindow)->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)hWindow)->getprgGlobal();
	HWND hwnd;
	int rc;
#ifdef _LINUX /* 00.12.14 add by Nakata : 値変化時でのMSGBOX表示最大数は、1個とする */
	/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
	if( wincmn->getnInitMsgbox() == 1 ){
		wincmn->setnInitMsgbox(2);
	} else if( wincmn->getnInitMsgbox() == 2 ){
		return(IDCANCEL);
	}

	// 2004.11.09[NSV612]場所が悪かったので移動
	/* MSGBOX表示中は、フラグをクリアしてはいけない */
	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		return(IDCANCEL);
	}

	if (pprgGlobal->getoemmode() == OEM_MODE_NSD) {
		if ( nMsgBoxCnt>0 ) return (IDCANCEL);	/* 2個目以降は、全てｷｬﾝｾﾙで返る */
		nMsgBoxCnt = 1;
	}
#endif

	hwnd = (pprwGlobal)? pprwGlobal->getwnd():pprgGlobal->getmessagewindow();
	pprgGlobal->setlockquit(1);
	pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
#ifdef _LINUX		// 00.9.5 K.Konomi base window handleを親としてメッセージを表示する
	// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( pVideoInfo->display == 1 ){
			video_through( 0 );
		}
	}

	pprgGlobal->setmessageboxopend(TRUE);		// 00.10.3 MsgBoxが開いているフラグON
/* V200_X pprwGlobalTb[0]がNULLの場合を考慮 2001.09.13 T.Shimizu↓ */
	if ( pprgGlobal->getchildrunwindow(0) ){
		rc = MessageBox(pprgGlobal->getchildrunwindow(0)->getwnd(), pszMessage, pszTitle, flag );
	} else {
		rc = MessageBox(pprgGlobal->getframewindow(), pszMessage, pszTitle, flag );
	}
/* V200_X pprwGlobalTb[0]がNULLの場合を考慮 2001.09.13 T.Shimizu↑ */
	pprgGlobal->setmessageboxopend(FALSE);		// 00.10.3 MsgBoxが開いているフラグOFF

	// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
	PNLReDispVideo( pprgGlobal );
#else
	if(pprgGlobal->getexpandmessagebox() != 0)
		rc = PNLMessageBox(hwnd,pprgGlobal->getresourceinstance(),pszMessage,pszTitle,flag,pprgGlobal->getexpandmessagebox());
	else
		rc = MessageBox(hwnd, pszMessage, pszTitle, flag );
#endif
	pprgGlobal->setlockquit(0);
	pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end
	if (pprgGlobal->getoemmode() == OEM_MODE_NSD) {
		nMsgBoxCnt = 0;							/* 00.12.14 add by Nakata */
	}
	return rc;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetLanguageNum()
 * プロジェクトの最大言語数を取得する関数です
 * @param void* pHandle \n
 *         I: 部品ハンドル
 * @return int 最大言語数
 * @see
 * @note
 * @todo 1. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
int WINAPI IPSSGetLanguageNum(
						void *pHandle ) // 部品ハンドル
{
#ifdef _LINUX
	ASSERT(pHandle != NULL);
	short	nLoadPage = ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getloadpage();
	if ( nLoadPage != -1){	// file load中の時
		if( (IPSSIsSystemMenu(pHandle, nLoadPage)) || (IPSSIsPopupPage( pHandle, nLoadPage)==2) ) {
			// [NSV820] パスワードキーボード改善：ユーザキーボードではユーザ銘版数を適用。パスワードダイアログはシステム銘版数
			if ( !IPSSPnlisUsingPWD_POP() || (SYS_PASSWORD_PAGE == nLoadPage) ){
		   	return static_cast<int>( wincmn->getnSysLangCnt());
		}
		}
	} else if ( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() ){
		WORD	wCrntPage = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getcrntpage();
		if( (IPSSIsSystemMenu(pHandle, wCrntPage)) || (IPSSIsPopupPage( pHandle, wCrntPage)==2) ) {
			// [NSV820] パスワードキーボード改善：ユーザキーボードではユーザ銘版数を適用。パスワードダイアログはシステム銘版数
			if ( !IPSSPnlisUsingPWD_POP() || (SYS_PASSWORD_PAGE == wCrntPage) ){
		   	return static_cast<int>( wincmn->getnSysLangCnt());
		}
	}
	}
#endif /* _LINUX	*/
	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getprojectdata()->pnlSystem.wLangNum;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetCurrentLanguage()
 * 現在の言語番号を取得する関数です
 * @param void* pHandle \n
 *         I: 部品ハンドル
 * @return int 言語番号
 * @see
 * @note
 * @todo 1. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
int WINAPI IPSSGetCurrentLanguage(
							void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

#ifdef _LINUX
	if ( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() ){
		WORD	wCrntPage = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getcrntpage();
		if( (IPSSIsSystemMenu(pHandle, wCrntPage)) || (IPSSIsPopupPage( pHandle, wCrntPage)==2) ) {
			// [NSV820] パスワードキーボード改善：ユーザキーボードではユーザ銘版数を適用。パスワードダイアログはシステム銘版数
			if ( !IPSSPnlisUsingPWD_POP() || (SYS_PASSWORD_PAGE == wCrntPage) ){
			   	return	wincmn->getnSysLangType();
		}
	}
	}
#endif /* _LINUX	*/
	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getlanguage();
}


// 機能		:	自部品のデータ格納ポインタ取得
//
// 返り値	:	ポインタ
//
// 機能説明	:	自部品のパラメータデータを格納しているポインタアドレスを取得する。
//
void* WINAPI IPSSGetMyData(
					void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	return ((PANEL_USER_DLL*)pHandle)->getpdData()->pnlContents.vContents;
}

//
// 機能		:	自部品の矩形取得
//
// 返り値	:	なし
//
// 機能説明	:	自部品の矩形を取得する。
//
void WINAPI IPSSGetMyRect(
					void *pHandle, // 部品ハンドル
					RECT *pRect ) // 格納用矩形変数
{
	ASSERT(pHandle != NULL);

	pRect->left = ((PANEL_USER_DLL*)pHandle)->getpdData()->rBounds.Xmin;
	pRect->top =  ((PANEL_USER_DLL*)pHandle)->getpdData()->rBounds.Ymin;
	pRect->right = ((PANEL_USER_DLL*)pHandle)->getpdData()->rBounds.Xmax;
	pRect->bottom =  ((PANEL_USER_DLL*)pHandle)->getpdData()->rBounds.Ymax;
}

//
// 機能		:	自部品の親矩形取得
//
// 返り値	:	なし
//
// 機能説明	:	自部品の親矩形を取得する。
//
void WINAPI IPSSGetMyFrame(
					void *pHandle, // 部品ハンドル
					RECT *pRect ) // 格納用矩形変数
{
	ASSERT(pHandle != NULL);

	if(((PANEL_USER_DLL*)pHandle)->getpFrame()){
		rect *r = ((PANEL_USER_DLL*)pHandle)->getpFrame();
		PNLGenRect2Rect(r, pRect);
	} else {
		pRect->left = 0;
		pRect->top = 0;
		pRect->right = 0;
		pRect->bottom = 0;
	}
}


//
// 機能		:	モニタ値読み出し後再描画
//
// 返り値	:	なし
//
// 機能説明	:	モニタ値を読み出した後に再描画の処理を行う。
//
void WINAPI IPSSReadAndDraw(
						void *pHandle )  // 部品ハンドル
{
	void *p;

	ASSERT(pHandle != NULL);

	// 00.11.25 K.Konomi Redrawしようとするウィンドウにポインタを変更する
	p = ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getrunwindow();
	((PANEL_USER_DLL*)pHandle)->getprgGlobal()->setrunwindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal());

	PNLReadAndDraw(((PANEL_USER_DLL*)pHandle)->getprgGlobal());

	((PANEL_USER_DLL*)pHandle)->getprgGlobal()->setrunwindow((PPANEL_RUN_WINDOW)p);	// 元に戻す
}

// 機能		:	画面の描画設定（一斉描画/枠優先描画の確認)
//
// 返り値	:	1:枠優先描画
//				0:一斉描画
//
//  @note 2009.01.22 [NSV820]画面切換高速化

int WINAPI IPSSGetDrawPreference( void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);
	// [NSV820.2] POPUP画面が残っている状態でベース画面切換時の例外発生を回避
	if( NULL == pHandle ){
		TRACE4(("IPSSGetDrawPreference: pHandle==NULL\n" ));
		return	0;
	}
	PPANEL_RUN_GLOBAL	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( NULL == pprgGlobal ){
		TRACE4(("IPSSGetDrawPreference: getprgGlobal()==NULL\n" ));
		return	0;
	}
	PPANEL_RUN_WINDOW	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	if( NULL == pprwGlobal ){
		TRACE4(("IPSSGetDrawPreference: getchildrunwindow(0)==NULL\n" ));
		return	0;
	}
	if( NULL == pprwGlobal ){
		TRACE4(("IPSSGetDrawPreference: getchildrunwindow(0)==NULL\n" ));
		return	0;
	}
	if ( NULL == pprwGlobal->getpfgpage() ){
		TRACE4(("IPSSGetDrawPreference: pprwGlobal->getpfgpage()==NULL\n" ));
		return	0;
	}
	return pprwGlobal->getpfgpage()->nDrawPreference;
}

// 機能		:	先描きタイムアウト時間判定フラグ
//
// 返り値	:	1:枠優先描画
//				0:一斉描画
//
//  @note 2009.03.21 [NSV820]画面切換高速化
int WINAPI IPSSGetSignalError( void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);
	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getSignalError();
}

// 機能		:	部品の先描きフラグ（先描き描画の確認)
//
// 返り値	:	1:枠優先描画
//				0:一斉描画
//
//  @note 2009.02.09 [NSV820]画面切換高速化
int WINAPI IPSSGetAtDraw( void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);
	return ((PPANEL_USER_DLL)pHandle)->getpdData()->nAtDraw;
}

// 機能		:	はい／いいえ確認ダイアログ表示(リソースID指定型)
//
// 返り値	:	1:Yes
//				0:No
//
// 機能説明	:	指定したリソースIDを表示するYES/NO確認
//				ダイアログを表示します。
//
int WINAPI IPSSMsbYesNoID(
					void *pHandle, // 部品ハンドル
					ULONG dwMsg) //リソースID
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	int rc;
	HWND hOrg;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	hOrg = pprgGlobal->getframewindow();
#ifdef _LINUX		// 00.9.6 K.Konomi base windowのハンドルをparentにする
	pprgGlobal->setframewindow(pprgGlobal->getchildrunwindow(0)->getwnd());
#else
	if(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwindowid() > 0)	// from popup window
		pprgGlobal->setframewindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd());
#endif
	if(dwMsg==IDS_PNL_CLOSE || dwMsg==IDS_SYS_CLOSE){
		PROJECT_FILE *pprjfileData;
		pprjfileData = pprgGlobal->getprojectdata();
		if(pprjfileData->nEndFocus){		// いいえの方にﾌｫｰｶｽを当てる
			rc = PNLFrameYesNoID2(pprgGlobal, dwMsg );
			pprgGlobal->setframewindow(hOrg);
			return rc;
		}
	}
	rc = PNLFrameYesNoID(pprgGlobal, dwMsg );
	pprgGlobal->setframewindow(hOrg);
	return rc;
}

// 機能		:	はい／いいえ確認ダイアログ表示(文字列指定型)
//
// 返り値	:	1:Yes
//				0:No
//
// 機能説明	:	指定した文字列を表示するYES/NO確認
//				ダイアログを表示します。
//
int WINAPI IPSSMsbYesNoString(
					void *pHandle, // 部品ハンドル
					_TCHAR *pszString) //表示文字列
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	int rc;
	HWND hOrg;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	hOrg = pprgGlobal->getframewindow();

#ifdef _LINUX		// 00.9.6 K.Konomi base windowのハンドルをparentにする
	pprgGlobal->setframewindow(pprgGlobal->getchildrunwindow(0)->getwnd());
#else
	if(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwindowid() > 0)	// from popup window
		pprgGlobal->setframewindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd());
#endif
	rc = PNLFrameYesNoStr(pprgGlobal, pszString );
	pprgGlobal->setframewindow(hOrg);
	return rc;
}

// 機能		:	はい／いいえ確認ダイアログ表示(指定位置文字表示型)
//
// 返り値	:	1:Yes
//				0:No
//
// 機能説明	:	リソースIDで指定した文字列の中の%S部分に指定した
//				文字列を表示するYES/NO確認ダイアログを表示します。
//
int WINAPI IPSSMsbYesNoID1String(
					void *pHandle, // 部品ハンドル
					ULONG dwMsg, //リソースID
					_TCHAR *pszString) //リソース内の%s部分に表示する文字列
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	int rc;
	HWND hOrg;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	hOrg = pprgGlobal->getframewindow();

#ifdef _LINUX		// 00.9.6 K.Konomi base windowのハンドルをparentにする
	pprgGlobal->setframewindow(pprgGlobal->getchildrunwindow(0)->getwnd());
#else
	if(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwindowid() > 0)	// from popup window
		pprgGlobal->setframewindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd());
#endif
	rc = PNLFrameYesNoIDTchar(pprgGlobal, dwMsg, pszString );
	pprgGlobal->setframewindow(hOrg);
	return rc;
}

// 機能		:	OKボタン確認ダイアログ表示(指定位置文字表示型)
//
// 返り値	:	なし
//
// 機能説明	:	リソースIDで指定した文字列の中の2つの%S部分に指定した
//				文字列を表示するOKボタンのみの確認ダイアログを表示します。
//
void WINAPI IPSSMsbContinueID2String(
					void *pHandle, // 部品ハンドル
					ULONG dwMsg, //リソースID
					_TCHAR *pszString1, //リソース内の最初の%s部分に表示する文字列
					_TCHAR *pszString2) //リソース内の2番目の%s部分に表示する文字列
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	HWND hOrg;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	hOrg = pprgGlobal->getframewindow();

#ifdef _LINUX		// 00.9.6 K.Konomi base windowのハンドルをparentにする
	pprgGlobal->setframewindow(pprgGlobal->getchildrunwindow(0)->getwnd());
#else
	if(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwindowid() > 0)	// from popup window
		pprgGlobal->setframewindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd());
#endif
	PNLFrameContinIDTchar2(pprgGlobal, dwMsg, pszString1, pszString2 );
	pprgGlobal->setframewindow(hOrg);
}

// 機能		:	OKボタン確認ダイアログ表示(指定位置文字表示型)
//
// 返り値	:	なし
//
// 機能説明	:	リソースIDで指定した文字列の中の2つの%S部分に指定した
//				文字列を表示するOKボタンのみの確認ダイアログを表示します。
//
void WINAPI IPSSMsbContinueID(
					void *pHandle, // 部品ハンドル
					ULONG dwMsg ) //リソースID
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	HWND hOrg;

	ASSERT(pHandle != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	hOrg = pprgGlobal->getframewindow();

#ifdef _LINUX		// 00.9.6 K.Konomi base windowのハンドルをparentにする
	pprgGlobal->setframewindow(pprgGlobal->getchildrunwindow(0)->getwnd());
#else
	if(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwindowid() > 0)	// from popup window
		pprgGlobal->setframewindow(((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd());
#endif
	PNLFrameContinID(pprgGlobal, dwMsg );
	pprgGlobal->setframewindow(hOrg);
}

// 機能		:	RUN 共通リソース文字列の取得
//
// 返り値	:	文字列長
//
// 機能説明	:	RUNで使用しているリソース文字列の取得
//
int WINAPI IPSSLoadString(
					void *pHandle, // 部品ハンドル
					ULONG dwMsg, // リソースID
					_TCHAR *pszString ) // 取得文字列格納用
{
	ASSERT(pHandle != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	if( pprgGlobal != NULL )
		return PNLLoadStringGlobal( pprgGlobal, dwMsg, pszString );
	else
		return PNLLoadStringWindow( pprwGlobal, dwMsg, pszString );
}
// 機能		:	キーボード表示
//
// 返り値	:	無し
//
// 機能説明	:	文字入力の初期値をセット
//
void WINAPI IPSSInitInputStrings(
					void *pHandle,  // (i)部品ハンドル
					_TCHAR *szStr)	// (i)文字列
{
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	pprwGlobal->setinput(szStr);
	pprwGlobal->setinputlen(_tcslen(szStr));
	pprwGlobal->setcursorpos(_tcslen(szStr));
	/* NSV6:ﾃﾝﾎﾟﾗﾘ入力用のｶｰｿﾙ位置保存 */
#ifdef _LINUX
	pprwGlobal->getrunglobal()->set_wCursor( pprwGlobal->getcursorpos() );
#else
	pprwGlobal->pprgGlobal->wCursor = pprwGlobal->wCursorPos;
#endif
}
//////////////////////////////////////////////////////////////////////////////
/**
* IPSSKeyboardの説明\n
* 文字列入力用仮想キーボードを表示する
*
* @param	HWND	hwnd		I:ウィンドウハンドル
* @param	void	*pHandle	I:部品ハンドル
* @param	WORD	wType		I:キーボードタイプ
* @param	WORD	wXpos		I:X座標
* @param	WORD	wYpos		I:Y座標
* @param	WORD	wPosition	I:キーボード表示方法
* @param	RECT	*pBounds	I:表示領域
* @param	RECT	*pFrame		I:フレーム/表領域
*
* @return int		 1 : 確定\n
*					 0 : キャンセル\n
*					-1 : ダイアログ表示失敗
*
*/
int WINAPI IPSSKeyboard(
					HWND hWnd, // ウィンドウハンドル
					void *pHandle, // 部品ハンドル
					WORD wType, // キーボードタイプ
					WORD wXpos, // X座標
					WORD wYpos, // Y座標
					WORD wPosition, // キーボード表示方法
					RECT *pBounds, // 表示／非表示領域
					RECT *pFrame) // フレーム/表領域
{
#ifdef	_LINUX
	ULONG ulID;
	HINSTANCE		hInstanceRK		= NULL;
	VIRTUALKEYPROC	RKDLLKeyboard	= NULL;
	rect rectR, rBounds, rectFrame;
	int i;

	ASSERT(pHandle != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	// 00.9.21 K.Konomi 2重押しが発生したので入力は中止
	if(wincmn->getPageChangePostedFlag()){
		if(pprwGlobal){
			pprwGlobal->getcursor()->nInput = 0;
			PNLStringEnter(pprwGlobal, CANCEL_EVENT);
		}
		return(-1);
	}

	wincmn->setStyleMsg( wincmn->getStyleMsg() | WS_POPUP );//	wincmn->StyleMsg|=WS_POPUP;			// 仮想キーボード用画面をポップアップ画面として開く

	//	一度ロードしたのでおぼえておく
	//	開放は最後におこなう
	pprgGlobal->setkeyboardinstance(hInstanceRK);
	pprgGlobal->setkeyboardfunc(RKDLLKeyboard);

	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );
	//	ターゲット矩形
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);
	PNLGenRect2Rect(&rectR, wincmn->getrEreaaddr());

	if ( wPosition == 0 ){             // 部品の下
		wPosition = 8;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymax);
	} else if(wPosition == 1){			// 部品の上
		wPosition = 9;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymin);
	} else if(wPosition == 7){			// 直接指定
		pprgGlobal->setinputpopup(wXpos, wYpos);
	}
	// 00.9.5 K.Konomi popupから呼ばれる時の位置計算
	//===============================================================
	//[NSV3 Porting]:: dwr_gdc funcction call Popup window changes
	//===============================================================
	if(pprwGlobal->getwindowid() > 0){		// from popup window
		xw::Rect stat;								//[NSV3 Porting]
		pprwGlobal->getwnd()->win.GetRect(stat);	//[NSV3 Porting]
		pprgGlobal->addinputpopup(
			(stat.x-GetSystemMetrics(SM_CXFRAME)),	//[NSV3 Porting]
			(stat.y-GetSystemMetrics(SM_CYFRAME)));	//[NSV3 Porting]
	}

	pprgGlobal->setinputpopuptype(wPosition);

	wType = wType | ( wPosition << 8 );

	switch(wType&0xff)
//	FUKE_VER2	[仮想キーの指定位置表示]	<---
	{
		case 0:		ulID = SYS_KEY_FULL;	break;
		case 1:		ulID = SYS_KEY1_DEC;	break;
		case 2:		ulID = SYS_KEY1_HEX;	break;
		case 3:		ulID = SYS_KEY2_DEC;	break;
		case 4:		ulID = SYS_KEY2_HEX;	break;
		case 5:		ulID = SYS_KEY3_DEC;	break;
		case 6:		ulID = SYS_KEY3_HEX;	break;
		case 100:	ulID = SYS_KEY_FULL_LARGE;	break;
		case 101:	ulID = SYS_KEY1_DEC_LARGE;	break;
		case 102:	ulID = SYS_KEY1_HEX_LARGE;	break;
		case 103:	ulID = SYS_KEY2_DEC_LARGE;	break;
		case 104:	ulID = SYS_KEY2_HEX_LARGE;	break;
		case 105:	ulID = SYS_KEY3_DEC_LARGE;	break;
		case 106:	ulID = SYS_KEY3_HEX_LARGE;	break;
		default:	return(0);
	}
#ifdef _LINUX
	// 00.9.9 K.Konomi for password input dialog
	for(i = 1; i < pprgGlobal->getmaxopen(); i++){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage()==SYS_PASSWORD_PAGE){
			ulID = SYS_KEY_FULL_PASSWORD;
			break;
		}
	}
	/* 2000.10.16 T.Shimizu パスワード設定画面 */
	if( pprgGlobal->getchildrunwindow(0)->getcrntpage()==SYS_MENU_PASSWORDSET){
		ulID = SYS_KEY_FULL_PASSWORD;
	}
#endif /*LINUX*/

	TRACE0(("IPSSKeyboard ulID=%ld post flag=%d\n", ulID, wincmn->getPageChangePostedFlag()));
	/* 表でのフォーカス移動対策 2000.09.08 */
	if ( pprwGlobal ) wincmn->setpprwNextCell(pprwGlobal);
	else			  wincmn->setpprwNextCell(pprgGlobal->getchildrunwindow(0));
	wincmn->setulNextCell(0);
	if(ulID != SYS_KEY_FULL_PASSWORD)
		wincmn->setnModalParentID( ((PPANEL_RUN_WINDOW)wincmn->getpprwNextCell())->getwindowid() );	// 00.9.11 K.Konomi system modal dialogの元のwindow ID
//	TRACE0(("%%%%%%%%%%parentid=%d\n", wincmn->getnModalParentID()));
	//	文字列入力モードへ移行
	PNLSetInputMode(pprgGlobal->getrunwindow());
	/* ページ変更メッセージをポスト */
	PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)ulID);

	return( 1 );
#else //_LINUX
	HINSTANCE hInstanceRK = 0;
	VIRTUALKEYPROC RKDLLKeyboard;
	RECT rErea;
	rect rectR, rBounds, rectFrame;
	int iRet;
	POINT *pt;
#ifdef _WIN32_WCE
	TCHAR szPath[_MAX_PATH+1];
#endif
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );
	//	ターゲット矩形
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);
	PNLGenRect2Rect(&rectR, &rErea);

	if ( wPosition == 0 ){             // 部品の下
		wPosition = 7;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymax;
		rErea.right = -1;
		rErea.bottom = -1;
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 1){			// 部品の上
		wPosition = 8;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymin;
		rErea.right = -1;
		rErea.bottom = -1;
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 7){			// 直接指定
		rErea.left = wXpos;
		rErea.top = wYpos;
		rErea.right = -1;
		rErea.bottom = -1;
	} else {
		//	スクロール対応
		pprwGlobal = pprgGlobal->getrunwindow();
		if ( pprwGlobal != NULL )
		{
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
			rErea.right = rErea.right - pprwGlobal->getviewHscrollpos();
			rErea.bottom = rErea.bottom - pprwGlobal->getviewVscrollpos();
		}

		//	クライアント座標をスクリーン座標へ
		pt = (POINT *)&rErea;
		ClientToScreen(hWnd, pt);
		ClientToScreen(hWnd, pt+1);
	}

	wType = wType | ( wPosition << 8 );
	//	仮想キーボードDLLをロードしたことがあるか？
	if ( pprgGlobal->getkeyboardinstance() == 0 )
	{
#ifdef _WIN32_WCE
		_stprintf(szPath,TEXT("%s\\%s"),pprgGlobal->getsystemdirectory(),RKDLL);
		hInstanceRK = LoadLibrary(szPath);
#else
		//	仮想キーボードDLLをロードする
		hInstanceRK = LoadLibrary(RKDLL);
#endif
		if ( hInstanceRK == 0 )
		{
			//	DLLのロードに失敗
			PNLFrameContinID(pprgGlobal, IDS_NO_RKDLL);
			return(-1);
		}

		//	仮想キーボード関数エントリポイントを取得する
#ifdef _WIN32_WCE
		RKDLLKeyboard = (VIRTUALKEYPROC)GetProcAddress(hInstanceRK,
													TEXT(RKDLLKEYBOARD));
#else
		RKDLLKeyboard = (VIRTUALKEYPROC)GetProcAddress(hInstanceRK,
													RKDLLKEYBOARD);
#endif

		if ( RKDLLKeyboard == NULL )
		{
			//	関数エントリポイントが無い
			FreeLibrary(hInstanceRK);
			PNLFrameContinID(pprgGlobal, IDS_NO_RKEY);
			return(-1);
		}

		//	一度ロードしたのでおぼえておく
		//	開放は最後におこなう
		pprgGlobal->setkeyboardinstance(hInstanceRK);
		pprgGlobal->setkeyboardfunc(RKDLLKeyboard);
	}
	else
	{
		//	一度ロードしている
		hInstanceRK = pprgGlobal->getkeyboardinstance();
		RKDLLKeyboard = pprgGlobal->getkeyboardfunc();
	}

	//	文字列入力モードへ移行
	PNLSetInputMode(pprgGlobal->getrunwindow());
	pprgGlobal->setduringnewinput(0);

	//	仮想キーボード呼び出し
	if(pprwGlobal->getwindowid() > 0) wType |= 0x8000;
	iRet = (int)(*RKDLLKeyboard)((pprwGlobal->getwindowid()==0)? pprgGlobal->getframewindow(): pprwGlobal->getwnd(),
								hInstanceRK, wType, &rErea);
	if ( iRet == -1 )
	{
		//	ダイアログ表示に失敗
		PNLFrameContinID(pprgGlobal, IDS_ERR_RKEY);
		return(-1);
	}

	return iRet;
#endif//_LINUX
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSTenKeyboardの説明\n
* 数値入力用仮想キーボードを表示する（上下限値表示付き）
*
* @param	HWND	hwnd		I:ウィンドウハンドル
* @param	void	*pHandle	I:部品ハンドル
* @param	WORD	wType		I:キーボードタイプ
* @param	WORD	wPosition	I:キーボード表示方法
* @param	WORD	wXpos		I:X座標
* @param	WORD	wYpos		I:Y座標
* @param	RECT	*pBounds	I:表示領域
* @param	RECT	*pFrame		I:フレーム/表領域
* @param	_TCHAR	*pszUpper	I:上限値文字列
* @param	_TCHAR	*pszLower	I:下限値文字列
* @param	_TCHAR	*pszVal		I:現在の数値
*
* @return int		 1 : 確定\n
*					 0 : キャンセル\n
*					-1 : ダイアログ表示失敗
*
*/
int WINAPI IPSSTenKeyboard(
					HWND hWnd, // ウィンドウハンドル
					void *pHandle, // 部品ハンドル
					WORD wType, // キーボードタイプ
					WORD wPosition, // キーボード表示方法
					WORD wXpos,
					WORD wYpos,
					RECT *pBounds, // 表示／非表示領域
					RECT *pFrame, // フレーム/表領域
					_TCHAR *pszUpper, // 上限値文字列
					_TCHAR *pszLower, // 下限値文字列
					_TCHAR *pszVal)	  //  現在の数値  2000.2.22
{
#ifdef	_LINUX
	ULONG ulID;
	HINSTANCE		hInstanceRTK = NULL;
	VIRTUALTKEYPROC	RTKDLLTenKey = NULL;
	rect rectR, rBounds, rectFrame;
	char cNum[42];

	TRACE0(("IPSSTenKeyboard wType=%ld, wPosition=%ld,wXpos=%ld,wYpos=%ld\n",
			wType, wPosition, wXpos, wYpos));

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	// 00.9.21 K.Konomi 2重押しが発生したので入力は中止
	if(wincmn->getPageChangePostedFlag()){
		if(pprwGlobal){
			pprwGlobal->getcursor()->nInput = 0;
			PNLStringEnter(pprwGlobal, CANCEL_EVENT);
		}
		return(-1);
	}

	// FFBM-1390 最大値／最小値文字列の前側にｽﾍﾟｰｽが入り表示しきらない 2001.04.12 T.Shimizu↓
	int nStrCnt;
	int nStrLen;

	// 最大値
	nStrLen = _tcslen( pszUpper );
	for (nStrCnt=0 ; nStrCnt<nStrLen ; nStrCnt++){
		if ( pszUpper[nStrCnt] != 0x20 ) break;
	}
	if ( nStrCnt != 0 ){
		memmove ( &pszUpper[0], &pszUpper[nStrCnt], (nStrLen-nStrCnt+1)*sizeof(TCHAR) );
	}
	// 最小値
	nStrLen = _tcslen( pszLower );
	for (nStrCnt=0 ; nStrCnt<nStrLen ; nStrCnt++){
		if ( pszLower[nStrCnt] != 0x20 ) break;
	}
	if ( nStrCnt != 0 ){
		memmove ( &pszLower[0], &pszLower[nStrCnt], (nStrLen-nStrCnt+1)*sizeof(TCHAR) );
	}
	// FFBM-1390 最大値／最小値文字列の前側にｽﾍﾟｰｽが入り表示しきらない 2001.04.12 T.Shimizu↑

	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );

	//	ターゲット矩形
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);
	PNLGenRect2Rect(&rectR, wincmn->getrEreaaddr());

	wincmn->setStyleMsg( wincmn->getStyleMsg() | WS_POPUP );//	wincmn->StyleMsg|=WS_POPUP;			// 仮想キーボード用画面をポップアップ画面として開く

	if ( wPosition == 0 ){             // 部品の下
		wPosition = 8;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymax);
	} else if(wPosition == 1){			// 部品の上
		wPosition = 9;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymin);
	} else if(wPosition == 7){			// 直接指定
		pprgGlobal->setinputpopup(wXpos, wYpos);
	}
	// 00.9.5 K.Konomi popupから呼ばれる時の位置計算
	if(pprwGlobal->getwindowid() > 0){		// from popup window
		xw::Rect stat;									//[NSV3 Porting]
		pprwGlobal->getwnd()->win.GetRect(stat);		//[NSV3 Porting]
		pprgGlobal->addinputpopup(
			(stat.x-GetSystemMetrics(SM_CXFRAME)),		//[NSV3 Porting]
			(stat.y-GetSystemMetrics(SM_CYFRAME)));		//[NSV3 Porting]
	}
	pprgGlobal->setinputpopuptype(wPosition);

	// 0:dec 1:hex 100:dec large 101:hex large
	wType |= ( wPosition << 8 );

	//	一度ロードしたのでおぼえておく
	//	開放は最後におこなう
	pprgGlobal->settenkeyinstance(hInstanceRTK);
	pprgGlobal->settenkeyfunc(RTKDLLTenKey);

	//2001/08/01 add t.baba (数値キーパッドのテンポラリ入力機能追加) start

	ulID = IPSSGetTenKeybordID(pHandle, wType, pszVal);

	//2001/08/01 add t.baba (数値キーパッドのテンポラリ入力機能追加) end

	TRACE8(("IPSSTenKeyboard ulID=%ld\n",ulID));

	/* 最大値／最小値表示 */
	ASSERT(0);
	WideCharToMultiByte(CP_ACP, 40, (WCHAR*)pszUpper, -1, cNum, 40, NULL, NULL);
	//===============================================================
	//[NSV3 Porting]:: swapt for tenkey
	//===============================================================
#ifdef _LINUX		//NSV3 porting: swap required for max value in TENKEY
	if(!IPSSIsSystemMenu(pHandle,-1) ){				//Don't swap if in system menu
	short *cNum_dmy = (short*)cNum;
	for(int i=0;cNum_dmy[i] != 0;i++)
		cNum_dmy[i] = SWAPWORD(cNum_dmy[i]);
	}
#endif
	VLA_EvntWrite(SMEM_OM_TR, AD_TENKEY_MAX, 20, (short *)cNum);
	WideCharToMultiByte(CP_ACP, 40, (WCHAR*)pszLower, -1, cNum, 40, NULL, NULL);
#ifdef _LINUX		//NSV3 porting: swap required for min value in TENKEY
	if(!IPSSIsSystemMenu(pHandle,-1) ){				//Don't swap if in system menu
		short *cNum_dmy = (short*)cNum;
	for(int i=0;cNum_dmy[i] != 0;i++)
		cNum_dmy[i] = SWAPWORD(cNum_dmy[i]);
	}
#endif
	VLA_EvntWrite(SMEM_OM_TR, AD_TENKEY_MIN, 20, (short *)cNum);

	/* 表でのフォーカス移動対策 2000.08.05 */
	if ( pprwGlobal ) wincmn->setpprwNextCell(pprwGlobal);
	else			  wincmn->setpprwNextCell(pprgGlobal->getchildrunwindow(0));
	wincmn->setulNextCell(0);
	wincmn->setnModalParentID(((PPANEL_RUN_WINDOW)wincmn->getpprwNextCell())->getwindowid());	// 00.9.11 K.Konomi system modal dialogの元のwindow ID
	TRACE0(("%%%%%%%%%%parentid=%d\n", wincmn->getnModalParentID()));
	//	数値入力モードへ移行
	/* ページ変更メッセージをポスト */
	PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)ulID);

	return( 1 );

#else //_LINUX

	HINSTANCE hInstanceRTK = 0;
	VIRTUALTKEYPROC RTKDLLTenKey;
	RECT rErea,rB;
	rect rectR, rBounds, rectFrame;;
	int iRet;
	POINT *pt;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	WORD wPara[16];
#ifdef _WIN32_WCE
	TCHAR szPath[_MAX_PATH+1];
#endif
	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );
	//	ターゲット矩形
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);
	PNLGenRect2Rect(&rectR, &rErea);
	rB = rErea;
	if ( wPosition == 0 ){             // 部品の下
		wPosition = 7;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymax;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 1){			// 部品の上
		wPosition = 8;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymin;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 7){			// 直接指定
		rErea.left = wXpos;
		rErea.top = wYpos;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
	} else {
		//	スクロール対応
		pprwGlobal = pprgGlobal->getrunwindow();
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
			rErea.right = rErea.right - pprwGlobal->getviewHscrollpos();
			rErea.bottom = rErea.bottom - pprwGlobal->getviewVscrollpos();
		}
		//	クライアント座標をスクリーン座標へ
		pt = (POINT *)&rErea;
		ClientToScreen(hWnd, pt);
		ClientToScreen(hWnd, pt+1);
	}
	// 0:dec 1:hex 100:dec large 101:hex large
	if(pprgGlobal->getnumnewinput()) wType += 10;		// 2000.2.22
	wType |= ( wPosition << 8 );

	//	仮想キーボードDLLをロードしたことがあるか？
	if ( pprgGlobal->gettenkeyinstance() == 0 )
	{
		//	仮想テンキーボードDLLをロードする
#ifdef _WIN32_WCE
		_stprintf(szPath,TEXT("%s\\%s"),pprgGlobal->getsystemdirectory(),RTKDLL);
		hInstanceRTK = LoadLibrary(szPath);
#else
		hInstanceRTK = LoadLibrary(RTKDLL);
#endif
		if ( hInstanceRTK == 0 )
		{
			//	DLLのロードに失敗
			PNLFrameContinID(pprgGlobal, IDS_NO_RTKDLL);
			return(-1);
		}

		//	仮想キーボード関数エントリポイントを取得する
#ifdef _WIN32_WCE
		RTKDLLTenKey = (VIRTUALTKEYPROC)GetProcAddress(hInstanceRTK, TEXT(RTKDLLTENKEY));
#else
		RTKDLLTenKey = (VIRTUALTKEYPROC)GetProcAddress(hInstanceRTK, RTKDLLTENKEY);
#endif

		if ( RTKDLLTenKey == NULL )
		{
			//	関数エントリポイントが無い
			FreeLibrary(hInstanceRTK);
			PNLFrameContinID(pprgGlobal, IDS_NO_RTKEY);
			return(-1);
		}
		//	一度ロードしたのでおぼえておく
		//	開放は最後におこなう
		pprgGlobal->settenkeyinstance(hInstanceRTK);
		pprgGlobal->settenkeyfunc(RTKDLLTenKey);
	}
	else
	{
		//	一度ロードした
		hInstanceRTK = pprgGlobal->gettenkeyinstance();
		RTKDLLTenKey = pprgGlobal->gettenkeyfunc();
	}

	//	数値入力モードへ移行
	if(pprgGlobal->getnumnewinput()){
		pprgGlobal->getrunwindow()->setinput(pszVal);
		pprgGlobal->setduringnewinput(1);				// 2000.2.22
		InvalidateRect(pprwGlobal->getwnd(),&rB,TRUE);
	} else{
		pprgGlobal->getrunwindow()->setiput(0, 0);
	}
	PNLSetInputMode(pprgGlobal->getrunwindow());

	//	仮想テンキー呼び出し
	wPara[0] = pprwGlobal->getmaxinput();
	wPara[1] = pprwGlobal->getdecsize();
	wPara[2] = pprwGlobal->getsigned();
	wPara[3] = pprwGlobal->getfloat();
	wPara[4] = pprwGlobal->getnum16();
	wPara[5] = pprwGlobal->getwindowid();

	iRet =(int)(*RTKDLLTenKey)((pprwGlobal->getwindowid()==0)? pprgGlobal->getframewindow(): pprwGlobal->getwnd(),
			hInstanceRTK, wType, &rErea, pszLower, pszUpper,pszVal,wPara);
	if ( iRet == -1 )
	{
		//	ダイアログ表示に失敗
		PNLFrameContinID(pprgGlobal, IDS_ERR_RTKEY);
		return(-1);
	}

	return(iRet);
#endif//_LINUX
}


// 機能		:	GENIFA描画ハンドル取得
//
// 返り値	:	1:取得成功
//				0:取得失敗
//
// 機能説明	:	GENIFA描画ハンドルを取得する
//
int WINAPI IPSSGenifaGetAgs(
						void *pHandle, // 部品ハンドル
						AGSWINDOW_SYS **agsGS ) // 描画ハンドル
{
	ASSERT(pHandle != NULL);
	ASSERT(agsGS != NULL);

	PNLGetAgs( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() );
	*agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();

	if( agsGS == NULL )
		return 0;
	return 1;
}

// 機能		:	2つの色のXOR色をデバイスコンテキストにセット
//
// 返り値	:	なし
//
// 機能説明	:	2つの色のXOR色をデバイスコンテクストにセットする
//
void IPSSSetXORColor( HDC hDC, BYTE bColor1, BYTE bColor2 )
{
	COLORREF rgb;

	ASSERT((bColor1 >= 0) && (bColor1 < UC_COLOR_SYS_NUM));
	ASSERT((bColor2 >= 0) && (bColor2 < UC_COLOR_SYS_NUM));

	rgb = RGB( ucColorRedSys[bColor1] ^ ucColorRedSys[bColor2],
			   ucColorGreenSys[bColor1] ^ ucColorGreenSys[bColor2],
			   ucColorBlueSys[bColor1] ^ ucColorBlueSys[bColor2] );
	SetTextColor(hDC, rgb);
}

// 機能		:	単位ﾃﾞｰﾀの取り出し
//
// 返り値	:	 1:OK
//				 0:no data
//
// 機能説明	:	指定したwUnitNoの単位設定が存在するか確認します。
//

int WINAPI IPSSGetUnitData(
						    void *pHandle, // 部品ハンドル
							WORD wUnitNo,	// 単位番号
							NUM_NUM *numProp,	// 倍率
							NUM_NUM *numOfst,	// オフセット
							TCHAR *szUnitName)	// 単位名称
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;
	int i;

	ASSERT(pHandle != NULL);
	ASSERT(numProp != NULL);
	ASSERT(numOfst != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	pprjfileData = pprgGlobal->getprojectdata();
	szUnitName[0]=0;
	for(i=0;i<UNIT_NUM;i++){
		if(pprjfileData->unitData[i].wId == wUnitNo){
			memcpy(numProp,&pprjfileData->unitData[i].numProp,sizeof(NUM_NUM));
			memcpy(numOfst,&pprjfileData->unitData[i].numOfst,sizeof(NUM_NUM));
			_tcscpy(szUnitName,pprjfileData->unitData[i].szUniName);
			return 1;
		}
	}
	return 0;
}


//[NSV830] 入力方法制限(BCR/機能部品)
// MODULE   : PNLsetLimitOtherInput
// ABSTRACT : 数値/文字列入力の入力方法制限方法
// RETURN   : none
void WINAPI IPSSSetLimitOtherInput(PVOID pHandle, short nLimitOtherInput)
{
	PPANEL_RUN_WINDOW	pprwGlobal = ((PPANEL_USER_DLL)pHandle)->getprwGlobal();
	if ( pprwGlobal == NULL ){
		return;
	}
	pprwGlobal->setnLimitOtherInput( nLimitOtherInput );
}

#ifdef _LINUX
// 機能		:	文字・数値入力開始前チェック
//
// 返り値	:	nFunc = 0: 押されている個数 (-1の時はパスワード・日時設定中)
//
// 機能説明	:	nFunc = 0: 選択されている部品数を調べる（2点押し防止のため）
//					  > 0: 予約
//
static int StartInputModeSub(PPANEL_RUN_GLOBAL pprgGlobal,PPANEL_DATA *pppdPage,int nFunc,PPANEL_RUN_WINDOW pprwGlobal)
{
	int i,j,k,iMax,iMax1,index;
	PANEL_USER_DLL pudData;
	PPANEL_DATA ppdData,*pppdTemp,*pppdTemp1;
	PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ
    PPANEL_TABLE_RUN ppnlActT;     	    		//  表動画データ
    PPANEL_FRAME_RUN ppnlActF;     	    		//  フレーム動画データ
	int nCnt = 0;
	long lResult;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03

	if(wincmn->getnNoCheckStartInput()){
		return -1;		// 00.11.23 K.Konomi SetFocus時はチェックしない
	}
	if(pprwGlobal && pprwGlobal->getcrntpage() >= SYS_PASSWORD_PAGE && pprwGlobal->getcrntpage() <= SYS_DATETIME_PAGE+3){
		if(wincmn->getbEndFlag() == 0 || wincmn->getbEndFlag()==1){
			return 2;		// 00.11.30 K.Konomi OK,Cancel押した後は無効とする
		}
		return -1;		// 00.11.4 K.Konomi Password,日時設定中はチェックしない
	}
	ASSERT(pppdPage != NULL);

	for(i=0;pppdPage[i];i++){
		ppdData = pppdPage[i];
		if(ppdData->wType == ACT_TABLE || ppdData->wType == ACT_TABLE_USER){
			pnlContents = ppdData->pnlContents;
			ppnlActT = pnlContents.ppnlTableRun;
			iMax = (int)ppnlActT->nXCell * (int)ppnlActT->nYCell;
			pppdTemp = ppnlActT->pppnldataCell;
			if ( pppdTemp == NULL ) continue;
			for ( j = 0 ; j < iMax ; j++ ){
				if ( pppdTemp[j] == NULL )
					break;
				if(pppdTemp[j]->nSelected){
					///[松下PDP対応] ﾓｰﾒﾝﾀﾘﾎﾞﾀﾝは2点押しを許可 2005.04.26
					pudData.setpdData( pppdTemp[j] );
					index = pppdTemp[j]->ulSizeOfData;	/* ここにDLL index no.がセットされている  */
					if( pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand != NULL ){
						lResult = 0;
						pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand( &pudData, IPPI_COMMAND_CHECK_MOMENTARY, NULL, &lResult);
						if( lResult == 0 ){
							TRACE0(("Parts(%d) pressed(in table)\n",
									pppdTemp[j]->wID));
							nCnt++;
						}
					}
				}
			}
		} else if(ppdData->wType == ACT_FRAME){
		    pnlContents = ppdData->pnlContents;
			ppnlActF = pnlContents.ppnlFrameRun;
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdData,pprwGlobal,0);
			if ( wPage >= ppnlActF->wPageMax ) continue;	// out of page
			//	フレーム内部の部品
			iMax = (int)ppnlActF->pwActNumInPage[wPage];
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ) continue;	// no data
			for(j=0;j<iMax;j++){
				if ( pppdTemp[j] == NULL )
					break;
				if(pppdTemp[j]->wType == ACT_TABLE || pppdTemp[j]->wType == ACT_TABLE_USER){	// 00.12.4 K.Konomi Frame内の表のチェックを追加
					pnlContents = pppdTemp[j]->pnlContents;
					ppnlActT = pnlContents.ppnlTableRun;
					iMax1 = (int)ppnlActT->nXCell * (int)ppnlActT->nYCell;
					pppdTemp1 = ppnlActT->pppnldataCell;
					if ( pppdTemp1 == NULL ) continue;
					for ( k = 0 ; k < iMax1 ; k++ ){
						if ( pppdTemp1[k] == NULL )
							break;
						if(pppdTemp1[k]->nSelected){
							///[松下PDP対応] ﾓｰﾒﾝﾀﾘﾎﾞﾀﾝは2点押しを許可 2005.04.26
							pudData.setpdData( pppdTemp1[k] );
							index = pppdTemp1[k]->ulSizeOfData;	/* ここにDLL index no.がセットされている  */
							if( pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand != NULL ){
								lResult = 0;
								pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand( &pudData, IPPI_COMMAND_CHECK_MOMENTARY, NULL, &lResult);
								if( lResult == 0 ){
									TRACE0(("Parts(%d) pressed(in table in frame)\n",
											pppdTemp1[k]->wID));
									nCnt++;
								}
							}
						}
					}
					continue;
				}
				if(pppdTemp[j]->nSelected){
					///[松下PDP対応] ﾓｰﾒﾝﾀﾘﾎﾞﾀﾝは2点押しを許可 2005.04.26
					pudData.setpdData( pppdTemp[j] );
					index = pppdTemp[j]->ulSizeOfData;	/* ここにDLL index no.がセットされている  */
					if( pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand != NULL ){
						lResult = 0;
						pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand( &pudData, IPPI_COMMAND_CHECK_MOMENTARY, NULL, &lResult);
						if( lResult == 0 ){
							TRACE0(("Parts(%d) pressed(in frame)\n",
								pppdTemp[j]->wID));
							nCnt++;
						}
					}
				}
			}
		} else {
			if(ppdData->nSelected){
				///[松下PDP対応] ﾓｰﾒﾝﾀﾘﾎﾞﾀﾝは2点押しを許可 2005.04.26
				pudData.setpdData( ppdData );
				index = ppdData->ulSizeOfData;	/* ここにDLL index no.がセットされている  */
				if( pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand != NULL ){
					lResult = 0;
					pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand( &pudData, IPPI_COMMAND_CHECK_MOMENTARY, NULL, &lResult);
					if( lResult == 0 ){
						TRACE0(("Parts(%d) pressed\n", ppdData->wID));
						nCnt++;
					}
				}
			}
		}
	}
	return nCnt;
}
#endif


#ifdef _LINUX
// 機能		:	文字・数値入力開始可能かどうかのCheck
//
// 返り値	:	 0:OK
//				 >0:NG
//				-1:Password,日時設定の時
//
// 機能説明	:	指定したパラメータで文字・数字入力を開始可能かどうか
//
int WINAPI IPSSCheckTenkeyInput(void *pHandle)
{
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_DATA *pppdPage = ((PANEL_USER_DLL*)pHandle)->getpppdPage();
	int rc;

	if(pppdPage){	// 00.10.2 K.Konomi 複数の部品がON状態の時は止める(2点押し防止)
		rc = StartInputModeSub(pprgGlobal,pppdPage,0,pprwGlobal);
		if(rc>1 || rc <0){		// 00.11.4 K.Konomi 2点押ししている or Password,date,time設定中
			return rc;
		}
	}
	if(pprgGlobal->getmessageboxopend()){	// 00.9.10 K.Konomi MsgBoxが開いている時は入力modeに入らない
		return 1;
	}

/* ======================================================================== */
/* APT04-143 V620 2004.12.21                                                */
/* 値変化時ﾏｸﾛでのSETFOCUS実行と値変化時ﾏｸﾛでのMsgBox表示が同時に発生すると */
/* MsgBoxで[OK]押下後に画面ﾀｯﾁができなくなる場合がある                      */
/* この時にシステムメニューへの移行は可能                                   */
/* 上記現象は稀にしか発生しないため、ｵﾑﾛﾝ殿と合意により制限を外す           */
/* ======================================================================== */
#ifdef _SETFOCUS_V620_
	// 2003.06.16 V5 5442 以下条件があると文字列に対して値変化時でSetFocusが効かない。削除してよいか不明
	if(pprgGlobal->getindataallpage() || pprgGlobal->getindataallproject()){	// 00.10.2 K.Konomi 値変化時のマクロエラー中にはやめる(再入防止)
		return 1;
	}
#endif

	if(wincmn->getPageChangePostedFlag()){
		return 1;
	}
	return 0;
}
#endif


/**
* IPSSisInputingOtherWinの説明\n
* 他のウィンドウで数値・文字列入力中の場合は、数値・文字列を入力禁止にするために\n
* 他のウィンドウで数値・文字列入力中かどうかを調べる
*
* @param	void	*pHandle	I:部品ハンドル
*
* @return	bool	 false : 別ウィンドウでは入力中ではない
*					 true  : 別ウィンドウでは入力中である
* [NSV820] CB60
*/
bool IPSSisInputingOtherWin(void *pHandle){
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	int	i;
	int iMax =
	#ifdef _LINUX
		1+MAX_POPUP_CNT;
	#else
		pprgGlobal->getmaxopen();
	#endif

	for(i = 0; i < iMax; i++){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i) != pprwGlobal){
			if(pprgGlobal->getchildrunwindow(i)->getcursor() && pprgGlobal->getchildrunwindow(i)->getcursor()->nInput){
				return true;
			}
		}
	}
	return false;
}


/**
* IPSSStartInputModeの説明\n
* 指定したパラメータで文字・数字入力を開始する\n
* 戻り値として仮想キーを使用するモードと直接入力するモードを返す
* 文字・数値入力モードに移行できない場合はエラーを返す
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		nType		I:0:数値 1:文字
* @param	int		nSubType	I:モード詳細 (B0: 1=hex 0:dec  B1: 1=signed 0:unsigned B2: 1=float 0:not B3:1=OCT 0=Not B4:1=BIN 0=Not B5:1=UTF8 0=UTF16orMB )
* @param	int		nMax		I:最大文字数
*
* @return	int		-1 : エラー (入力モードへの移行禁止)
*					 0 : 仮想キーボードモード
*					 1 : 直接キー入力モード
*
* @todo 1. 2011.04.06 [APT10-049] NS15でファンクションキーがON残りする件を修正
*/
int WINAPI IPSSStartInputMode(
						    void *pHandle,  // 部品ハンドル
							int nType,		// 0:数値 1:文字
							int nSubType,	// モード詳細 (B0: 1=hex 0:dec  B1: 1=signed 0:unsigned B2: 1=float 0:not B3:1=OCT 0=Not B4:1=BIN 0=Not B5:1=UTF8 0=UTF16orMB )
							int nMax)		// 最大文字数
{
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PROJECT_FILE *pprjfileData = pprgGlobal->getprojectdata();
	long lAdrCB = pprjfileData->pnlSystem.lCB;
	int nPC = 0;
	int i;
	PPANEL_DATA *pppdPage = ((PANEL_USER_DLL*)pHandle)->getpppdPage();

#ifdef _LINUX
	TRACE0(("####### Msgbox flag=%d data all flag=%d,%d\n",
			pprgGlobal->getmessageboxopend(), pprgGlobal->getindataallpage(),
			pprgGlobal->getindataallproject()));
	if(pprgGlobal->getmessageboxopend()){	// 00.9.10 K.Konomi MsgBoxが開いている時は入力modeに入らない
		return -1;
	}
	if(pprgGlobal->getindataallpage() || pprgGlobal->getindataallproject()){	// 00.10.2 K.Konomi 値変化時のマクロエラー中にはやめる(再入防止)
		return -1;
	}
	if(pppdPage){	// 00.10.2 K.Konomi 複数の部品がON状態の時は止める(2点押し防止)
		if(StartInputModeSub(pprgGlobal,pppdPage,0,pprwGlobal) > 1){
			return -1;
		}
	}
	/* 00.12.20 add by Nakata:ﾊﾟｽﾜｰﾄﾞ/日付は入力可能とする */
	if ( wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus != WINDISP_ON ) {
		// 00.11.13 K.Konomi 他のWindowで入力中は入力禁止
		if ( IPSSisInputingOtherWin( pHandle ) ){
			/* ウィンドウが開く時の同時押しによるON残りを防止する 2002.10.14 */
			((PANEL_USER_DLL*)pHandle)->getpdData()->nSelected=0;
			((PANEL_USER_DLL*)pHandle)->getpdData()->cDownUp  =0;
			return -1;
		}
	}
#else
	// 00.11.13 K.Konomi 他のWindowで入力中は入力禁止
	if ( IPSSisInputingOtherWin( pHandle ) ){
		return 1;
	}
#endif
	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INPUT,1, nPC);	// 入力開始
	//カーソルモード選択不可
	EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE,MF_GRAYED);

	pprwGlobal->setinput(0, 0);
	PNLSetInputMode(pprwGlobal);

	// todo 1. フォーカスをセットする際にはファンクションキーをOFFする
	PNLFunctionKeyClearEvent( pprwGlobal->getrunglobal() );

	pprwGlobal->setstringinput(nType);					// タイプ
	pprwGlobal->setmaxinput((WORD)(nMax & 0xffff));		// 最大文字数
	pprwGlobal->setdecsize((WORD)(nMax >> 16));			// 小数点以下桁数
	pprwGlobal->setnum16((nSubType & 1) ? 1 : 0);		// HEX or DEC
	pprwGlobal->setsigned((nSubType & 2) ? 1 : 0);		// signed or unsigned
	pprwGlobal->setfloat((nSubType & 4)? 1 : 0);			// float or not
	if(nType == 1){		// 2000.2.15 文字入力時
		pprwGlobal->setinpunicode((nSubType & 1) ? 1 : 0);	// multi byte or not
		pprwGlobal->setinpunicodetype((nSubType & 32) ? 1 : 0);	// UTF16 or UTF8
	} else {
		pprwGlobal->setinpunicode(1);		// multi byte or not
		pprwGlobal->setinpunicodetype(0);	// UTF16
	}
	if(nSubType & 8){		// OCT
		pprwGlobal->setnum16(2);
		pprwGlobal->setsigned(0);
	}
	if(nSubType & 16){		// BIN
		pprwGlobal->setnum16(3);
		pprwGlobal->setsigned(0);
	}
	pprwGlobal->setframepointer(((PANEL_USER_DLL*)pHandle)->getpFrame());//	カーソルフォーカスオフセット
	if ( ((PANEL_USER_DLL*)pHandle)->getpFrame() != NULL ){
		pprwGlobal->setframe(((PANEL_USER_DLL*)pHandle)->getpFrame());//	カーソルフォーカスオフセット
	}
	pprwGlobal->settable(((PANEL_USER_DLL*)pHandle)->getpdTable());		//	カーソルフォーカス親表
	pprwGlobal->setcell(((PANEL_USER_DLL*)pHandle)->getcellX(),
						((PANEL_USER_DLL*)pHandle)->getcellY());	//	カーソルフォーカス表位置
	if(pppdPage){	// 元の入力をオフ
		for(i=0;pppdPage[i];i++){
			if(pppdPage[i]->nInput){
				pppdPage[i]->nInput = 0;
				break;
			}
		}
	}
	pprwGlobal->setcursor(((PANEL_USER_DLL*)pHandle)->getpdData());
	pprwGlobal->setcursorframe(pprwGlobal->getclipframe());
	pprgGlobal->setduringnewinput(0);				// 2000.2.22
	((PANEL_USER_DLL*)pHandle)->getpdData()->nInput = 1;	// input start

	TRACE0(("IPSSStartInputMode nInputMode=%d,nCursorMode=%d\n",
			((PANEL_USER_DLL*)pHandle)->getpdData()->nInputMode,
			((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getcursormode()));

	if(((PANEL_USER_DLL*)pHandle)->getpdData()->nInputMode == 1)	/* いつも直接入力 */
		return 1;

	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getcursormode();
}


/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(S) */
// 機能		:	入力モードを取得
//
// 返り値	:	 無し
//
// 機能説明	:	テンポラリ入力かどうか確認するためフラグ取得する手段を用意した
//
int WINAPI IPSSGetInputMode(
						    void *pHandle)  // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	return ((PANEL_USER_DLL*)pHandle)->getpdData()->nInputMode;
}


/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(E) */
// 機能		:	文字・数値入力終了
//
// 返り値	:	 無し
//
// 機能説明	:	文字・数字入力を終了
//
void WINAPI IPSSEndInputMode(
						    void *pHandle)  // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	((PANEL_USER_DLL*)pHandle)->getpdData()->nInput = 0;	// input end
	((PANEL_USER_DLL*)pHandle)->getpdData()->nCursor = 0;	// input end
}


// 機能		:	文字・数字入力中か？
//
// 返り値	:	 1:YES
//				 0:NO
//
// 機能説明	:	文字・数字入力中か確認します。
//
int WINAPI IPSSIsInputMode(
					void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

#ifdef _LINUX /* 入力系部品のチェタリ対策カウンタ補正 2000.05.18 */
	if (((PANEL_USER_DLL*)pHandle)->getpdData()->nInput){
		((PANEL_USER_DLL*)pHandle)->getpdData()->cDownUp = 0;
	}
#endif

#ifdef _LINUX
	/* 2001.08.02 テンポラリ入力画面を使用するなら */
	if(((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getnumnewinput()){
#else
	if(((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getduringnewinput()){
#endif
		if(((PANEL_USER_DLL*)pHandle)->getpdData()->nInput | ((PANEL_USER_DLL*)pHandle)->getpdData()->nCursor)
			return 2;		// 拡張テンキー入力中
	}
	return ((PANEL_USER_DLL*)pHandle)->getpdData()->nInput | ((PANEL_USER_DLL*)pHandle)->getpdData()->nCursor;
}


// 機能		:	入力された文字列の取り出し
//
// 返り値	:	 無し
//
// 機能説明	:	今までに入力された文字列を返す
//
void WINAPI IPSSGetInputData(
 						    void *pHandle,  // 部品ハンドル
							TCHAR *szBuf,
							WORD *wCursorPos)
{
	ASSERT(pHandle != NULL);
	ASSERT(szBuf != NULL);
	ASSERT(wCursorPos != NULL);

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	pprwGlobal->getinput(szBuf);
	*wCursorPos = pprwGlobal->getcursorpos();
}


// 機能		:	指定の入力モードにして部品を描きかえる
//
// 返り値	:	 無し
//
// 機能説明	:	指定した入力モードにして部品を描きかえる
//
void WINAPI IPSSDrawInputArea(
							  void *pHandle, // 部品ハンドル
							  short nType)	 // 0:OFF 1:ON（入力開始）
{
	int nStopPeekMessage;

	ASSERT(pHandle != NULL);

	nStopPeekMessage = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getstoppeekmessage();
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setstoppeekmessage(1);
	PNLDrawSetCursor(((PANEL_USER_DLL*)pHandle)->getprwGlobal(),
					((PANEL_USER_DLL*)pHandle)->getwnd(),
					((PANEL_USER_DLL*)pHandle)->getpdData(),nType);
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setstoppeekmessage(nStopPeekMessage);
}


// 機能		:	現ウィンドウ中での入力中表示を通常表示に描き返る
//
// 返り値	:	 無し
//
// 機能説明	:	数値・文字入力にパスワード確認後、別部品で既に入力中なら、その入力中を解除して表示更新する
//
void WINAPI IPSSDrawNotInputArea(void* pHandle){
	PPANEL_RUN_GLOBAL	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_DATA *		pppdPage   = ((PANEL_USER_DLL*)pHandle)->getpppdPage();
	if(pppdPage){	// 元の入力をオフ
		for(int i=0;pppdPage[i];i++){
			if(pppdPage[i]->nInput){
				pppdPage[i]->nInput = 0;
				pppdPage[i]->nCursor = 0;
				pppdPage[i]->nChanged = 1;
				PNLDispAllProj(pprgGlobal->getframewindow(), pprgGlobal, DRAW_ALL);
				break;
			}
		}
	}
}


// 機能		:	イベント時のマウス座標取り出し
//
// 返り値	:	 無し
//
// 機能説明	:	クリックされた座標を取り出します
//
void WINAPI IPSSGetMousePosition(
						void *pHandle,// 部品ハンドル
						WORD *wX,// X座標
						WORD *wY) // Y座標
{
	ASSERT(pHandle != NULL);

	*wX = ((PANEL_USER_DLL*)pHandle)->getx();
	*wY = ((PANEL_USER_DLL*)pHandle)->gety();
}
// 機能		:	ユーザ作成の書込み確認メッセージの表示
//
// 返り値	:	 1:OK
//				 0:CANCEL
//				-1:ｴﾗｰ終了
//
// 機能説明	:	指定したIDの書込み確認メッセージの表示する。
//
int WINAPI IPSSMsbConfirmID(
					    void *pHandle,  // 部品ハンドル
						short nID ) // ﾒｯｾｰｼﾞID
{
	int iRet;
	PANEL_MESSAGE_TABLE pmtData;
	short i,j;

#ifdef _LINUX
	CHAR szPath[1025];
#else /* _LINUX */
	_TCHAR szPath[1025];
#endif /* _LINUX */
	FILE *fp;
	_TCHAR szTitleBuffer[(MAX_TITLE_LEN+1)*2];
	_TCHAR szMessageBuffer[(MAX_MESSAGE_LEN+1)*2];
	PANEL_MESSAGE pmHeader;
	WORD wLangNo,wData;
	_TCHAR szBuf[(STRING_MAX+1)*2];
	char *p;

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	/* V40DB_5396 ﾒｯｾｰｼﾞNoが正しく無い場合はOKとして扱う 2003.04.09 */
	if( nID <= 0 ){
		return( 1 );
	}

#ifdef _LINUX
	sprintf( szPath, "%s",FromPathCheck("message.ipm", 0) );
	fp = fopen(szPath,"rb");
#else /* _LINUX */
	_stprintf(szPath, TEXT("%s\\message.ipm"),pprgGlobal->getprojectdatapath());
#ifdef _WIN32_WCE
	fp = wfopen(szPath,TEXT("rb"));
#else
	fp = _tfopen(szPath,TEXT("rb"));
#endif
#endif /* _LINUX */
	if( fp == NULL )
		return NULL;

#ifdef SH_4
	get_PANEL_MESSAGE( (void *)&pmHeader, fp );
#else
	fread( &pmHeader, sizeof(PANEL_MESSAGE),1,fp);
#endif
#ifdef CPU_BIGEND
	chg_PANEL_MESSAGE( (void *)&pmHeader );
#endif /* CPU_BIGEND */
	if(pmHeader.wVersion == 0x300){
		for(i = 0;i < nID;i++){
			memset(&pmtData,0,sizeof(pmtData));
			fread( &wData, sizeof(WORD),1,fp);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&wData );
#endif /* CPU_BIGEND */
			if(wData == 0xffff){
				continue;		// no data
			}
#ifdef SH_4
			get_PANEL_MESSAGE_TABLE( (void *)&pmtData, fp );
			p = (char *)&pmtData;
			memcpy(p,&wData,sizeof(WORD));
#else
			p = (char *)&pmtData;
			memcpy(p,&wData,sizeof(WORD));
			fread( p+sizeof(WORD), sizeof(PANEL_MESSAGE_TABLE)-sizeof(WORD),1,fp);
#endif
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&pmtData.wMessageID );
			pmtData.nLang = pmtData.xxx;
			for( j=0 ; j<MAX_LANGUAGE ; j++ ){
				IPSSChgEndian16( (short *)&pmtData.pCaption[j].wTitleLen );
				IPSSChgEndian16( (short *)&pmtData.pCaption[j].wMessageLen );
			}
#endif /* CPU_BIGEND */
			for( j = 0; j < pmHeader.lang; j++ ){
				if( pmtData.pCaption[j].wTitleLen != 0 ){
					fread( szTitleBuffer, (pmtData.pCaption[j].wTitleLen + 1) * sizeof(WCHAR),1,fp);
#ifdef CPU_BIGEND
					for( short k=0 ; k<pmtData.pCaption[j].wTitleLen ; k++ ){
						IPSSChgEndian16( (short *)&szTitleBuffer[k] );
					}
#endif /* CPU_BIGEND */
				} else {
					szTitleBuffer[0]=0;
				}
				if(i == nID-1){
					pmtData.pCaption[j].pszTitle = (_TCHAR*)malloc((pmtData.pCaption[j].wTitleLen + 1) * sizeof(WCHAR));
					memset( pmtData.pCaption[j].pszTitle, 0, (pmtData.pCaption[j].wTitleLen + 1) * sizeof(WCHAR) );
					_tcscpy(pmtData.pCaption[j].pszTitle, szTitleBuffer);
				}
				if( pmtData.pCaption[j].wMessageLen != 0 ){
					fread( szMessageBuffer, (pmtData.pCaption[j].wMessageLen + 1) * sizeof(WCHAR),1,fp);
#ifdef CPU_BIGEND
					for( short k=0 ; k<pmtData.pCaption[j].wMessageLen ; k++ ){
						IPSSChgEndian16( (short *)&szMessageBuffer[k] );
					}
#endif /* CPU_BIGEND */
				} else {
					szMessageBuffer[0]=0;
				}
				if(i == nID-1){
					pmtData.pCaption[j].pszMessage = (_TCHAR*)malloc((pmtData.pCaption[j].wMessageLen + 1) * sizeof(WCHAR));
					memset( pmtData.pCaption[j].pszMessage, 0, (pmtData.pCaption[j].wMessageLen + 1) * sizeof(WCHAR) );
					_tcscpy(pmtData.pCaption[j].pszMessage, szMessageBuffer);
				}
			}
			if(i == nID-1){
				for(j=pmHeader.lang;j<MAX_LANGUAGE;j++){
					pmtData.pCaption[j].pszTitle = NULL;
					pmtData.pCaption[j].pszMessage = NULL;
				}
				break;
			}
		}
	} else {
#ifdef SH_4
{
		char	*pData_dmy;
		pData_dmy = (char *)malloc(SZ_PANEL_MESSAGE);
		if ( pData_dmy == NULL ) return( -1 );
		fseek( fp, (nID - 1) * (SZ_PANEL_MESSAGE_TABLE + (sizeof(WCHAR)*( MAX_MESSAGE_LEN + 1 + MAX_TITLE_LEN + 1 ))* MAX_LANGUAGE ), SEEK_CUR );
		IPSSfread(pData_dmy, SZ_PANEL_MESSAGE_TABLE, 1, fp);
		cpy_PANEL_MESSAGE_TABLE( (void *)&pmtData, (void *)pData_dmy );
		free( pData_dmy );
}
#else
		fseek( fp, (nID - 1) * (sizeof(PANEL_MESSAGE_TABLE) + (sizeof(WCHAR)*( MAX_MESSAGE_LEN + 1 + MAX_TITLE_LEN + 1 ))* MAX_LANGUAGE ), SEEK_CUR );
		fread( &pmtData, sizeof(PANEL_MESSAGE_TABLE),1,fp);
#endif
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&pmtData.wMessageID );
		pmtData.nLang = pmtData.xxx;
		for( j=0 ; j<MAX_LANGUAGE ; j++ ){
			IPSSChgEndian16( (short *)&pmtData.pCaption[j].wTitleLen );
			IPSSChgEndian16( (short *)&pmtData.pCaption[j].wMessageLen );
		}
#endif /* CPU_BIGEND */
		for( j = 0; j < 16; j++ ){
			pmtData.pCaption[j].pszTitle = (_TCHAR*)malloc((pmtData.pCaption[j].wTitleLen + 1) * sizeof(WCHAR));
			memset( pmtData.pCaption[j].pszTitle, 0, (pmtData.pCaption[j].wTitleLen + 1) * sizeof(WCHAR) );
			if( pmtData.pCaption[j].wTitleLen != 0 ){
				fread( szTitleBuffer, (MAX_TITLE_LEN + 1) * sizeof(WCHAR),1,fp);
				_tcscpy(pmtData.pCaption[j].pszTitle, szTitleBuffer);
			}
			else if( pmtData.pCaption[j].wTitleLen == 0 ){
				// 2000.2.7 Bug fix
				fread( szMessageBuffer, (MAX_TITLE_LEN + 1) * sizeof(WCHAR),1,fp);
			}
			pmtData.pCaption[j].pszMessage = (_TCHAR*)malloc((pmtData.pCaption[j].wMessageLen + 1) * sizeof(WCHAR));
			memset( pmtData.pCaption[j].pszMessage, 0, (pmtData.pCaption[j].wMessageLen + 1) * sizeof(WCHAR) );
			if( pmtData.pCaption[j].wMessageLen != 0 ){
				fread( szMessageBuffer, (MAX_MESSAGE_LEN + 1) * sizeof(WCHAR),1,fp);
				_tcscpy(pmtData.pCaption[j].pszMessage,  szMessageBuffer);
			}
			else if( pmtData.pCaption[j].wMessageLen == 0 ){
				// 2000.2.7 Bug fix
				fread( szMessageBuffer, (MAX_MESSAGE_LEN + 1) * sizeof(WCHAR),1,fp);
			}
#ifdef CPU_BIGEND
			for( short k=0 ; k<pmtData.pCaption[j].wTitleLen ; k++ ){
				IPSSChgEndian16( (short *)&pmtData.pCaption[j].pszTitle[k] );
			}
			for( short k=0 ; k<pmtData.pCaption[j].wMessageLen ; k++ ){
				IPSSChgEndian16( (short *)&pmtData.pCaption[j].pszMessage[k] );
			}
#endif /* CPU_BIGEND */
		}
	}

	fclose(fp);

	wLangNo = IPSSGetCurrentLanguage( pHandle );

	if(pmtData.pCaption[wLangNo].pszMessage == NULL || pmtData.pCaption[wLangNo].pszTitle==NULL){
#ifdef _LINUX
		TCHAR	szTit[16] = { '\0' };
		TCHAR	szMes[16] = { '\0' };
		iRet = IPSSMsbConfirmYesNo((PANEL_USER_DLL*)pHandle,szTit,szMes,pmtData.bIcon,pmtData.bDfltButton ,0);
#else /*LINUX*/
		iRet = IPSSMsbConfirmYesNo((PANEL_USER_DLL*)pHandle,_T(""),_T(""),pmtData.bIcon,pmtData.bDfltButton ,0);
#endif /*LINUX*/
	} else {
		iRet = IPSSMsbConfirmYesNo((PANEL_USER_DLL*)pHandle,pmtData.pCaption[wLangNo].pszMessage,pmtData.pCaption[wLangNo].pszTitle,pmtData.bIcon,pmtData.bDfltButton ,0);
	}
	for( j = 0; j < MAX_LANGUAGE; j++ ){
		if(pmtData.pCaption[j].pszTitle) free(pmtData.pCaption[j].pszTitle);
		if(pmtData.pCaption[j].pszMessage) free(pmtData.pCaption[j].pszMessage);
	}

	if( iRet == IDYES || iRet == IDOK )
		return 1;
	else if(  iRet == IDCANCEL )
		return 0;
	else if( iRet == 0 )
		return -1;
	else
		return 0;
}


/**
 * ポップアップメニューの表示を行う関数です。\n
 * メニューの登録から表示・終了までの一連の処理を行う。 \n
 * @param void *pHandle  \n
 *         I: 部品ハンドル \n
 * @param int nMenuCnt \n
 *         I: メニュの行数 \n
 * @param int nDirection  \n
 *         I: 方向 0:上 1:下 \n
 * @param LPCTSTR *szItem  \n
 *         I: メニューｰデータの配列のポインタ \n
 * @param RECT *pBounds  \n
 *         I: 表示矩形領域 \n
 * @param RECT *pFrame \n
 *         I: フレーム矩形領域 \n
* @param int nExtFunc \n
*         I: 拡張機能フラグ(NS本体のみ使用)「2004-06-01：データログの読み出しのポップアップ高速化時追加」
* @param void *pExtFunc \n
*         I: 拡張機能用ポインタ(NS本体のみ使用)「2004-06-01：データログの読み出しのポップアップ高速化時追加」
 *
 * @return int >=0 選択された行番号／< 0  canceled \n
 *
 * @see \n
 * @note Ver5.0より、メニュー設定情報をセットする関数を呼び出す。 \n
 *
 */
int WINAPI IPSSPopUpMenu(
				    void *pHandle,  // 部品ハンドル
					int nMenuCnt,	// メニュの行数
					int nDirection,		// 方向 0:上 1:下
					LPCTSTR *szItem,	// メニューｰデータ
					RECT *pBounds, // 表示領域
					RECT *pFrame, // フレーム矩形
					int nExtFunc,		// 拡張機能フラグ
					void *pExtFunc)		// 拡張機能用ポインタ
{
	HMENU hMenu = (HMENU)NULL;
	HWND hWnd = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd();
	int i;
	int iRet = 0;
	POINT ptc;
	rect rBounds,rectFrame,rectR;
	rect rClip;

	ASSERT(pBounds != NULL);
	ASSERT(pFrame != NULL);

	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);

	//	座標をクライアント座標からスクリーン座標へ変換
	ptc.x = rectR.Xmin;
	ptc.y = (nDirection)? rectR.Ymax:rectR.Ymin;
	ClientToScreen(hWnd, &ptc);

#ifdef _LINUX
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↓ */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if(pprgGlobal->getmessageboxopend()){
		return -1;
	}
/* APT01-173 MessageBox表示中はSystemDialogを開かない 2001.10.23 T.Shimizu↑ */

	PPANEL_RUN_WINDOW pprwGlobal =  ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
#endif
	/* 下にそっくりな処理！？ */
	//	ポップアップメニュー作成
	hMenu = CreatePopupMenu();

	if ( hMenu == (HMENU)NULL )
		return(-1);
	// 2003.06.17 NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善
	short nPopMenuColor=0,nPopMenuSize=0x8101,nPopMenuBack=7,nPopupMenuSeparate=0;
	if ( IPSSGetVersionInfo(pHandle) >= 0x500 ) {
		// ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ用表示設定をｾｯﾄする(OEM領域から取得した値をｾｯﾄする)
		memcpy( &nPopMenuColor, &pprgGlobal->getprojectdata()->cOemPara[3024], sizeof(nPopMenuColor) );
		memcpy( &nPopMenuSize, &pprgGlobal->getprojectdata()->cOemPara[3026], sizeof(nPopMenuSize) );
		memcpy( &nPopMenuBack, &pprgGlobal->getprojectdata()->cOemPara[3028], sizeof(nPopMenuBack) );
		memcpy( &nPopupMenuSeparate, &pprgGlobal->getprojectdata()->cOemPara[3030], sizeof(nPopupMenuSeparate) );
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&nPopMenuColor );
		IPSSChgEndian16( (short *)&nPopMenuSize );
		IPSSChgEndian16( (short *)&nPopMenuBack );
		IPSSChgEndian16( (short *)&nPopupMenuSeparate );
#endif /* CPU_BIGEND */
	}
	SetPopupMenuStatus(hMenu, nPopMenuColor, nPopMenuSize, nPopMenuBack, nPopupMenuSeparate );

// 2004-06-01	データログの読み出しのポップアップ高速化
	InitPopupMenu(nExtFunc, pExtFunc);
	//	メニュー項目登録
	for ( i = 0 ; i < nMenuCnt ; i++ )
	{
		AppendMenu(hMenu, MFT_STRING, 41000 + i, szItem[i]);
	}

	///ﾌﾚｰﾑ外の部品でもﾌﾚｰﾑのｸﾘｯﾌﾟをかける場合があるので,ﾌﾚｰﾑのｸﾘｯﾌﾟをはずしておく
	if( pprwGlobal->getclipframe() != NULL ){
		memcpy(&rClip,pprwGlobal->getclipframe(),sizeof(rect));
	}

	//	メニュー表示
	if(nDirection){		// 下方向
		iRet = TrackPopupMenu(hMenu, IPS_POPUPMENU_BASE_PROPERTY | TPM_TOPALIGN,
						ptc.x, ptc.y, 0, hWnd, NULL);
	} else {			// 上方向
		iRet = TrackPopupMenu(hMenu, IPS_POPUPMENU_BASE_PROPERTY | TPM_BOTTOMALIGN ,
						ptc.x, ptc.y, 0, hWnd, NULL);
	}

	if( pprwGlobal->getclipframe() != NULL ){
		memcpy(pprwGlobal->getclipframe(),&rClip,sizeof(rect));
	}

	if ( iRet == 0 )
	{
		//	未選択
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-10);
	}
	else if ( iRet == -1 )
	{
		//	エラー
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-3);
	}

	iRet = iRet - 41000;

	//	メニューの破棄
	DestroyMenu(hMenu);

	return(iRet);
}


/**
 *  HMLアイコン（チェック付きリスト）ポップアップメニューの表示を行う関数です。\n
 * アラーム履歴選択中表示専用関数 \n
 * @param void *pHandle  \n
 *         I: 部品ハンドル \n
 * @param int nMenuCnt \n
 *         I: メニュの行数 \n
 * @param int nDirection  \n
 *         I: 方向 0:上 1:下 \n
 * @param LPCTSTR *szItem  \n
 *         I: メニューｰデータの配列のポインタ \n
 * @param RECT *pBounds  \n
 *         I: 表示矩形領域 \n
 * @param RECT *pFrame \n
 *         I: フレーム矩形領域 \n
 * @param int nFlags[] \n
 *         I: HMLアイコン付きかどうかのフラグの配列（0:なし／1:付き） \n
 *
 * @return int >=0 選択された行番号／< 0  canceled \n
 *
 * @see \n
 * @note Ver5.0より、メニュー設定情報をセットする関数を呼び出す。 \n
 *
 */
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
/* アラーム履歴選択中表示のため追加 ソースはIPSSPopUpMenu()流用 */

// 機能		:	ﾎﾟｯﾌﾟｱｯﾌﾟメニューの表示 選択中表示対応
//
// 返り値	:	 >=0 選択された行番号
//				< 0  canceled
//
// 機能説明	:	ﾎﾟｯﾌﾟｱｯﾌﾟメニューの表示 選択中表示対応
//
int WINAPI IPSSPopUpMenuSel(
				    void *pHandle,  // 部品ハンドル
					int nMenuCnt,	// メニュの行数
					int nDirection,		// 方向 0:上 1:下
					LPCTSTR *szItem,	// メニューｰデータ
					RECT *pBounds, // 表示領域
					RECT *pFrame, // フレーム矩形
					int nFlags[])
{
	HMENU hMenu = (HMENU)NULL;
	HWND hWnd = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getwnd();
	int i;
	int iRet = 0;
	POINT ptc;
	rect rBounds,rectFrame,rectR;

	PNLRect2GenRect( pBounds, &rBounds );
	PNLRect2GenRect( pFrame, &rectFrame );
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);

	//	座標をクライアント座標からスクリーン座標へ変換
	ptc.x = rectR.Xmin;
	ptc.y = (nDirection)? rectR.Ymax:rectR.Ymin;
	ClientToScreen(hWnd, &ptc);

#ifdef _LINUX
	PPANEL_RUN_WINDOW pprwGlobal =  ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
#endif
	/* 下にそっくりな処理！？ */
	//	ポップアップメニュー作成
	hMenu = CreatePopupMenu();
	if ( hMenu == (HMENU)NULL )
		return(-1);

	// 2003.06.17 NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	short nPopMenuColor=0,nPopMenuSize=0x8101,nPopMenuBack=7,nPopupMenuSeparate=0;
	if ( IPSSGetVersionInfo(pHandle) >= 0x500 ) {
		// ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ用表示設定をｾｯﾄする(OEM領域から取得した値をｾｯﾄする)
		memcpy( &nPopMenuColor, &pprgGlobal->getprojectdata()->cOemPara[3024], sizeof(nPopMenuColor) );
		memcpy( &nPopMenuSize, &pprgGlobal->getprojectdata()->cOemPara[3026], sizeof(nPopMenuSize) );
		memcpy( &nPopMenuBack, &pprgGlobal->getprojectdata()->cOemPara[3028], sizeof(nPopMenuBack) );
		memcpy( &nPopupMenuSeparate, &pprgGlobal->getprojectdata()->cOemPara[3030], sizeof(nPopupMenuSeparate) );
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&nPopMenuColor );
		IPSSChgEndian16( (short *)&nPopMenuSize );
		IPSSChgEndian16( (short *)&nPopMenuBack );
		IPSSChgEndian16( (short *)&nPopupMenuSeparate );
#endif /* CPU_BIGEND */
	}
	SetPopupMenuStatus(hMenu, nPopMenuColor, nPopMenuSize, nPopMenuBack, nPopupMenuSeparate );

	//	メニュー項目登録
	for ( i = 0 ; i < nMenuCnt ; i++ )
	{
		if(nFlags[i])
			AppendMenu(hMenu, MFT_STRING | MF_CHECKED, 41000 + i, szItem[i]);
		else
			AppendMenu(hMenu, MFT_STRING, 41000 + i, szItem[i]);
	}

	//	メニュー表示
	if(nDirection){		// 下方向
		iRet = TrackPopupMenu(hMenu, IPS_POPUPMENU_BASE_PROPERTY | TPM_TOPALIGN,
						ptc.x, ptc.y, 0, hWnd, NULL);
	} else {			// 上方向
		iRet = TrackPopupMenu(hMenu, IPS_POPUPMENU_BASE_PROPERTY | TPM_BOTTOMALIGN,
						ptc.x, ptc.y, 0, hWnd, NULL);
	}
	if ( iRet == 0 )
	{
		//	未選択
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-10);
	}
	else if ( iRet == -1 )
	{
		//	エラー
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-3);
	}

	iRet = iRet - 41000;

	//	メニューの破棄
	DestroyMenu(hMenu);

	return(iRet);
}
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/

// 機能		:	ユーザ部品ＤＬＬの呼び出し
//
// 返り値	:	ユーザ部品から返される返り値
//
// 機能説明	:	ユーザ部品ＤＬＬの呼び出し
//
int WINAPI IPSSCallUserDllFunc(
			 				    void *pHandle,  // 部品ハンドル
								short nCommand,	// type
								TCHAR *pszDll,	// DLL name
								WORD wDrawType)	// draw type
{
	int nRet=0;

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_WINDOW pprwGlobal = pudData->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	point ptMouse;
	int nType;

	ASSERT(pHandle != NULL);

	ptMouse.X = pudData->getx();
	ptMouse.Y = pudData->gety();
	switch(nCommand){
	case IPPI_DLL_INIT:					// ユーザＤＬＬの初期化関数呼び出し
 		nRet = PNLUserPartsInit(pprwGlobal, pudData->getpdData(),
 				pszDll, pudData->getpFrame(), pudData->getpdTable(),
 				pudData->getcellX(), pudData->getcellY(),pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_QUIT:					// ユーザＤＬＬの終了関数呼び出し
		nRet = PNLUserPartsQuit(pprwGlobal, pudData->getpdData(),
				(char *)pszDll, pudData->getpFrame(), pudData->getpdTable(),
				pudData->getcellX(), pudData->getcellY(),pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_ON_EVENT:				// ユーザＤＬＬのMOUSE ON関数呼び出し
	case IPPI_DLL_KEY_EVENT:			// ユーザＤＬＬのHOT KEY関数呼び出し
		nType = (nCommand==IPPI_DLL_ON_EVENT)? MOUSE_ON_EVENT:KEY_ON_EVENT;
		nRet = PNLDispUserOnEvent(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), nType, &ptMouse,
				0, pudData->getpFrame(),pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_OFF_EVENT:			// ユーザＤＬＬのMOUSE OFF関数呼び出し
		nRet = PNLDispUserOffEvent(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), MOUSE_OFF_EVENT, &ptMouse,
				0, pudData->getpFrame(),pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_REFRESH:				// ユーザＤＬＬのRefresh関数呼び出し
		PNLGetAgs( pprwGlobal );
		nRet = PNLDispUserReflesh(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pprwGlobal->getgsGlobal(), wDrawType,
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_CONFIRM:				// ユーザＤＬＬの確認メッセージ関数呼び出し
		nRet = PNLDispUserConfirm(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_FLICKER_ON:			// ユーザＤＬＬのFlicker On関数呼び出し
	case IPPI_DLL_FLICKER_OFF:			// ユーザＤＬＬのFlicker Off関数呼び出し
		PNLGetAgs( pprwGlobal );
		nType = (nCommand == IPPI_DLL_FLICKER_ON)? 1:0;
		nRet = PNLUserPartsFlickerOnOff(pprwGlobal,pudData->getpdData(),
			(char *)pszDll, pudData->getpFrame(), pudData->getpdTable(),
			pudData->getcellX(), pudData->getcellY(), nType, pprwGlobal->getgsGlobal(),
			pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_LISTBAR:
		PNLGetAgs( pprwGlobal );
		nRet = PNLDispUserListBar( pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pudData->getrow() ,pudData->getoldrow() , pprwGlobal->getgsGlobal(), wDrawType,
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_SETDATA:
		nRet = PNLDispUserSetData( pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pudData->getmessageType(),pudData->getlParam());
		break;
	case IPPI_DLL_ENTRY:
		nRet = PNLDispUserEntry( pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(), pudData );
		break;
	case IPPI_DLL_DEFAULT:
		nRet = PNLDispUserDefault( pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(), pudData );
		break;
	case IPPI_DLL_REFRESHBACK:
		nRet = PNLDispUserRefleshBack(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)pszDll, pudData->getpdData(), pudData->getpFrame(),
				pudData->getpdTable(), pudData->getcellX(), pudData->getcellY(),
				pprwGlobal->getgsGlobal(), wDrawType,
				pudData->getmessageType(),pudData->getlParam());
		break;
	}
	return nRet;
}


/**
 * 指定されたマクロを実行する関数です。 \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param void *pMacro \n
 *         I: マクロデータ \n
 * @param short nPage \n
 *         I: 画面番号（-1、0：指定なし／1～：画面ロード時、アンロード時） \n
 * @param short nID \n
 *         I: 未使用（-1､0） \n
 * @param short nEventNo \n
 *         I: イベント実行番号 \n
 *             0:Project load 1:Project unload 2:Project cyclic 3:Project time event \n
 *            10:Page load 11:Page unload 12:Page cyclic \n
 *            20:HMI parts ON 21:HMI parts OFF \n
 * @param void *inpData \n
 *         I: 数値書込み前データのバッファポインタ \n
 *
 * @return BOOL  TRUE:正常／FALSE:異常
 *
 * @see 各マクロ実行箇所
 * @todo 1. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
 *
 */
int WINAPI IPSSCallMacroProgram(void *pHandle,  // 部品ハンドル
								void *pMacro,	// Macro data
								short nPage,	// Page no.
								short nID,		// ID no.
								short nEventNo,	// 0:Project load 1:Project unload 2:Project cyclic 3:Project time event
												// 10:Page load 11:Page unload 12:Page cyclic
												// 20:HMI parts ON 21:HMI parts OFF
								void *inpData)	// 数値書込み前データ
{
	int nRet=0;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	PIPSS_MACRO pMac = (PIPSS_MACRO)pMacro;
	short nSheetNo=0;			// todo 2. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。

#ifdef _LINUX
// テストモードの場合は通信を行わない 2000.09.06
	if ( pprgGlobal->gettestmode() == 1 ){ return(nRet); }
#endif

	if(nEventNo == IPSS_MACRO_PROJECT_ALARMON){
		pMac = (PIPSS_MACRO)&pprgGlobal->getprojectdata()->dMacro.data[4][1];
	} else if(nEventNo == IPSS_MACRO_PROJECT_ALARMOFF){
		pMac = (PIPSS_MACRO)&pprgGlobal->getprojectdata()->dMacro.data[5][1];
	}
	if(pMac==NULL || pMac->ulByteSize==0 || pMac->pBuf==NULL) return 0;
	if(pprgGlobal->getmacrorun() == NULL) return 0;

	if(nEventNo == IPSS_MACRO_PROJECT_CYCLIC || nEventNo == IPSS_MACRO_PROJECT_TIMEEVENT ||
			nEventNo == IPSS_MACRO_PAGE_CYCLIC){
		long lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
		if(PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MACRO_CYCLIC, 0))
			return 0;		/* 定周期プログラムは停止 */
	}
	/* 2001.12.29 mod by S.Nakata : ランプ系の値変化時ﾏｸﾛ実行の場合、ﾏｸﾛｴﾗｰなのか判別つかないため(S)*/
	/* 2002.01.10 mod by S.Nakata : マクロ実行中ステータス追加し判断するように変更 */
	pprgGlobal->setpanelstatus(pprgGlobal->getpanelstatus() | MAC_RUN_FLAG);

	nRet = (pprgGlobal->getmacrorun())(pHandle,pMac->ulByteSize,pMac->pBuf,nEventNo,inpData);

	/* 2001.12.29 mod by S.Nakata : ランプ系の値変化時ﾏｸﾛ実行の場合、ﾏｸﾛｴﾗｰなのか判別つかないため(S)*/
	/* 2002.01.10 mod by S.Nakata : マクロ実行中ステータス追加し判断するように変更 */
	pprgGlobal->setpanelstatus(pprgGlobal->getpanelstatus() & ~(MAC_RUN_FLAG));

	if(nEventNo >= IPSS_MACRO_CLICK_ON){	/* 部品のｲﾍﾞﾝﾄ時はnPage,nIDをセット */
		if(pudData->getprwGlobal()){
			nPage = pudData->getprwGlobal()->getcrntpage();
			// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
			if( pudData->getpdData() && pudData->getpdData()->nMaster ) {
				nSheetNo = pudData->getpdData()->wSheetNo;
			}
		}
		if(pudData->getpdData()){
			nID = pudData->getpdData()->wID;
		}
	}
	// todo 2. [APT15-021]シート上の部品操作ログを区別させるため、シートNoをパラメータに追加。
	PNLAddDatalog(pprgGlobal,MACROEXEC_LOG_TYPE,nPage,nID,nEventNo,0,nSheetNo);

	return nRet;
}
/**
* Macro programのエラー処理を行う関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	int nErrorNo \n
*			I:エラー番号 \n
* @param	int nEventNo \n
*			I:イベント番号 \n
* @return	int 0:処理を続行／1: この後の処理は中止 \n
* @see		NONE \n
* @todo 1. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
* @todo 2. 2016.04.18 [APT15-021] 操作ログ機能改善対応（ログ処理にシートNoをパラメータに追加）
* @todo 3. 2016.10.08 [APT16-014]プロジェクトマクロでエラー発生するとフリーズする件。
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
int WINAPI IPSSMacroError(void *pHandle,  // 部品ハンドル
						  int nErrorNo,	  // Error no.
						  int nEventNo)	  // 0:Project load 1:Project unload 2:Project cyclic 3:Project time event
										  // 4:Alarm ON 5:Alarm OFF
										  // 10:Page load 11:Page unload 12:Page cyclic
										  // 20:HMI parts ON 21:HMI parts OFF
{
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報 2002.01.04
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	long lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
	long lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
	int nPage,nSheetNo,nId,rc;			// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
	WORD wNum;

	/* error flag on */
	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MACRO_ERR_FLAG,1, 0);
	/* error data set */
// 2004-04-27	$SWのBCD／バイナリ対応
	wNum = nErrorNo;
	PNLCnvSWBcdBin(pprgGlobal, TYPE_MACRO, CNVTYPE_BIN2BCD, &wNum);
	PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_NO,wNum, 0);  /* $23 */
// 2004-04-27	$SWのBCD／バイナリ対応
	wNum = nEventNo;
	PNLCnvSWBcdBin(pprgGlobal, TYPE_MACRO, CNVTYPE_BIN2BCD, &wNum);
	PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_EVENT,wNum, 0); /* $26 */
	nPage = -1;
	nSheetNo = 0;						// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
	nId = -1;
	if(pudData->getprwGlobal()){
// 2004-04-27	$SWのBCD／バイナリ対応
		wNum = pudData->getprwGlobal()->getcrntpage();
		PNLCnvSWBcdBin(pprgGlobal, TYPE_MACRO, CNVTYPE_BIN2BCD, &wNum);
		PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_PAGE, wNum, 0);
		nPage = pudData->getprwGlobal()->getcrntpage();
		// todo 2. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
		if( pudData->getpdData() && pudData->getpdData()->nMaster ) {
			nSheetNo = pudData->getpdData()->wSheetNo;
		} else {
			nPage = pudData->getprwGlobal()->getcrntpage();
		}
		if(pudData->getpdData()){
// 2004-04-27	$SWのBCD／バイナリ対応
			wNum = pudData->getpdData()->wID;
			PNLCnvSWBcdBin(pprgGlobal, TYPE_MACRO, CNVTYPE_BIN2BCD, &wNum);
			PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_ID, wNum, 0);
			nId = pudData->getpdData()->wID;
		} else {
			PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_ID,
				(WORD)0xffff, 0);
		}
	} else {
		PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_PAGE,
			(WORD)0xffff, 0);
		PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_MACRO_ERR_ID,
			(WORD)0xffff, 0);
	}
	// todo 2. [APT15-021]シート上の部品操作ログを区別させるため、シートNoをパラメータに追加。
	PNLAddDatalog(pprgGlobal,MACROERROR_LOG_TYPE,nPage,nId,nEventNo,nErrorNo,nSheetNo);

	if(!PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MACRO_ERR_ACTION, 0)){
		/* error dialog */
		_TCHAR szStr[STRING_MAX+1],szWk[STRING_MAX],szWk1[STRING_MAX],szWk2[STRING_MAX];
		BOOL bCyclic = FALSE;
		szStr[0] = 0;
		LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERROR0, szWk,sizeof(szWk)/sizeof(_TCHAR));
		_tcscat(szStr,szWk);
		if(nEventNo == IPSS_MACRO_PROJECT_CYCLIC || nEventNo == IPSS_MACRO_PROJECT_TIMEEVENT ||
			nEventNo == IPSS_MACRO_PAGE_CYCLIC){
			bCyclic = TRUE;
			LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERRORMSG1, szWk,sizeof(szWk)/sizeof(_TCHAR));
			_tcscat(szStr,szWk);
		}
#ifdef _LINUX
		WCHAR szBuf[STRING_MAX_CHAR];
		//===============================================================
		//[NSV3 Porting]:: carrriage return replaced with new line .
		//===============================================================
#ifndef _LINUX
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\n[",
					2, szBuf, sizeof(szBuf) );
#else
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\r[",		//NSV3 Porting: \r and \n are different in Linux
					2, szBuf, sizeof(szBuf) );
#endif
		// [SAKAUE_2000_10_05 NULL挿入位置を調整]
		szBuf[wcslen(szBuf)] = L'\0';
		_tcscat(szStr,szBuf);
		LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERROR1+nErrorNo-1, szWk,sizeof(szWk)/sizeof(_TCHAR));
		_tcscat(szStr,szWk);
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"]",
					1, szBuf, sizeof(szBuf) );
		// [SAKAUE_2000_10_05 NULL挿入位置を調整]
		szBuf[wcslen(szBuf)] = L'\0';
		_tcscat(szStr,szBuf);
#else /*  _LINUX */
		_tcscat(szStr,_T("\n["));
		LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERROR1+nErrorNo-1, szWk,sizeof(szWk)/sizeof(_TCHAR));
		_tcscat(szStr,szWk);
		_tcscat(szStr,_T("]"));
#endif /*  _LINUX */
		// todo 2. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
		if( pudData->getpdData() && pudData->getpdData()->nMaster ) {
			LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERRORMSG0, szWk,sizeof(szWk)/sizeof(_TCHAR));
		} else {
			LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERRORMSG, szWk,sizeof(szWk)/sizeof(_TCHAR));
		}
		if(nEventNo < 10){
			if(nEventNo >= 4){		// 00.10.20 K.Konomi for Alarm On/off macro
				LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERREVENT20+nEventNo-4, szWk2,sizeof(szWk2)/sizeof(_TCHAR));
			} else {
				LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERREVENT0+nEventNo, szWk2,sizeof(szWk2)/sizeof(_TCHAR));
			}
		} else if(nEventNo < 20){
			LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERREVENT4+nEventNo-10, szWk2,sizeof(szWk2)/sizeof(_TCHAR));
		} else {
			LoadString(pprgGlobal->getresourceinstance(), IDS_MACRO_ERREVENT7+nEventNo-20, szWk2,sizeof(szWk2)/sizeof(_TCHAR));
		}
#ifdef _LINUX
		CHAR szMC1[STRING_MAX+1],szMC2[STRING_MAX+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWk,
							-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWk2,
							-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
		// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
		if(pudData->getprwGlobal()){
			int nSheetPage=0;
			if( PNLIsSheetPage ( nSheetNo, &nSheetPage )==OPE_PAGE_SHEET) {
				_stprintf(szWk1,szMC1, nPage, nSheetPage, nId,szMC2);
			} else {
				_stprintf(szWk1,szMC1,nPage,nId,szMC2);
			}
		} else {
			_stprintf(szWk1,szMC1,nPage,nId,szMC2);
		}
#else /* _LINUX */
		// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
		if(pudData->getprwGlobal()){
			int nSheetPage=0;
			if( PNLIsSheetPage ( nSheetNo, &nSheetPage )==OPE_PAGE_SHEET) {
				_stprintf(szWk1,szWk, nPage,nSheetPage,nId,szWk2);
			} else {
				_stprintf(szWk1,szWk,nPage,nId,szWk2);
			}
		} else {
			_stprintf(szWk1,szWk,nPage,nId,szWk2);
		}
#endif /* _LINUX */
		_tcscat(szStr,szWk1);
		if(nEventNo == IPSS_MACRO_PAPGE_LOAD && pudData->getprwGlobal()){
			InvalidateRect(pudData->getprwGlobal()->getwnd(), NULL, TRUE);		// 元の画面をｸﾘｱするために必要
		}
		HWND hWnd;			// 00.7.28 Bugfix
		if(pudData->getprwGlobal() && pudData->getprwGlobal()->getwindowid() > 0){
			hWnd = pudData->getprwGlobal()->getwnd();		// from popup window
			pprgGlobal->setlockquit(1);
			pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
		} else {
			hWnd = pprgGlobal->getframewindow();
			pprgGlobal->setlockquit(1);				// 00.8.9 終了させないようにしておく
			pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
		}
		if(bCyclic){
#ifdef _LINUX		// 00.9.5 K.Konomi base window handleを親としてメッセージを表示する
			// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
			pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
			if ( pVideoInfo ){
				if( pVideoInfo->display == 1 ){
					video_through( 0 );
				}
			}

			pprgGlobal->setmessageboxopend(TRUE);		// 00.10.3 MsgBoxが開いているフラグON
			rc = MessageBox(pprgGlobal->getchildrunwindow(0)->getwnd(), szStr, pprgGlobal->getapplicationname(), MB_YESNO | MB_ICONSTOP);
			pprgGlobal->setmessageboxopend(FALSE);		// 00.10.3 MsgBoxが開いているフラグOFF
#else
			if(pprgGlobal->getexpandmessagebox() != 0){
				rc = PNLMessageBox(hWnd,pprgGlobal->getresourceinstance(),szStr,pprgGlobal->getapplicationname(),MB_YESNO | MB_ICONSTOP,pprgGlobal->getexpandmessagebox());
			} else {
				rc = MessageBox(hWnd, szStr, pprgGlobal->getapplicationname(), MB_YESNO | MB_ICONSTOP);
			}
#endif
			pprgGlobal->setlockquit(0);
			pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく END
#ifdef _LINUX		// 00.9.5 K.Konomi base window handleを親としてメッセージを表示する
			pprgGlobal->setmessageboxopend(TRUE);		// 00.10.3 MsgBoxが開いているフラグON
			rc = MessageBox(pprgGlobal->getchildrunwindow(0)->getwnd(), szStr,
							pprgGlobal->getapplicationname(), MB_YESNO | MB_ICONSTOP);
			pprgGlobal->setmessageboxopend(FALSE);		// 00.10.3 MsgBoxが開いているフラグOFF

			// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
			PNLReDispVideo( pprgGlobal );
#else
			rc = MessageBox(pprgGlobal->getframewindow(), szStr,
							pprgGlobal->getapplicationname(), MB_YESNO | MB_ICONSTOP);
#endif
			if(rc == IDYES){
				/* cyclic stop flag on */
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MACRO_CYCLIC,1, 0);
				return(1);
			} else {
				return(0);
			}
		} else {
#ifdef _LINUX		// 00.9.5 K.Konomi base window handleを親としてメッセージを表示する
			/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
			if( wincmn->getnInitMsgbox() == 1 ){
				wincmn->setnInitMsgbox(2);
			} else if( wincmn->getnInitMsgbox() == 2 ){
				return(IDCANCEL);
			}

/* 2001.11.10 add by S.Nakata (S) */
/* MSGBOX表示中は、フラグをクリアしてはいけない */
			if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
				/* 表示中 */
				return(IDCANCEL);
			}
/* 2001.11.10 add by S.Nakata (E) */
			/* 00.12.18 add by Shimizu : ﾏｸﾛでのMSGBOX表示最大数は、1個とする */
			if ( nMsgBoxCnt>0 ){
				return (0);	/* 2個目以降は、全てｷｬﾝｾﾙで返る */
			}
			nMsgBoxCnt = 1;

			// ビデオの一時停止処理追加 2002.01.04 T.Shimizu
			pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
			if ( pVideoInfo ){
				if( pVideoInfo->display == 1 ){
					video_through( 0 );
				}
			}

			pprgGlobal->setmessageboxopend(TRUE);		// 00.10.3 MsgBoxが開いているフラグON
			rc = MessageBox(pprgGlobal->getchildrunwindow(0)->getwnd(), szStr,pprgGlobal->getapplicationname(), MB_OK | MB_ICONSTOP);
			pprgGlobal->setmessageboxopend(FALSE);		// 00.10.3 MsgBoxが開いているフラグOFF

			// ビデオの一時停止処理追加(再表示) 2002.01.04 T.Shimizu
			PNLReDispVideo( pprgGlobal );
#else
			if(pprgGlobal->getexpandmessagebox() != 0){
				rc = PNLMessageBox(hWnd,pprgGlobal->getresourceinstance(),szStr,pprgGlobal->getapplicationname(),MB_OK | MB_ICONSTOP,pprgGlobal->getexpandmessagebox());
			} else {
				rc = MessageBox(hWnd, szStr,pprgGlobal->getapplicationname(), MB_OK | MB_ICONSTOP);
			}
#endif
			pprgGlobal->setlockquit(0);
			pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく END
#ifdef _LINUX /* 00.12.18 add by Shimizu : ﾏｸﾛｴﾗｰでのMSGBOX表示最大数は、1個とする */
			nMsgBoxCnt = 0;
#endif
			return(0);
		}
	} else {
		return 0;	/* 処理を続行 */
	}
}


// 機能		:	Alarm data の取り出し
//
// 返り値	:	Alarm data のポインタ
//
//
// 機能説明	:	Alarm data の先頭ポインタを返す
//
void* WINAPI IPSSGetAlarmData(void* pHandle)
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	return pprgGlobal->getalarmdata();
}


// 機能		:	アラーム文字列の取り出し
//
// 返り値	:	アラームの文字列
//
// 機能説明	:	指定したアラーム番号の文字列を取得します。
//
int WINAPI IPSSGetAlarmString(
							void *pHandle,	//	部品ハンドル
							WORD wID,		//	アラーム番号
							WORD wLang,		//	言語番号
							TCHAR *pszString)	// 文字列格納バッファ
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	if(pprgGlobal->isalarmmsg()){
		return pprgGlobal->alarmmsg(pHandle, wID, wLang, pszString);
	} else {
		return 0;
	}
}


// 機能		:	リストの選択バーの位置保存
//
// 返り値	:	なし
//
// 機能説明	:	リスト部品のバーの位置を設定します。
//
void WINAPI IPSSSetBarPosition(
					void *pHandle, // 部品ハンドル
					short nOldPosition, // 現在の選択バーの位置
					short nNewPosition ) // 新しい選択バーの位置
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;

	ASSERT(pHandle != NULL);

	pudData->setrow(nNewPosition);
	pudData->setoldrow(nOldPosition);
}


static _TCHAR szProjectFile[_MAX_PATH];

// 機能		:	プロジェクトファイル名取得(フルパス)
//
// 返り値	:	プロジェクトファイル名
//
// 機能説明	:	現在選択中のプロジェクトパスを取得します。
//
_TCHAR* WINAPI IPSSGetProjectFileName(
							void *pHandle ) // 部品ハンドル
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
#ifdef _LINUX
	CHAR sztxtpath[256];
	CHAR *ptxtfile;
	CHAR txtfilewk = 0x00;
	//新/旧プロジェクトファイル検索
//	ptxtfile = SearchIPP( sztxtpath );
	ptxtfile = SearchPrjFile( sztxtpath );
	if ( ptxtfile == NULL ) ptxtfile = &txtfilewk;
	_stprintf(szProjectFile, MAKE_PROJ_PATH_FNAME, sztxtpath, ptxtfile);
#else
	_stprintf(szProjectFile,TEXT("%s\\%s.IPP"),pprgGlobal->getprojectdatapath(),pprgGlobal->szProject);
#endif

	return szProjectFile;
}


//
// 機能		:	共有メモリサーバ接続ハンドル取得
//
// 返り値	:	共有メモリサーバ接続ハンドル
//
// 機能説明	:	RUNが共有メモリサーバと接続しているハンドルを取得します。
//
HANDLE* WINAPI IPSSGetVlapiHandle(
						void *pHandle ) //部品ハンドル
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	return pprgGlobal->getvlinksaddr(0);
}


void WINAPI IPSSWaitForSingleObject( void *pHandle )
{

}

void WINAPI IPSSReleaseMutex( void *pHandle )
{
}

FILE* WINAPI IPSSfopen( TCHAR *pszFileName, TCHAR *pszMode )
{
#ifdef _WIN32_WCE
	FILE *stream;

	stream = wfopen( pszFileName, pszMode );

	if( stream == NULL )
		return(NULL);

	if( fseek( stream, 0, SEEK_END ) != 0 ){
		fclose(stream);
		return(NULL);
	}

	stream->fsize = ftell( stream );
	stream->fbuff = (BYTE*)malloc(stream->fsize);

	if( stream->fbuff == NULL ){
		fclose(stream);
		return(NULL);
	}

	fseek( stream, 0, SEEK_SET );
	if( fread(stream->fbuff, stream->fsize, 1, stream ) != 1 ){
		free( stream->fbuff );
		fclose(stream);
		return(NULL);
	}
	stream->fseekp = 0;
	return(stream);
#else
	return _tfopen( pszFileName, pszMode );
#endif
}

int WINAPI IPSSfclose( FILE *fp)
{
#ifdef _WIN32_WCE
	if( fp != NULL ){
		if( fp->fbuff != NULL )
			free( fp->fbuff );
		fp->fbuff = NULL;
		return(fclose(fp));
	}
	return(0);
#else
	return(fclose(fp));
#endif
}

size_t WINAPI IPSSfread( void *buffer, size_t size, size_t count, FILE *fp)
{
	ASSERT(fp != NULL);
	ASSERT(buffer != NULL);

#ifdef _WIN32_WCE
	if( fp->fsize < (fp->fseekp+(size*count)))
		return(0);
	memcpy(buffer,&fp->fbuff[fp->fseekp],size*count);
	fp->fseekp += (size*count);
	return(count);
#else
	return(fread(buffer,size,count,fp));
#endif
}

int WINAPI IPSSfseek( FILE *fp, long offset, DWORD origin )
{
	ASSERT(fp != NULL);

#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
#ifndef CLIB2
	if( origin == SEEK_SET ){
		if( offset < fp->fsize )
			fp->fseekp = offset;
		else
			return(-1);
	}else if( origin == SEEK_CUR ){
		if( fp->fseekp + offset < fp->fsize )
			fp->fseekp += offset;
		else
			return(-1);
	}else if( origin == SEEK_END ){
		if( fp->fsize + offset < fp->fsize )
			fp->fseekp = fp->fsize + offset - 1;
		else
			return(-1);
	}
	return(0);
#else
	return(fseek(fp,offset,origin ));
#endif
#else
	return(fseek(fp,offset,origin));
#endif
}

#ifndef	_LINUX
void WINAPI IPSSDebugWindowText( void *pHandle, TCHAR *pszMessage )
{
	ASSERT(pHandle != NULL);

	PNLDebugWindowText( ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), pszMessage );
}

void WINAPI IPSSDebugWindowTextTime( void *pHandle, TCHAR *pszMessage )
{
	ASSERT(pHandle != NULL);

	PNLDebugWindowTextTime( ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), pszMessage );
}
#endif//!_LINUX



// 機能		:	指定のID no.の機能部品の外周矩形を取り出す
//
// 返り値	:	-1:Error
//				 0:OK
//
// 機能説明	:	ID no. がnID の機能部品の外周矩形を取り出す
//
short WINAPI IPSSGetPartsRectByID(
						void *pHandle,			// 部品ハンドル
						short nID,				// ID no.
						rect *r)				// 外周矩形
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA *pppdPage = pudData->getpppdPage();

	if(pppdPage == NULL) return -1;
	if( !PNLDoPartsOperation(pppdPage,1,nID,pudData->getprwGlobal(),r,NULL))
		return 0;
	return -1;
}

/**
 * 指定した部品IDに該当する部品の位置、大きさを変更する関数です。 \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param short nID \n
 *         I: 部品ID番号(０～３２７６７)
 * @param rect *r \n
 *         I: 外周矩形座標
 * @return int 0:成功／－1:失敗 \n
 * @see ExecMOVEPARTS()
 * @todo 1. 2003.11.19 NSV6:すべての選択中ﾌﾗｸﾞとﾀｯﾁｶｳﾝﾄを削除していたので処理削除
 * @note
 */
short WINAPI IPSSSetPartsRectByID(
						void *pHandle,			// 部品ハンドル
						short nID,				// ID no.
						rect *r)				// 外周矩形
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA *pppdPage = pudData->getpppdPage();

	if(pppdPage == NULL) return -1;
	if(pudData->getprwGlobal() == NULL) return -1;

	if( !PNLDoPartsOperation(pppdPage,2,nID,pudData->getprwGlobal(),r,NULL)){
		return 0;
	}
	return -1;
}

// 機能		:	指定のID no.の機能部品の位置、大きさを変更する
//
// 返り値	:	-1:Error
//				 0:OK
//
// 機能説明	:	ID no. がnID の機能部品の位置、大きさを変更する
//
short WINAPI IPSSSetPolyPointsByID(
						void *pHandle,			// 部品ハンドル
						short nID,				// ID no.
						short nPoints,			// 点数
						short *nPts)			// 座標
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA *pppdPage = pudData->getpppdPage();

	if(pppdPage == NULL) return -1;
	if(pudData->getprwGlobal() == NULL) return -1;

	if( !PNLDoPartsOperation(pppdPage,3,nID,pudData->getprwGlobal(),&nPoints,nPts))
		return 0;
	return -1;
}

//////////////////////////////////////////////////////////////////////////////////////////////
/**
* IPSSSendData2Partsの説明 \n
* Focusがある機能部品に制御コードデータを送信する
*
* @param void	*pHandle	部品ハンドル
* @param short	nPage		Page no.(-1:base windowへ送信 -2:最前面の入力中Windowへ送信 \n
*							-3:ｱｸﾃｲﾌﾞなWindowへ送信、0以上：該当ﾊﾟｰｼﾞ番号(NS未対応))
* @param short	nAction		動作タイプ(0:pDatの文字列 1:現在の部品文字列 2:指定部品ID \n
*							3:pDatの文字列(入力文字ﾀｲﾌﾟに合わせる))
* @param void	*pHandle	送信データ
* @return long -1 : データ送信未実施 \n
*			    0 :	データ送信実施
*
* @todo 1. 2011.04.06 [APT10-050] NS15でENTERキー押下後ファンクションキーが効かなくなる件を修正
*/
long WINAPI IPSSSendData2Parts(
						void *pHandle,			// 部品ハンドル
						short nPage,			// Page no.(-1:base windowへ -2:入力中Windowへ)
						short nAction,			// 動作タイプ(0:pDatの文字列 1:現在の部品文字列 2:指定ｷｰ 3:pDatの文字列(入力文字ﾀｲﾌﾟに合わせる))
						void *pDat)				// data
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL 	pprgGlobal 			= NULL;
	PPANEL_RUN_WINDOW pprwGlobal=NULL;
	PPANEL_DATA 		ppdOrg				= NULL;
	_TCHAR 				*szStrings			= NULL;
	_TCHAR 				szCaption[257]		= {0};
	BOOL bOtherWindowOnInput=FALSE;		// 他のウィンドウに入力中があるかチェック 2000.12.20
	int					nStopPeekMessage 	= 0;		/* 現在のPeek実行有無保持用 */
	short				nWcnt				= 0;		/* 現在表示中のWindow数 */
	void 				*pGlobal 			= NULL;
	int i;

	if ( !pudData ) {
		return -1;
	}
 	pprgGlobal = (PPANEL_RUN_GLOBAL)pudData->getprgGlobal();
	if ( !pprgGlobal ) {
		return -1;
	}

	TRACE0(("@@@IPSSSendData2Parts Page=%d,Action=%d pDat=%x\n",
			nPage, nAction, pDat));

	/// 指定ページ番号から送信先を決定する
	if(nPage == -1){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	} else if(nPage == -2){
		/// 最前面から入力中のWindowを検索
		for(i = pprgGlobal->getmaxopen() - 1; i >= 0; i--){
			if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getoninput()
				&& pprgGlobal->getchildrunwindow(i)->getcursor()){
				/* 入力中 */
				pprwGlobal = pprgGlobal->getchildrunwindow(i);
				break;
			}
		}
	}
// 00/08/30 Add by Jiang(S) Win版修正により変更
	else if(nPage == -3){
		pprwGlobal = pudData->getprwGlobal();
		// ↓NSD専用 入力中の他のウィンドウを検索する 2000.12.20 //////////////
		if (pprgGlobal->getoemmode() == OEM_MODE_NSD) {
			for(i = 0; i < pprgGlobal->getmaxopen(); i++){
				if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getoninput()){
					if ( pprwGlobal != pprgGlobal->getchildrunwindow(i) ){
						bOtherWindowOnInput = TRUE;
						break;
					}
				}
			}
		}
		// ↑NSD専用 //////////////////////////////////////////////////////////
	}
// 00/08/30 Add by Jiang(E) Win版修正により変更
	else {
		/* page指定のため、該当する画面を検索する */
		for(i = 0; i < pprgGlobal->getmaxopen(); i++){
			if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage()==nPage){
				pprwGlobal = pprgGlobal->getchildrunwindow(i);
				break;
			}
		}
	}

	///	ウィンドウ情報がない場合は実施しない
	if(pprwGlobal == NULL) {
		return -1;
	}

	// ↓NSD専用 InputModeでなければ入力できない 2000.12.15 ///////////////////
	if (pprgGlobal->getoemmode() == OEM_MODE_NSD) {
		// スクロールバー制御は通す＆どこにも入力中がなければ通す 2000.12.20
		short *pKey;
		pKey = (short *)pDat;
		if ( nAction == 2 && pKey[0] >= 18 ){
			;
		} else {
#ifdef _LINUX
			if(!pprwGlobal->getoninput() && bOtherWindowOnInput &&
				nAction != 2 ) return -1;
#else
			if(!pprwGlobal->getoninput() && bOtherWindowOnInput) return -1;
#endif
		}
	}
	// ↑NSD専用 //////////////////////////////////////////////////////////////

	// InputModeでなければ入力できない 2000.12.15
#ifndef _LINUX
	if(!pprwGlobal->getoninput()) return -1;
#endif

	if(nAction == 0){				// 指定文字列を送信
		if(pDat == NULL) {
			return -1;
		}
		szStrings = (_TCHAR*)pDat;
	} else if(nAction == 1){		// 銘板文字列を送信
		ppdOrg = pudData->getpdData();
		if(ppdOrg == NULL) {
			return -1;	/* 機能部品が指定無し */
		}
		i = ppdOrg->ulSizeOfData;	/* ここにDLL index no.がセットされている  */
		if(pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			BOOL bRet;
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
						pHandle, IPPI_COMMAND_GET_CAPTION, NULL, szCaption);
			TRACE0(("IPSSSendData2Parts "
					"OnCommand ret=%d, szCaption[%x][%x]\n",
					bRet, szCaption[0], szCaption[1]));
			if(bRet) {
				return -1;		/* no support */
			}
			szStrings = szCaption;
		} else {
			return -1;
		}
	} else if(nAction == 2){		// 制御コードを送信
		short 	*nTb	= (short *)pDat;
		short 	nKey	= 0;
		short	nID 	= 0;
		if(nTb == NULL) {
			return -1;
		}
		nKey 	= nTb[0];			// ﾌｧﾝｸｼｮﾝ番号を取得
		nID 	= nTb[1];			// 部品ID取得
		if(!pprwGlobal->getoninput()){	// 2000.2.15
#ifdef _LINUX
			if(wincmn->getnDlgFlag() && (nKey==4 || nKey==7 || nKey==8))		// 00.11.2 K.Konomi flag追加
				;														// DialogではOK,Cancelは有効とする
			else if(nKey<18)						   // スクロールバー制御は許可 2000.12.20
				return -1;	// not input mode
#else
			if(nKey>=1 && nKey<=10 && nKey != 3)
				return -1;	// not input mode
#endif
		}
		/// ﾌｧﾝｸｼｮﾝ番号を確認しそれぞれ処理を行う。
		switch(nKey){
			case 1:		/* left */
				/* NSV5:カーソル左移動へ対応 */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_LEFT,1);
				break;
			case 2:		/* right */
				/* NSV5:カーソル右移動へ対応 */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_RIGHT,1);
				break;
			case 3:		/* clear */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_CLEAR,1);
				break;
			case 4:		/* can */
#ifdef _LINUX
				/* 2001.12.19 add by S.Nakata : APT01-188不具合修正
					ｼｽﾃﾑﾀﾞｲｱﾛｸﾞでCANCEL、「×」でｼｽﾃﾑﾒﾆｭｰに移行してしまう
				*/
				if(pprgGlobal->getrunwindow()->getwaitpage() == (SYS_MENU_PAGE+1)) {
					pprgGlobal->getrunwindow()->setwaitpage(0);
				}
				for(i = 0; i < pprgGlobal->getmaxopen(); i++){
					if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwaitpage() == (SYS_MENU_PAGE+1)){
						pprgGlobal->getchildrunwindow(i)->setwaitpage(0);
						break;
					}
				}

				/* OK / Cancel 同時押しの時return */
				if(wincmn->getnDlgFlag() && wincmn->getbEndFlag()==1){
					break;
				}

			 	 wincmn->setbEndFlag(0);		// 00.9.3 K.Konomi Dialog のCancel button
				 if(!pprwGlobal->getoninput()) break;	// 00.9.30 K.Konomi focusがなければポストはしない
#endif
				 PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_ESCAPE,1);
				break;
			case 5:		/* BS */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_BACK,1);
				break;
			case 6:		/* del */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_DELETE,1);
				break;
			case 7:		/* return */

#ifdef _LINUX
				/* 2001.12.26 add by S.Nakata : APT01-188不具合修正
					ｼｽﾃﾑﾀﾞｲｱﾛｸﾞでCANCEL、「×」でｼｽﾃﾑﾒﾆｭｰに移行してしまうので
					ｼｽﾃﾑﾒﾆｭｰ移行移行待ちは解除する
				*/
				if(pprgGlobal->getrunwindow()->getwaitpage() == (SYS_MENU_PAGE+1)) {
					pprgGlobal->getrunwindow()->setwaitpage(0);
				}
				for(i = 0; i < pprgGlobal->getmaxopen(); i++){
					if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwaitpage() == (SYS_MENU_PAGE+1)){
						pprgGlobal->getchildrunwindow(i)->setwaitpage(0);
						break;
					}
				}

				/* OK / Cancel 同時押しの時return */
				if(wincmn->getnDlgFlag() && wincmn->getbEndFlag()==0){
					break;
				}
			 	wincmn->setbEndFlag(1);		// 00.9.3 K.Konomi Dialog のOK button
				if(!pprwGlobal->getoninput()) break;	// 00.9.30 K.Konomi focusがなければポストはしない

#endif
				/* Ver6.02 [Return]入力時で入力中ならばPeekMessageを一時停止する->高速化対応 */
				for(nWcnt=pprgGlobal->getmaxopen()-1 ; nWcnt>=0 ; nWcnt-- ){/* popupの入力を優先 */
					if(pprgGlobal->getchildrunwindow(nWcnt)){
						if(pprgGlobal->getchildrunwindow(nWcnt)->getoninput()){
							nStopPeekMessage = pprgGlobal->getchildrunwindow(nWcnt)->getstoppeekmessage();
							break;
						}
					}
				}

/* APT02-006 PostMessageの場合、確定処理がONイベントの後になるためSendMessageに置き換えて */
/* ONイベント中に処理してMsgBoxが表示された場合のOFF通知を実行できるようにする 2002.06.10 T.Shimizu */
				if( nWcnt >= 0 ){
					pprwGlobal->setstoppeekmessage(1);
					SendMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_RETURN,1);
					pprgGlobal->getchildrunwindow(0)->setstoppeekmessage(nStopPeekMessage);
				}else{
					SendMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_RETURN,1);
				}
				/* APT04-080:値変化時ﾏｸﾛのﾀｲﾐﾝｸﾞが変わらないようにWM_USER_KEYでのPNLMessTimerProcはやめた */
				/*           変わりに高速表示するためにここでPNLMessTimerProcを呼んでﾓﾆﾀ&描画を実施する   */
				PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);
#ifdef _LINUX
				if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd && wincmn->getuiEventChkTbl(3) == (UINT)wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){
					// 00.10.2 K.Konomi 数値・文字ダイアログからのEnter時には書き込み確認ダイアログを考慮してCLOSEをポストしておく
					wincmn->setuiEventChkTbl(0, 0);
					PostMessage(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd,WM_CLOSE,0,0);
				}
#endif
				break;
			case 8:		/* return (ENT=フォーカスを次に移す) */
				// 2000.2.15
#ifdef _LINUX
				/* 2001.12.26 add by S.Nakata : APT01-188不具合修正
					ｼｽﾃﾑﾀﾞｲｱﾛｸﾞでCANCEL、「×」でｼｽﾃﾑﾒﾆｭｰに移行してしまうので
					ｼｽﾃﾑﾒﾆｭｰ移行移行待ちは解除する
				*/
				if(pprgGlobal->getrunwindow()->getwaitpage() == (SYS_MENU_PAGE+1)) {
					pprgGlobal->getrunwindow()->setwaitpage(0);
				}
				for(i = 0; i < pprgGlobal->getmaxopen(); i++){
					if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwaitpage() == (SYS_MENU_PAGE+1)){
						pprgGlobal->getchildrunwindow(i)->setwaitpage(0);
						break;
					}
				}
			 	 wincmn->setbEndFlag(1);		// 00.9.3 K.Konomi Dialog のOK button
				if(!pprwGlobal->getoninput()) break;	// 00.9.30 K.Konomi focusがなければポストはしない
#endif
				ppdOrg = pprwGlobal->getcursor();
#ifdef _LINUX
				pGlobal = pprgGlobal;		/* 00.11.30 add by S.Nakata Sendmessage後にpprgGlobal=NULLとなる可能性があるので記憶しておく */
#endif
				SendMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_RETURN,1);
#ifdef _LINUX
				pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;	/* 00.11.30 add by S.Nakata */
#endif
				if(pprwGlobal->getoninput()){		// error発生
					pprwGlobal->setsendmacro(1);		/* SEND** macro実行あり */
					return -1;
				}
				pprwGlobal->setoninput(1);
				pprwGlobal->setcursor(ppdOrg);
				if(PNLSearchInputPos(pprwGlobal,5)){
					/* 次が見つからず */
					pprwGlobal->setsendmacro(1);		/* SEND** macro実行あり */
					// todo 1. 入力が無い場合は入力中をOFFしておく
					pprwGlobal->setoninput( 0 );

					return -1;
				}
				/* APT04-080:値変化時ﾏｸﾛのﾀｲﾐﾝｸﾞが変わらないようにWM_USER_KEYでのPNLMessTimerProcはやめた */
				/*           変わりに高速表示するためにここでPNLMessTimerProcを呼んでﾓﾆﾀ&描画を実施する   */
				PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);
#ifndef _LINUX
				while(1){	// 不要なマウスｲﾍﾞﾝﾄは取り除く
					MSG msg;
					if( !PeekMessage( &msg, pprwGlobal->getwnd(), WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_REMOVE ) ){
						break;
					}
				}
#endif
				break;
			case 9:		/* +- */
				if(pprwGlobal->getstringinput()) break;	// 2000.2.15 文字入力中は無視
				if(pprwGlobal->getinput(0) != '-')	// 2000.2.15
					PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,'-',0);
				else if(pprwGlobal->getinput(0) == '-')
					PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,'+',0);
				break;
			case 10:		/* . */
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,'.',0);
				break;
			default:
				if(nKey >= 11 && nKey<=17){		/* フォーカス移動 */
					wincmn->setnPostOff(1);			/* ﾌｫｶｰｽ移動による強制OFFｲﾍﾞﾝﾄ送信準備 2003.02.17 */
					if(PNLSearchInputPos(pprwGlobal,nKey-11)){
						/* 次が見つからず */
						pprwGlobal->setsendmacro(1);		/* SEND** macro実行あり */
						wincmn->setnPostOff(0);		/* 次が無いのでOFFｲﾍﾞﾝﾄ送信不要 2003.02.17 */
						return -1;
					}
				}
				// ［NSV700］マルチファンクション部品からのキー送信に対応(nKey = 100として送られてくる)
				if( ( nKey >= 18 && nKey <= 23 ) || ( nKey == 100 ) ){		/* イベント発行 */
					PPANEL_DATA *pppdPage = pprwGlobal->getpdpage();		// 指定画面のﾃﾞｰﾀ
					BOOL bFound = FALSE;
					long lRet=0,lIndex=0,j=0,lMax=0;
					BOOL bRet=0;
				    PPANEL_FRAME_RUN ppnlAct=NULL;          		//  フレーム動画データ
					PANEL_CONTENTS pnlContents={0};                 //  動画のデータポインタ
					PPANEL_DATA *pppdTemp=NULL,pPanelData=NULL;
					rect *pFrame=NULL;
					WORD wPage=0;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
																///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
					for(i=0;pppdPage[i] != NULL;i++){
						/// 2007.06.16 [NSV700] シートを除外する
						if( !pppdPage[i]->nMaster && pppdPage[i]->wID == nID){
							lIndex = pppdPage[i]->ulSizeOfData;	// ここにDLL index no.がセットされている
							if( lIndex < 0 ){ break; }			// 部品外の場合は処理しない 2005.01.31
							bFound = TRUE;
							pPanelData = pppdPage[i];
							pFrame = NULL;
							break;
						}
						if(pppdPage[i]->wType == ACT_FRAME){
						    pnlContents = pppdPage[i]->pnlContents;
							ppnlAct = pnlContents.ppnlFrameRun;
							wPage = (long)PNLGetFramePage(pppdPage[i],pprgGlobal->getrunwindow(),0);
							if ( wPage >= ppnlAct->wPageMax ) continue;
							lMax = (long)ppnlAct->pwActNumInPage[wPage];
							pppdTemp = ppnlAct->ppppnldataCell[wPage];
							if ( pppdTemp == NULL ) continue;
							for ( j = 0 ; j < lMax ; j++ ){
								if(pppdTemp[j] == NULL ) break;
								/// 2007.06.16 [NSV700] シートを除外する
								if(!pppdTemp[j]->nMaster && pppdTemp[j]->wID == nID){
									bFound = TRUE;
									lIndex = pppdTemp[j]->ulSizeOfData;	// ここにDLL index no.がセットされている
									pPanelData = pppdTemp[j];
									pFrame = &pppdPage[i]->rBounds;
									break;
								}
							}
							if(bFound) break;
						}
					}
					if(!bFound) {
						/// 該当する部品IDが見つからない。
						return -1;
					}
					/// 部品のONイベント関数へ制御コードを送信する
					if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(lIndex)->procIppiOnEvent != NULL ){
						PANEL_USER_DLL pudDataw;// = {0};/* MMM *//* delete */
						pudDataw.setprwGlobal(pprwGlobal);
						pudDataw.setprgGlobal(pprwGlobal->getrunglobal());
						pudDataw.setpdData(pPanelData);
						pudDataw.setpppdPage(pppdPage);
						pudDataw.setpFrame(pFrame);
						pudDataw.setwnd(pprwGlobal->getwnd());
						if( nKey >= 18 && nKey <= 23 ){
							nKey += 100;		// 2000.2.11 部品へEvent cmdを送る
							bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(lIndex)->procIppiOnEvent(
									&pudDataw, 12 , &nKey, &lRet);
						// ［NSV700］マルチファンクション部品からのキー送信に対応(nKey = 100)
						}else if( nKey == 100 ){
							BYTE* pCtrlData = NULL;
							pCtrlData = ( BYTE* )pDat;
							/// IPPI_EVENT_SENDCMD(=12)送信
							bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(lIndex)->procIppiOnEvent(
									&pudDataw, 12 , &pCtrlData[sizeof( short ) * 2], &lRet);
							if( !bRet || lRet != 1 ){
								return -1;
							}
						}else{
							;
						}
						if(!bRet) {
							return -1;	/* not supported */
						}
					}
				}
				break;
		}
	} else if(nAction == 3){	// 2000.2.15 指定アドレスから取得した文字列を送信
		WCHAR szWk[256];	// szWkはUTF16に変換した結果を入れるためのbufferなので、WCHARで文字数+1（NULL）分のサイズがあればよい。
							// ただし_UNICODEで無い場合はWideChar→MultiByte変換用bufferとして使用されるため、メモリを過剰に確保することになる。
		WORD *temp_pDat = NULL;
		switch(pprwGlobal->getinpunicodeid())
		{
			case PARTS_CHARCODE_MULTIBYTE:	// 入力先の文字列表示部品設定がマルチバイト
//====================================================
// [NSV3 Porting] <SWAP required for string display input handling>
//====================================================
#ifdef _LINUX
			if(!IPSSIsSystemMenu(pHandle,-1))		//Don't swap if in system menu
			{
				temp_pDat = (WORD *)pDat;
				for(int i=0;temp_pDat[i] !=0;i++)
				temp_pDat[i] = SWAPWORD(temp_pDat[i]);
			}
#endif /* _LINUX */
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)pDat,-1,(WCHAR*) szWk, 256);
				szStrings = (_TCHAR*)szWk;
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// 入力先の文字列表示部品設定がUTF16
				szStrings = (_TCHAR*)pDat;
				if(pprwGlobal->getstringinput() == 0){	// 00.11.23 K.Konomi 数値入力もサポート
					if(szStrings[0] & 0xff00){	// 数値入力の場合、上位バイトが0でなければ全角数値入力として扱うということ？2009.11.18 N.II
						// 送信元がMultibyteである
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)pDat,-1,(WCHAR*) szWk, 256);
						szStrings = (_TCHAR*)szWk;
					}
				}
				break;
			case PARTS_CHARCODE_UTF8:		// 入力先の文字列表示部品設定がUTF8
//====================================================
// [NSV3 Porting] <SWAP required for string display input handling>
//====================================================
#ifdef _LINUX
			if(!IPSSIsSystemMenu(pHandle,-1))		//Don't swap if in system menu
			{
				temp_pDat = (WORD *)pDat;
				for(int i=0;temp_pDat[i] !=0;i++)
				temp_pDat[i] = SWAPWORD(temp_pDat[i]);
			}
#endif /* _LINUX */
				MultiByteToWideChar( CP_UTF8, 0, (char*)pDat,-1,(WCHAR*) szWk, 256);
				szStrings = (_TCHAR*)szWk;
				break;
		}
		nAction = 0;
	}

	// 固定文字列送信時に改行コードをチェックしながら送信する
	if(nAction == 0 || nAction == 1){
		for(i=0;i<(int)_tcslen(szStrings);i++){
			if(szStrings[i] == '\\' && szStrings[i+1] == 'n'){		// 00.9.30 K.Konomi \文字が送付できない不具合修正
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,VK_RETURN,1);
				i++;
			} else {
				TRACE0(("IPSSSendData2Parts "
						"PostMessage h=%x msg=%08X, szString[%x]\n",
						pprgGlobal->getframewindow(), WM_USER_KEY, szStrings[i]));
				PostMessage(pprgGlobal->getframewindow(),WM_USER_KEY,szStrings[i],0);
			}
		}
	}
	pprwGlobal->setsendmacro(1);		/* SEND** macro実行あり */
	return 0;
}
// 機能		:	指定のID no.の機能部品にフォーカスを当てる
//
// 返り値	:	-1:Error
//				 0:OK
//
// 機能説明	:	指定のID no.の機能部品にフォーカスを当てる
//
/**
 * 指定のID no.の機能部品にフォーカスを当てる処理です。 \n
 * パラメータで指定された部品IDにフォーカスを移動します。\n
 * @param void *pHandle \n
 *      	I:部品ハンドル \n
 * @param short nID \n
 * 			I:フォーカスを当てる部品ID番号(-1:HOME部品/0-32676:部品ID) \n
 *
 * @return int 0:フォーカスがセットされた/-1:指定した部品IDにﾌｫｰｶｽｾｯﾄできなかった \n
 *
 * @see ExecSETFOCUS(),EventParts() [ｺﾏﾝﾄﾞﾎﾞﾀﾝ]\n
 * @note Ver5より実装する。\n
 *       部品ID=-1の場合、入力順序が先頭の機能部品にフォーカスをセットする。\n
 */
long WINAPI IPSSSetFocus(
						void *pHandle,			// 部品ハンドル
						short nID)				// ID no.
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA *pppdPage = pudData->getpppdPage();
	long	lrc=0;

	if(pppdPage == NULL) {return -1;}
	if(pudData->getprwGlobal() == NULL) {return -1;}

	// 部品IDを調べて、それぞれ処理する
	if( nID == -1 ) {
		// 部品IDがｰ1の場合は、HOMEへﾌｫｰｶｽｾｯﾄする
		// 画面先頭フォーカス位置の部品ＩＤ取得
		nID = PNLGetInputID(pudData->getprwGlobal(),0);
		if( nID < 0 ) {
			return -1;
		}
		lrc = PNLDoPartsOperation(pppdPage,0,nID,pudData->getprwGlobal(),NULL,NULL);
		if ( lrc == 0 || lrc == -2 ) {
			return 0;
		}
	} else {
		// 指定部品IDにﾌｫｰｶｽｾｯﾄする
		lrc = PNLDoPartsOperation(pppdPage,0,nID,pudData->getprwGlobal(),NULL,NULL);
		if ( lrc == 0 || lrc == -2 ) {
			return 0;
		}
	}
	return -1;										// ﾌｫｰｶｽｾｯﾄできなかった
}

// 機能		:	指定のView Positionへ
//
// 返り値	:	0:OL
//				<>0: error
//
// 機能説明	:	指定のView Positionへ
//
int WINAPI IPSSSetViewPos(
						void *pHandle,		// 部品ハンドル
						long x,				//(i) x
						long y)				//(i) y
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	if(pprwGlobal == NULL) return -1;
	if(pprwGlobal->getpfgpage() == NULL)  return -1;
	int nX,nY;
	nX = pprwGlobal->getpfgpage()->nXScreen;
	nY = pprwGlobal->getpfgpage()->nYScreen;
	if(x < 0 || y < 0 || x >= nX || y >= nY) return -1;
	if(pprwGlobal->getchildclientwidth()+x > nX)
		x = nX - pprwGlobal->getchildclientwidth();
	if(pprwGlobal->getchildclientheight()+y > nY)
		y = nY - pprwGlobal->getchildclientheight();
	pprwGlobal->setviewscrollpos(x, y);
#ifndef _LINUX
	SetScrollPos(pprwGlobal->getwnd(), SB_HORZ, x, TRUE);
	SetScrollPos(pprwGlobal->getwnd(), SB_VERT, y, TRUE);
#endif /* _LINUX */
	InvalidateRect(pprwGlobal->getwnd(), NULL, TRUE);
	return 0;
}
/* ======================================================================== */
// 機能		:	Log data clear
//
// 返り値	:	0:OK
//				<>0:Error
//
// 機能説明	:	Log data clear
//
/**
* @param void 	*pHandle	I:部品ハンドル
* @param int	nType		I:ｸﾘｱｵﾌﾟｼｮﾝ[0:Alarm log,1:Alarm on count 2:event log 3:event on count\n
*							  4:Opration log 5:Macro error log]
* @todo 6.	2007.04.21 [NSV700]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応(6,7,8追加)
* @todo 2.	2008.09.11 [NSV8002]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応(9追加)
*/
int WINAPI IPSSClearLog(
						void *pHandle,		// 部品ハンドル
						int nType)			//(i) 0:Alarm log,1:Alarm on count 2:event log 3:event on count
											//    4:Opration log 5:Macro error log
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;

	switch(nType){
	case 0:
	case 1:
	case 2:
	case 3:
	case 6:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ
	case 7:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀをｸﾘｱ
	case 8:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀで確認済みﾃﾞｰﾀｸﾘｱ
	case 9:		// todo 2. [NSV8002] ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀで確認済みﾃﾞｰﾀｸﾘｱ+発生回数=1
		if(!pprgGlobal->isalarmclear()) return -1;
		pprgGlobal->alarmclear(pHandle, nType);
		break;
	case 4:
		pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
		if(!pOpelog) return -1;
		pOpelog->nHead = -1;
		pOpelog->wFlag &= LOG_RING;
#ifdef _LINUX /* $Lのクリア処理追加 2000.10.03 */
		ClrLogHead( 1 );
#endif
		break;
	case 5:
		pMerror = (PPANEL_MERROR_DATA)pprgGlobal->getmacroerrorlog();
		if(!pMerror) return -1;
		pMerror->nHead = -1;
		pMerror->wFlag &= LOG_RING;
#ifdef _LINUX /* $Lのクリア処理追加 2000.10.03 */
		ClrLogHead( 2 );
#endif
		break;
	default:
		break;
	}
	return 0;
}
// 機能		:	Trend data の取り出し
//
// 返り値	:	Trend data のポインタ
//
//
// 機能説明	:	Trend data の先頭ポインタを返す
//
void* WINAPI IPSSGetTrendData(void* pHandle)
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	return pprgGlobal->gettrenddata();
}
// 機能		:	Log data access
//
// 返り値	:	0:OK
//				<>0:Error
//
// 機能説明	:	Log data clear
//
int WINAPI IPSSAccessTrendData(
						void *pHandle,		// 部品ハンドル
						short nType,		//(i) 0:Trend 登録flag ON 1:Trend data clear
											//    2:Trend stop 3:Trend restart 4:Trend save
						short nGroup)		//(i) Trend group no.
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	if(pprgGlobal->istrendaccess())
		return pprgGlobal->trendaccess(pHandle, nType, nGroup);
	else
		return -1;
}
/**
*   履歴データ保存処理
*
* @param	 void 		*pHandle 		I:部品ハンドル
* @param	 short		nType	 		I:保存内容\n
*										0=ｱﾗｰﾑ履歴, 1=ｲﾍﾞﾝﾄ履歴, 4=操作ﾛｸﾞ, 5=ﾏｸﾛｴﾗｰﾛｸﾞ   \n
*										1000=ｱﾗｰﾑ履歴を$Lに保存(Head除く), 1001=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head除く) \n
*										1002=ｱﾗｰﾑ履歴を$Lに保存(Head含む), 1003=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head含む) \n
*
* @return	int 0:成功, 0以外:失敗
*
* @note NSV62	ｱﾗｰﾑ･ｲﾍﾞﾝﾄ履歴の$L保存でHeadを含めて全て保存するｵﾌﾟｼｮﾝを追加
*/
int WINAPI IPSSSaveDataLog(
						void *pHandle,		// 部品ハンドル
						short nType)		//(i) 0:alarm log 2:event log 4:operation log 5:macro error log
											//    1000/1002:alarm SRAM save
											//    1001/1003:event SRAM save
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	switch(nType){
	case 0:
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, 0);
		break;
	case 2:
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, 1);
		break;
	case 4:
		return PNLSaveDatalog(pprgGlobal,OPERATION_LOG_TYPE);
		break;
	case 5:
		return PNLSaveDatalog(pprgGlobal,MACROERROR_LOG_TYPE);
		break;
	case -1:
		if(pprgGlobal->isalarmsave()){
			return pprgGlobal->alarmsave(pHandle, -1);
		}
		break;
#ifdef _LINUX	// 00.9.28 K.Konomi Alarm SRAM save用に追加
	case 1000:
	case 1001:
	case 1002:	// NSV62
	case 1003:	// NSV62
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, nType);
		break;
#endif
	}
	return -1;
}
// 機能		:	Data block data の取り出し
//
// 返り値	:	Data block のポインタ
//				
//
// 機能説明	:	Data block の先頭ポインタを返す
//
void* WINAPI IPSSGetDBlockData(void* pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();

	return pprgGlobal->getdatablockdata();
}
// 機能		:	Data block access
//
// 返り値	:	0:OK
//				<>0:Error
//
// 機能説明	:	Log data clear
//
int WINAPI IPSSAccessDBlock(
						void *pHandle,		// 部品ハンドル
						short nType,		//(i) 0:Data block登録flag ON 1:load CSV
											//    2:save CSV 3:read record 4:write record
											//	  5:add 6:delete
						short nNo)			//(i) Data block no.
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	if(pprgGlobal->isdblockaccess())
		return pprgGlobal->dblockaccess(pHandle, nType, nNo);
	else
		return -1;
}
// 機能		:	指定ﾍﾟｰｼﾞの(X,Y)へｸﾘｯｸｲﾍﾞﾝﾄ送信
//
// 返り値	:	-1:Error
//				 0:OK
//
// 機能説明	:	指定ﾍﾟｰｼﾞの(X,Y)へｸﾘｯｸｲﾍﾞﾝﾄ送信(nPage >= 0:Page no.指定)
//
long WINAPI IPSSSendClick(
						void *pHandle,			// 部品ハンドル
						short nPage,			// Page no.(-1:base windowへ -2:入力中Windowへ)
						long x,					// 座標x
						long y)					// 座標y
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal=NULL;
	int i;

	if(nPage < 0){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	} else {
		/* page指定 */
		for(i = 0; i < pprgGlobal->getmaxopen(); i++){
			if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getcrntpage()==nPage){
				pprwGlobal = pprgGlobal->getchildrunwindow(i);
				break;
			}
		}
	}
	if(pprwGlobal == NULL) return -1;
	PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,0,(y<<16) | x);
	return 0;
}


/*KIMURA 2001/12/19 ラベルBMPをメモリ上に保持する start */
// 機能		:	メモリBMPの表示
//
// 返り値	:	なし
//
// 機能説明	:	メモリBMPを表示します。
//
void WINAPI IPSSDispMemBmp( void *pHandle, AGSWINDOW_SYS *agsGS, void *pData, RECT *rBox, BOOL bRealSize, short nVPos, short nHPos )
{
	rect rBounds;
	TCHAR szDrive[_MAX_DRIVE+1],szDir[_MAX_DIR+1],szFName[_MAX_FNAME+1],szExt[_MAX_EXT+1];
	CHAR szVectFileName[_MAX_PATH+1];
	static HANDLE htagJpeg;
	HANDLE htagDib = (HANDLE)0;
	RECT rClipBox;
	rect rClip,rTemp,rClipNew;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();


	/* クリップ範囲クリア */
	memset( &rClipBox, 0x00, sizeof(RECT) );
	memset( &rClip,    0x00, sizeof(rect) );

	if( agsGS != NULL ){		// 2000.2.16
		ASSERT(rBox != NULL);

		PNLRect2GenRect( rBox, &rBounds );
		get_clip_rect( agsGS, &rClip );
		PNLGenRect2Rect( &rClip, &rClipBox );
		TRACE1(("rClip   = %d, %d, %d, %d\nrBounds = %d, %d, %d, %d\n"
			,	rClip.Xmin, rClip.Ymin, rClip.Xmax, rClip.Ymax
			,	rBounds.Xmin, rBounds.Ymin, rBounds.Xmax, rBounds.Ymax));
		if( incept_rect( &rClip, &rBounds, &rTemp ) == 0 )
			return;
		if(pprwGlobal->getclipframe()){
			TRACE1(("clipFrame = %d, %d, %d, %d\n",
					pprwGlobal->getclipframe()->Xmin, pprwGlobal->getclipframe()->Ymin,
					pprwGlobal->getclipframe()->Xmax, pprwGlobal->getclipframe()->Ymax));
			if( incept_rect( &rTemp, pprwGlobal->getclipframe(), &rClipNew ) == 0 )
				return;
			clip_rect(agsGS, &rClipNew);
		} else {
			clip_rect(agsGS, &rTemp);
		}

		/////////////////////////////////////
		//メモリビットマップを表示する
		GetMemBitMapVir2( agsGS, pData, &rBounds );


		if( !(rClipBox.left == 0 && rClipBox.top == 0 && rClipBox.bottom == 0 && rClipBox.right == 0) )
			clip_rect(agsGS, &rClip);
		else
			clip_rect(agsGS, NULL);
	}
}


// 機能		:	time_tﾃﾞｰﾀをsystem timeへ変換
//
// 返り値	:	なし
//
// 機能説明	:	time_tﾃﾞｰﾀをsystem timeへ変換
//
void WINAPI IPSSTimeToSystemTime(time_t *t,LPSYSTEMTIME st)
{
	struct tm *tn;

	ASSERT(st != NULL);

	tn = localtime(t);
	if(tn == NULL){
		memset(st,0,sizeof(SYSTEMTIME));
		return;
	}
	st->wYear = tn->tm_year+1900;
	st->wMonth = tn->tm_mon+1;
	st->wDayOfWeek = tn->tm_wday;
	st->wDay = tn->tm_mday;
	st->wHour = tn->tm_hour;
	st->wMinute = tn->tm_min;
	st->wSecond = tn->tm_sec;
	st->wMilliseconds = 0;
}

void WINAPI IPSSSetBackImageFile( void *pHandle, TCHAR *pszImageFile )
{
	ASSERT((pHandle != NULL)
		&& (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL)
		&& (((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getbackfile()));
	ASSERT(pszImageFile != NULL);

	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->copybackfile(pszImageFile);
}

void WINAPI IPSSGetBackImageFile( void *pHandle, TCHAR *pszImageFile )
{
	ASSERT((pHandle != NULL)
		&& (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL)
		&& (((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getbackfile()));
	ASSERT(pszImageFile != NULL);

	_tcscpy( pszImageFile,((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getbackfile() );
}

void WINAPI IPSSSetExtData( void *pHandle, short nSize, ULONG *lData )
{
	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL));

	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setsize(nSize);
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setdata(lData);
}

void WINAPI IPSSGetExtData( void *pHandle, short *nSize, ULONG *lData )
{
	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL));
	ASSERT(nSize != NULL);

	*nSize = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getsize();
	lData = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getdata();
}

void WINAPI IPSSSetMyExUsrData(
	void* pHandle ,		//(i)部品ハンドル
	DWORD dwLength ,	//(o)ユーザ拡張バッファのサイズ
	void* vpBuff )		//(o)ユーザ拡張バッファのポインタ
{
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	if ( pprgGlobal->getchildrunwindow(0) ){
		pprgGlobal->getchildrunwindow(0)->setuserdata(vpBuff, dwLength);	//  ユーザデータサイズ
	} else {
		((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setuserdata(vpBuff, dwLength);		//  ユーザデータサイズ
	}
#else
	((PANEL_USER_DLL*)pHandle)->getprwGlobal()->setuserdata(vpBuff, dwLength);		//  ユーザデータサイズ
#endif
}


void* WINAPI IPSSGetMyExUsrData(
	void* pHandle ,		//(i)部品ハンドル
	DWORD *dwLength ,	//(o)ユーザ拡張バッファのサイズ
	void** vpBuff )		//(o)ユーザ拡張バッファのポインタ
{
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if ( pprgGlobal->getchildrunwindow(0) ){
		*dwLength = pprgGlobal->getchildrunwindow(0)->getuserdatasize();	//  ユーザデータサイズ
	    *vpBuff   = pprgGlobal->getchildrunwindow(0)->getuserdata();		//  ユーザデータポインタ
	} else {
		*dwLength = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getuserdatasize();	//  ユーザデータサイズ
	    *vpBuff = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getuserdata();			//  ユーザデータポインタ
	}
#else
	*dwLength = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->dwUserDataSize();	//  ユーザデータサイズ
    *vpBuff = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->pvUserData;			//  ユーザデータポインタ
#endif
	return(*vpBuff);
}

// 機能		:	Buzzer 処理
//
// 返り値	:	0:OK -1:NG
//
// 機能説明	:	Buzzer制御
//
int WINAPI IPSSControlBuzzer(
			void* pHandle ,
			int nOnOff)				//(i) 0:Off 1:On
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

#ifdef _LINUX
	/* 00.10.11 s.nakamura IPSSControlBuzzerでブザー制御処理を実装		*/
	long 			lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	long 			lAdrCW=PANEL_SYSMEM_OM_OFFSET;
	int nPC = 0;					//	PCは0固定

	switch(nOnOff) {
	case 0:					/* OFF			*/
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER1, 0, nPC);
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER2, 0, nPC);
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER3, 0, nPC);
		break;
	case 1:					/* ON (連続)			*/
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER1, 1, nPC);
		break;
	case 2:					/* ON (断音・短)		*/
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER2, 1, nPC);
		break;
	case 3:					/* ON (断音・長)		*/
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER3, 1, nPC);
		break;
	default:
		break;
	}

#else

	if(pprgGlobal->gettestmode()){
		PNLFrameContinID( pprgGlobal,IDS_TEST_NOTSUPPORT);
		return -1;
	}

#endif /* _LINUX */

	return 0;
}

/**
* ブザーの設定を取得する関数である \n
* @param	short*	pnBeep \n
*				O : ブザー設定 \n
* @param	short* pnNowErrorBeep \n
*				O : エラー発生によるブザーを鳴らしているかいないか
* @return	none \n
*/
void IPSSGetBuzzerStatus( void* pHandle, short* pnBeep, short* pnNowErrorBeep )
{
	if( pnBeep ){
		*pnBeep = wincmn->getnBuzzer();
	}

	if( pnNowErrorBeep ){
		*pnNowErrorBeep = wincmn->getnNowErrorBeep();
	}
}

//
// 分類		:	ＩＤ情報
//
// 機能		:	自部品のＩＤ番号取得
//
// 返り値	:	ＩＤ番号
//
// 機能説明	:	自部品のＩＤ番号を取得する。
//
// 作成日	:	'99.02.01
//
// 作成者	:	有吉 健一
//
int WINAPI IPSSGetMyID(
	void* pHandle)	//(i)部品ハンドル
{
	PANEL_USER_DLL* pippiHand;

	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getpdData() != NULL));

	pippiHand = (PANEL_USER_DLL*)pHandle;
	return(pippiHand->getpdData()->wID);
}

// ==========================================================================
/**
 * IPSSChangeDeviceStringOffset \n
 * アドレスにＯＦＦＳＥＴ足したデバイス表示用のアドレス文字列を返す関数です。
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal	I:RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀ
 * @param PADDRESS_NUM padnumData		I:アドレス構造体
 * @param _TCHAR		*pszBuf			O:デバイス表示用のアドレス文字列
 * @return int  1:デバイス変換が正常に行われた/0:該当しないデバイスタイプ
 * @see 未使用
 * @note
 * @todo 1. 2005.03.03 [NSV7]:NSD表示ｲﾒｰｼﾞ用のｱﾄﾞﾚｽ文字列に変換する
*/
int WINAPI IPSSChangeDeviceStringOffset(
					void *pHandle,	// 部品ハンドル
					ADDRESS_NUM *padnumData,// 通信アドレス
					TCHAR *pszBuf,
					long lOffset) // 通信アドレス文字列
{
	int nCM;
	long lIndex;
	int nPC = 0;

	PANEL_USER_DLL pudData;

	ASSERT(pHandle != NULL);
	ASSERT(padnumData != NULL);

	pudData.setprwGlobal( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() );
	pudData.setprgGlobal( ((PANEL_USER_DLL*)pHandle)->getprgGlobal() );
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	//	ここでデバイス変換
	nCM = 0;
	if ( pprgGlobal->getstruct2stringindex(nCM) == NULL ){
		_stprintf(pszBuf, EMSG_MISSING_ADDRESS_MESSAGE);
	} else {
		if(padnumData->data.localdevDev.bIndex &&
		   pprgGlobal->getstruct2stringindex(nCM) != NULL ){
			lIndex = PNLGetIndex(pprgGlobal,padnumData->data.localdevDev.nIndexNo, nPC);
			(pprgGlobal->getstruct2stringindex(nCM))(
					&pudData, &padnumData->data.localdevDev, pszBuf,(short)(lIndex+lOffset),1);
			return(1);
		}
		(pprgGlobal->getstruct2stringindex(nCM))(
					&pudData, &padnumData->data.localdevDev, pszBuf,(short)(lOffset),1);
	}
	return(1);
}
//	機能	: 	Clip機能
//
//	返り値	: 	1:Clip変更あり 0:なし
//
//	機能説明: 	指定の矩形にフレームも考慮してクリップをかける
//
BOOL WINAPI IPSSStartClip(
	void* pHandle,			//(i)部品ハンドル
	AGSWINDOW_SYS *agsGS,	//(i)GENIFA handle
	RECT *rBox,				//(i)矩形領域
	rect *rOrgClip)			//(o)クリップされる前の領域
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	RECT rClipBox;
	rect rClip,rClipNew,rBounds,rTemp;

	ASSERT(rBox != NULL);

	if( agsGS == NULL) return FALSE;

	PNLRect2GenRect( rBox, &rBounds );
#ifdef _LINUX
	SetRect( &rClipBox, agsGS->agsUser.rectClip.left,  agsGS->agsUser.rectClip.top,
						agsGS->agsUser.rectClip.right, agsGS->agsUser.rectClip.bottom );
#else /*LINUX*/
	GetClipBox( agsGS->hGenifaDC, &rClipBox );
#endif /*LINUX*/
	if( !(rClipBox.left == 0 && rClipBox.top == 0 && rClipBox.bottom == 0 && rClipBox.right == 0) ) {
		rClipBox.bottom--;		// 2000.2.17 補正
		rClipBox.right--;
		PNLRect2GenRect( &rClipBox, &rClip );
		if( incept_rect( &rClip, &rBounds, &rTemp ) == 0 )
			return FALSE;
		if(pprwGlobal->getclipframe()){
			if( incept_rect( &rTemp, pprwGlobal->getclipframe(), &rClipNew ) == 0 ){
				clip_rect(agsGS, pprwGlobal->getclipframe());
			}else{
				clip_rect(agsGS, &rClipNew);
			}
		} else {
			clip_rect(agsGS, &rTemp);
		}
		ASSERT(rOrgClip != NULL);
		memcpy(rOrgClip,&rClip,sizeof(rect));
		return TRUE;
	}else{
		if(pprwGlobal->getclipframe()){
			if( incept_rect( &rBounds, pprwGlobal->getclipframe(), &rClipNew ) == 0 ){
				clip_rect(agsGS, pprwGlobal->getclipframe());
			}else{
				clip_rect(agsGS, &rClipNew);
			}
		} else {
			clip_rect(agsGS, &rBounds);
		}
		/* ｵﾘｼﾞﾅﾙのｸﾘｯﾌﾟは画面全体とする 2005.02.24 */
		memcpy(rOrgClip,&agsGS->agsUser.localrect,sizeof(rect));
		return TRUE;
	}
}


#define WORK4SUM_SIZE	1024
//(r)  0: OK
//    -1: no file
//    -2: open file error
//    -3: read error
//    -4: chaeck error
#ifdef _LINUX
long CheckCheckSum(CHAR *pszFileName)	//CheckSum
#else /* _LINUX */
long CheckCheckSum(_TCHAR *pszFileName)	//CheckSum
#endif /* _LINUX */
{
	BYTE		bSum,bSumCode;
	PBYTE		pbBuf;
	FILE		*file = NULL;
	size_t		i,ret,fsize,j,frest;
	BYTE        bWork[WORK4SUM_SIZE];

#ifdef _LINUX
	if (access(pszFileName, 00) != 0) {
		return(-1);
	}
	file = fopen(pszFileName, "rb");
	if (file == NULL) {
		return(-2);
	}
#elif defined(_WIN32_WCE)
	if (waccess(pszFileName, 00) != 0) {
		return(-1);
	}
	file = wfopen(pszFileName, _FILE_LOAD_MODE_);
	if (file == NULL) {
		return(-2);
	}
#else
	if (_taccess(pszFileName, 00) != 0) {
		return(-1);
	}
	file = _tfopen(pszFileName, _FILE_LOAD_MODE_);
	if (file == NULL) {
		return(-2);
	}
#endif /* _LINUX */

	fseek(file, 0, FILE_END);	//FILE END
	fsize = ftell(file);

#ifdef OLD	// 00.10.3 K.Konomi 大きいファイルだとメモリが無くなってしまうため下のロジックに修正
	pbBuf= (PBYTE)malloc(fsize);
	fseek(file, 0, FILE_BEGIN);	//FILE TOP
	ret = fread(pbBuf, fsize, 1, file);
	if (ret != 1) {
		free(pbBuf);
		fclose(file);
		return(-3);
	}

	bSum = 0;
	for(i = 0;i < (fsize-1);i++)
	{
		bSum += pbBuf[i];
	}
	bSumCode = pbBuf[i];

	free(pbBuf);
	fclose(file);
#else
	fseek(file, 0, FILE_BEGIN);	//FILE TOP
	bSum = 0;
	for(i=0;i<(fsize-1)/WORK4SUM_SIZE;i++){
		ret = fread(bWork, WORK4SUM_SIZE, 1, file);
		if (ret != 1) {
			fclose(file);
			return(-3);
		}
		for(j=0;j<WORK4SUM_SIZE;j++)
			bSum += bWork[j];
	}
	frest = (fsize-1) % WORK4SUM_SIZE;
	if(frest != 0){
		ret = fread(bWork, frest, 1, file);
		if (ret != 1) {
			fclose(file);
			return(-3);
		}
		for(j=0;j<frest;j++)
			bSum += bWork[j];
	}
	ret = fread(&bSumCode, 1, 1, file);
	if (ret != 1) {
		fclose(file);
		return(-3);
	}
	fclose(file);
#endif
	//CHECK CHECK-SUM
	if (bSum != bSumCode) {
		TRACE3(("CheckCheckSum Error bSum=%04X,bSumCode=%04X\n"));
		return(-4);
	}

	return(0);
}
/**
* 数値・文字入力から呼ばれるポップアップの位置情報のセット \n
* 数値・文字入力から呼ばれるポップアップの位置情報のセット(ポップアップを開いて入力時) \n
*
* @param	void*	pHandle \n
*				I : 部品ハンドル \n
* @param	WORD	wPosition \n
*				I : キーボード表示位置指定 \n
* @param	WORD	wXpos \n
*				I : ポップアップ表示X座標 \n
* @param	WORD	wYpos \n
*				I : ポップアップ表示Y座標 \n
*
* @return	void	none \n
*
*/
void WINAPI IPSSSetInputPopwPosition(
					void *pHandle, // 部品ハンドル
					WORD wPosition, // キーボード表示方法
					WORD wXpos,
					WORD wYpos)
{
	RECT rErea,rMine,rFrame;
	rect rectR, rBounds, rectFrame;;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	IPSSGetMyRect(pHandle,&rMine);
	IPSSGetMyFrame(pHandle,&rFrame);
	PNLRect2GenRect( &rMine, &rBounds );
	PNLRect2GenRect( &rFrame, &rectFrame );
	//	ターゲット矩形
	PNLOffsetRect(&rBounds, &rectR, &rectFrame);
	PNLGenRect2Rect(&rectR, &rErea);		// rErea = 部品の矩形位置

#ifdef _LINUX
	if ( wPosition == 0 ){             // 部品の下
		wPosition = 8;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymax);
	} else if(wPosition == 1){			// 部品の上
		wPosition = 9;
		pprgGlobal->setinputpopup(rectR.Xmin, rectR.Ymin);
	} else if(wPosition == 7){			// 直接指定
		pprgGlobal->setinputpopup(wXpos, wYpos);
	}
	pprgGlobal->setinputpopuptype(wPosition);
#else /*LINUX*/
	if ( wPosition == 0 ){             // 部品の下
		wPosition = 8;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymax;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 1){			// 部品の上
		wPosition = 9;
		rErea.left = rectR.Xmin;
		rErea.top = rectR.Ymin;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
#ifdef _WIN32_WCE
		if( pprgGlobal->getmenu() )
			rErea.top += pprgGlobal->getcommandbarheight();
#endif
	} else if(wPosition == 7){			// 直接指定
		rErea.left = wXpos;
		rErea.top = wYpos;
		rErea.right = -1;
		rErea.bottom = -1;
		if ( pprwGlobal != NULL ){
			rErea.left = rErea.left - pprwGlobal->getviewHscrollpos();
			rErea.top = rErea.top - pprwGlobal->getviewVscrollpos();
		}
	}
	pprgGlobal->setinputpopuptype(wPosition);
	pprgGlobal->setinputpopup((short)rErea.left, (short)rErea.top);
#endif /*LINUX*/
}


#ifndef _LINUX /* 00.12.20 ﾏｰｼﾞ(OMRON版本体では、使用していない) */
// 機能		:	OEMモードの判定
//
// 返り値	:	モード(0:INTAPANEL, 1:MOTIONPANEL, 7:NS-Designer)
// 機能説明	:	OEMモードの判定
//
int WINAPI IPSSRcDllGetMode(
					void *pHandle) // 部品ハンドル
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return(pprgGlobal->getoemmode());
}
#endif
/* 2000.10.4 s.nakamura追加
//
//  機能     : SW用のBCD→BIN変換
//
//  返り値   : 1:変換成功  0:変換失敗(wBCDがBCDとして値がおかしい)
//
//  機能説明 : SWに現在セットされている値をバイナリに変換し値を返す
//
//  備考     : 本関数は符号付き1ワードBCD(上位4桁が符号)をshort型のバイナリに変換する。
//
*/
short IPSSPNLConvBcd2BinShortForSW(
	WORD	wBCD,					// 変換元の値
	short	*psResult				// 変換結果を返すエリア
	)
{
	short i;						/* ループカウンタ	*/
	short n[4]={0};					/* 変換用バッファ	*/
	short nVal;						/* 変換後の値を組み立て用バッファ	*/
	short nMinus = 1;				/* マイナスフラグ	*/

	// マイナスの値か検査
	if((wBCD & 0xf000) == 0xf000){
		wBCD &= 0xfff;	/* マイナスの場合最上位桁は0にしておく	*/
		nMinus = -1;
	}

	// バイナリに変換
	for (i=0; i<4; i++) {
		n[i] = wBCD & 0xf;
		if (n[i] > 9) {
			return(0);
		}
		wBCD >>= 4;
	}
	nVal = 0;
	for (i=3; i>=0; i--) {
		nVal = nVal*10+n[i];
	}

	// 結果をセット
	if (psResult != (short *)NULL) {
		if(nMinus == -1) {		/* マイナス?	*/
			*psResult = -(nVal);
		}
		else {
			*psResult = nVal;
		}
	}
	return(1);
}

/* 2000.10.4 s.nakamura追加
//
//  機能     : SW用のBIN→BCD変換
//
//  返り値   : 1:変換成功  0:変換失敗(wBCDの範囲を超えている)
//
//  機能説明 : 指定されたバイナリ値をBCDに変換
//
//  備考     : sBinが9999を超えている場合は、返り値に0を返すとともにpwResultには9999がセットされる
//             sBinが-999を下回る場合は、返り値に0を返すとともにpwResultにはF999がセットされる
//
*/

short IPSSPNLConvBin2BcdShortForSW(
	short	sBIN,					// 変換元の値
	WORD	*pwResult				// 変換結果を返すエリア
	)
{
	int		i;				/* ループカウンタ			*/
	short	sRet = 1;		/* 戻り値					*/
	short	nMinus = 0;		/* マイナスフラグ			*/
	WORD	wBuf;			/* 変換用バッファ(変換元)	*/
	WORD	wVal;			/* 変換用バッファ(変換先)	*/
	WORD	n[4];			/* 変換用バッファ			*/

	// 変換可能範囲かどうかをチェックして超えていれば上下限値でリミット処理
	if (sBIN > 9999) {
		sRet = 0;
		sBIN = 9999;
	}
	else if (sBIN < -999) {
		sRet = 0;
		sBIN = -999;
	}

	// 変換元がマイナスか検査
	if (sBIN < 0) {
		nMinus = -1;
		wBuf = (WORD)(sBIN * (-1));
	}
	else {
		wBuf = (WORD)sBIN;
	}

	// BCDに変換
	for (i = 0; i < 4; i++) {
		n[i] = wBuf % 10;
		wBuf /= 10;
	}
	wVal = 0;
	for (i = 0; i < 4; i++) {
		wVal *= 0x10;
		wVal += n[3-i];
	}

	// マイナスならマイナス符号をつける
	if (nMinus == -1) {
		wVal |= 0xf000;
	}

	// 結果をセット
	if (pwResult != (WORD *)NULL) {
		*pwResult = wVal;
	}

	return(sRet);
}

//
//  機能     : SW用のBCD→BIN変換
//
//  返り値   : 1:変換成功  0:変換失敗(dwBCDがBCDとして値がおかしい)
//
//  機能説明 : SWに現在セットされている値をバイナリに変換し値を返す
//
//  備考     : 本関数は符号付き1ワードBCD(上位4桁が符号)をlong型のバイナリに変換する。
//
short IPSSPNLConvBcd2BinLongForSW(
	DWORD	dwBCD,					// 変換元の値
	long	*plResult				// 変換結果を返すエリア
	)
{
	short i;						/* ループカウンタ	*/
	unsigned long n[8]={0};					/* 変換用バッファ	*/
	long lVal;						/* 変換後の値を組み立て用バッファ	*/
	short nMinus = 1;				/* マイナスフラグ	*/

	// マイナスの値か検査
	if((dwBCD & 0xf0000000) == 0xf0000000){
		dwBCD &= 0x0fffffff;	/* マイナスの場合最上位桁は0にしておく	*/
		nMinus = -1;
	}

	// バイナリに変換
	for (i=0; i<8; i++) {
		n[i] = dwBCD & 0xf;
		if (n[i] > 9) {
			return(0);
		}
		dwBCD >>= 4;
	}
	lVal = 0;
	for (i=7; i>=0; i--) {
		lVal = lVal*10+n[i];
	}

	// 結果をセット
	if (plResult != (long *)NULL) {
		if(nMinus == -1) {		/* マイナス?	*/
			*plResult = -(lVal);
		}
		else {
			*plResult = lVal;
		}
	}
	return(1);
}

//
//  機能     : SW用のBIN→BCD変換
//
//  返り値   : 1:変換成功  0:変換失敗(dwBCDの範囲を超えている)
//
//  機能説明 : 指定されたバイナリ値をBCDに変換
//
//  備考     : sBinが99999999を超えている場合は、返り値に0を返すとともにpdwResultには99999999がセットされる
//             sBinが-9999999を下回る場合は、返り値に0を返すとともにpdwResultにはF9999999がセットされる
//
short IPSSPNLConvBin2BcdLongForSW(
	long	lBIN,					// 変換元の値
	DWORD	*pdwResult				// 変換結果を返すエリア
	)
{
	int		i;				/* ループカウンタ			*/
	short	sRet = 1;		/* 戻り値					*/
	short	nMinus = 0;		/* マイナスフラグ			*/
	DWORD	dwBuf;			/* 変換用バッファ(変換元)	*/
	DWORD	dwVal;			/* 変換用バッファ(変換先)	*/
	DWORD	n[8];			/* 変換用バッファ			*/

	// 変換可能範囲かどうかをチェックして超えていれば上下限値でリミット処理
	if (lBIN > 99999999) {
		sRet = 0;
		lBIN = 99999999;
	}
	else if (lBIN < -9999999) {
		sRet = 0;
		lBIN = -9999999;
	}

	// 変換元がマイナスか検査
	if( lBIN < 0) {
		nMinus = -1;
		dwBuf = (DWORD)(lBIN * (-1));
	}
	else {
		dwBuf = (DWORD)lBIN;
	}

	// BCDに変換
	for (i = 0; i < 8; i++) {
		n[i] = dwBuf % 10;
		dwBuf /= 10;
	}
	dwVal = 0;
	for (i = 0; i < 8; i++) {
		dwVal *= 0x10;
		dwVal += n[3-i];
	}

	// マイナスならマイナス符号をつける
	if (nMinus == -1) {
		dwVal |= 0xf0000000;
	}

	// 結果をセット
	if (pdwResult != (DWORD *)NULL) {
		*pdwResult = dwVal;
	}

	return(sRet);
}

/*
//
// 分類		:	情報
//
// 機能		:	SB/SW のBCD・バイナリモード取得
//
// 返り値	:	0=BIN mode  1=BCD mode
//
// 機能説明	:	SB/SW のBCD・バイナリモードを取得する。
//
// 作成日	:	'00.10.04
//
// 作成者	:	中村伸一郎
//
*/

short IPSSGetSwBcdBinMode(
	void* pHandle)			// (i)部品ハンドル
{
// 2004-04-27	BCD／バイナリフラグ対応
	return 1;
}

/*
//
// 分類		:	情報
//
// 機能		:	指定画面番号の画面ファイルが存在するかチェック
//
// 返り値	:	0=画面ファイルが存在しない  1=画面ファイルが存在する
//
// 機能説明	:	指定画面番号の画面ファイルが存在するかチェックする
//
// 作成日	:	'00.10.06
//
// 作成者	:	中村伸一郎
//
* @todo 1. 2015.03.08 NSV89:高速転送対応（IPCファイル読出し対応）
*/

extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
short IPSSChkScreenExist(
				short nNumber)		// (i) 存在確認したい画面番号
{
	char	sztxtbuf[64];

	/* 00.12.01 add by Nakata */
	if (nNumber >= SYS_MENU_PAGE ) {
		return(1);		/* ｼｽﾃﾑﾒﾆｭｰ画面ﾌｧｲﾙは、必ず存在する		*/
	}

	// todo 1. IPCファイル読出し対応
	// ※シート画面は対象外。この関数でシート画面有無チャックはしない
	PANEL_USER_DLL pudData;
	memset( &pudData,0x00, sizeof(PANEL_USER_DLL));
	pudData.setprgGlobal(pprgGlobalData);
	return IPSSIsExistPage( (void*)&pudData, nNumber );
}

/*
//
// 分類		:	情報
//
// 機能		:	Popup Windowが開いているか調べる
//
// 返り値	:	0:base画面のみ !=0:popupが開いている
//
// 機能説明	:	Popup Windowが開いているか調べる
//
// 作成日	:	'00.10.31
//
// 作成者	:	K.Konomi
//
*/
BOOL WINAPI IPSSPopupOpened(
	void* pHandle)			// (i)部品ハンドル
{
	int i;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	for(i = 1; i < pprgGlobal->getmaxopen(); i++){
		if(pprgGlobal->getchildrunwindow(i) != NULL)
			return TRUE;
	}
	return FALSE;
}
//
//  機能     : 機能部品用のBCD->BIN変換(short)
//
//  返り値   : BIN値
//
//  機能説明 : 指定されたBCDをBINに変換
//
//  備考     : 変換エラー時はfErr=TRUEがセットされる
//
short WINAPI IPSSConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr,short nKeta)
{
	short i,n[4]={0},nVal,nMinus;
	WORD wOrg;

	ASSERT(fErr != NULL);

	*fErr = 1;
	wOrg = wBCD;
	nFlag &= 1;
	nMinus = 1;
	if(wBCD & 0x8000){
		if(nSign){
			if(!nFlag){		/* 最上位4bit=fが符号 */
				if((wBCD & 0xf000) == 0xf000){
					wBCD &= 0xfff;
					nMinus = -1;
				}
			} else {
				wBCD &= 0x7fff;
				nMinus = -1;
			}
		}
	}
	nKeta = (nKeta > 4 ) ? 4: nKeta;
	
	for(i=0;i<4;i++){
		n[i] = wBCD & 0xf;
		if(n[i]>9){
			// APT02-050 BCDで0～9以外であれば全てエラーとする 2002.10.23
			return -1;
		}
		wBCD >>= 4;
	}
	nVal = 0;
	for(i=3;i>=0;i--)
		nVal = nVal*10+n[i];
	*fErr = 0;
	if(nSign && nMinus == -1) return -nVal;
	return nVal;

}
//
//  機能     : 機能部品用のBCD->BIN変換(long)
//
//  返り値   : BIN値
//
//  機能説明 : 指定されたBCDをBINに変換
//
//  備考     : 変換エラー時はfErr=TRUEがセットされる
//
long WINAPI IPSSConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr,short nKeta)
{
	short i,n[8]={0};
	unsigned long ulOrg;
	long lVal,lMinus;

	ASSERT(fErr != NULL);

	*fErr = 1;
	ulOrg = ulBCD;
	nFlag &= 1;
	lMinus = 1;
	if(ulBCD & 0x80000000){
		if(nSign){
			if(!nFlag){		/* 最上位4bitが符号 */
				if((ulBCD & 0xf0000000) == 0xf0000000){
					ulBCD &= 0xfffffff;
					lMinus = -1;
				}
			} else {
				ulBCD &= 0x7fffffff;
				lMinus = -1;
			}
		}
	}
	nKeta = (nKeta > 8 ) ? 8: nKeta;
	for(i=0;i<8;i++){
		n[i] = (short)(ulBCD & 0xf);
		if(n[i]>9){
			// APT02-050 BCDで0～9以外であれば全てエラーとする 2002.10.23
			return -1;
		}
		ulBCD >>= 4;
	}
	lVal = 0;
	for(i=7;i>=0;i--)
		lVal = lVal*10+n[i];
	*fErr = 0;
	if(nSign && lMinus == -1) return -lVal;
	return lVal;

}
#ifdef _LINUX
//
//  機能     : 自分の部品矩形がクリップエリアに完全に入っているか調べる
//
//  返り値   :	1:クリップエリアと交差している
//				0:クリップエリアに全部含まれる(ウィンドウに入りきらないときも含む)
//				-1:まったく含まれていない
//
//  機能説明 : 自分の部品矩形がクリップエリアに完全に入っているか調べる
//				DRAW_ALLで描画時に変化フラグを０にするかを判別するために使う
//				ret=1の時は変化フラグを０にしない。
//  備考     :
//
short WINAPI IPSSCheckMyRectClipped(
	void* pHandle,			//(i)部品ハンドル
	RECT *rBox				//(i)矩形領域
	)
{
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	RECT rClip;
	WIN_STATUS 	winstat;
	AGSWINDOW_SYS *agsGS;

	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL));

	PNLGetAgs( pprwGlobal );
	agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
	if( agsGS == NULL) return -1;

	SetRect( &rClip, agsGS->agsUser.rectClip.left,  agsGS->agsUser.rectClip.top,
						agsGS->agsUser.rectClip.right, agsGS->agsUser.rectClip.bottom );
	if(pprwGlobal){
		//===============================================================
		//[NSV3 Porting]:: rect winstat changes
		//===============================================================

		xw::Rect winstat;								//[NSV3 Porting]
		pprwGlobal->getwnd()->win.GetRect(winstat);		//[NSV3 Porting]
		if(pprwGlobal->getwindowid() == 0){
			if(rClip.left == 0 && rClip.top == 0 && rClip.right >= winstat.width && rClip.bottom >= winstat.height){
				return 0;	// window全表示のときは関係なし
			}
		} else {
			if(rClip.left <= GetSystemMetrics(SM_CXFRAME) && rClip.top <= GetSystemMetrics(SM_CYMINIMIZED)
				&& (rClip.right >= winstat.width-GetSystemMetrics(SM_CXFRAME))
				&& (rClip.bottom >= winstat.height-GetSystemMetrics(SM_CYFRAME))){
				return 0;	// window全表示のときは関係なし
			}
		}
	}

	ASSERT(rBox != NULL);

	if(rBox->left >= rClip.left && rBox->right <= rClip.right &&
		rBox->top >= rClip.top && rBox->bottom <= rClip.bottom){
		return 0;		// 全部内側
	}
	if(rBox->right < rClip.left || rBox->left > rClip.right || rBox->bottom < rClip.top ||
		rBox->top > rClip.bottom){
		return -1;		// 完全に外側
	}
	return 1;	// 交差している
}
/*----------------------------------------------------------------------------------
//
//  機能     : 文字列表示＆入力の表示タイプを返す
//
//  返り値   :	2:ユニコード（UTF8）で入力中
//				1:ユニコード（UTF16）で入力中
//				0:マルチバイトコードで入力中 (default)
//
//  機能説明 : 文字列表示＆入力で現在入力中のコードが何かを返す。
//             OMKeyRで使用する。
//  備考     :
//
------------------------------------------------------------------------------------*/
long WINAPI IPSSGetInputUnicode(
						void *pHandle)			// 部品ハンドル
{
	PPANEL_USER_DLL pudData 		= (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal 	= pudData->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal	=NULL;
	int	i;
	
	for(i = pprgGlobal->getmaxopen() - 1; i >= 0; i--){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getoninput() && pprgGlobal->getchildrunwindow(i)->getcursor()){
			/* 入力中 */
			pprwGlobal = pprgGlobal->getchildrunwindow(i);
			break;
		}
	}
	if(pprwGlobal)
	{
		return (long)(pprwGlobal->getinpunicodeid());
	}
	else {
		/* あってはいけない */
		return (0);
	}
}

#endif
#ifdef _LINUX
// ===========================================================================
/*行数計算関数*/
/*01/07/23 add t.baba*/
// ============================================================================
// @(h) IPSSLINECOUNT.cpp
//

void IPSSLineCount(	int *len,			//最長行の文字数
					int *lines,			//行数
					LPCWSTR pszString)	//文字列
{
int i,		//ループ数
	count,	//文字数
	line,	//行数
	size;	//最長文字列の文字数

	ASSERT(len != NULL);
	ASSERT(lines != NULL);

	/* 行数のカウント */
	count = line = size= *len = *lines = 0;
	for( i=0; *pszString != '\0'; pszString++ ){	//文字があればループ

		/* 改行コード確認 */
		//===============================================================
		//[NSV3 Porting]:: Planio 217 changes
		//===============================================================
		// NSV3 Porting: to check line feed: planio#217
#ifdef _LINUX
		if( *pszString == 0x0a){
#else
		if( *pszString == 0x0d){
#endif
			if( size < count ) size = count;
			line++;
			i=0; count = 0;

			continue;
		} else {
			i++;
		}
		if ( *pszString < 0x00A0 || *pszString == 0xF8F0 ||
			(*pszString >= 0xFF61 && *pszString <= 0xFF9C) ) 	count++;
		else 											count+=2;
	}

	if(i>0 && pszString[i-1]!=0x0d)	// 最後が0dでない時は行数を増やす

		line++;
	if( size < count )				//	最大文字数を決める
		size = count;

	*lines = line;
	*len = size;
}

// ===========================================================================
/*アドレス表示機能改善*/
/*01/07/23 add t.baba*/
// ============================================================================
// @(h) IPSSAPI2.cpp
void IPSSDrawAddress(
				HWND hWnd,				//	ウィンドウハンドル
				AGSWINDOW_SYS *agsGS,	//	GENIFA描画ハンドル
				RECT *r,				//	描画矩形
				TCHAR *pszString )		//	アドレス文字列
{
	rect rClip;									//	クリップ矩形領域保存用
	rect rld;									//	文字列表示領域矩形
	rect rBounds;								//	アドレス表示領域矩形
	rect clip_r = agsGS->agsUser.cliprect;		//	クリップ矩形
	LPTSTR p;									//	文字列
	TEXTATTRIBUTE ta;							//	文字属性
	int lines;									//	行数
	int len;									//	最長文字数

	ASSERT(r != NULL);

	/* 今のクリップ矩形取得 */
	get_clip_rect( agsGS, &rClip );

	//行数、文字数のカウント//
	p = pszString;
	IPSSLineCount( &len, &lines, p);

	//文字表示領域の設定//
	set_rect(&rld,
			(short)r->left+1,
			(short)r->top+1,
#ifdef _UNICODE
			(short)r->left+4+len*8,
#else	//UNICODE
	 		(short)r->left+4+string_width(agsGS,p),
#endif	//UNICODE
#ifdef _LINUX
	 		(short)r->top+(16+2)*lines+1);
#else
			(short)r->top+(char_height(agsGS)+2)*lines+1);
#endif
    clip_rect(agsGS, &rld);

#ifdef _LINUX
	GsLockDctx( agsGS, 0, r->left+1, r->top+1, (r->left+4+len*8)-(r->left+1), (r->top+(16+2)*lines+1)-(r->top+1) );	/*描画の前後はLock－Unlockをかける*/
#endif /*_LINUX*/

	draw_rect( agsGS, &rld, WIN_COLOR_BLUE, WIN_COLOR_WHITE, WIN_COLOR_WHITE, 0, 0);
	//文字描画//
	_stprintf((TCHAR*)ta.szFontName,FONT_NAME_STANDARD);
	ta.nFontPoint = 0x8101;
	ta.wFontStyle = 0;
	ta.bFontColor = LBLUE;
	ta.bBackColor = WIN_COLOR_WHITE;
	ta.wStrikeOut = 0;
	ta.nHPosition = 1;
	ta.nHOffset = 0;
	ta.nVPosition = 0;
	ta.nVOffset = 0;
	rBounds.Xmin = rld.Xmin + 1;
	rBounds.Ymin = rld.Ymin	+ 2;
	rBounds.Xmax = rld.Xmax;
	rBounds.Ymax = rld.Ymax - 2;

	DROW_CAPTION( agsGS, &rBounds, &ta, p );

#ifdef _LINUX
	GsUnlockDctx( agsGS );
#endif /*_LINUX*/


	/* 呼び出し前のクリップ矩形に戻す */
    clip_rect(agsGS, &rClip);
}

#endif


/*2001/08/01 add t.baba (数値キーパッドのテンポラリ入力機能追加) start*/
/*/////////////////////////////////////////////////////////////
//機能		:	テンポラリ入力用画面ID取得					 //
//															 //
//返り値	:	画面ID番号									 //
//															 //
//機能説明	:	RUNで使用している仮想キーボードの画面IDを取得//
/////////////////////////////////////////////////////////////*/
ULONG IPSSGetTenKeybordID(
		VOID	*PnlHandle,					/*RUN共通Global構造体*/
		WORD	wType,						/*キーボードタイプ*/
		_TCHAR	*pszVal)					/*現在の数値*/
{

	ULONG	ulID;							/*画面IDの番号*/
	char	cNum[42];						/*マルチバイト変換数値格納*/
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)PnlHandle)->getprgGlobal();

	if(pprgGlobal->getnumnewinput() == 1){			/*テンポラリ入力画面を使用するなら*/

		switch(wType&0xff)						/*画面タイプの判定(wTypeの下位8ビットを取る)*/
		{
			case 0:		ulID = SYS_TMP_TENKEY_DEC;	break;			/*キーボードタイプが10進数(小)なら画面ID4046を返す*/
			case 1:		ulID = SYS_TMP_TENKEY_HEX;	break;			/*キーボードタイプが16進数(小)なら画面ID4047を返す*/
			case 100:	ulID = SYS_TMP_TENKEY_DEC_LARGE;	break;	/*キーボードタイプが10進数(大)なら画面ID4048を返す*/
			case 101:	ulID = SYS_TMP_TENKEY_HEX_LARGE;	break;	/*キーボードタイプが16進数(大)なら画面ID4049を返す*/
			default:	return(0);
		}

		//ユニコードからマルチバイトへ入力数値を変換し、cNumへ格納
		WideCharToMultiByte(CP_ACP, 40, (WCHAR*)pszVal, -1, cNum, sizeof(cNum), NULL, NULL);

		//===============================================================
		//[NSV3 Porting]:: swap required for tenkey
		//===============================================================
#ifdef _LINUX		//NSV3 porting: swap required for temporary input in TENKEY
		if(!PNLIsSystemMenu(pprgGlobal,-1) ){				//Don't swap if in system menu
			short *cNum_dmy = (short*)cNum;
			for(int i=0;i<(sizeof(cNum)/2);i++)
				cNum_dmy[i] = SWAPWORD(cNum_dmy[i]);
		}
#endif
		VLA_EvntWrite(SMEM_OM_TR, AD_TENKEY_TMP, 20, (short *)cNum);	//現在の数値を$STR940-949にセット

	} else {
		/* 通常テンキー表示  */
		switch(wType&0xff)										//画面タイプの判定(wTypeの下位8ビットを取る)
		{
			case 0:		ulID = SYS_TENKEY_DEC;	break;			//キーボードタイプが10進数(小)なら画面IDSYS_TENKEY_DECを返す
			case 1:		ulID = SYS_TENKEY_HEX;	break;			//キーボードタイプが16進数(小)なら画面IDSYS_TENKEY_HEXを返す
			case 100:	ulID = SYS_TENKEY_DEC_LARGE;	break;	//キーボードタイプが10進数(大)なら画面IDSYS_TENKEY_DEC_LARGEを返す
			case 101:	ulID = SYS_TENKEY_HEX_LARGE;	break;	//キーボードタイプが16進数(大)なら画面IDSYS_TENKEY_HEX_LARGEを返す
			default:	return(0);
		}
	}

	return (ulID);							//ulIDが返り値となる
}
/*2001/08/01 add t.baba (数値キーパッドのテンポラリ入力機能追加) end*/

/*2001/08/02 add t.baba (数値キーパッドのテンポラリ入力機能追加) start*/

/**
*	IPSSDrawCaptionTmpKey
*	テンポラリキーの描画をする関数である \n
* @param	void*	pHandle			I : 部品ハンドル \n
* @param	HWND*	hWnd			I : ウィンドウハンドル \n
* @param	IPSS_CAPTION*	Caption I : 文字列情報構造体 \n
* @param	_TCHAR*	szNum			I : 入力文字 \n
* @param	RECT*	Inside			I : 内接の矩形 \n
* @param	void*	pPartsHandle	I : 入力中部品のﾊﾝﾄﾞﾙ  \n
*
* @return	none \n
* @todo 1.	2007.05.08 きれいなフォント対応 描画文字列を渡す \n
*/
static int WINAPI IPSSDrawCaptionTmpKey(
								void 			*pHandle,		/*部品ハンドル	(I)		*/
								HWND 			hWnd,			/* ウィンドウハンドル(I) */
								IPSS_CAPTION	*Caption,		/*文字列情報構造体	(I)	*/
								_TCHAR			*szNum,			/*入力文字	(I)		*/
								RECT 			Inside,			/* 内接の矩形(I) */
								void			*pPartsHandle	/*入力中部品のﾊﾝﾄﾞﾙ */
								 )
{
	RECT rInput,rDummy,rectFrame;
	AGSWINDOW_SYS *agsGS;
	rect	rInp, rClip, r;
	short	nFont=0;			/* フォント番号			*/

	short	nBackupFontPoint;
	TCHAR	szFontBackup[32];

	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getprwGlobal()));
	ASSERT(Caption != NULL);

	agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
	if( agsGS == NULL )
		return 0;

/* V200-105: 文字サイズは1x1にする  2002.01.12 木村　(S) */
	nBackupFontPoint = Caption->font.nFontPoint;
	Caption->font.nFontPoint = 0x8101;
/* V200-105: 文字サイズは1x1にする  2002.01.12 木村　(E) */
/* APT20-438 文字フォントはstandardにする  2002.03.08 T.Shimizu　(S) */
	lstrcpy( szFontBackup, Caption->font.szFontName );
	_stprintf( Caption->font.szFontName, "%s", "Standard" );
/* APT20-438 文字フォントはstandardにする  2002.03.08 T.Shimizu　(E) */

	/*------------------------------------------------------------------------------
	/// 白枠を描く
	--------------------------------------------------------------------------------*/
	// todo 1.
	int nHeight = IPSSGetFontHeight( pHandle, Caption, szNum );
	rInp.Xmin = (short)Inside.left;
	rInp.Ymin = Inside.top+(Inside.bottom-Inside.top)/2 - nHeight/2-1;
	if(rInp.Ymin < 0) rInp.Ymin = 0;
	rInp.Xmax = (short)Inside.right;
	rInp.Ymax = Inside.top+(Inside.bottom-Inside.top)/2 + nHeight/2+1;
	if(rInp.Ymax > Inside.bottom) rInp.Ymax = (short)Inside.bottom;
	rInput.left = rInp.Xmin;
	rInput.top = rInp.Ymin - 2;
	rInput.right = rInp.Xmax - 2;
	rInput.bottom = rInp.Ymax +2;

	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

 	IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, LWHITE,
					LWHITE,
					0,
					-1,
					-1,
					WHITE);

	/*------------------------------------------------------------------------------
	/// 数値を描画
	--------------------------------------------------------------------------------*/
/*テンキーから数値がはみ出ないように入力範囲を狭くする 2001.12.17 T.Shimizu↓ */
	Inside.right -= 8;
/*テンキーから数値がはみ出ないように入力範囲を狭くする 2001.12.17 T.Shimizu↑ */

	IPSSDrawCaptionEx2(pHandle, hWnd, agsGS, &Inside,
					Caption,		// 文字属性
					szNum,			// 数値
					&nFont,
					-1 );

	// NSV5:カーソルを表示
	IPSSDrawCursor( pPartsHandle, agsGS, szNum, Caption, rDummy, 0 );

/* V200-105: 文字サイズは1x1にする  2002.01.12 木村　(S) */
	//元に戻す
	Caption->font.nFontPoint = nBackupFontPoint;
/* V200-105: 文字サイズは1x1にする  2002.01.12 木村　(E) */
/* APT20-438 文字フォントはstandardにする  2002.03.08 T.Shimizu　(S) */
	lstrcpy( Caption->font.szFontName, szFontBackup );
/* APT20-438 文字フォントはstandardにする  2002.03.08 T.Shimizu　(E) */
	return 1;
}

/*
//
//機能		:	テンポラリ入力ウィンドウ検索
//
//機能説明	:	テンポラリ入力ウィンドウを検索する
//
//返り値	:	検索した部品ハンドル
//
//備考		:
//
*/

#define		TEMP_INPUT_ID	9995	/*入力用部品ID*/
#define		BLACK			0	/*文字色指定*/

void *IPSSTempKeyInputString(
		void 			*pHandle,		/*部品ハンドル	(I)		*/
		IPSS_CAPTION	*Caption,		/*文字列情報構造体	(O)	*/
		_TCHAR			*szNum			/*入力文字	(I/O)		*/
		)
{
	short				j;					/*テンキー画面検索用*/
	short				i;					/*ウィンドウ毎構造体検索用*/
	short				k;					/*入力用部品ID検索用*/
	TCHAR				szWkNum[8];
	PPANEL_DATA 		*pppdTemp;			/*部品データ格納用*/
	PPANEL_RUN_GLOBAL 	pprgGlobal;			/*部品ハンドル取得用*/
	PPANEL_RUN_WINDOW	*pprwGlobalTb;  	/*ウィンドウハンドル取得用*/
	PANEL_USER_DLL  	pudData;			/*ユーザDLLインタフェース構造体*/
	IPPI_DRAW_PARTS 	idpDraw;
	rect 				rInp;
	RECT 				rInput;				/* 内接の矩形 */
	AGSWINDOW_SYS		*agsGS = NULL;		/* Genifaハンドル 2001.09.04 */
	rect				rTempClip;			/* クリップ範囲一時保存領域 2001.09.04 */

	ASSERT(pHandle != NULL);
	ASSERT(Caption != NULL);

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();	/*部品ハンドルからグローバル構造体を取得*/
	pprwGlobalTb = pprgGlobal->getwholechildrunwindow();	/*部品ハンドルから全体外部構造体を取得*/

	/*--------------------------------------------------------------------------
	/// 文字列表示属性セット
	---------------------------------------------------------------------------*/
	Caption->nCaptionAttrH = 1;			/*銘板の位置 横*/
	Caption->nCaptionAttrV = 0;			/*銘板の位置 縦*/
	Caption->font.bFontColor = BLACK;	/*文字色*/

//@	_stprintf(szWkNum, _T("_"));		/*szWkNumに"_"を格納*/
//@	_tcscat(szNum, szWkNum);			/*szNumに"_"を追加*/

	/*--------------------------------------------------------------------------
	/// テンポラリーウィンドウ表示中か確認
	---------------------------------------------------------------------------*/

	for( j = TKEY_WIN_NO; j <= FKEY_WIN_NO; j++){		/*画面検索ループ*/

		if( wincmn->getChild_Dataaddr(j)->child_hwnd ){			/*テンキー画面があるなら*/

			break;										/*ループ終了*/

		}

	}
	if(j >= FKEY_WIN_NO){							/*最後まで画面が見つからなかったら無視*/

		return(NULL);

	}

	/*--------------------------------------------------------------------------
	/// テンポラリーウィンドウ検索
	---------------------------------------------------------------------------*/
	for( i = 0; i<wincmn->getchild_cnt(); i++){		/*ウィンドウ毎構造体検索ループ*/

		if(( pprgGlobal->getchildrunwindow(i) )&& 											/*子ウィンドウデータ配列*/
		   (( pprgGlobal->getchildrunwindow(i)->getwnd() )==( wincmn->getChild_Dataaddr(j)->child_hwnd ))){	/*子ウィンドウデータのハンドルとテンポラリウィンドウのハンドルが等しいなら*/

			if((pprwGlobalTb[i]->getpdpage()) == NULL){
				/* 画面データなし */

				return(NULL);
			} else {

				pppdTemp = pprwGlobalTb[i]->getpdpage();	/*全体画面構造体の画面データ*/
			}
			break;									 	/*ループ終了*/

		}

	}
	if(pppdTemp==NULL) {
		return (NULL);
	}
	/*--------------------------------------------------------------------------
	/// テンポラリーウィンドウ内部品検索
	---------------------------------------------------------------------------*/
	for( k = 0 ; k < (int)pprwGlobalTb[i]->getpfgpage()->nTotalAct; k++ ){	/*部品の画面ファイルヘッダの全動画部品の数だけループ*/

		if(pppdTemp[k]->wID == TEMP_INPUT_ID){				/*画面のIDと入力用部品のIDが等しいなら*/
			/* テンポラリー入力用部品ＩＤあり */

			/*--------------------------------------------------------------------------
			/// 部品ハンドルへ各種情報セット
			---------------------------------------------------------------------------*/
			pudData.setwnd(pprgGlobal->getchildrunwindow(i)->getwnd());			/* Windowsﾊﾝﾄﾞﾙ */
			pudData.setprwGlobal(pprgGlobal->getchildrunwindow(i));			/*テンポラリウインドウ毎構造体*/
			pudData.setprgGlobal(((PANEL_USER_DLL*)pHandle)->getprgGlobal());	/*グローバル構造体*/
			pudData.setpdData(pppdTemp[k]);								/* 部品データ */
			pudData.setpppdPage(pprgGlobal->getchildrunwindow(i)->getpdpage());	/* 画面データ */
			pudData.setpFrame(NULL);
			pudData.setpdTable(NULL);
			pudData.setcellX(0);
			pudData.setcellY(0);
			idpDraw.hWnd = pprgGlobal->getchildrunwindow(i)->getwnd();			/* Windowsﾊﾝﾄﾞﾙ */
			PNLGenRect2Rect(  &pppdTemp[k]->rBounds, &idpDraw.r );		/* 矩形座標 */
			idpDraw.lDispIndex = k+1;		// frame,table以外は自分の次の番号をセット
			pudData.setmessageType(DRAW_CHANGED);
			pudData.setlParam((void*)&idpDraw);

			PNLOffsetRect(&pppdTemp[k]->rBounds, &rInp, NULL);
			rInput.left = rInp.Xmin + 2;
			rInput.top = rInp.Ymin;
			rInput.right = rInp.Xmax;
			rInput.bottom = rInp.Ymax;

/* 現在のクリップ領域は変更しないようにする 2001.09.04 T.Shimizu↓ */
			IPSSGenifaGetAgs( pHandle, &agsGS );
			get_clip_rect( agsGS, &rTempClip );
/* 現在のクリップ領域は変更しないようにする 2001.09.04 T.Shimizu↑ */

			IPSSDrawCaptionTmpKey(
									(void *)&pudData,		/*部品ハンドル	(I)	*/
									pudData.getwnd(),			/* ウィンドウハンドル(I) */
									Caption,				/*文字列情報構造体	(I)	*/
									szNum,					/*入力文字	(I)		*/
									rInput,					/* 内接の矩形(I) */
									pHandle		 );

/* 現在のクリップ領域は変更しないようにする 2001.09.04 T.Shimizu↓ */
			clip_rect( agsGS, &rTempClip );
/* 現在のクリップ領域は変更しないようにする 2001.09.04 T.Shimizu↑ */

			return((void *)&pudData);				/*検索した部品ハンドルを返す*/
		}
		
	}
	return(NULL);

}

/*2001/08/02 add t.baba (数値キーパッドのテンポラリ入力機能追加) end*/


// MODULE   : IsPanelDataChanged
// ABSTRACT : 部品の変化フラグを返す
// FUNCTION : none
// NOTE     :
// RETURN   : 0=変化なし  1=変化あり
// CREATE   : 02-03-18    T.Shimizu
// UPDATE   : none
short WINAPI IPSSIsPartsChanged(
			void *pHandle )		// 部品ハンドル
{
	PPANEL_DATA pPanelData = ((PANEL_USER_DLL*)pHandle)->getpdData();

	if ( pPanelData == NULL ){
		return(0);
	}
	
	return( pPanelData->nChanged );
}
/*
 * 機能:
 *          フリッカ方法種別取得
 *
 * 形式:
 *         WORD WINAPI IPSSGetFlickerType( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           WORD フリッカ方法種別
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         フリッカ方法種別取得0：表示色と反転色を交互に表示
 *         １：表示／非表示を交互に表示２：指定色を表示
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetFlickerType( void *pHandle, WORD wFlickerIndex )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pnlBlink[wFlickerIndex - 1].wFlickerType;
}

/*
 * 機能:
 *          フリッカ指定色取得
 *
 * 形式:
 *         WORD WINAPI IPSSGetFlickerColor( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           WORD フリッカ指定色
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         フリッカ指定色取得 0:
 *							　0以外：プロジェクトフリッカ色
 *
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetFlickerColor(void *pHandle, WORD wFlickerIndex)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pOption->pnlBlinkColor[wFlickerIndex - 1].wBackColorParts;
}

/*
 * 機能:
 *          部品色指定取得
 *
 * 形式:
 *         WORD WINAPI IPSSGetBackColorPartsFlag( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           WORD フリッカ方法種別
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         部品色指定取得	0：指定なし
 *							1: 指定
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetBackColorPartsFlag( void *pHandle, WORD wFlickerIndex )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pnlBlink[wFlickerIndex - 1].nBackColor;
}

/*
 * 機能:
 *          銘板色指定取得
 *
 * 形式:
 *         WORD WINAPI IPSSGetLabelColorPartsFlag( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           WORD フリッカ方法種別
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         銘板色指定取得	0：指定なし
 *							1: 指定
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *           07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetLabelColorPartsFlag( void *pHandle, WORD wFlickerIndex )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pnlBlink[wFlickerIndex - 1].nLabelColor;
}

/*
 * 機能:
 *          銘板フリッカ指定色取得
 *
 * 形式:
 *         WORD WINAPI IPSSGetLabelFlickerColor( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           WORD 銘板フリッカ指定色
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         銘板フリッカ指定色取得 0:
 *							　0以外：プロジェクト銘板フリッカ色
 *
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetLabelFlickerColor(void *pHandle, WORD wFlickerIndex)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pOption->pnlBlinkColor[wFlickerIndex - 1].wLabelColorParts;

}

/*
 * 機能:
 *          銘板・部品の非表示
 *
 * 形式:
 *         WORD WINAPI IPSSGetLabelColorPartsFlag( void *pHandle, WORD wFlickerIndex )
 *
 * 引数:
 *          (i) void *pHandle;					- 部品ハンドル
 *          (i) WORD wFlickerIndex;				- フリッカー番号
 * 戻り値:
 *           銘板・部品の非表示
 * 入力:
 *          void *pHandle;
 *          WORD wFlickerIndex;
 * 出力:
 *          無
 *
 * 機能説明:
 *         銘板色指定取得	0：部品非表示
 *							1: 銘板非表示
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
WORD WINAPI IPSSGetDispType( void *pHandle, WORD wFlickerIndex )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return pprgGlobal->getrunwindow()->getpfgpage()->pnlBlink[wFlickerIndex - 1].nDispType;
}

/*
 * 機能:
 *          PANEL_USER_DLLのnMessageTypeの設定
 *
 * 形式:
 *          void WINAPI IPSSSetFlickerMessageType(void *pHandle, int nMessageType)
 *
 * 引数:
 *          (i) void *pHandle;      - 部品ハンドル
 *          (i) int nMessageType;   - nMessageType Value
 * 戻り値:
 *          void
 * 入力:
 *          void *pHandle;
 *          int nMessageType;
 * 出力:
 *          無
 *
 * 機能説明:
 *         PANEL_USER_DLLのnMessageTypeの設定
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
void WINAPI IPSSSetFlickerMessageType(void *pHandle, int nMessageType)
{
	((PANEL_USER_DLL*)pHandle)->setmessageType( nMessageType );
}

/*
 * 機能:
 *          PANEL_USER_DLLのnMessageTypeの取得
 *
 * 形式:
 *          void WINAPI IPSSSetFlickerMessageType(void *pHandle, int nMessageType)
 *
 * 引数:
 *          (i) void *pHandle;      - 部品ハンドル
 * 戻り値:
 *           int    - nMessageType Value
 * 入力:
 *          void *pHandle;
 * 出力:
 *          int nMessageType;
 *
 * 機能説明:
 *         PANEL_USER_DLLのnMessageTypeの取得
 *
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.1.9   郎希倹   新規作成
 */
int WINAPI IPSSGetFlickerMessageType(void *pHandle)
{
	return ((PANEL_USER_DLL*)pHandle)->getmessageType();
}


// Added by langxj 2007.1.9 <---

/*
 * 機能:
 *          nBlinkを取得
 *
 * 形式:
 *          void* IPSSGetpdDataBlink( void pHandle ) \n
 *
 * 戻り値:
 *           void*	pdData \n
 * 入力:
 *          なし;
 * 出力:
 *
 * 機能説明:
 *       pdData->nBlinkを取得 \n
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.4.23   郎希倹 新規作成
 */

int IPSSGetpdDataBlink( void* pHandle )
{
	PPANEL_DATA	pData = NULL;
	pData = PPANEL_DATA((( PPANEL_USER_DLL )pHandle)->getpdData());
	return	(pData->nBlink);
}

/*
 * 機能:
 *          nBlinkをSET
 *
 * 形式:
 *          void* IPSSSetpdDataBlink( void pHandle, int nBlink ) \n
 *
 * 戻り値:
 *           void*	pdData \n
 * 入力:
 *          なし;
 * 出力:
 *
 * 機能説明:
 *       pdData->nBlinkをSET \n
 *
 * 履歴:
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '07.4.23   郎希倹 新規作成
 */

void IPSSSetpdDataBlink( void* pHandle, int nBlink )
{
	PPANEL_DATA	pData = PPANEL_DATA((( PPANEL_USER_DLL )pHandle)->getpdData());
	pData->nBlink = nBlink;
}


/////////////////////////////////////////////////////////////////////////////
/**
* IPSSDispFlickerSaftyの説明（二度押しフリッカ対応）\n
* フリッカNoにより設定された範囲を反転表示する
*
* @param void			*pHandle		I:部品ハンドル
* @param AGSWINDOW_SYS	*agsGS			I:描画ハンドル（Genifaハンドル）
* @param RECT			*rBounds		I:部品矩形
* @param RECT			*pInside		I:部品の周辺枠内部矩形
* @param RECT			*prectFrame		I:フレーム領域
* @param int			nType			I:図形タイプ(0:矩形 1:円)
* @param WORD			wFlickerIndex	I:フリッカNo
*
* @return   なし \n
*
* @todo 1. 2005.02.10 [WinRun] テストラン クラス化 \n
* @note 2005.03.04 [WinRun] ちらつき防止 \n
* @note 2005.03.19 [WinRun] ソース統合 \n
*/
void WINAPI IPSSDispFlickerSafty(
						void *pHandle, // 部品ハンドル
						AGSWINDOW_SYS *agsGS, // GENIFAハンドル
						RECT *rBounds, // 矩形領域
						RECT *pInside, // 矩形内部領域
						RECT *prectFrame, // フレーム領域
						int nType) // 図形タイプ(0:矩形、1:円形)
{
	rect rBorder = {0};
	rect rInside = {0};
	WORD wBlinkType = 0;
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

#ifdef _LINUX
	/* [フリッカ修正のためOS-9の場合,色数を255に変更可能とした] */
	short	nXorNo = 0xFF;
#else
	short	nXorNo = 15;
#endif

	PNLRect2GenRect( rBounds, &rBorder );
	// 補正
	rBorder.Xmax--;
	rBorder.Ymax--;
	PNLRect2GenRect( pInside, &rInside );
#ifdef FLICKER_TEST
	rInside.Xmax--;
	rInside.Ymax--;
#endif
	if( prectFrame != NULL ){
		if(prectFrame->left==0 && prectFrame->top==0 && prectFrame->right==0 && prectFrame->bottom==0)
			;		// 2000.2.9 Bugfix
		else {
			rBorder.Xmin += (short)prectFrame->left;
			rBorder.Ymin += (short)prectFrame->top;
			rBorder.Xmax += (short)prectFrame->left;
			rBorder.Ymax += (short)prectFrame->top;
			rInside.Xmin += (short)prectFrame->left;
			rInside.Ymin += (short)prectFrame->top;
			rInside.Xmax += (short)prectFrame->left;
			rInside.Ymax += (short)prectFrame->top;
			if(rBorder.Xmax < (short)prectFrame->left || rBorder.Xmin > (short)prectFrame->right ||
				rBorder.Ymax < (short)prectFrame->top || rBorder.Ymin > (short)prectFrame->bottom ){
				return;		// 00.11.11 K.Konomi 完全にエリア外
			}
			// 2000.2.7 Frame内のクリップ処理追加
			if(rBorder.Xmin < (short)prectFrame->left) rBorder.Xmin = (short)prectFrame->left;
			if(rBorder.Ymin < (short)prectFrame->top) rBorder.Ymin = (short)prectFrame->top;
			if(rBorder.Xmax > (short)prectFrame->right) rBorder.Xmax = (short)prectFrame->right;
			if(rBorder.Ymax > (short)prectFrame->bottom) rBorder.Ymax = (short)prectFrame->bottom;
		}
	}

	push_graphics( agsGS );
	clip_rect( agsGS, &rBorder );

	// lock-unlockは部品単位で行う 2000.06.27
	GsLockDctx( agsGS, 0, rBorder.Xmin, rBorder.Ymin, rBorder.Xmax-rBorder.Xmin, rBorder.Ymax-rBorder.Ymin );
#ifdef _LINUX
	drw_gdc_sync( agsGS->drwctx );	/* APT03-091 ﾌﾘｯｶ前に待つ */
#endif
	pen_size(agsGS, 1, 1 );
	if( nType == 0 ) {
		draw_rect( agsGS, &rInside, -1, nXorNo, nXorNo, 1, agsXOR );
	} else if( nType == 1 ) {
		draw_oval( agsGS, &rInside, -1, nXorNo, nXorNo, 1, agsXOR );
	}

	pop_graphics( agsGS );

	// lock-unlockは部品単位で行う 2000.06.27
	GsUnlockDctx( agsGS );
}

/////////////////////////////////////////////////////////////////////////////
/**
* IPSSDispShapeSaftyの説明（図形の描画処理）\n
* 指定された図形種別で図形を描画する
* 図形共通構造体のオプション設定により立体枠、影の描画を行なう
*
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param rect				*rB			I:図形の外接矩形
* @param WORD				wShapeType	I:図形種別\n
*										ACT_POLY (104):多角形\n
*										ACT_PIE  (105):扇型\n
* @param PPANEL_SHAPE		pPnl		I:図形共通構造体
* @param RECT			*prectFrame		I:フレーム領域
*
* @return なし
*
*/
void WINAPI IPSSDispShapeSafty(void* pHandle, RECT *rBounds,WORD wShapeType,PPANEL_SHAPE pPnl, RECT* prectFrame )
{
	// 2007.02.21 [NSV700]引数チェック追加
	if(  pPnl == NULL ){
		return;
	}

	PPANEL_DATA ppdOrg = NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	AGSWINDOW_SYS *agsGS = NULL;
	PPANEL_USER_DLL		pudData		= NULL;
	rect rB ;

	PNLRect2GenRect( rBounds, &rB );
	pudData = ( ( PPANEL_USER_DLL )pHandle );
	pprgGlobal = pudData->getprgGlobal();
	ppdOrg = pudData->getpdData();
	agsGS = pudData->getprwGlobal()->getgsGlobal();

	rect rBound = {0},rShadow = {0};
	RECT r = {0},rIn = {0};
	PANEL_USER_DLL hHandle;
	short	nGrow = 0;				/* 図形サイズ戻す用 */

	short	nXorNo   = 0xFF;
	short	nXorLine = 0xFF;

#ifdef _LINUX
	ASSERT(pPnl != NULL);
	ASSERT(rB != NULL);
#endif /* LINUX */

	short nParaFill = 0;							/// 部品全体を塗りつぶさない(0以下)塗りつぶす（0以上）

	if( prectFrame != NULL ){
		if(prectFrame->left==0 && prectFrame->top==0 && prectFrame->right==0 && prectFrame->bottom==0)
			;		// 2000.2.9 Bugfix
		else {
			rB.Xmin += (short)prectFrame->left;
			rB.Ymin += (short)prectFrame->top;
			rB.Xmax += (short)prectFrame->left;
			rB.Ymax += (short)prectFrame->top;
			if(rB.Xmax < (short)prectFrame->left || rB.Xmin > (short)prectFrame->right ||
				rB.Ymax < (short)prectFrame->top || rB.Ymin > (short)prectFrame->bottom ){
				return;		// 00.11.11 K.Konomi 完全にエリア外
			}
			// 2000.2.7 Frame内のクリップ処理追加
			if(rB.Xmin < (short)prectFrame->left) rB.Xmin = (short)prectFrame->left;
			if(rB.Ymin < (short)prectFrame->top) rB.Ymin = (short)prectFrame->top;
			if(rB.Xmax > (short)prectFrame->right) rB.Xmax = (short)prectFrame->right;
			if(rB.Ymax > (short)prectFrame->bottom) rB.Ymax = (short)prectFrame->bottom;
		}
	}

	push_graphics( agsGS );
	clip_rect( agsGS, &rB );
	// lock-unlockは部品単位で行う
	GsLockDctx( agsGS, 0, rB.Xmin, rB.Ymin, rB.Xmax-rB.Xmin, rB.Ymax-rB.Ymin );
#ifdef _LINUX
	drw_gdc_sync( agsGS->drwctx );	/* ﾌﾘｯｶ前に待つ */
#endif

	if(pPnl->para.nShadow){
		/// 影つき
		memcpy(&rShadow,&rB,sizeof(rect));
		memcpy(&rBound,&rB,sizeof(rect));
		short nWidth = pPnl->para.nOptWidth;
		switch(pPnl->para.nShadowDir){
		case 0:		// 左上
			rShadow.Xmax -= nWidth;
			rShadow.Ymax -= nWidth;
			rBound.Xmin += nWidth;
			rBound.Ymin += nWidth;
			break;
		case 1:		// 右上
			rShadow.Xmin += nWidth;
			rShadow.Ymax -= nWidth;
			rBound.Ymin += nWidth;
			rBound.Xmax -= nWidth;
			break;
		case 2:		// 左下
			rShadow.Ymin += nWidth;
			rShadow.Xmax -= nWidth;
			rBound.Xmin += nWidth;
			rBound.Ymax -= nWidth;
			break;
		case 3:		// 右下
			rShadow.Xmin += nWidth;
			rShadow.Ymin += nWidth;
			rBound.Xmax -= nWidth;
			rBound.Ymax -= nWidth;
			break;
		}

		r.left = rBound.Xmin;
		r.right = rBound.Xmax;
		r.top = rBound.Ymin;
		r.bottom = rBound.Ymax;
	} else {
		/// 影なし
		hHandle.setprgGlobal(pprgGlobal);
		hHandle.setprwGlobal(pprwGlobal);
		r.left = rB.Xmin;
		r.right = rB.Xmax;
		r.top = rB.Ymin;
		r.bottom = rB.Ymax;

		IPSSDrawBox(
			&hHandle, // 部品ハンドル
			NULL, // ウィンドウハンドル
			NULL, // GENIFA描画ハンドル
			&r, // 描画矩形領域
			&rIn, // 内部矩形エリア格納用
			(wShapeType==ACT_OVAL)? (IPSS_OVAL_GROUP):(IPSS_RECT_GROUP), // 描画タイプ
			-1, // メインカラー (-1:描画なし)
			-1, // サブカラー (-1:描画なし)
			0, // 枠の幅
			pPnl->para.bOptCol1, // 左上描画色 (-1:描画なし)
			pPnl->para.bOptCol2, // 右下描画色 (-1:描画なし)
			(pPnl->para.n3DOutline)? pPnl->para.bOptCol3:-1); // 縁描画色 (-1:描画なし)
		PNLRect2GenRect( &rIn, &rBound );
	}

	/*************************************************************************/
	/* 図形の線の幅とスタイルを設定 */
	pen_dash_win(agsGS,0);
	pen_size(agsGS,0,0);

	/*************************************************************************/
	/* 図形の描画 */
	switch(wShapeType){
	case ACT_POLY:		// 多角形
		{
			poly pl;
			point pts[MAX_SHAPE_POINTS];
			pl.num_pts = pPnl->shape_data.data.is_poly.num_pts;
			pl.pts = pts;
			memcpy(pts,pPnl->shape_data.data.is_poly.pts,pPnl->shape_data.data.is_poly.num_pts*sizeof(point));
			offset_poly(&pl,rB.Xmin,rB.Ymin);
			if(pPnl->para.nShadow || pPnl->para.bPenWidth > 1)	// 2000.2.13
				map_poly(&pl,&rB,&rBound);
			if(pPnl->para.nFill == -1){
				int i;
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx );
#endif
				pen_color(agsGS,15);

				move_to(agsGS,pts[0].X,pts[0].Y);
				for(i=1;i<pl.num_pts;i++){
					line_to(agsGS,pts[i].X,pts[i].Y);
				}
				line_to(agsGS,pts[0].X,pts[0].Y);
			} else {
				draw_poly(agsGS, &pl,nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
			}
		}
		break;
	case ACT_PIE:		// 扇形
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		drw_gdc_sync( agsGS->drwctx );
#endif
		draw_pie(agsGS, &rBound,
			pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
		break;
	default:
		break;
	}

	pop_graphics( agsGS );
	// lock-unlockは部品単位で行う 2000.06.27
	GsUnlockDctx( agsGS );
}


#ifdef _LINUX
short	IPSSgetnumnewinput(){
	extern PPANEL_RUN_GLOBAL	pprgGlobalData;

	return	pprgGlobalData->getnumnewinput();
}
#endif
