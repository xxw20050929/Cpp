#pragma once
#include "Hashtable.h"

template<class K>
class Myunordered_set
{
public:
	// 取键仿函数：set 存储的是 const K，数据本身就是键
	struct SetKeyOft
	{
		const K& operator()(const K& key) const
		{
			return key;
		}
	};

	using HT = HashBucket::HashBucket<K, const K, SetKeyOft, HashBucket::HashFunc<K>>;

	using const_iterator = typename HT::ConstIterator;
	using iterator = const_iterator;

	// 插入
	std::pair<iterator, bool> insert(const K& key)
	{
		return _ht.Insert(key);
	}

	// 查找
	iterator find(const K& key)
	{
		return _ht.Find(key);
	}
	const_iterator find(const K& key) const
	{
		return _ht.Find(key);
	}

	//统一返回 const 迭代器，禁止修改 set 中的键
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
		return _ht.cbegin();
	}
	const_iterator end() const
	{
		return _ht.cend();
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
	void clear()
	{
		_ht.Clear();
	}
	void swap(Myunordered_set& other)
	{
		_ht.Swap(other._ht);
	}
	size_t bucket_count() const
	{
		return _ht._tables.size();
	}
private:
	HT _ht;
};