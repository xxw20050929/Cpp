#pragma once
#include <iostream>
#include <cassert>
#include <utility>

enum Colour
{
    RED,
    BLACK
};

template<class T>
struct RBTreeNode
{
    T _data;
    RBTreeNode* _left;
    RBTreeNode* _right;
    RBTreeNode* _parent;
    Colour _col;

    RBTreeNode(const T& data)
        : _data(data)
        , _left(nullptr)
        , _right(nullptr)
        , _parent(nullptr)
        , _col(RED)
    {
    }
};

template<class T, class ref, class ptr>
struct RBTreeIterator
{
    typedef RBTreeNode<T> Node;
    Node* _node;
    RBTreeIterator() : _node(nullptr) {}
    RBTreeIterator(Node* node) : _node(node) {}

    // 支持 iterator 转 const_iterator
    RBTreeIterator(const RBTreeIterator<T, T&, T*>& it) : _node(it._node) {}

    ref operator*() const { return _node->_data; }
    ptr operator->() const { return &_node->_data; }

    RBTreeIterator& operator++()
    {
        // 中序遍历的下一个节点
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

    RBTreeIterator operator++(int)
    {
        auto temp = *this;
        ++(*this);
        return temp;
    }

    //RBTreeIterator& operator--(Node* root)
    //{
    //    if(_node == nullptr) // end()迭代器，返回最大节点
    //    {
    //        _node = root;
    //        while (_node && _node->_right)
    //            _node = _node->_right;
       //}
    //    else if (_node->_left)
    //    {
    //        _node = _node->_left;
    //        while (_node->_right)
    //            _node = _node->_right;
    //    }
    //    else
    //    {
    //        Node* parent = _node->_parent;
    //        while (parent && _node == parent->_left)
    //        {
    //            _node = parent;
    //            parent = parent->_parent;
    //        }
    //        _node = parent;
    //    }
    //    return *this;
    //}

    bool operator!=(const RBTreeIterator& other) const { return _node != other._node; }
    bool operator==(const RBTreeIterator& other) const { return _node == other._node; }

};

// RBTree<K, pair<K, V>, mapKeyOFT> _t;-> // map
// RBTree<K, K, setKeyOFT> _t;->		   // set
template<class K, class T, class KeyOFT>
class RBTree
{
    typedef RBTreeNode<T> Node;
public:
    typedef typename RBTreeIterator< T, T&, T*> iterator;
    typedef typename RBTreeIterator< T, const T&, const T*> const_iterator;

    iterator begin()
    {
        Node* cur = _root;
        while (cur && cur->_left)
            cur = cur->_left;
        return iterator(cur);
    }

    iterator end() { return iterator(nullptr); }

    const_iterator begin()const
    {
        Node* cur = _root;
        while (cur && cur->_left)
            cur = cur->_left;
        return const_iterator(cur);
    }

    const_iterator end()const { return const_iterator(nullptr); }

    RBTree() : _root(nullptr) {}

    // 禁用拷贝（红黑树拷贝实现复杂，且通常作为map/set底层容器使用）
    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    ~RBTree()
    {
        _Destroy(_root);
        _root = nullptr;
    }


