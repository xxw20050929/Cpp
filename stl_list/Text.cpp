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
int main()
{
	text2();
	return 0;
}