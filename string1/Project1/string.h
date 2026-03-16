#pragma once
#include <string.h>
#include<assert.h>
#include <algorithm>
namespace xxw 
{
	class string{
	public:
		/*string()
			:_str(new char[1]{'\0'})
			,_size(0)
			,_capacity(0)
		{}*/
		string(const char* str = "\0");
		~string();




		char& operator[](size_t pos)
		{
			assert(pos < _size);
			return _str[pos];
		}
		const char& operator[](const size_t pos) const 
		{
			assert(pos < _size);
			return _str[pos];
		}

		typedef char* iterator;
		iterator begin()
		{
			return _str;
		}
		iterator end()
		{
			return _str + _size;
		}

		typedef const char* const_iterator;
		iterator begin()const
		{
			return _str;
		}
		iterator end()const
		{
			return _str + _size;
		}

		size_t size() const//读取_size
		{
			return _size;
		}
		const char* c_str() const//读取_str
		{
			return _str;
		}
		void reserve(size_t n);
		void push_back(const char ch);
		void append(const char* ch);
		string& operator +=(const char* str);
		string& operator +=(const char sh);
		void insert(size_t pos,const char ch);
		void insert(size_t pos,const char* str);
		void erase(size_t pos=0,size_t len=npos );
	private:
		char* _str;
		size_t _size;
		size_t _capacity;
		//在cpp中对整形const static进行了特殊处理，一般声明与定义分离
		const static size_t npos=-1;
	};
}