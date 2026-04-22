#pragma once
#include <iostream>
#include <cassert>
#include <utility>

enum Colour
{
    RED,
    BLACK
};

template<class K, class V>
struct RBTreeNode
{
    std::pair<K, V> _kv;
    RBTreeNode* _left;
    RBTreeNode* _right;
    RBTreeNode* _parent;
    Colour _col;

    RBTreeNode(const std::pair<K, V>& kv)
        : _kv(kv)
        , _left(nullptr)
        , _right(nullptr)
        , _parent(nullptr)
        , _col(RED)
    {
    }
};

template<class K, class V>
class RBTree
{
    typedef RBTreeNode<K, V> Node;
public:
    RBTree() : _root(nullptr) {}

    // 禁用拷贝（红黑树拷贝实现复杂，且通常作为map/set底层容器使用）
    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    ~RBTree()
    {
        _Destroy(_root);
        _root = nullptr;
    }

    bool Insert(const std::pair<K, V>& kv)
    {
        if (_root == nullptr)
        {
            _root = new Node(kv);
            _root->_col = BLACK;
            return true;
        }

        Node* parent = nullptr;
        Node* cur = _root;
        while (cur)
        {
            if (cur->_kv.first < kv.first)
            {
                parent = cur;
                cur = cur->_right;
            }
            else if (cur->_kv.first > kv.first)
            {
                parent = cur;
                cur = cur->_left;
            }
            else
            {
                return false; // 重复key
            }
        }

        // 新增节点为红色
        cur = new Node(kv);
        if (parent->_kv.first < kv.first)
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
        return true;
    }

    // ==================== Erase 删除操作 ====================
    bool Erase(const K& key)
    {
        Node* target = Find(key);
        if (target == nullptr)
            return false;

        _Erase(target);
        return true;
    }

    void Clear()
    {
        _Destroy(_root);
        _root = nullptr;
    }

    Node* Find(const K& key)
    {
        Node* cur = _root;
        while (cur)
        {
            if (cur->_kv.first < key)
                cur = cur->_right;
            else if (cur->_kv.first > key)
                cur = cur->_left;
            else
                return cur;
        }
        return nullptr;
    }

    bool IsBalanceTree()
    {
        if (_root == nullptr)
            return true;
        if (_root->_col == RED)
            return false;

        // 计算最左路径黑色节点数作为基准
        int leftBlackNum = 0;
        Node* cur = _root;
        while (cur)
        {
            if (cur->_col == BLACK)
                leftBlackNum++;
            cur = cur->_left;
        }

        return _CheckColour(_root, 0, leftBlackNum);
    }

    int Height()
    {
        return _Height(_root);
    }

    int Size()
    {
        return _Size(_root);
    }

    void InOrder()
    {
        _InOrder(_root);
        std::cout << std::endl;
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
            target->_kv = successor->_kv;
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

    int _Size(Node* root)
    {
        if (root == nullptr) return 0;
        return _Size(root->_left) + _Size(root->_right) + 1;
    }

    int _Height(Node* root)
    {
        if (root == nullptr) return 0;
        int leftH = _Height(root->_left);
        int rightH = _Height(root->_right);
        return (leftH > rightH ? leftH : rightH) + 1;
    }

    bool _CheckColour(Node* root, int blackCount, const int refBlackCount)
    {
        if (root == nullptr)
        {
            if (blackCount != refBlackCount)
            {
                std::cout << "黑色节点数量不相等" << std::endl;
                return false;
            }
            return true;
        }

        if (root->_col == BLACK)
            blackCount++;

        if (root->_col == RED && root->_parent && root->_parent->_col == RED)
        {
            std::cout << root->_kv.first << " 存在连续红色节点" << std::endl;
            return false;
        }

        return _CheckColour(root->_left, blackCount, refBlackCount) && _CheckColour(root->_right, blackCount, refBlackCount);
    }

    void _InOrder(Node* root)
    {
        if (root == nullptr) return;
        _InOrder(root->_left);
        std::cout << root->_kv.first << " ";
        _InOrder(root->_right);
    }

private:
    Node* _root;
};