    std::pair<iterator, bool> Insert(const T& data)
    {
        if (_root == nullptr)
        {
            _root = new Node(data);
            _root->_col = BLACK;
            return std::pair<iterator, bool>(iterator(_root), true);
        }

        KeyOFT OFT{};
        Node* parent = nullptr;
        Node* cur = _root;
        while (cur)
        {
            if (OFT(cur->_data) < OFT(data))
            {
                parent = cur;
                cur = cur->_right;
            }
            else if (OFT(cur->_data) > OFT(data))
            {
                parent = cur;
                cur = cur->_left;
            }
            else
            {
                return std::pair<iterator, bool>(iterator(cur), false);// 重复key
            }
        }

        // 新增节点为红色
        cur = new Node(data);
        if (OFT(parent->_data) < OFT(data))
        {
            parent->_right = cur;
        }
        else
        {
            parent->_left = cur;
        }
        cur->_parent = parent;

        // 调整红黑树性质
        while (parent && parent->_col == RED)
        {
            Node* grandfather = parent->_parent;
            if (grandfather->_left == parent)
            {
                //    g(B)
                //  p(R)  u
                Node* uncle = grandfather->_right;

                // 情况1：叔叔存在且为红 -> 变色，继续向上处理
                if (uncle && uncle->_col == RED)
                {
                    parent->_col = BLACK;
                    uncle->_col = BLACK;
                    grandfather->_col = RED;

                    cur = grandfather;
                    parent = cur->_parent;
                }
                else // 情况2/3：叔叔不存在或为黑 -> 旋转+变色
                {
                    // 情况2：cur在parent左子树 -> 右单旋
                    //    g(B)           p(B)
                    //  p(R)  u   ->   c(R)  g(R)
                    // c(R)                u
                    if (cur == parent->_left)
                    {
                        RotateR(grandfather);
                        parent->_col = BLACK;
                        grandfather->_col = RED;
                    }
                    else // 情况3：cur在parent右子树 -> 左右双旋
                    {
                        //    g(B)           c(B)
                        //  p(R)  u   ->   p(R)  g(R)
                        //    c(R)                u
                        RotateL(parent);
                        RotateR(grandfather);
                        cur->_col = BLACK;
                        grandfather->_col = RED;
                    }
                    break;
                }
            }
            else // parent是grandfather的右孩子
            {
                //    g(B)
                //  u   p(R)
                Node* uncle = grandfather->_left;

                if (uncle && uncle->_col == RED)
                {
                    parent->_col = BLACK;
                    uncle->_col = BLACK;
                    grandfather->_col = RED;

                    cur = grandfather;
                    parent = cur->_parent;
                }
                else
                {
                    if (cur == parent->_right)
                    {
                        RotateL(grandfather);
                        parent->_col = BLACK;
                        grandfather->_col = RED;
                    }
                    else
                    {
                        RotateR(parent);
                        RotateL(grandfather);
                        cur->_col = BLACK;
                        grandfather->_col = RED;
                    }
                    break;
                }
            }
        }

        _root->_col = BLACK; // 根节点始终为黑
        return std::pair<iterator, bool>(iterator(cur), true);
    }

    // ==================== Erase 删除操作 ====================
    bool Erase(const K& key)
    {
        iterator it = Find(key);
        if (it == end())
            return false;

        _Erase(it._node);
        return true;
    }

    void Clear()
    {
        _Destroy(_root);
        _root = nullptr;
    }

    iterator Find(const K& key)
    {
        KeyOFT OFT{};
        Node* cur = _root;
        while (cur)
        {
            if (OFT(cur->_data) < key)
                cur = cur->_right;
            else if (OFT(cur->_data) > key)
                cur = cur->_left;
            else
                return iterator(cur);
        }
        return end();
    }

    const_iterator Find(const K& key) const
    {
        KeyOFT OFT{};
        Node* cur = _root;
        while (cur)
        {
            if (OFT(cur->_data) < key)
                cur = cur->_right;
            else if (OFT(cur->_data) > key)
                cur = cur->_left;
            else
                return const_iterator(cur);
        }
        return end();
    }

    int Height() const
    {
        return _Height(_root);
    }

    int Size() const
    {
        return _Size(_root);
    }


private:
    // ==================== 旋转操作 ====================
    void RotateR(Node* parent)
    {
        Node* subL = parent->_left;
        Node* subLR = subL->_right;

        parent->_left = subLR;
        if (subLR)
            subLR->_parent = parent;

        Node* parentParent = parent->_parent;

        subL->_right = parent;
        parent->_parent = subL;

        if (parent == _root)
        {
            _root = subL;
            subL->_parent = nullptr;
        }
        else
        {
            if (parentParent->_left == parent)
                parentParent->_left = subL;
            else
                parentParent->_right = subL;
            subL->_parent = parentParent;
        }
    }

    void RotateL(Node* parent)
    {
        Node* subR = parent->_right;
        Node* subRL = subR->_left;

        parent->_right = subRL;
        if (subRL)
            subRL->_parent = parent;

        Node* parentParent = parent->_parent;

        subR->_left = parent;
        parent->_parent = subR;

        if (parent == _root)
        {
            _root = subR;
            subR->_parent = nullptr;
        }
        else
        {
            if (parentParent->_left == parent)
                parentParent->_left = subR;
            else
                parentParent->_right = subR;
            subR->_parent = parentParent;
        }
    }

