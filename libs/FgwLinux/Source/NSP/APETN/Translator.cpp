/**
	@file Translator.cpp
	@brief Fins<=>TCPメッセージ変換オブジェクト作成
*/
#include "myfins.h"
#include "Translator.h"
#include "Mdbs2FinsTranslator.h"
#include "Fins2MdbsTranslator.h"
#include "SharedData.h"
#include <finspdu.h>
#include <FinsResp.h>

/**
	@brief Fins<=>TCPメッセージ変換オブジェクト作成
	@param hostNo [in] ホスト番号
	@param type [in] 変換方向(REQUEST or RESPONSE)
	@return メッセージ変換オブジェクトのインスタンス
*/
ITranslator &TranslatorFactory::create(int hostNo, APETN_PDUTYPE type)
{
	ITranslator *obj = NULL;
	switch(SD->getProtocol(hostNo)) {
	case 35:  ///modbusTCP
		if (type == APETN_RESPONSE) {
			obj = new Mdbs2FinsTranslator();
		} else if (type == APETN_REQUEST) {
			obj = new Fins2MdbsTranslator();
		}
	}
	if (!obj) {
		obj = new NullTranslator();
	}
	return *obj;	
}
