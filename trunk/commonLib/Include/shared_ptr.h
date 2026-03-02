#ifndef SHARED_PTR_H_
#define SHARED_PTR_H_
//--------------------------------------------------------------------
//  (C)Copyright OMRON Corporation 2008
//  All Rights Reserved.
//--------------------------------------------------------------------
/** @file
    @brief C++のイディオムを集めたものです。

  下記URLなども参考にしてください。
	http://www.boost.org/
	http://ja.wikibooks.org/wiki/More_C%2B%2B_Idioms

  [2008/01/10][V3.0][CJ2/CIP対応][内山]
  [2008/09/11][内山] CX-Dのソースから持ってきました
 */

#include <algorithm>


/**	前方参照が必要ならばここからコピペしてください。
*/
class RefCounter;
struct IntrusiveCount;
struct ExtrusiveCount;
template<class T, class Counter> class RefPtr;
template<class T> class shared_ptr;
template<class T, class BasePtr> class DelayedPtr;




/** 侵入型参照カウンタの実装
	参照カウンタを実装するクラスに継承させるか、メンバとして持たせます。
*/
class RefCounter
{
public:
	//コンストラクタ : 参照カウンタの初期値は0とします。（スマートポインタに代入されて1になる）
	RefCounter() : m_nRefCount(0) {}
	//コピーコンストラクタ : オブジェクトの値をコピーしても、参照カウンタはコピーしません。
	RefCounter(const RefCounter&) : m_nRefCount(0) {}
	//代入演算子 : オブジェクトの値を代入しても、参照カウンタは上書きしません。
	RefCounter& operator=(const RefCounter&) {return *this;}

	void AddRef() const {++m_nRefCount;}
	bool Release() const {--m_nRefCount; return (m_nRefCount == 0);}
	bool IsUnique() const {return m_nRefCount <= 1;}
	//このオブジェクトがスマートポインタの管理下にあるかテストする
	//（thisポインタをスマートポインタに代入するには、そのオブジェクトがすでにスマートポインタの管理下に置かれていなければならない）
	bool IsShared() const {return m_nRefCount >= 1;}
private:
	mutable int m_nRefCount;
};


/** 上のクラスをメンバとして持たせる場合に使用するマクロ。
	参照カウンタを実装するクラスの定義の中にこのマクロを埋め込みます。
	@param m_nRefCount 参照カウンタとして使用するRefCounterオブジェクトの名前。
*/
#define IMPLEMENT_REFCOUNT(m_nRefCount)\
public:\
	void AddRef() {m_nRefCount.AddRef();}\
	bool Release(T* pThis) {return m_nRefCount.Release();}\
	bool IsUnique() const {return m_nRefCount.IsUnique();}\
	bool IsShared() const {return m_nRefCount.IsShared();}\
private:\
	RefCounter m_nRefCount;


/// 侵入型参照カウントを行うスマートポインタのポリシー
struct IntrusiveCount
{
	IntrusiveCount() {}
	template<class T> explicit IntrusiveCount(T* ptr) {AddRef(ptr);}
	template<class T> explicit IntrusiveCount(T* ptr, const IntrusiveCount& rhs) {AddRef(ptr);}

	template<class T> static void AddRef(T* pObj)
	{
		if(pObj)
		{
			pObj->AddRef();
		}
	}
	template<class T> static void Release(T* pObj)
	{
		return;
		if(pObj && pObj->Release())
		{
			delete pObj;
		}
	}
	template<class T> static bool unique(const T* pObj)
	{
		return pObj ? pObj->IsUnique() : true;
	}
	void swap(IntrusiveCount& rhs) {}
};