    // ==================== 删除核心逻辑 ====================
    void _Erase(Node* target)
    {
        Node* nodeToRemove = target;
        Node* child = nullptr;      // 替代节点的孩子
        Node* parent = nullptr;     // 替代节点的父节点
        Colour originalColor = nodeToRemove->_col;

        // 情况1：有两个孩子 -> 找后继节点替代
        if (target->_left && target->_right)
        {
            // 找右子树最小节点（后继）替代
            Node* successor = target->_right;
            while (successor->_left)
                successor = successor->_left;

            // 只交换key-value，颜色保持原节点的颜色
            // 然后删除后继节点（后继最多有一个右孩子）
            target->_data = successor->_data;
            nodeToRemove = successor;
            originalColor = nodeToRemove->_col;
        }

        // 现在nodeToRemove最多有一个孩子
        child = (nodeToRemove->_left) ? nodeToRemove->_left : nodeToRemove->_right;
        parent = nodeToRemove->_parent;

        // 用child替代nodeToRemove
        if (child)
            child->_parent = parent;

        if (parent == nullptr)
        {
            _root = child;
        }
        else
        {
            if (parent->_left == nodeToRemove)
                parent->_left = child;
            else
                parent->_right = child;
        }

        // 情况2：删除红色节点 -> 直接结束，不影响黑高
        if (originalColor == RED)
        {
            delete nodeToRemove;
            return;
        }

        // 情况3：删除黑色节点 -> 黑高被破坏，需要调整
        // 如果child为红，直接涂黑即可
        if (child && child->_col == RED)
        {
            child->_col = BLACK;
            delete nodeToRemove;
            return;
        }

        // 情况4：删除黑色节点，且child为黑/空（双黑）-> 最复杂的情况
        delete nodeToRemove;
        _FixErase(parent, child); // child可能为nullptr
    }

    // 修复双黑节点
    void _FixErase(Node* parent, Node* node)
    {
        // node是"双黑"节点（黑高比正常少1），需要兄弟节点帮忙
        while ((node == nullptr || node->_col == BLACK) && node != _root)
        {
            if (parent->_left == node) // node是左孩子
            {
                Node* brother = parent->_right;
                assert(brother);
                // 情况A：兄弟为红 -> 旋转把兄弟变黑，转化为兄弟为黑的情况
                if (brother->_col == RED)
                {
                    RotateL(parent);
                    parent->_col = RED;
                    brother->_col = BLACK;
                    brother = parent->_right; // 更新brother
                }

                // 现在brother为黑
                // 情况B：兄弟的两个孩子都是黑 -> 兄弟变红，父节点承担双黑，向上传递
                if ((brother->_left == nullptr || brother->_left->_col == BLACK) &&
                    (brother->_right == nullptr || brother->_right->_col == BLACK))
                {
                    brother->_col = RED;
                    if (parent->_col == RED)
                    {
                        parent->_col = BLACK;
                        break;
                    }
                    // 父节点原来是黑，现在父节点变成双黑，继续向上
                    node = parent;
                    parent = node->_parent;
                }
                else
                {
                    // 情况C：兄弟的右孩子为黑，左孩子为红 -> 右旋brother，转化为情况D
                    if (brother->_right == nullptr || brother->_right->_col == BLACK)
                    {
                        RotateR(brother);
                        brother->_col = RED;
                        brother->_left->_col = BLACK;
                        brother = parent->_right; // 更新brother
                    }

                    // 情况D：兄弟的右孩子为红 -> 左旋parent，结束
                    RotateL(parent);
                    brother->_col = parent->_col;
                    parent->_col = BLACK;
                    brother->_right->_col = BLACK;
                    break;
                }
            }
            else // node是右孩子，对称情况
            {
                Node* brother = parent->_left;

                if (brother->_col == RED)
                {
                    RotateR(parent);
                    parent->_col = RED;
                    brother->_col = BLACK;
                    brother = parent->_left;
                }

                if ((brother->_left == nullptr || brother->_left->_col == BLACK) &&
                    (brother->_right == nullptr || brother->_right->_col == BLACK))
                {
                    brother->_col = RED;
                    if (parent->_col == RED)
                    {
                        parent->_col = BLACK;
                        break;
                    }
                    node = parent;
                    parent = node->_parent;
                }
                else
                {
                    if (brother->_left == nullptr || brother->_left->_col == BLACK)
                    {
                        RotateL(brother);
                        brother->_col = RED;
                        brother->_right->_col = BLACK;
                        brother = parent->_left;
                    }

                    RotateR(parent);
                    brother->_col = parent->_col;
                    parent->_col = BLACK;
                    brother->_left->_col = BLACK;
                    break;
                }
            }
        }

        if (node)
            node->_col = BLACK;
    }

    // ==================== 辅助函数 ====================
    void _Destroy(Node* root)
    {
        if (root == nullptr) return;
        _Destroy(root->_left);
        _Destroy(root->_right);
        delete root;
    }

    int _Size(Node* root) const
    {
        if (root == nullptr) return 0;
        return _Size(root->_left) + _Size(root->_right) + 1;
    }

    int _Height(Node* root) const
    {
        if (root == nullptr) return 0;
        int leftH = _Height(root->_left);
        int rightH = _Height(root->_right);
        return (leftH > rightH ? leftH : rightH) + 1;
    }


private:
    Node* _root;
};