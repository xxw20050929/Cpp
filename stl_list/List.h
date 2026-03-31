#pragma once
#include<iostream>
#include<algorithm>

namespace xxw {

	template <class T>
	struct list_node
	{
		list_node<T>* _next;
		list_node<T>* _prev;
		T _data;

		list_node(const T& x=T())
			:_next(nullptr)
			,_prev(nullptr)
			,_data(x)
		{}
	};

	template <class T,class Ref,class Ptr>
	struct list_iterator
	{
		using Node = list_node<T>;
		Node* _node;
		using Self = list_iterator<T,Ref,Ptr>; 
		list_iterator(Node* node)
			:_node(node)
		{}
		//lt*
		Ref operator *()
		{
			return _node->_data;
		}
		//++lt
		Self& operator ++()
		{
			_node = _node->_next;
			return *this;
		}
		Self& operator --()
		{
			_node = _node->_prev;
			return *this;
		}
		Self operator ++(int)
		{
			Self tmp(*this);
			_node = _node->_next;
			return tmp;
		}
		Self operator --(int)
		{
			Self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}
		bool operator != (const Self& lt)const
		{
			return _node != lt._node;
		}
		Ptr operator->() 
		{
			return &_node->_data;
		}

		//const T* operator->() const  // const版本
		//{
		//	return &_node->_data;
		//}
		bool operator==(const Self& lt) const
		{ 
			return _node == lt._node; 
		}
	};


	template<class T>
	class list
	{
		using Node = list_node<T>;
	public:
		using iterator = list_iterator<T, T&,T*>;
		using const_iterator = list_iterator<T, const T&,const T*>;
		iterator begin()
		{
			return iterator(_head->_next);
		}
		iterator end()
		{
			return iterator(_head);
		}
		const_iterator begin() const 
		{ 
			return const_iterator(_head->_next); 
		}
		const_iterator end() const 
		{ 
			return const_iterator(_head); 
		}
		void empty_init()
		{
			_head = new Node;
			_head->_next = _head;
			_head->_prev = _head;
		}
		list()
		{
			empty_init();
		}
		list(std::initializer_list<T> il)
		{
			empty_init();
			for (auto& a : il)
			{
				push_back(a);
			}

		}
		list(size_t n, T val = T())
		{
			empty_init();
			for (size_t i = 0; i < n; i++)
			{
				push_back(val);
			}
		}
		/*list(int n, T val = T())
		{
			empty_init();
			for (size_t i = 0; i < n; i++)
			{
				push_back(val);
			}
		}*/
		template <class InputIterator,
			class = typename std::enable_if<
			!std::is_integral<InputIterator>::value
		>::type>
		list(InputIterator first, InputIterator last)
		{
			empty_init();
			while (first != last)
			{
				push_back(*first);
				++first;
			}
		}
		//传统写法
		/*list(list<T>& lt)
		{
			empty_init();
			for (auto& a : lt)
			{
				push_back(a);
			}
		}*/
		list(const list<T>& lt) 
		{ 
			empty_init();
			list<T> tmp(lt.begin(), lt.end());
			swap(tmp);
		}
		/*list<T>& operator=(const list<T>& lt)
		{
			if (this != &lt)
			{
				clear();
				for (auto& a : lt)
				{
					push_back(a);
				}
			}
		}*/
		list<T>& operator=(list<T> tmp)
		{
			swap(tmp);
			return *this;
		}
		void swap(list<T>& lt)
		{
			std::swap(_head, lt._head);
			std::swap(_size,lt._size);
		}
		~list()
		{
			clear();
			delete _head;
			_head = nullptr;
			_size = 0;
		}
		void clear()
		{
			iterator it = begin();
			while(it != end())
			{
				it = erase(it);
			}
		}

		/*void push_back(const T& x)
		{
			Node* newnode = new Node(x);
			Node* tail = _head->_prev;
			newnode->_prev = tail;
			newnode->_next = _head;
			tail->_next = newnode;
			_head->_prev = newnode;
			++_size;
		}*/
		void push_back(const T& x)
		{
			insert(end(), x);
		}
		void push_front(const T& x)
		{
			insert(begin(), x);
		}
		void pop_back()
		{
			erase(--end());
		}
		void pop_front()
		{
			erase(begin());
		}
		void insert(iterator pos, const T& x)
		{
			Node* cur = pos._node;
			Node* newnode = new Node(x);
			Node* tail = cur->_prev;
			newnode->_prev = tail;
			newnode->_next = cur;
			tail->_next = newnode;
			cur->_prev = newnode;
			++_size;
		}
		iterator erase(iterator pos)
		{
			Node* cur = pos._node;
			Node* tail = cur->_prev;
			Node* next = cur->_next;
			//tail cur next
			tail->_next = next;
			next->_prev = tail;
			delete cur;
			--_size;
			return next;
		}
		size_t size()const
		{
			return _size;
		}


	private:
		Node* _head;
		size_t _size = 0;
	};




}