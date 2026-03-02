#ifndef CACHEMANAGER_H_
#define CACHEMANAGER_H_

#include <map>
#include <list>
#include <functional>


/**	オブジェクトキャッシュの実装
	@param Key キーとする型
	@param Val キャッシュに格納するオブジェクトの型
	@param Size キャッシュに格納するオブジェクトの最大数。キャッシュをOFFにするなら0とする。
	@param Pred キーの比較に使用する述語関数
*/
template<class Key, class Val, unsigned Size, class Pred=std::less<Key> >
class CacheManager
{
private:
	struct _O
	{
		_O() : age(0) {}
		_O(const Val& _val) : age(0), val(_val) {}
		int age;
		Val val;
	};
	typedef _O Object;

public:
	typedef std::map<Key, _O, Pred> Cont;
	typedef typename Cont::iterator iterator;
	typedef typename Cont::const_iterator const_iterator;

public:
	CacheManager() {}

	/**	新しいオブジェクトを追加する
		@param[in] key オブジェクトをuniqueに識別するキー。Predによる比較によって順序付けができること。
		@param[in] obj キャッシュに格納するオブジェクト
		[2008/04/28][V3.0][CJ2/CIP対応][内山]
	*/
	void push(const Key& key, const Val& obj)
	{
		iterator p;
		for(p = cnt.begin(); p != cnt.end(); ++p)
		{
			//キャッシュ中のオブジェクトのageをすべて+1する
			++(p->second.age);
		}

		//[NSV3 Porting]: Cache issue for BMP display
//		for(p = cnt.begin(); p != cnt.end(); ++p)
//		{
//			//溢れたオブジェクトを消去する
//			if((Size-1) < p->second.age)
//			{
//				cnt.erase(p);
//			}
//		}
		for(p = cnt.begin(); p != cnt.end(); )
		{
			if((Size-1) < p->second.age)
			{
				iterator toBeDeleted = p;
				++p;
				cnt.erase(toBeDeleted);
			}
			else{
				++p;
			}
		}

		//新しいオブジェクトを挿入する
		cnt[key] = obj;
	}

	/**	キャッシュされているオブジェクトを検索する
		@param[in] key オブジェクトを識別するキー
		@return 見つかったオブジェクトのイテレータ。見つからなければCont::end()を返す。
		[2008/04/28][V3.0][CJ2/CIP対応][内山]
	*/
	iterator find(const Key& key)
	{
		iterator pFound;
		for(pFound = cnt.begin(); pFound != cnt.end(); ++pFound)
		{
			if(pFound->first.name.compare(key.name) == 0)
				break;
		}

		if(pFound != end())
		{
			//キャッシュに見つかった
			const int nFoundAge = pFound->second.age;
			for(iterator p = begin(); p != end(); ++p)
			{
				//見つかったオブジェクトは、最新のオブジェクトに昇格する。
				//それ以外のオブジェクトで、見つかったオブジェクトよりも若いオブジェクトを加齢する。
				if(p == pFound)
				{
					p->second.age = 0;
				}
				else if(p->second.age < nFoundAge)
				{
					++(p->second.age);
				}
			}
		}

		return pFound;
	}
	
	static Val& get_value(iterator& p)
	{
		return p->second.val;
	}

	//キャッシュを消去する
	void clear()
	{
		cnt.clear();
	}

	//特定のオブジェクトをキャッシュから消去する
	bool erase(const Key& key)
	{
		const int nDeleted = cnt.erase(key); //削除した要素数が返る
		const bool bSuccess = (nDeleted == 1);
		return bSuccess;
	}

	//キャッシュに格納されたオブジェクトの数
	int size() {return cnt.size();}

	//イテレータを取得する
	const_iterator begin() const {return cnt.begin();}
	iterator begin() {return cnt.begin();}
	const_iterator end() const {return cnt.end();}
	iterator end() {return cnt.end();}

private:
	Cont cnt;
};

#endif /*CACHEMANAGER_H_*/
