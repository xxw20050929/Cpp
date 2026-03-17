#pragma once
#include <string.h>
#include<assert.h>
#include <algorithm>
#include<iostream>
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
		string(const string& s);
		string& operator +=(const char* str);
		string& operator +=(const char sh);
		string& operator =(string& s);
		string& operator =(const char* ch);
		bool operator <(const string& str);
		bool operator<=(const string& str);
		bool operator==(const string& str);
		bool operator!=(const string& str);
		bool operator>(const string& str);
		bool operator>=(const string& str);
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
		void resize(size_t n, char ch = '\0');
		void reserve(size_t n);
		void push_back(const char ch);
		void append(const char* ch);
		void clear()
		{
			_str[0] = '\0';
			_size = 0;
		}
		void swap(string& str);

		//插入
		void insert(size_t pos,const char ch);
		void insert(size_t pos,const char* str);
		size_t find(const char ch,size_t pos=0);
		size_t find(const char* str,size_t pos=0);
		string substr(size_t pos = 0, size_t len = npos) const;//提取子串
		//删除
		void erase(size_t pos=0,size_t len=npos );
		//


	//在cpp中对整形const static进行了特殊处理，一般声明与定义分离
		const static size_t npos = -1;
	private:
		char* _str;
		size_t _size;
		size_t _capacity;
	};

	std::ostream& operator<<(std::ostream& out, const string& s);
	std::istream& operator>>(std::istream& in, string& s);
	std::istream& getline(std::istream& in, string& s, char delim = '\n');
	template <class T> void swap(T& a, T& b)
	{
		T c(a); a = b; b = c;
	}
	void swap(string& x, string& y);
}