/// 非侵入型参照カウントを行うスマートポインタのポリシー
/// こちらを使用すれば、参照カウンタを実装していないオブジェクトを寿命管理できますが、
/// 侵入型参照カウンタよりも効率が劣る上、自分自身をスマートポインタに代入する記述ができなくなります。
struct ExtrusiveCount
{
	ExtrusiveCount() : m_pCount(NULL) {}
	template<class T> explicit ExtrusiveCount(T* ptr) : m_pCount(NULL) {AddRef(ptr);}
	template<class T> explicit ExtrusiveCount(T* ptr, const ExtrusiveCount& rhs)
		: m_pCount(rhs.m_pCount) {AddRef(ptr);}
	ExtrusiveCount& operator=(const ExtrusiveCount& rhs)
	{
		ExtrusiveCount(rhs).swap(*this);
		return *this;
	}
	~ExtrusiveCount()
	{
		if(m_pCount && *m_pCount == 0)
		{
			delete m_pCount;
		}
	}
	template<class T> void AddRef(T* /*pObj*/)
	{
		//侵入型参照カウンタで管理されたオブジェクトに
		//非侵入型参照カウンタを適用してはならない
//		STATIC_ASSERT(false == SUPERSUBCLASS(RefCounter,T));

		if(NULL == m_pCount)
			m_pCount = new int(1);
		else
			++*m_pCount;
	}
	template<class T> void Release(T* pObj)
	{
		if(m_pCount)
		{
			--*m_pCount;
			if(*m_pCount == 0)
			{
				delete pObj;
			}
		}
	}
	template<class T> bool unique(const T* /*pObj*/) const
	{
		return (NULL == m_pCount) || (*m_pCount == 1);
	}
	void swap(ExtrusiveCount& rhs) {std::swap(m_pCount, rhs.m_pCount);}
private:
	mutable int* m_pCount;
};


struct static_cast_tag {};
struct const_cast_tag {};
struct dynamic_cast_tag {};


/** 侵入型または非侵入型の参照カウントを行うスマートポインタ

	@param T このスマートポインタが参照するオブジェクトの型
	@param Counter 参照カウントのポリシーを定義する構造体の型。
		IntrusiveCounterまたはExtrusiveCounterとする。

	[2008/01/15][V3.0][CJ2/CIP対応][内山]
	[2008/02/10][V3.0][CJ2/CIP対応][内山] 非侵入型参照カウント方式に変更
		（参照カウンタの初期化忘れを防いだり、COMスマートポインタを入れるため。
			フリーストア使用によるオーバーヘッドは、カスタムアロケータを作って解決します）
	[2008/02/14][V3.0][CJ2/CIP対応][内山] boost::shared_ptr下位互換に変更
	[2008/02/26][V3.0][CJ2/CIP対応][内山] 侵入型にも切り替えられるように変更
		（非侵入型参照カウンタだと、自分自身をスマートポインタに代入できなくなるため）
*/
template<class T, class Counter=ExtrusiveCount>
class RefPtr
{
public:
    typedef RefPtr<T,Counter> this_type;
    typedef T element_type;
    typedef T value_type;
    typedef T * pointer;

	//デフォルトコンストラクタ(NULLポインタとして初期化)
	RefPtr() : m_pObj(NULL) {}

	/**	参照先オブジェクトを指定して初期化するコンストラクタ
		このコンストラクタで初期化する場合、
		参照先のオブジェクトはまだ他のスマートポインタの管理下にないものとします。
		つまり、以下のように、newしたらすぐに代入すること!!
			RefPtr<Foo> pFoo(new Foo());
	*/
	explicit RefPtr(T* ptr)
		: m_pObj(ptr), m_Count(ptr)
	{
	}

	/** static_pointer_castから呼び出されるコンストラクタ (ダウンキャストに使用)
	*/
	template<typename From> explicit RefPtr(const From& rhs, static_cast_tag)
		: m_pObj(static_cast<T*>(rhs.m_pObj)), m_Count(rhs.m_pObj, rhs.m_Count)
	{
	}
	template<typename From> explicit RefPtr(const From& rhs, const_cast_tag)
		: m_pObj(const_cast<T*>(rhs.m_pObj)), m_Count(rhs.m_pObj, rhs.m_Count)
	{
	}
	template<typename From> explicit RefPtr(const From& rhs, dynamic_cast_tag)
		: m_pObj(dynamic_cast<T*>(rhs.m_pObj)), m_Count(rhs.m_pObj, rhs.m_Count)
	{
	}

