#pragma once
#include<iostream>
#include<algorithm>
#include<list>
#include<deque>
namespace xxw
{

	template <class T, class Container = std::deque<T>>
	class queue
	{
	public:
		void push(const T& x)
		{
			_con.push_back(x);
		}
		void pop()
		{
			_con.pop_front();
		}
		size_t size()
		{
			return _con.size();
		}
		const T& back()
		{
			return _con.back();
		}
		const T& front()
		{
			return _con.front();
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
	void swap(queue<T, Container>& q1, queue<T, Container>& q2)
	{
		q1.swap(q2);
	}
}