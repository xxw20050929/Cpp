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
			:_start(nullptr)
			,_finish(nullptr)
			,_end_of_storage(nullptr)
		{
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

		void reserve(size_t n)
		{
			size_t sz = size();
			if (n > capacity())
			{
				T* tmp = new T[n];
				if (_start)
				{
					memcpy(tmp, _start, sizeof(T) * sz);
					delete[] _start;
				}
				_start = tmp;
				_finish = _start + sz;
				_end_of_storage = _start + n;
			}
		}

		size_t size()const
		{
			return _finish - _start;
		}
		size_t capacity()const
		{
			return _end_of_storage - _start;
		}


		void push_back(const T& x)
		{
			if (_finish == _end_of_storage)
			{
				reserve(capacity() == 0 ? 4 : capacity() * 2);
			}
			*_finish = x;
			++_finish;
		}

		bool empty() const
		{
			return _start == _finish;
		}
		void pop_back()
		{
			assert(!empty());
			_finish--;
		}
		void insert(iterator pos, const T& x)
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
		}
		iterator erase(iterator pos)
		{
			assert(pos <= _finish);
			assert(pos >= _start);
			iterator re = pos;
			while (pos < _finish)
			{
				*pos = *(pos + 1);
				pos++;
			}
			--_finish;
			return  re;
		}
		iterator erase(iterator first, iterator last)
		{
			assert(last >= first);
			assert(last <= _finish);
			assert(first >= _start);
			size_t len = last - first + 1;
			iterator end = _finish;
			iterator pos = last + 1;
			while (pos <= end)
			{
				*(pos - len) = *pos;
				pos++;
			}
			_finish -= len;
			return  first;
		}
	private:
		iterator _start;
		iterator _finish;
		iterator _end_of_storage;


	};






 }