	//コピーコンストラクタ : 派生型を参照するRefPtrからの代入ができるようにテンプレート関数とします
	template<typename U,typename V> RefPtr(const RefPtr<U,V>& rhs)
		: m_pObj(rhs.m_pObj), m_Count(rhs.m_pObj, rhs.m_Count)
	{
	}
	RefPtr(const RefPtr& rhs)
		: m_pObj(rhs.m_pObj), m_Count(rhs.m_pObj, rhs.m_Count)
	{
	}

	//	代入演算子 : 派生型を参照するRefPtrからの代入ができるようにテンプレート関数とします
	template<typename U,typename V> RefPtr& operator=(const RefPtr<U,V>& rhs)
	{
		this_type(rhs).swap(*this);
		return *this;
	}
	RefPtr& operator=(const RefPtr& rhs)
	{
		this_type(rhs).swap(*this);
		return *this;
	}

private:
	/** 通常のポインタからの代入は不可 */
	this_type& operator=(T* rhs);

public:
	//デストラクタ
	~RefPtr()
	{
		m_Count.Release(m_pObj);
	}


	//アクセサ
	T& operator*() const {return *m_pObj;}
	T* operator->() const {return m_pObj;}
	T* get() const {return m_pObj;}


	//NULL参照かどうか評価するためのもの
	bool IsNull() const {return NULL == m_pObj;}
	//↑の糖衣構文 : ポインタと同じように評価できるようにする
	//単にboolに変換してしまうと比較演算にも使われてしまうので、比較演算できないものに変換する
	//(ここではメンバ関数へのポインタに変換)
    typedef void (this_type::*bool_type)() const;
    void dummy() const {}
    operator bool_type() const
    {
        return m_pObj ? &this_type::dummy : NULL;
    }


	//このオブジェクトを参照しているスマートポインタが他にあるか
	bool unique() const {return m_Count.unique(m_pObj);}


	//同じオブジェクトを指しているかどうかテストする
	template<typename U>
	bool operator==(const RefPtr<U>& rhs) const {return m_pObj == rhs.m_pObj;}
	bool operator==(const RefPtr<T>& rhs) const {return m_pObj == rhs.m_pObj;}
	bool operator==(const T* rhs) const {return m_pObj == rhs;}

	template<typename U>
	bool operator!=(const RefPtr<U>& rhs) const {return !operator==(rhs);}
	bool operator!=(const RefPtr<T>& rhs) const {return !operator==(rhs);}
	bool operator!=(const T* rhs) const {return !operator==(rhs);}

	//スマートポインタの交換
	void swap(this_type& rhs)
	{
		std::swap(m_pObj, rhs.m_pObj);
		m_Count.swap(rhs.m_Count);
	}

	//オブジェクトの解放
	void reset()
	{
		this_type().swap(*this);
	}

//private:
	//本来はprivateにするべきものですが、VC6の仕様の制限によりpublicとします。
	//(テンプレートの部分特殊化ができないので、これらをprivateにすると、
	// コピーコンストラクタと代入演算子がコンパイルできなくなる)
	T*		m_pObj;		//参照先オブジェクト
	Counter	m_Count;	//参照カウンタ
};


/// キャスト演算 : ダウンキャストに使用する
template<class To, class From> To static_pointer_cast(const From& pFrom)
{
	return To(pFrom, static_cast_tag());
}
template<class To, class From> To const_pointer_cast(const From& pFrom)
{
	return To(pFrom, const_cast_tag());
}
template<class To, class From> To dynamic_pointer_cast(const From& pFrom)
{
	return To(pFrom, dynamic_cast_tag());
}


/// boost::shared_ptr互換のスマートポインタ
template<class T>
class shared_ptr  :  public RefPtr<T, ExtrusiveCount>
{
public:
	shared_ptr() : RefPtr<T, ExtrusiveCount>() {}
	shared_ptr(T* ptr) : RefPtr<T, ExtrusiveCount>(ptr) {}
};


#endif /*SHARED_PTR_H_*/
