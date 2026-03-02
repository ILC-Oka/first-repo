/** @file
	@brief イベント生成クラス・宣言部
*/
#ifndef  ___EVENTCTRL_H___
#define  ___EVENTCTRL_H___

#include <memory.h>

/** @class
	@brief イベント生成クラス
	現状は静的に保持して使用
*/
class EventCtrl{
public:
	///コンストラクタ
	///@param eventDisc [in] イベント識別子
	EventCtrl(char* eventDisc){
#ifndef NO_USE_ERROR_EVENT
		error_code err = _os_ev_creat(-1, 1, MP_WORLD_ACCESS, 
										&eventId, eventDisc, 0, MEM_ANY);
		if (err != 0) {
			 err = _os_ev_link(eventDisc, &eventId);
		}
#endif
	}
	event_id create(char* eventDisc){
		event_id id;
		error_code err = _os_ev_creat(-1, 1, MP_WORLD_ACCESS, 
										&id, eventDisc, 0, MEM_ANY);
		if (err != 0) {
			 err = _os_ev_link(eventDisc, &id);
		}
		return id;
		
	}
	///イベント待ち
	///@param id [in] イベントID
	void wait(event_id _id){
	    int32       value;
		signal_code signal;
		int32 ev_min = 1;
		int32 ev_max = 100;
		error_code err;
		do {
			err = _os_ev_wait(_id, &value, &signal, ev_min, ev_max);
			// signalと同時にeventを受信していることがあるのでチェックする
			if(ev_min <= value && value <= ev_max) break;
		} while (err != 0);
	}
	///イベント待ち
	void wait(){
		wait(eventId);
	}
	///イベント送信
	///@param id [in] イベントID
	void send(event_id _id){
		int32       value;
		error_code ret = _os_ev_signal(_id, &value, 0);
		if (ret != 0) return;  //@todo エラー時にどうする？？？
	}
	///イベント送信
	void send(){
		send(eventId);
	}
	///イベント送信
	void clear(){send();}
	///デストラクタ
	~EventCtrl(){
		_os_ev_unlink(eventId);
	}
private:
	event_id  eventId;
};

#endif //___EVENTCTRL_H___
