/**
	@file Translator.h
	@brief Fins=>TCPメッセージ変換用の定義
 *
 *  Created on: 2011/01/26
 *      Author: aimnext
 */

#ifndef TRANSLATOR_H_
#define TRANSLATOR_H_

#include "CommonDef.h"
#include "ApEtn.h"
#include "mytcp.h"
#include "myfins.h"

/**
	@class ITranslator
	@brief 翻訳実行クラスのインタフェース
*/
class ITranslator {
public:
	static const int FINSMESSAGE_NOT_FOUND = -0xf0;
	ITranslator(){}
	virtual ~ITranslator(){}

	virtual long translate(APETNBuffer* rsp, FinsMessageArray &fins) = 0;
};

/**
	@class TranslatorFactoryBase
	@brief Abstruct Factory Abstruction
*/
class TranslatorFactoryBase {
public:
	TranslatorFactoryBase(){}
	ITranslator &createInstance(int hostNo, APETN_PDUTYPE type) { return create(hostNo, type); }
	void deleteInstance(ITranslator& obj) { delete &obj; }
	virtual ~TranslatorFactoryBase(){}

protected:
	virtual ITranslator &create(int hostNo, APETN_PDUTYPE type) = 0;
};

/**
	@class TranslatorFactory
	@brief Abstruct Factory
*/
class TranslatorFactory : public TranslatorFactoryBase {
public:
	TranslatorFactory(){}
	~TranslatorFactory(){}

protected:
	ITranslator &create(int hostNo, APETN_PDUTYPE type);
};

/**
	@class NullTranslator
	@brief 不正な情報により作られるインスタンスクラス
*/
class NullTranslator : public ITranslator {
public:
	NullTranslator(){}
	long translate(APETNBuffer* tcp, FinsMessageArray &fins) { return 0x0401; }  ///未定義コマンド;
	void deleteInstance(ITranslator& obj) {  }
	~NullTranslator(){}
};


#endif /* TRANSLATOR_H_ */
