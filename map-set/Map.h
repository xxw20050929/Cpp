#pragma once
#include "RBTree.h"
#include <utility>

namespace xxw
{
    template<class K, class V>
    class map
    {
    protected:
        struct mapKeyOFT
        {
            const K& operator()(const std::pair<K, V>& data) const
            {
                return data.first;
            }
        };

        // 底层树存 pair<K, V>（非 const key），删除交换数据时不会编译失败
        typedef RBTree<K, std::pair<K, V>, mapKeyOFT> TreeType;
        typedef RBTreeNode<std::pair<K, V>> Node;

        template<class Ref, class Ptr>
        struct MapIterator
        {
            typedef MapIterator<Ref, Ptr> Self;
            Node* _node;

            MapIterator() : _node(nullptr) {}
            MapIterator(Node* node) : _node(node) {}

            Ref operator*() const { return (Ref)(_node->_data); }
            Ptr operator->() const { return (Ptr)(&_node->_data); }

            Self& operator++()
            {
                if (_node->_right)
                {
                    _node = _node->_right;
                    while (_node->_left)
                        _node = _node->_left;
                }
                else
                {
                    Node* parent = _node->_parent;
                    while (parent && _node == parent->_right)
                    {
                        _node = parent;
                        parent = parent->_parent;
                    }
                    _node = parent;
                }
                return *this;
            }

            Self operator++(int)
            {
                Self tmp = *this;
                ++(*this);
                return tmp;
            }

            operator MapIterator<const std::pair<const K, V>&, const std::pair<const K, V>*>() const
            {
                return MapIterator<const std::pair<const K, V>&, const std::pair<const K, V>*>(_node);
            }

            bool operator!=(const Self& other) const { return _node != other._node; }
            bool operator==(const Self& other) const { return _node == other._node; }
        };

    public:
        typedef MapIterator<std::pair<const K, V>&, std::pair<const K, V>*> iterator;
        typedef MapIterator<const std::pair<const K, V>&, const std::pair<const K, V>*> const_iterator;

        // 插入：标准接口返回 pair<iterator, bool>
        std::pair<iterator, bool> Insert(const std::pair<K, V>& value)
        {
            auto ret = _t.Insert(value);
            return { iterator(ret.first._node), ret.second };
        }

        bool Erase(const K& key)
        {
            return _t.Erase(key);
        }

        iterator Find(const K& key)
        {
            return iterator(_t.Find(key)._node);
        }

        const_iterator Find(const K& key) const
        {
            return const_iterator(_t.Find(key)._node);
        }

        iterator begin() { return iterator(_t.begin()._node); }
        iterator end() { return iterator(_t.end()._node); }
        const_iterator begin() const { return const_iterator(_t.begin()._node); }
        const_iterator end()   const { return const_iterator(_t.end()._node); }

        // operator[]：插入或访问，返回 value 的引用
        V& operator[](const K& key)
        {
            auto ret = _t.Insert(std::make_pair(key, V()));
            return ret.first._node->_data.second;
        }

        int Size() const { return _t.Size(); }
        bool Empty() const { return _t.Size() == 0; }
        void Clear() { _t.Clear(); }

    private:
        TreeType _t;
    };
}