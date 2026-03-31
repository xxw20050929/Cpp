#define _CRT_SECURE_NO_WARNINGS
#include"List.h"
void text1()
{
	xxw::list<int> lt;
	lt.push_back(1);
	lt.push_back(2);
	lt.push_back(3);
	lt.push_back(4);
	lt.push_front(-1);
	lt.push_front(-2);
	//std::cout << it.size();
	xxw::list<int>::iterator it = lt.begin();
	while (it != lt.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;
	lt.pop_back();
	lt.pop_back();
	lt.pop_front();
	lt.pop_front();
	it = lt.begin();
	while (it != lt.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;

}
void text2()
{
	xxw::list<int> lt1 = { 1,3,4,5,6,8 };
	xxw::list<int>::iterator it = lt1.begin();
	while (it != lt1.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;
	xxw::list<int> lt2(lt1);
	it = lt2.begin();
	while (it != lt2.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;
	xxw::list<int> lt3(10);
	it = lt3.begin();
	while (it != lt3.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;
}
struct A
{
	int _a1;
	int _a2;
	A(int a1 = 0, int a2 = 0)
		:_a1(a1)
		,_a2(a2)
	{}
};
void text3()
{
	xxw::list<A> lt1;
	lt1.push_front({ 1,1 });
	lt1.push_front({ -1,-1 });
	lt1.push_back({ 2,2 });
	xxw::list<A>::iterator it = lt1.begin();
	while (it != lt1.end())
	{
		std::cout << (*it)._a1 << ":" << (*it)._a2 << std::endl;
		//为了可读性省略一个->
		std::cout << it->_a1 <<":" << it->_a2 << std::endl;
		std::cout << it.operator->()->_a1 << ":" << it.operator->()->_a2 << std::endl;
		++it;
	}
	
}
int main()
{
	text3();
	return 0;
}