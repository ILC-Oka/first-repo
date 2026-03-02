/**
	@file Fins2MdbsTranslator.h
	@brief Fins=>modbus変換
 *
 *  Created on: 2011/01/26
 *      Author: aimnext
 */

#ifndef FINS2MDBSTRANSLATOR_H_
#define FINS2MDBSTRANSLATOR_H_

#include "Translator.h"

/**
	@class Fins2MdbsTranslator
	@brief Fins=>Modbus変換用クラス
*/
class Fins2MdbsTranslator : public ITranslator {

public :
	Fins2MdbsTranslator(){}
	virtual ~Fins2MdbsTranslator(){}

	virtual long translate(APETNBuffer* dst, FinsMessageArray &fins);
};

#endif /* FINS2MDBSTRANSLATOR_H_ */
