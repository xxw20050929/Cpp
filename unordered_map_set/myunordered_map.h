#pragma once
#include "Hashtable.h"
template<class K, class V>
class Myunordered_map
{

public:
	struct MapKeyOft
	{
		const K& operator()(const std::pair<const K, V>& kv) const
		{
			return kv.first;
		}
	};
	using iterator = typename HashBucket::HashBucket<K, std::pair<const K, V>, MapKeyOft>::Iterator;
	using const_iterator = typename HashBucket::HashBucket<K, const std::pair<const K, V>, MapKeyOft>::ConstIterator;

	std::pair<iterator, bool> insert(const std::pair<const K, V>& kv)
	{
		return _ht.Insert(kv);
	}
	iterator find(const K& key)
	{
		return _ht.Find(key);
	}
	const_iterator find(const K& key) const
	{
		return _ht.Find(key);
	}
	iterator begin()
	{
		return _ht.begin();
	}
	iterator end()
	{
		return _ht.end();
	}


	const_iterator begin() const
	{
		return _ht.begin();
	}
	const_iterator end() const
	{
		return _ht.end();
	}

	// 按值删除
	bool erase(const K& key)
	{
		return _ht.Erase(key);
	}

	// 按迭代器删除
	iterator erase(iterator pos)
	{
		return _ht.Erase(pos);
	}
	size_t size() const
	{
		return _ht.Size();
	}
	bool empty() const
	{
		return _ht.Empty();
	}
	V& operator[](const K& key)
	{
		/*auto it = find(key);
		if (it != end())
		{
			return it->second;
		}
		else
		{
			auto result = insert({ key,V() });
			return result.first->second;
		}*/
		auto result = insert({ key,V() });
		return result.first->second;
	}
	void clear()
	{
		_ht.Clear();
	}
	void swap(Myunordered_map& other)
	{
		_ht.Swap(other._ht);
	}
	size_t bucket_count() const
	{
		return _ht.BucketCount();
	}
private:
	HashBucket::HashBucket<K, std::pair<const K, V>, MapKeyOft> _ht;
};