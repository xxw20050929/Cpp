#pragma once
#include "RBTree.h"
#include <utility>

namespace xxw
{
    template<class K>
    class set
    {
    protected:
        struct setKeyOFT
        {
            const K& operator()(const K& key) const
            {
                return key;
            }
        };

    public:
        // 底层用 K（非 const），通过 const_iterator 保证只读
        typedef RBTree<K, K, setKeyOFT> TreeType;

        // set 的 iterator 就是 const_iterator（符合 C++ 标准）
        typedef typename TreeType::const_iterator iterator;
        typedef typename TreeType::const_iterator const_iterator;

        std::pair<iterator, bool> Insert(const K& key)
        {
            auto ret = _t.Insert(key);
            return { ret.first, ret.second };
        }

        bool Erase(const K& key)
        {
            return _t.Erase(key);
        }

        iterator Find(const K& key) const
        {
            return _t.Find(key);
        }

        iterator begin() const { return _t.begin(); }
        iterator end() const { return _t.end(); }

        int Size() const { return _t.Size(); }
        bool Empty() const { return _t.Size() == 0; }
        void Clear() { _t.Clear(); }

    private:
        TreeType _t;
    };
}