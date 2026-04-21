#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<vector>
#include<set>
#include<map>
using namespace std;
void text_1()
{
	set<int> s = { 1,3,4,5,6,7,9 };
	s.insert(10);
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
	auto a = s.find(11);
	cout << (a==s.end()) << endl;
	pair<set<int>::iterator, set<int>::iterator>it = s.equal_range(9);
	cout << s.erase(10) << endl;
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}
void text_2()
{
	multiset<int> s = { 1,3,4,5,6,7,9 };
	s.insert(10);
	s.insert(3);
	s.insert(3);
	s.insert(2);
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
	auto a = s.find(3);
	while (a != s.end() && *a == 3)

	{
		cout << *a <<" ";
		a++;
	}
	cout << endl;
	pair<set<int>::iterator, set<int>::iterator>it = s.equal_range(9);
	cout << s.erase(3) << endl;
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}
void text_3()
{
	string a[] = {"西瓜","苹果","西瓜","香蕉","苹果","苹果"};
	map<string, int> m;
	for (auto& e : a)
	{
		m[e]++;
	}
	for (const auto& [x, y] : m)
	{
		cout << x << ":" << y << endl;
	}
}
int main()
{
	text_3();
	return 0;
}