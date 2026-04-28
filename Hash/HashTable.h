#pragma once

#include<vector>

// 转换整型函数模板
template<class K>
struct HashFunc
{
	size_t operator()(const K& key)
	{
		return (size_t)key;
	}
};

// string特化
template<>
struct HashFunc<std::string>
{
	// BKDR
	size_t operator()(const std::string& key)
	{
		size_t hash = 0;
		for (auto ch : key)
		{
			hash += ch;
			hash *= 131;
		}

		return hash;
	}
};

static const int __stl_num_primes = 28;
static const unsigned long __stl_prime_list[__stl_num_primes] =
{
  53,         97,         193,       389,       769,
  1543,       3079,       6151,      12289,     24593,
  49157,      98317,      196613,    393241,    786433,
  1572869,    3145739,    6291469,   12582917,  25165843,
  50331653,   100663319,  201326611, 402653189, 805306457,
  1610612741, 3221225473, 4294967291
};

inline unsigned long __stl_next_prime(unsigned long n)
{
	const unsigned long* first = __stl_prime_list;
	const unsigned long* last = __stl_prime_list + __stl_num_primes;
	// >= n
	const unsigned long* pos = std::lower_bound(first, last, n);
	return pos == last ? *(last - 1) : *pos;
}
namespace open_address
{
	
	enum State
	{
		EMPTY,//空
		EXIST,//存在
		DELETE//删除
		// 0    1     2
	};
	

	template<class K, class V>
	struct HashData
	{
		std::pair<K, V> _kv;
		State _state = EMPTY;
	};

	template<class K, class V, class Hash = HashFunc<K>>
	class HashTable
	{
	public:
		HashTable()
			:_tables(__stl_next_prime(1))
		{
		}

		bool Insert(const std::pair<K, V> kv)
		{
			if (Find(kv.first))
				return false;

			// 负载因子 >= 0.7就扩容
			if ((double)_n / (double)_tables.size() >= 0.7)
			{
				//std::vector<HashData> newtables(_tables.size()*2);
				//for (size_t i = 0; i < _tables.size(); i++)
				//{
				//	if (_tables[i]._state == EXIST)
				//	{
				//		// 重新映射到新表
				//		// ...
				//	}
				//}

				//_tables.swap(newtables);

				HashTable<K, V, Hash> newht;
				newht._tables.resize(__stl_next_prime(_tables.size() + 1));
				for (size_t i = 0; i < _tables.size(); i++)
				{
					// 遍历旧表，旧表数据插入到newht
					if (_tables[i]._state == EXIST)
					{
						newht.Insert(_tables[i]._kv);
					}
				}
				//复用Insert函数，代码更简洁，但是效率较低
				_tables.swap(newht._tables);
			}

			Hash hs;
			size_t hash0 = hs(kv.first) % _tables.size();
			// 线性探测
			size_t i = 1;
			size_t hashi = hash0;
			while (_tables[hashi]._state == EXIST)
			{
				hashi = (hash0 + i) % _tables.size();
				++i;
			}
			//二次探测
			/*size_t i = 1;
			size_t hashi = hash0;
			while (_tables[hashi]._state != EMPTY)
			{
				if (_tables[hashi]._state != DELETE &&
				_tables[hashi]._kv.first == key)
				{
				return &_tables[hashi];
				}

				hashi = (hash0 + i*i) % _tables.size();
				++i;
			} */
			//双重哈希探测
			/*size_t i = 1;
			size_t hashi = hash0;
			while (_tables[hashi]._state != EMPTY)
			{
				if (_tables[hashi]._state != DELETE &&
					_tables[hashi]._kv.first == key)
				{
					return &_tables[hashi];
				}

				hashi = (hash0 + i * has1(key)) % _tables.size();//hash1(key) = 1 + (key % (tables.size() - 1))
				++i;
			}*/
			_tables[hashi]._kv = kv;
			_tables[hashi]._state = EXIST;
			++_n;

			return true;
		}

