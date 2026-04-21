#pragma once
#include<iostream>
#include<assert.h>
using namespace std;
template<class K,class V>
struct AVLTreeNode
{
	pair<K, V> _kv;
	AVLTreeNode* _left;
	AVLTreeNode* _right;
	AVLTreeNode* _parent;
	int _bf;//balance factor 平衡因子=H(_right)-H(_left);
	AVLTreeNode(const pair<K, V>& kv)
		:_kv(kv)
		, _left(nullptr)
		, _right(nullptr)
		,_parent(nullptr)
		, _bf(0)
	{

	}
};
template<class K,class V>
class AVLTree
{
	typedef AVLTreeNode<K,V> Node;
	// sing  Node = AVLTreeNode ;
public:
	void InOrder()
	{
		_InOrder(_root);
		cout << endl;
	}
	bool Insert(pair<K, V> kv)
	{
		if (_root == nullptr)
		{
			_root = new Node(kv);
			return true;
		}
		Node* cur = _root;
		Node* parent = nullptr;
		while (cur != nullptr)
		{
			parent = cur;
			if (cur->_kv.first < kv.first)
			{
				cur = cur->_right;
				if (cur == nullptr)
				{
					parent->_right = new Node(kv);
					cur = parent->_right;
					break;
				}
			}
			else if (cur->_kv.first > kv.first)
			{
				cur = cur->_left;
				if (cur == nullptr)
				{
					parent->_left = new Node(kv);
					cur = parent->_left;
					break;
				}
			}
			else {
				return false;
			}
		}
		cur->_parent = parent;
		//控制平衡
		//更新平衡因子
		while (parent)
		{ 
			if (cur == parent->_right)
			{
				parent->_bf++;
			}
			else
			{
				parent->_bf--;
			}
			if (parent->_bf == 0)
			{
				//树高度不变,不影响上一层;
				return true;
			}
			else if (parent->_bf == -1 || parent->_bf == 1)
			{
				//0->1||0->-1树高度改变影响上一层
				cur = parent;
				parent = parent->_parent;
			}
			else if (parent->_bf == -2 || parent->_bf == 2)
			{
				if (parent->_bf == -2 && cur->_bf == -1)
				{
					RobateR(parent);//右单旋转
					break;
				}
				else if(parent->_bf == 2 && cur->_bf == 1)
				{
					RobateL(parent);//左单旋转
					break;
				}
				else if (parent->_bf == -2 && cur->_bf == 1)
				{
					RobateLR(parent);//左右双旋转
					break;
				}
				else if (parent->_bf == 2 && cur->_bf == -1)
				{
					RobateRL(parent);//右左双旋转
					break;
				}
				else
				{
					assert(false);
				}
			}
			else {
				assert(false);
			}
		}
		return true;
	}
	void RobateR(Node* parent)//右单旋转
	{
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		Node* parentparent = parent->_parent;
		parent->_left = subLR;
		if (subLR != nullptr)//防止subLR==nullptr出现空指针解引用即H=0时;
		{
			subLR->_parent = parent;
		}
		subL->_right = parent;
		parent->_parent = subL;
		if (parentparent != nullptr)//parent为子树
		{
			if (parentparent->_left == parent)
			{
				parentparent->_left = subL;
			}
			else {
				parentparent->_right = subL;
			}
			subL->_parent = parentparent;
		}
		else 
		{
			subL->_parent = nullptr;
			_root = subL;//根节点更新
		}
		parent->_bf = subL->_bf = 0;
	}
	void RobateL(Node* parent)//左单旋转
	{
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		Node* parentparent = parent->_parent;
		parent->_right = subRL;
		if (subRL != nullptr)
		{
			subRL->_parent = parent;
		}
		subR->_left = parent;
		parent->_parent = subR;
		if (parentparent != nullptr)
		{
			if (parentparent->_left == parent)
			{
				parentparent->_left = subR;
			}
			else {
				parentparent->_right = subR;
			}
			subR->_parent = parentparent;
		}
		else
		{
			subR->_parent = nullptr;
			_root = subR;
		}
		parent->_bf = subR->_bf = 0;
	}
	void RobateLR(Node* parent)//左右双旋转
	{
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		int bf =subLR->_bf;
		RobateL(subL);
		RobateR(parent);
		if (bf == 0)
		{
			parent->_bf = 0;
			subL->_bf = 0;
			subLR->_bf = 0;
		}
		else if (bf == -1)
		{
			parent->_bf = 1;
			subL->_bf = 0;
			subLR->_bf = 0;
		}
		else if(bf == 1)
		{
			parent->_bf = 0;
			subL->_bf = -1;
			subLR->_bf = 0;
		}
	}
	void RobateRL(Node* parent)//右左双旋转
	{
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		int bf = subRL->_bf;
		RobateR(subR);
		RobateL(parent);
		if (bf == 0)
		{
			parent->_bf = 0;
			subR->_bf = 0;
			subRL->_bf = 0;
		}
		else if (bf == -1)
		{
			parent->_bf = 0;
			subR->_bf = 1;
			subRL->_bf = 0;
		}
		else if(bf==1)
		{
			parent->_bf = -1;
			subR->_bf = 0;
			subRL->_bf = 0;
		}
		else {
			assert(false);
		}
	}
	Node* Find(const K& key)
	{
		Node* cur = _root;
		while (cur)
		{
			if (cur->_kv.first < key)
			{
				cur = cur->_right;
			}
			else if (cur->_kv.first > key)
			{
			cur = cur->_left;
			}
			else
			{
				return cur;
			}
		}
		return nullptr;
	}
	int Height()
	{
		return _Height(_root);
	}
	bool IsBalanceTree()
	{
		return _IsBalanceTree(_root);
	}
	bool Erase(const K& key)
	{
		return _erase(_root, key);
	}
	int Size()
	{
		return _size(_root);
	}
protected:
	void _InOrder(const Node* root)
	{
		if (root == nullptr) return;
		_InOrder(root->_left);
		cout << root->_kv.first << " ";
		_InOrder(root->_right);
	}
	int _Height(const Node* root)
	{
		if (root == nullptr)
		{
			return 0;
		}
		return _Height(root->_left) > _Height(root->_right) ? _Height(root->_left) + 1: _Height(root->_right) + 1;
	}
	bool _IsBalanceTree(const Node* root)
	{
		// 空树也是AVL树
		if (nullptr == root)
			return true;
		// 计算pRoot结点的平衡因子：即pRoot左右子树的高度差
		int leftHeight = _Height(root->_left);
		int rightHeight = _Height(root->_right);
		int diff = rightHeight - leftHeight;
		// 如果计算出的平衡因子与pRoot的平衡因子不相等，或者
		// pRoot平衡因子的绝对值超过1，则一定不是AVL树
		if (abs(diff) >= 2)
		{
			cout << root->_kv.first << "高度差异常" << endl;
			return false;
		}
		if (root->_bf != diff)
		{
			cout << root->_kv.first << "平衡因子异常" << endl;
			return false;
		}
		// pRoot的左和右如果都是AVL树，则该树一定是AVL树
		return _IsBalanceTree(root->_left) && _IsBalanceTree(root->_right);
	}
	bool _erase(Node*& root, const K& key)
	{
		if (root == nullptr)
			return false;

		Node* del = root;
		Node* parent = nullptr;

		// 1. 找到要删除的节点
		while (del && del->_kv.first != key)
		{
			parent = del;
			if (del->_kv.first > key)
				del = del->_left;
			else
				del = del->_right;
		}

		if (del == nullptr) // 没找到
			return false;

		// 2. 开始删除
		Node* cur = nullptr; // 指向替代节点
		if (del->_left == nullptr)
		{
			cur = del->_right;
			if (parent == nullptr)
				_root = cur;
			else
			{
				if (parent->_left == del)
					parent->_left = cur;
				else
					parent->_right = cur;
			}
			if (cur) cur->_parent = parent;
		}
		else if (del->_right == nullptr)
		{
			cur = del->_left;
			if (parent == nullptr)
				_root = cur;
			else
			{
				if (parent->_left == del)
					parent->_left = cur;
				else
					parent->_right = cur;
			}
			if (cur) cur->_parent = parent;
		}
		else
		{
			// 找右子树最小节点
			Node* minNode = del->_right;
			Node* minParent = del;
			while (minNode->_left)
			{
				minParent = minNode;
				minNode = minNode->_left;
			}

			// 替换值
			del->_kv = minNode->_kv;
			del = minNode;
			parent = minParent;
			cur = del->_right;
		}

		delete del;
		del = nullptr;

		// 3. 关键：删除后向上调整平衡
		while (parent)
		{
			if (cur == parent->_right)
				parent->_bf--;
			else
				parent->_bf++;

			if (parent->_bf == -1 || parent->_bf == 1)
			{
				break;
			}
			else if (parent->_bf == 0)
			{
				cur = parent;
				parent = parent->_parent;
			}
			else if (parent->_bf == 2 || parent->_bf == -2)
			{
				Node* child;
				if (parent->_bf == 2)
					child = parent->_right;
				else
					child = parent->_left;

				int cbf = child->_bf;
				if (parent->_bf == -2 && cbf == -1)
				{
					RobateR(parent);
				}
				else if (parent->_bf == 2 && cbf == 1)
				{
					RobateL(parent);
				}
				else if (parent->_bf == -2 && cbf == 1)
				{
					RobateLR(parent);
				}
				else if (parent->_bf == 2 && cbf == -1)
				{
					RobateRL(parent);
				}
			}
			else
			{
				assert(false);
			}
		}

		return true;
	}
	int _size(const Node* root)
	{
		if (root == nullptr)
		{
			return 0;
		}
		return _size(root->_left) + _size(root->_right) + 1;
	}
private:
	Node* _root=nullptr;
};