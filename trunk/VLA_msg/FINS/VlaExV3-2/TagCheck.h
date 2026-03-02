// ============================================================================
// @(h) TagCheck.h 		ver 00.00 ( 2008.02.07 Nobuhiro Ii )

// @(s)
// Ethernet IP通信のタグ通信機能で、PLC側のTag ListとNS側のTag Listが異なったとき
// System Menuから解決に行きます。
// 本ファイルはその時に使用されるdefine等を集めたヘッダファイルです。
//
// 2008.02.07 作成
//
// ============================================================================

#ifndef	_TGCHK_ALREADY_DEFINED
#define	_TGCHK_ALREADY_DEFINED

// ==========================================================================
//	define
// ==========================================================================
/// タグ照合状態
#define	TGCHK_FINISHED						0			// タグ照合が終了しました／再照合の必要がありません。
#define	TGCHK_NOTYET_FINISHED				-1			// タグ照合が未終了です／再照合の必要があります。
#define	TGCHK_TRY_AGAIN						-2			// IOMエリアのタグ照合が未終了です／再照合の必要があります。

/// tgChkGetErrorStatus()のreturn value。BYTEにした時、必ず最上位bitが立つ値にしてください。
#define	TGCHK_STATUS_OK						0x80		// とりあえず、OKのときに使用します。
#define	TGCHK_STATUS_ERROR					0x81		// とりあえず、エラーのときに使用します。
#define	TGCHK_STATUS_PARAM_ERROR			0x82		// 引数が間違っていた時のエラー
#define	TGCHK_STATUS_HOST_IS_DOWNLOADED		0x83		// ホスト側の設定を書き換え中のときに使用します。
#define	TGCHK_STATUS_AUTO_RECOVERY			0x84		// 通信エラーが発生したが自動復帰モードが設定されていた場合に使用します。（この場合、タグ照合結果を表示せずに通常運転に戻ります。）
#define	TGCHK_STATUS_REFRESH_TIMEOUT		0x85		// リフレッシュが一定回数を越えた場合に使用します。タグ照合に行ったまま戻らなくなるのを防ぐためです。

/// 画面表示関連
#define	TGCHK_LENGTH_OF_HOST_NAME			12			// とりあえず照合中に表示するホスト名の長さを12文字とします。
#define	TGCHK_PROGRESS_FINISHED				100			// 終了時の進捗度合い。
#define	TGCHK_COMM_STATUS_STR_SIZE			32			// タグ照合中の通信状態表示文字数。

/// ホスト関連
#define	TGCHK_MAX_NUMOF_HOST				100			// ホストの登録可能個数は100個。（ツールで制限）
#define	TGCHK_INIT_ALL_HOST					0			// 全てのホストのタグリストを初期化する場合のID。
#define	TGCHK_FIRST_HOST_INDEX				0			// 最初にタグ解決を行うホストを指定する。ホストID配列のindex。

/// TrendProcと同期を取るための各state
#define	TGCHK_STATE_STARTUP					-1			// 起動時のタグ照合時
#define	TGCHK_STATE_NOCHECK					0			// 通常運転時（タグ照合無し）
#define	TGCHK_STATE_CHECKING				1			// 通常タグ照合時
#define	TGCHK_STATE_WAITING_TREND			2			// タグ照合終了してTrendProcのモニタ再登録終了を待つ時
#define	TGCHK_STATE_TREND_IS_DEAD			3			// 何らかの原因でTrendProcが終了してしまった時

/// TrendProcと同期を取るためのdefine
#define	TGCHK_TREND_IS_NOT_YET_CHECKED		0			// Trendが動作しているかどうか未確認の時
#define	TGCHK_TREND_IS_WORKING				1			// 確認後、Trendが動作している時
#define	TGCHK_TREND_IS_NOT_WORKING			2			// 確認後、Trendが動作してない時

/// タグ個数チェック用define
#define	TGCHK_NOT_NECESSARY					0			// タグ設定が無いので、タグ解決を行う必要が無い時
#define	TGCHK_NECESSARY						1			// タグ設定があり、タグ個数が許容範囲内の時
#define	TGCHK_TOO_MANY_TAGS					2			// タグ設定はあるが、タグ個数が許容範囲を超えている時
#define	TGCHK_TAG_IS_NOT_SUPPORTED			3			// タグ設定はあるが、ハードウエアがタグ変数をサポートしていない
#define	TGCHK_PROJECT_DATA_IS_NOT_FOUND		4			// 画面データが見つからなかった時（途中でフォーマットされた場合等）
#define	TGCHK_REFRESH_TIMEOUT				5			// リフレッシュ回数が一定回数を越えた時

