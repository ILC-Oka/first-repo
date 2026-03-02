/** @file
	@brief 取得用Finsレスポンスバッファクラス
*/

#ifndef  ___RUN_RESOPNSE_BUF_H___
#define  ___RUN_RESOPNSE_BUF_H___

#include "RunMemory.h"
#include "CNSError.h"

/** @class
	@brief 取得用Finsレスポンスバッファクラス
*/
class RunResponseBuf {
public:
	///コンストラクタ
	RunResponseBuf(){
		err[0] = new CNSError;
		err[1] = new CNSMacroError;
	}
	///デストラクタ
	~RunResponseBuf(){
		err[0]->destroy();
		err[1]->destroy();
		memory.destroy();
		delete err[0];
		delete err[1];
	}
	///レスポンスデータの取得
	///@param id [in] 取得ID（取得するデータの位置（チャネル単位））
	///@param data [out] 取得データ格納バッファ
	///@param proc [in] プロセスID
	bool read(unsigned short id, BYTE* data, int proc) {
		if (proc == 0 && false == memory.isRegist() && !memory.getHlk()) return false;
		bool ret = memory.get(id, data, proc);
		return ret;
	}
	///エラー情報の取得
	///@param _mode [in] コマンドモード(0:非マクロ通信、1:マクロ通信)
	///@param _data [out] エラー情報格納バッファ
	///@param proc [in] プロセスID
	bool getError(int _mode, respCode* _data, int proc){
		if(_mode < 0 || _mode > 1 ) return false;
		if (proc < 0 || proc >=MAX_PROC_NUM) return false;
		if (_mode == 1 && proc == 0){
			while (err[0]->get(_data, proc));
		}
		if (err[_mode]->get(_data, proc)){
			if (ID_RUN_FOR_CPROC == proc){
				/// up onecycleflag
				memory.setAllGotSign();
			}
			return true;
		} else {
			return false;
		}
	}
	///エラー処理の終了を通知する。
	///@param _mode [in] コマンドモード(0:非マクロ通信、1:マクロ通信)
	void endErrorProc(int _mode){
		if(_mode < 0 || _mode > 1 ) return;
		err[_mode]->clear();
		return;
	}
	/**
		@brief 共有メモリのクリア
	*/
	void clear() {
		memory.resetCommandID();
		memory.clear();
	}
	/**
		@brief モニタ登録を共有メモリに通知する
	*/
	int regist() {
		return memory.registRunMonitor();
	}
	bool isRegist(){return memory.isRegist();}
	bool hasAllResult() {return memory.hasAllResult();}
	/**
		@brief 優先キュー内の投入待ちコマンド数を取得する
	*/
	unsigned short getQRequestCount(){return memory.getPriorReqCount();};
	/**
		@brief 自動復帰中のコマンド停止フラグをセットする
		@param flg [in] true:停止/false:続行
	*/
	void setStopAutoRetryCommandFlag(bool flg){memory.setStopCommandFlag(flg);};
	/**
		@brief 通信プロセスより通知されたエラー情報をキャンセルする
		@param proc [in] procID 自プロセスID
	*/
	bool cancelErrNotice(int proc){
		if (proc < 0 || proc >=MAX_PROC_NUM) return false;
		respCode _data;
		return err[0]->get(&_data, proc);
	}
	
	/**
		@brief モニター停止処理終了通知を取得する(MONSTOP)
		Cprocからの終了通知を受け取るのみなので通知を受け取ったらFalseに戻しておく
	*/
	bool getCprocStopMonitorNotice(){
		bool notice = memory.getStopMonitorNotice();
		if( notice == true ){
			memory.setStopMonitorNotice(false);
		}
		return notice;
	};

	void setTagCmpStartSignal(bool flag){
		memory.setTagCmpStartSignal( flag );
	}
	bool getTagCmpStartSignal(){
		return  memory.getTagCmpStartSignal();
	}
	/**
		@brief PLCの値をSBSWに反映するためのフラグを落とす
	*/
	void resetSBSWInitialFlg( void ){
		memory.setSBSWInitialFlg( false );
	}
	void setSBSWInitialFlg( bool flg ){
		memory.setSBSWInitialFlg( flg );
	}
	bool getSBSWInitialFlg( void ){
		return memory.getSBSWInitialFlg();
	}
	
	/**
		@brief タイムアウトしているホストがいるかどうかチェックする
		@note. 2011.02.15 [APT10-051] 通信エラー中にパスワードダイアログが表示されない
	*/
	bool getTimeOutCheck(){
		return  memory.getTimeOutCheck();
	}

private:
	RunMemory memory;  ///< 共有メモリアクセスオブジェクト
	CNSComError *err[2];      ///< エラー情報オブジェクト
};

#endif //___C_RESOPNSE_BUF_H___
