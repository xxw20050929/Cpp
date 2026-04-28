#pragma once
#include <vector>
#include <string>

namespace HashBucket
{
    template<class K, class T, class KeyOfT, class Hash>
    class HashBucket;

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
                hash += (size_t)(unsigned char)ch;  
                hash *= 131;
            }
            return hash;
        }
    };

    static const int STL_NUM_PRIMES = 28;
    static const unsigned long STL_PRIME_LIST[STL_NUM_PRIMES] =
    {
        53,         97,         193,       389,       769,
        1543,       3079,       6151,      12289,     24593,
        49157,      98317,      196613,    393241,    786433,
        1572869,    3145739,    6291469,   12582917,  25165843,
        50331653,   100663319,  201326611, 402653189, 805306457,
        1610612741, 3221225473, 4294967291
    };

    inline unsigned long STLNextPrime(unsigned long n)
    {
        const unsigned long* first = STL_PRIME_LIST;
        const unsigned long* last = STL_PRIME_LIST + STL_NUM_PRIMES;
        const unsigned long* pos = std::lower_bound(first, last, n);
        return pos == last ? *(last - 1) : *pos;
    }

    template<class T>
    struct HashNode
    {
        T _data;
        HashNode<T>* _next;
        HashNode(const T& data)
            : _data(data)
            , _next(nullptr)
        {
        }
    };

    template<class K, class T, class Ref, class Ptr, class KeyOfT, class Hash>
    struct HTIterator
    {
        using Node = HashNode<T>;
        using Bucket = HashBucket<K, T, KeyOfT, Hash>;
        using Iterator = HTIterator<K, T, Ref, Ptr, KeyOfT, Hash>;

        Node* _cur;
        const Bucket* _pht;

        HTIterator(Node* cur, const Bucket* pht)
            : _cur(cur)
            , _pht(pht)
        {
        }

        Ref operator*()
        {
            return _cur->_data;
        }

        Ptr operator->()
        {
            return &_cur->_data;
        }

        bool operator!=(const Iterator& it) const
        {
            return _cur != it._cur;
        }

        bool operator==(const Iterator& it) const
        {
            return _cur == it._cur;
        }

        Iterator& operator++()
        {
            if (_cur->_next)  // 当前桶还有节点
            {
                _cur = _cur->_next;
            }
            else
            {
                KeyOfT kot{};
                Hash hs{};
                // 计算当前桶索引，从下一个桶开始查找
                size_t index = hs(kot(_cur->_data)) % _pht->_tables.size();
                ++index;
                while (index < _pht->_tables.size())
                {
                    if (_pht->_tables[index] != nullptr)
                    {
                        _cur = _pht->_tables[index];
                        break;
                    }
                    else
                    {
                        ++index;
                    }
                }
                if (index == _pht->_tables.size())  // 已遍历完所有桶
                {
                    _cur = nullptr;
                }
            }
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
    };

    template<class K, class T, class KeyOfT, class Hash = HashFunc<K>>
    class HashBucket
    {
    public:
        template<class K, class T, class Ref, class Ptr, class KeyOfT, class Hash>
        friend struct HTIterator;

        using Node = HashNode<T>;
        using Iterator = HTIterator<K, T, T&, T*, KeyOfT, Hash>;
        using ConstIterator = HTIterator<K,  T, const T&, const T*, KeyOfT, Hash>;

        HashBucket()
            : _tables(STLNextPrime(1))
            , _n(0)
        {
        }

        // 拷贝构造（深拷贝）
        HashBucket(const HashBucket& other)
            : _tables(STLNextPrime(1))
            , _n(0)
        {
            for (auto it = other.begin(); it != other.end(); ++it)
            {
                Insert(*it);
            }
        }

        // 拷贝赋值
        HashBucket& operator=(const HashBucket& other)
        {
            if (this != &other)
            {
                HashBucket tmp(other);
                Swap(tmp);
            }
            return *this;
        }

        // 移动构造
        HashBucket(HashBucket&& other) noexcept
            : _tables(std::move(other._tables))
            , _n(other._n)
        {
            other._n = 0;
        }

        // 移动赋值
        HashBucket& operator=(HashBucket&& other) noexcept
        {
            if (this != &other)
            {
                Clear();
                _tables = std::move(other._tables);
                _n = other._n;
                other._n = 0;
            }
            return *this;
        }

        ~HashBucket()
        {
            Clear();
        }

        void Swap(HashBucket& other)
        {
            _tables.swap(other._tables);
            std::swap(_n, other._n);
        }

        void Clear()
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
                _tables[i] = nullptr;
            }
            _n = 0;
        }

        Iterator begin()
        {
            for (size_t i = 0; i < _tables.size(); i++)
            {
                if (_tables[i] != nullptr)
                {
                    return { _tables[i], this };
                }
            }
            return { nullptr, this };
        }

        ConstIterator begin() const
        {
            for (size_t i = 0; i < _tables.size(); i++)
            {
                if (_tables[i] != nullptr)
                {
                    return ConstIterator(_tables[i], const_cast<HashBucket*>(this));
                }
            }
            return ConstIterator(nullptr, const_cast<HashBucket*>(this));
        }

        Iterator end()
        {
            return { nullptr, this };
        }

        ConstIterator end() const
        {
            return ConstIterator(nullptr, const_cast<HashBucket*>(this));
        }

        std::pair<Iterator, bool> Insert(const T& kv)
        {
            KeyOfT kot{};
            auto it = Find(kot(kv));
            if (it != end())
            {
                return { it, false };
            }

            Hash hs{};
            // 负载因子 >= 1.0 时扩容
            if (_n >= _tables.size())
            {
                std::vector<Node*> newTables;
                newTables.resize(STLNextPrime(_tables.size() + 1));

                for (size_t i = 0; i < _tables.size(); i++)
                {
                    Node* cur = _tables[i];
                    while (cur != nullptr)
                    {
                        Node* next = cur->_next;
                        size_t hashi = hs(kot(cur->_data)) % newTables.size();
                        cur->_next = newTables[hashi];
                        newTables[hashi] = cur;
                        cur = next;
                    }
                    _tables[i] = nullptr;  // 清空原桶，避免重复释放
                }
                _tables.swap(newTables);
                // _n 保持不变，节点数量未变
            }

            size_t hash = hs(kot(kv)) % _tables.size();
            Node* newnode = new Node(kv);
            newnode->_next = _tables[hash];
            _tables[hash] = newnode;
            ++_n;
            return { { newnode, this }, true };
        }

        Iterator Find(const K& key)
        {
            Hash hs{};
            KeyOfT kot{};
            size_t hash = hs(key) % _tables.size();
            Node* cur = _tables[hash];
            while (cur)
            {
                if (kot(cur->_data) == key)
                {
                    return { cur, this };
                }
                cur = cur->_next;
            }
            return { nullptr, this };
        }

        ConstIterator Find(const K& key) const
        {
            Hash hs{};
            KeyOfT kot{};
            size_t hash = hs(key) % _tables.size();
            Node* cur = _tables[hash];
            while (cur)
            {
                if (kot(cur->_data) == key)
                {
                    return ConstIterator(cur, this);
                }
                cur = cur->_next;
            }
            return ConstIterator(nullptr, this);
        }

        // 返回被删除元素之后的迭代器
        Iterator Erase(Iterator pos)
        {
            if (pos == end())
                return end();

            KeyOfT kot{};
            Hash hs{};
            const K& key = kot(*pos);
            size_t hashi = hs(key) % _tables.size();
            Node* cur = _tables[hashi];
            Node* prev = nullptr;

            while (cur)
            {
                if (kot(cur->_data) == key)
                {
                    Node* next = cur->_next;
                    if (prev)
                    {
                        prev->_next = next;
                    }
                    else
                    {
                        _tables[hashi] = next;
                    }
                    delete cur;
                    --_n;

                    // 返回下一个有效迭代器
                    if (next)
                        return { next, this };

                    // 当前桶已空，找下一个非空桶
                    ++hashi;
                    while (hashi < _tables.size())
                    {
                        if (_tables[hashi] != nullptr)
                            return { _tables[hashi], this };
                        ++hashi;
                    }
                    return { nullptr, this };
                }
                prev = cur;
                cur = cur->_next;
            }
            return end();
        }

        bool Erase(const K& key)
        {
            Hash hs{};
            KeyOfT kot{};
            size_t hashi = hs(key) % _tables.size();
            Node* cur = _tables[hashi];
            Node* prev = nullptr;

            while (cur)
            {
                if (kot(cur->_data) == key)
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

        size_t BucketCount() const { return _tables.size(); }

    private:
        std::vector<Node*> _tables;
        size_t _n = 0;
    };
}