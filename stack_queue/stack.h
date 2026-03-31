#pragma once
#include<iostream>
#include<algorithm>
#include<vector>
#include<list>
#include<string>
#include<deque>
namespace xxw
{

	template <class T, class Container = std::deque<T>>
	class stack
	{
	public:
		void push(const T& x)
		{
			_con.push_back(x);
		}
		void pop()
		{
			_con.pop_back();
		}
		size_t size()
		{
			return _con.size();
		}
		const T& top()
		{
			return _con.back();
		}
		bool empty()
		{
			return _con.empty();
		}
		void swap()
		{
			_con.swap();
		}
	private:
		Container _con;
	};
	template <class T, class Container = std::deque<T>>
	void swap(stack<T, Container>& s1, stack<T, Container>& s2)
	{
		s1.swap(s2);
	}
}