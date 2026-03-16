#define _CRT_SECURE_NO_WARNINGS
#include"string.h"
#include<iostream>
int main()
{
	xxw::string a("hello world");
	std::cout << a.c_str() << std::endl;
	a[0] = 'x';
	std::cout << a.c_str() << std::endl;
	for (auto w : a)
	{
		std::cout<<w;
	}
	std::cout << std::endl;
	xxw::string::iterator it1 = a.begin();
	while (it1 != a.end())
	{
		std::cout << *it1 << " ";
		++it1;
	}
	std::cout << std::endl;
	a.push_back('w');
	std::cout << a.c_str() << std::endl;
	a += "xshjdj";
	std::cout << a.c_str() << std::endl;
	xxw::string s1("hhhxxx");
	//char a1 = 'q';
	s1.insert(0, "sssiiijjj");
	std::cout << s1.c_str() << std::endl;
	return 0;
}
