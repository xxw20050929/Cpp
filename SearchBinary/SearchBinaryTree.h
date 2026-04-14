#pragma once
#include<iostream>
#include<assert.h>
using namespace std;
template<class K>
struct BStreeNode
{
	BStreeNode* _left;
	BStreeNode* _right;
	K _key;
	BStreeNode(K key)
		:_left(nullptr)
		,_right(nullptr)
		,_key(key)
	{ }
};

template<class K>
class BStree
{
	typedef BStreeNode<K> Node;
public:
	//不允许相等的数插入
	bool Insert(const K& key)
	{
		if (_root == nullptr)
		{
			_root=new Node(key);
			return true;
		}
		Node* cur = _root;
		Node* parent = nullptr;
		while (cur != nullptr)
		{
			parent = cur;
			if (cur->_key < key)
			{
				cur = cur->_right;
				if (cur == nullptr)
				{
					parent->_right = new Node(key);
					return true;
				}
			}
			else if (cur->_key > key) 
			{
				cur = cur->_left;
				if (cur == nullptr)
				{
					parent->_left = new Node(key);
					return true;
				}
			}
			else {
				return false;
			}
		}
	}
	bool Find(const K& key)
	{
		if (_root == nullptr)
		{
			return false;
		}
		Node* cur = _root;
		while (cur != nullptr)
		{
			if (cur->_key < key)
			{
				cur = cur->_right;
			}
			else if (cur->_key > key)
			{
				cur = cur->_left;
			}
			else {
				return true;
			}
		}
		return false;
	}
	void InOrder()//中序遍历
	{
		_InOrder(_root);
		cout << endl;
	}

	bool Erase(const K& key)
	{
		if (_root == nullptr)
		{
			return false;
		}
		Node* cur = _root;
		Node* parent = cur;
		while (cur != nullptr)
		{
			if (cur->_key < key)
			{
				parent = cur;
				cur = cur->_right;
			}
			else if (cur->_key > key)
			{
				parent = cur;
				cur = cur->_left;
			}
			else 
			{
				if (cur->_left == nullptr)
				{
					if (parent->_right == cur)
					{
						parent->_right = cur->_right;
					}
					if (parent->_left == cur)
					{
						parent->_left = cur->_right;
					}
					delete cur;
					return true;
				}
				else if (cur->_right == nullptr)
				{

					if (parent->_right == cur)
					{
						parent->_right = cur->_left;
					}
					if (parent->_left == cur)
					{
						parent->_left = cur->_left;
					}
					delete cur;
					return true;
				}
				else
				{
					Node* replace = cur->_right;
					Node* replaceparent = cur;
					while (replace->_left != nullptr)
					{
						replaceparent = replace;
						replace = replace->_left;
					}
					cur->_key = replace->_key;
					if (replaceparent != cur)
					{
						replaceparent->_left = replace->_right;
					}
					else {
						replaceparent->_right = replace->_right;
					}
					delete replace;
					return true;
				}
			}
		}
		return false;
	}
protected:
	void _InOrder(Node* root)
	{
		if (root == nullptr)
			return ;
		_InOrder(root->_left);
		cout << root->_key << " ";
		_InOrder(root->_right);
	}
private:
	Node* _root = nullptr;
};