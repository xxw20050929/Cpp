#define _CRT_SECURE_NO_WARNINGS
#include"vector.h"
namespace xxw {
	void print(const vector<int>& x)
	{
		for (auto a : x)
		{
			std::cout << a << " ";
		}
		std::cout << std::endl << x[1] << std::endl;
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
		x.erase(i, i);
		print(x);
	}
}
int main()
{
	xxw::text1();
	return 0;
}