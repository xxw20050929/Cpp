#pragma once
#include<iostream>
#include<algorithm>
#include<assert.h>
namespace xxw {
	template<class T>
	class vector
	{
	public:
		//typedef T* iterator;
		using iterator = T*;
		using const_iterator = const T*;
		vector()
		{}
		vector(std::initializer_list<T> il)
		{
			reserve(il.size());
			for (const auto a : il)
			{
				push_back(a);
			}
		}
		/*vector(const vertor<T>& v)
		{
			reserve(v.capacity());
			for (const auto e : v)
			{
				push_back(e);
			}
		}
		
		vector<T>& operator =(const vector<T>& v)
		{
			if (this != &val)
			{
				clear();
				reserve(v.capacity());
				for (const auto e : v)
				{
					push_back(e);
				}
			}
			return *this;
		}*/

		//现代写法
		vector(const vector<T>& v)
			:_start(nullptr), _finish(nullptr), _end_of_storage(nullptr)
		{
			vector<T> tmp(v.begin(), v.end());
			std::swap(_start, tmp._start);
			std::swap(_finish, tmp._finish);
			std::swap(_end_of_storage, tmp._end_of_storage);
		}

		vector<T>& operator =(vector<T> v)
		{
			swap(v);
			return *this;
		}

		vector(size_t n,const T& v = T())
		{
			reserve(n);
			while (_finish != _end_of_storage)
			{
				push_back(v);
			}
		}
		
		/*template <class InputIterator>
		vector(InputIterator first, InputIterator last)
		{
			while (first != last)
			{
				push_back(*first);
			}
		}*/

		template <class InputIterator>
		vector(InputIterator first, InputIterator last,
			typename std::enable_if<
			std::is_base_of<std::input_iterator_tag,
			typename std::iterator_traits<InputIterator>::iterator_category
			>::value
			>::type* = nullptr)
		{
			while (first != last)
			{
				push_back(*first);
				++first;
			}
		}
		void clear()
		{
			_finish = _start;
		}

		~vector()
		{
			if (_start)
			{
				delete[] _start;
				_finish = nullptr;
				_end_of_storage = nullptr;
			}
		}
		iterator begin()
		{
			return _start;
		}
		iterator end()
		{
			return _finish;
		}
		const_iterator begin()const
		{
			return _start;
		}
		const_iterator end()const
		{
			return _finish;
		}

		T& operator[](size_t i)
		{
			assert(i < size());
			return _start[i];
		}

		const T& operator[](size_t i) const
		{
			assert(i < size());
			return _start[i];
		}

		void reserve(size_t n)//扩容
		{
			size_t sz = size();
			if (n > capacity())
			{
				T* tmp = new T[n];
				if (_start)
				{
					for (size_t i = 0; i < sz; i++)
					{
						//tmp[i] = _start[i];//拷贝构造效率低时深拷贝
						std::swap(tmp[i], _start[i]);
					}
					//memcpy(tmp, _start, sizeof(T) * sz);//string需要深拷贝，否则浅拷贝出问题
					delete[] _start;
				}
				_start = tmp;
				_finish = _start + sz;
				_end_of_storage = _start + n;
			}
		}

		void resize(size_t n, T val = T())//改大小n，多填val
		{
			if (n < size())
			{
				_finish = _start+n;
			}
			else
			{
				if (capacity() < n)
				{
					reserve(n);
				}
				while (_finish != _start + n)
				{
					(*_finish) = val;
					++_finish;
				}
			}
		}


		size_t size()const//大小
		{
			return _finish - _start;
		}
		size_t capacity()const//容量
		{
			return _end_of_storage - _start;
		}


		void push_back(const T& x)//尾插
		{
			if (_finish == _end_of_storage)
			{
				reserve(capacity() == 0 ? 4 : capacity() * 2);
			}
			*_finish = x;
			++_finish;
		}

		bool empty() const//判断vector是否为空
		{
			return _start == _finish;
		}
		void pop_back()//尾删
		{
			assert(!empty());
			_finish--;
		}
		iterator insert(iterator pos, const T& x)//在pos位置插入x
		{
			assert(pos <= _finish);
			assert(pos >= _start);
			size_t len = pos - _start;
			if (_finish == _end_of_storage)
			{
				reserve(capacity() == 0 ? 4 : capacity() * 2);
				pos = _start + len;
			}
			iterator end = _finish + 1;
			while (end>pos)
			{
				*end = *(end - 1);
				end--;
			}
			*pos = x;
			_finish++;
			return pos;
		}
		iterator erase(iterator pos)//删除pos位置的元素
		{
			assert(pos < _finish);
			assert(pos >= _start);
			iterator re = pos;
			while (pos + 1 < _finish)
			{
				*pos = *(pos + 1);
				pos++;
			}
			--_finish;
			return  re;
		}
		iterator erase(iterator first, iterator last)//删除first到last位置的元素
		{
			assert(last >= first);
			assert(last <= _finish);
			assert(first >= _start);
			size_t len = last - first;
			iterator end = _finish;
			iterator pos = last;
			while (pos < end)
			{
				*(pos - len) = *pos;
				pos++;
			}
			_finish -= len;
			return  first;
		}

		void swap(vector<T>& v)
		{
			std::swap(_start, v._start);
			std::swap(_finish, v._finish);
			std::swap(_end_of_storage, v._end_of_storage);
		}


	private:
		iterator _start = nullptr;
		iterator _finish = nullptr;
		iterator _end_of_storage = nullptr;

	};
	template <class T>
	void swap(vector<T>& v1, vector<T>& v2)
	{
		v1.swap(v2);
	}
 }
