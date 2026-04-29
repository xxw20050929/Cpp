#define _CRT_SECURE_NO_WARNINGS
#include"vector.h"
namespace xxw {
	void print(const vector<int>& x)
	{
		for (auto a : x)
		{
			std::cout << a << " ";
		}
		std::cout << std::endl;
	}
	void text1()
	{
		vector<int> x;
		x.push_back(1);
		x.push_back(2);
		x.push_back(3);
		x.push_back(4);
		x.push_back(5);
		x[1] = 1;
		for (auto a : x)
		{
			std::cout << a << " ";
		}
		std::cout << std::endl;
		auto i = x.begin() + 1;
		x.erase(i, i + 1);
		print(x);
	}
	void text2()
	{
		vector<int> x;
		x.push_back(1);
		x.push_back(2);
		x.push_back(3);
		x.push_back(4);
		x.push_back(5);
		print(x);
		x.resize(6,5);
		print(x);
	}
	void text3()
	{
		vector<int> x = { 1,2,3,4,5 };
		print(x);
	}
	void text4()
	{
		vector<int> x(10,1);
		print(x);
	}
}
int main()
{
	std::cout << "=== text1 ===" << std::endl;
	xxw::text1();
	std::cout << "=== text2 ===" << std::endl;
	xxw::text2();
	std::cout << "=== text3 ===" << std::endl;
	xxw::text3();
	std::cout << "=== text4 ===" << std::endl;
	xxw::text4();
	return 0;
}