/** @file
	@brief SB/SW共有領域 排他制御クラス
*/
#ifndef  ___SBSW_EXCLUSION_H___
#define  ___SBSW_EXCLUSION_H___

#ifdef _OS9000
#include <semaphore.h>
#endif

#define  SEM_LOCKCHECK  0  ///< SBSWメモリ領域用排他制御チェック用
#define  FLG_LOCKCHECK  0  ///< 更新フラグ用排他制御チェック用
#define  __LOCKCHECK   (SEM_LOCKCHECK|FLG_LOCKCHECK)  // 共通出力

#define SB_SEMAPHORE_NAME "SB_SEMAPHORE"
#define SW_SEMAPHORE_NAME "SW_SEMAPHORE"
#define SB_UPDATE_FLG_SEMAPHORE_NAME "SB_UPDATE_FLG"
#define SW_UPDATE_FLG_SEMAPHORE_NAME "SW_UPDATE_FLG"

/** @class
	@brief SB/SW共有領域 排他制御クラス（基底クラス）
*/
class Exclusion{
public:
	///コンストラクタ
	///@param  [in] セマフォ名称
	///@param  [out] セマフォ変数（原則、サブクラスで定義される）
	Exclusion(char *_name, semaphore **_sem);
	Exclusion(){}
	///リソースの破棄
	void destroy();
	///デストラクタ
	virtual ~Exclusion();
protected:
	void semFree();
private:
	semaphore *sem;  ///< セマフォ変数へのポインタ
};


/** @class
	@brief SBデータ領域 排他制御クラス（実装）
*/
class SbExclusion : public Exclusion {
public:
	///コンストラクタ
	SbExclusion() : Exclusion(SB_SEMAPHORE_NAME, &sbsem){}
	///デストラクタ
	virtual ~SbExclusion(){semFree();}
private:
	static semaphore *sbsem;  ///< セマフォ変数へのポインタ
};

/** @class
	@brief SB更新フラグ領域 排他制御クラス（実装）
*/
class SbUpFlgExclusion : public Exclusion {
public:
	///コンストラクタ
	SbUpFlgExclusion() : Exclusion(SB_UPDATE_FLG_SEMAPHORE_NAME, &sbFlgsem){}
	///デストラクタ
	virtual ~SbUpFlgExclusion(){semFree();}
private:
	static semaphore *sbFlgsem;  ///< セマフォ変数へのポインタ
};

/** @class
	@brief SWデータ領域 排他制御クラス（実装）
*/
class SwExclusion : public Exclusion {
public:
	///コンストラクタ
	SwExclusion() : Exclusion(SW_SEMAPHORE_NAME, &swsem){}
	///デストラクタ
	virtual ~SwExclusion(){semFree();}
private:
	static semaphore *swsem;  ///< セマフォ変数へのポインタ
};

/** @class
	@brief SW更新フラグ領域 排他制御クラス（実装）
*/
class SwUpFlgExclusion : public Exclusion {
public:
	///コンストラクタ
	SwUpFlgExclusion() : Exclusion(SW_UPDATE_FLG_SEMAPHORE_NAME, &swFlgsem){}
	///デストラクタ
	virtual ~SwUpFlgExclusion(){semFree();}
private:
	static semaphore *swFlgsem;  ///< セマフォ変数へのポインタ
};

#endif //___SBSW_EXCLUSION_H___

