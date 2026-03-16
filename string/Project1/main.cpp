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
	string::~string()
	{
		delete[] _str;
		_str = nullptr;
		_size = 0;
		_capacity = 0;
	}
	void string::reserve(size_t n)//À©Èİ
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
	void string::push_back(const char ch)//Î²²å
	{
		if (_size == _capacity)
		{
			reserve(0 ? 4 : _capacity * 2);
		}
		_str[_size] = ch;
		_size++;
		_str[_size] = '\0';
	}
	void string::append(const char* ch)//Î²²å×Ö·û´®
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
	void string::insert(size_t pos, const char ch)
	{
		if (_size == _capacity)
		{
			reserve(0 ? 4 : _capacity * 2);
		}
		int end = _size;
		while (end >= (int)pos)
		{
			_str[end + 1] = _str[end];
			end--;
		}
		_str[pos] = ch;
		_size++;
	}
	void string::insert(size_t pos, const char* str)
	{
		size_t len = strlen(str);
		if (_size+len >= _capacity)
		{
			reserve(std::max(len + _size, _capacity));
		}
		int end = _size;
		while (end >= (int)pos)
		{
			_str[end + len] = _str[end];
			end--;
		}
		int y = 0;
		for (int i = pos; i < pos + len; i++)
		{
			_str[i] = str[y];
			y++;
		}
		_size+=len;
	}
	void string::erase(size_t pos, size_t len)
	{
		if (len < _size - pos)
		{

		}
	}
	// const size_t string::npos=-1;
}