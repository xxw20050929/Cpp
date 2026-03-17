#define _CRT_SECURE_NO_WARNINGS
#include"string.h"
namespace xxw {
	void test1()
	{
		/*string a("hello world");
		std::cout << a.c_str() << std::endl;
		a[0] = 'x';
		std::cout << a.c_str() << std::endl;
		for (auto w : a)
		{
			std::cout << w;
		}
		std::cout << std::endl;
		string::iterator it1 = a.begin();
		while (it1 != a.end())
		{
			std::cout << *it1 << " ";
			++it1;
		}
		std::cout << std::endl;
		a.push_back('w');
		std::cout << a.c_str() << std::endl;
		a += "xshjdj";
		std::cout << a.c_str() << std::endl;*/
		string s1("hhhxxx");
		std::cout << s1.c_str() << std::endl;
 		s1.insert(2, "sssiiijjj");
		std::cout << s1.c_str() << std::endl;
	}
	void test2()
	{
		string s1="hello world";
		std::cout << s1.c_str() << std::endl;
		s1.erase(1,1 );
		std::cout << s1.c_str() << std::endl;
	}
	void test3()
	{
		string s1("hello world");
		std::cout << s1.c_str() << std::endl;
		s1 = "xxxwww";
		std::cout << s1.c_str() << std::endl;
	}
	void test4()
	{
		string s1("hello world");
		std::cout << s1.c_str() << std::endl;
		s1.resize(20, 'x');
		std::cout << s1.c_str() << std::endl;
	}
	void test5()
	{
		/*string s1("xusguwygwuwws");
		size_t a = s1.find("s");
		std::cout << a << std::endl;*/
		string url = "https://legacy.cplusplus.com/reference/string/string/rfind/";
		size_t i1 = url.find(':');
		if (i1 != string::npos)
		{
			string protocol = url.substr(0, i1);
			std::cout << protocol << std::endl;

			size_t i2 = url.find('/', i1 + 3);
			if (i2 != string::npos)
			{
				string domain = url.substr(i1 + 3, i2 - (i1 + 3));
				std::cout << domain << std::endl;

				string uri = url.substr(i2 + 1);
				std::cout << uri <<std:: endl;
			}
		}
	}
	void test6()
	{
		string s1;
		std::cin >> s1;
		std::cout << s1.c_str() << std::endl;
	}
	void test7()
	{
		string s1("hello world");
		string s2("xxw hello");
		swap(s1, s2);
		s1.swap(s2);
	}
}
int main()
{
	xxw::test7 ();
	return 0;
}
