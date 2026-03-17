#define _CRT_SECURE_NO_WARNINGS
#include"string.h"
namespace xxw 
{
	string::string(const char* str )
		:_size(strlen(str))
	{
		_str = new char[_size + 1];
		_capacity = _size;
		strcpy(_str, str);
	}
	string::string(const string& s)
	{
		_str = new char[s._capacity + 1];
		memcpy(_str, s._str,s._size+1);
		_size = s._size;
		_capacity = s._capacity;
	}
	string::~string()
	{
		delete[] _str;
		_str = nullptr;
		_size = 0;
		_capacity = 0;
	}
	void string::resize(size_t n, char ch)
	{
		if (n < _size)
		{
			_size = n;
			_str[_size] = '\0';
		}
		else if (n == _size)
		{
			;
		}
		else
		{
			reserve(n);
			for (; _size < n ; _size++)
			{
				_str[_size] = ch;
			}
			_str[_size] = '\0';
		}
	}
	void string::reserve(size_t n)//扩容
	{
		if (n > _capacity)
		{
			char* tmp = new char[n + 1];
			strcpy(tmp, _str);
			delete[] _str;
			_str = tmp;
			_capacity = n;
		}
	}
	void string::push_back(const char ch)//尾插
	{
		if (_size == _capacity)
		{
			reserve(0 ? 4 : _capacity * 2);
		}
		_str[_size] = ch;
		_size++;
		_str[_size] = '\0';
	}
	void string::append(const char* ch)//尾插字符串
	{
		size_t len = strlen(ch);
		if (len + _size > _capacity)
		{
			reserve(std::max(len + _size, _capacity));
		}
		strcpy(_str + _size, ch);
		_size += len;
	}
	string& string::operator+=(const char* str)
	{
		append(str);
		return *this;
	}
	string& string::operator+=(const char ch)
	{
		push_back(ch);
		return *this;
	}
	string& string::operator=(string& s)
	{
		if (this != &s)
		{
			char* tmp = new char[s._capacity + 1];
			memcpy(tmp, s._str,s._size+1);
			delete[]_str;
			_str = tmp;
			_size = s._size;
			_capacity = s._capacity;
		}
		return *this;
	}
	string& string::operator=(const char* ch)
	{
		size_t len = strlen(ch);
		if (len > _capacity)
		{
			reserve(len);
			_capacity = len;
		}
		_size = len;
		strcpy(_str, ch);

		return *this;
	}
	bool string::operator<(const string& str)
	{
		return strcmp(_str, str._str) < 0;
	}
	bool string::operator<=(const string& str)
	{
		return *this == str || *this < str;
	}
	bool string::operator==(const string& str)
	{
		return strcmp(_str, str._str) == 0;
	}
	bool string::operator!=(const string& str)
	{
		return !(*this == str);
	}
	bool string::operator>(const string& str)
	{
		return !(*this <= str);
	}
	bool string::operator>=(const string& str)
	{
		return !(*this < str);
	}
	void string::swap(string& str)//算法库swap避免深拷贝
	{
		std::swap(_str , str._str);//地址互换
		std::swap(_size, str._size);
		std::swap(_capacity, str._capacity);
	}
	void string::insert(size_t pos, const char ch)
	{
		assert(pos < _size);
		if (_size == _capacity)
		{
			reserve(0 ? 4 : _capacity * 2);
		}
		size_t end = _size+1;
		while (end >= pos && end != npos)
		{
			_str[end] = _str[end-1];
			end--;
		}
		_str[pos] = ch;
		_size++;
	}
	void string::insert(size_t pos, const char* str)
	{
		assert(pos <= _size);
		size_t len = strlen(str);
		if (_size+len >= _capacity)
		{
			reserve(std::max(len + _size, _capacity));
		}
		size_t end = _size;
		while (end>=pos&&end!=npos)
		{
			_str[end + len] = _str[end];
			end--;
		}
		
		/*int y = 0;
		for (int i = pos; i < pos + len; i++)
		{
			_str[i] = str[y];
			y++;
		}*/
		//可以直接用strncpy
		memcpy(_str + pos, str, len);
		_size+=len;
	}
	size_t string::find(const char ch,size_t pos)
	{
		assert(pos < _size);
		for(size_t i = pos ; i < _size; i++)
		{
			if (_str[i] == ch)
			{
				return i;
			}
		}
		return npos;
	}
	size_t string::find(const char* str, size_t pos)
	{
		assert(pos < _size);
		const char* ptr = strstr(_str + pos, str);
		if (ptr)
		{
			return ptr - _str;
		}
		else {
			return npos;
		}
	}
	string string::substr(size_t pos, size_t len) const
	{
		assert(pos < _size);
		if (len == npos || len > _size - pos)
		{
			len = _size - pos;
		}
		
		string sub;
		sub.reserve(len);
		memcpy(sub._str, _str + pos, len);
		sub._size = len;
		return sub;
	}
	void string::erase(size_t pos, size_t len)
	{
		assert(pos < _size);
		if (len < _size - pos)
		{
			//strcpy(_str + pos, _str + pos + len);_str可能有“\0”;可以用memcpy();
			memcpy(_str + pos, _str + pos + len, _size - pos - len + 1);
			_size -= len;
		}
		else
		{
			_size = pos;
			_str[pos] = '\0';
		}
	}
	std::ostream& operator<<(std::ostream& out, const string& s)
	{
		for (auto ch : s)
		{
			out << ch;
		}
		return out;
	}
	std::istream& operator>>(std::istream& in, string& s)
	{
		s.clear();
		int i = 0;
		char buff[256]{};//可以减少s开空间的次数
		char ch;
		ch = in.get();
		while (ch!='\n'&&ch!=' ')
		{
			buff[i++] = ch;
			if (i == 255)
			{
				buff[i] = '\0';
				s += buff;
				i = 0;
			}
			ch = in.get();
		}
		if (i > 0)
		{
			buff[i] = '\0';
			s += buff;
		}
		return in;
	}
	std::istream& getline(std::istream& in, string& s, char delim)
	{
		s.clear();
		int i = 0;
		char buff[256]{};//可以减少s开空间的次数
		char ch;
		ch = in.get();
		while (ch != delim)
		{
			buff[i++] = ch;
			if (i == 255)
			{
				buff[i] = '\0';
				s += buff;
				i = 0;
			}
			ch = in.get();
		}
		if (i > 0)
		{
			buff[i] = '\0';
			s += buff;
		}
		return in;
	}
	void swap(string& x, string& y)
	{
		x.swap(y);
	}
	// const size_t string::npos=-1;
}