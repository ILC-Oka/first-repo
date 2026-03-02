/**
	@file Mdbs2FinsTranslator.h
	@brief Modbus=>Fins変換
 *
 *  Created on: 2011/01/26
 *      Author: aimnext
 */

#ifndef MDBS2FINSTRANSLATOR_H_
#define MDBS2FINSTRANSLATOR_H_

#include "Translator.h"

/**
	@class Mdbs2FinsTranslator
	@brief Modbus=>Fins変換用クラス
*/
class Mdbs2FinsTranslator : public ITranslator {

public :
	Mdbs2FinsTranslator(){}
	virtual ~Mdbs2FinsTranslator(){}

	virtual long translate(APETNBuffer* src, FinsMessageArray &fins);
};

#endif /* MDBS2FINSTRANSLATOR_H_ */
