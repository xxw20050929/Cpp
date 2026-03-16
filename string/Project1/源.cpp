#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
int main()
{
	int a = 0;
	auto a1 = a;
	auto a2 = &a;
	auto* a3 = &a;
	auto& a4 = a;
	int& a5 = a;
	auto a6 = a5;
	std::cout << &a << std::endl;
	std::cout << &a1 << std::endl;
	std::cout << &a2 << std::endl;
	std::cout << a3 << std::endl;
	std::cout << &a4 << std::endl;
	std::cout << &a5 << std::endl;
	std::cout << &a6 << std::endl;
	std::string s1("xxxx");
	std::cout << s1 << std::endl;
	std::string s2();
	std::cout << s2 << std::endl;
	std::string s3(s1);
	std::cout << s3 << std::endl;
	std::string s4(2,x);
	std::cout << s4 << std::endl;
	return 0;
}