/// タグ照合関連通信エラーID
#define	TGCHK_COMM_NO_ADDITION				0x00		// Additionalが無い時の値
#define	TGCHK_COMM_REVISION_ERROR			0x0C		// Revision IDエラーの場合の値
#define	TGCHK_COMM_OBJECT_STATE_CONFLICT_ERROR		0x0C	// Host設定変更中エラーの場合の値（RevisionIDエラーと同じGenでも、コマンドによって意味が変わるため、defineは分けています。）
#define	TGCHK_COMM_HOST_IS_DOWNLOADED_ERROR_SUB_H	0x80	// Host設定変更中エラーの場合の、Additional値のHの値(0xHHLL)
#define	TGCHK_COMM_HOST_IS_DOWNLOADED_ERROR_SUB_L	0x10	// Host設定変更中エラーの場合の、Additional値のLの値(0xHHLL)
#define	TGCHK_COMM_HOST_DB_IS_BROKEN_ERROR_SUB_H	0x80	// Host側タグDBが壊れているエラーの場合の、Additional値のHの値(0xHHLL)
#define	TGCHK_COMM_HOST_DB_IS_BROKEN_ERROR_SUB_L	0x11	// Host側タグDBが壊れているエラーの場合の、Additional値のLの値(0xHHLL)

/// マクロ用ステータス
#define	TGCHK_MACRO_OK						0x00		// マクロコマンドの場合に、上位アプリに通信OKだったということを知らせるためのID。現在はRevisionIDエラーを検出するためにのみ使用されています。
#define	TGCHK_MACRO_REVISION_ERROR			0x0C		// マクロコマンドの場合に、上位アプリにRevisionIDエラーだということを知らせるためのID。（RevisionIDエラーと同じ値にしています。）

/// 次ホスト照合関連
#define	TGCHK_FIRST_HOST_CHECK				0			// 初めてそのホストに対して照合をかける場合の値
#define	TGCHK_NEXT_HOST_CHECK				1			// 次のホストに対して照合をかける場合の値
#define	TGCHK_SAME_HOST_CHECK				2			// 前と同じホストに対して再照合をかける場合の値
#define	TGCHK_NEXT_BUTTON_DISAPPEAR			0			// タグ照合結果表示画面で次ホスト照合ボタンを非表示にしたい時の値
#define	TGCHK_NEXT_BUTTON_APPEAR			1			// タグ照合結果表示画面で次ホスト照合ボタンを表示したい時の値

/// リフレッシュタイムアウト関連
#define	TGCHK_REFRESH_MAX_COUNT				30			// 30回リフレッシュが連続して呼ばれたらタイムアウトとする。
#define	TGCHK_REFRESH_MAX_COUNT_FOR_NEX		300			// 300回（5分）リフレッシュが連続して呼ばれたらタイムアウトとする。

/// 汎用define
#define	TGCHK_BYTE_MASK						0x000000FF	// 0xFFでマスクしたい時に使用するdefine。
#define	TGCHK_WORD_MASK						0x0000FFFF	// 0xFFFFでマスクしたい時に使用するdefine。
#define	TGCHK_BYTE_WORD_MASK				0x00FFFFFF	// 0xFFFFFFでマスクしたい時に使用するdefine。
#define	TGCHK_BYTE_SHIFT					8			// 8bitシフトしたい時に使用するdefine。
#define	TGCHK_WORD_SHIFT					16			// 16bitシフトしたい時に使用するdefine。
#define	TGCHK_BYTE_AND_WORD_SHIFT			24			// 24bitシフトしたい時に使用するdefine。


// ==========================================================================
//	関数宣言
// ==========================================================================
/** システムメニューから呼ばれるインターフェース関数 */
extern	void	TgChkStartTagCheck(void*);
extern	void	TgChkRefreshTagCheck(void*);

/** 実際にタグ解決処理を行う関数 */
extern	void	PNLTgChkDeleteTagCheckResult();
extern	int		PNLTgChkGetHostAndSendTagCheckCommand(void*);
extern	int		PNLTgChkCheckProgressAndUpdatePanel(void*);

/** 通信エラー発生時に呼ばれる関数 */
extern	void	PNLTgChkSetCommunicationError(int);
extern	int		PNLTgChkGetCommunicationError();

/** 起動時に呼ばれる関数 */
extern	int		PNLCheckTagList();

/** タグ名を取得するための関数 */
extern	int		PNLTgChkGetTagNameById(int, unsigned long, char*, int );

/** マクロ通信結果を取得するための関数 */
extern	int		PNLTgChkGetMacroResult();
extern	void	PNLTgChkSetMacroResult(int);

#endif	// _TGCHK_ALREADY_DEFINED
// 2重定義されて困るものはこのendifより上で定義してください。