		HashData<K, V>* Find(const K& key)
		{
			Hash hs;
			size_t hash0 = hs(key) % _tables.size();
			// 线性探测
			size_t i = 1;
			size_t hashi = hash0;
			while (_tables[hashi]._state != EMPTY)
			{
				if (_tables[hashi]._state != DELETE &&
					_tables[hashi]._kv.first == key)
				{
					return &_tables[hashi];
				}

				hashi = (hash0 + i) % _tables.size();
				++i;
			}
			//二次探测
			/*size_t i = 1;
			size_t hashi = hash0;
			while (_tables[hashi]._state != EMPTY)
			{
				if (_tables[hashi]._state != DELETE &&
				_tables[hashi]._kv.first == key)
				{
				return &_tables[hashi];
				}

				hashi = (hash0 + i*i) % _tables.size();
				++i;
			} */
			//............
			return nullptr;
		}

		bool Erase(const K& key)
		{
			HashData<K, V>* ret = Find(key);
			if (ret)
			{
				ret->_state = DELETE;
				--_n;
				return true;
			}
			else
			{
				return false;
			}
		}
		size_t Size() const { return _n; }
		bool Empty() const { return _n == 0; }
	private:
		std::vector<HashData<K, V>> _tables;

		size_t _n = 0; // 存储数据个数
	};
}
namespace Hash_bucket
{
	template<class K, class V>
	struct HashNode
	{
		std::pair<K, V> _kv;
		HashNode<K, V>* _next;
		HashNode(const std::pair<K, V>& kv)
			:_kv(kv)
			, _next(nullptr)
		{

		}
	};
	template<class K, class V, class Hash = HashFunc<K>>
	class Hashbucket
	{
		using Node = HashNode<K, V>;
	public:
		Hashbucket()
			:_tables(__stl_next_prime(1))
			, _n(0)
		{
		}
		~Hashbucket()
		{
			for (size_t i = 0; i < _tables.size(); i++)
			{
				Node* cur = _tables[i];
				while (cur)
				{
					Node* next = cur->_next;
					delete cur;
					cur = next;
				}
			}
		}
		bool Insert(const std::pair<K, V>& kv)
		{
			if (Find(kv.first))
				return false;
			Hash hs{};
			if ((double)_n / (double)_tables.size() >= 1.00)
			{
				Hashbucket<K, V, Hash> newht;
				newht._tables.resize(__stl_next_prime(_tables.size() + 1));
				for (size_t i = 0; i < _tables.size(); i++)
				{
					Node* cur = _tables[i];
					while (cur != nullptr)
					{
						Node* next = cur->_next;
						size_t hashi = hs(cur->_kv.first) % newht._tables.size();
						cur->_next = newht._tables[hashi];
						newht._tables[hashi] = cur;
						cur = next;
					}
					// 清空原桶，避免临时 newht 在析构时重复删除同一节点
					_tables[i] = nullptr;
				}
				_tables.swap(newht._tables);
			}
			size_t hash = hs(kv.first) % _tables.size();
			Node* newnode = new Node(kv);
			newnode->_next = _tables[hash];
			_tables[hash] = newnode;
			++_n;
			return true;
		}
		Node* Find(const K& key)
		{
			Hash hs{};
			size_t hash = hs(key) % _tables.size();
			Node* cur = _tables[hash];
			while (cur)
			{
				if (cur->_kv.first == key)
				{
					return cur;
				}
				cur = cur->_next;
			}
			return nullptr;
		}
		bool Erase(const K& key)
		{
			Hash hs{};
			size_t hashi = hs(key) % _tables.size();
			Node* cur = _tables[hashi];
			Node* prev = nullptr;
			while (cur)
			{
				if (cur->_kv.first == key)
				{
					if (prev)
					{
						prev->_next = cur->_next;
					}
					else
					{
						_tables[hashi] = cur->_next;
					}
					delete cur;
					--_n;
					return true;
				}
				prev = cur;
				cur = cur->_next;
			}
			return false;
		}
		size_t Size() const { return _n; }
		bool Empty() const { return _n == 0; }
	private:
		//std::vector<std::list<Node<K, V>>> _tables;
		std::vector<Node*> _tables;
		size_t _n; // 存储数据个数
	};
}