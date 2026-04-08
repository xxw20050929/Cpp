#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<list>
#include<string>
using namespace std;
namespace xxw
{
	class person
	{
	public:
		person(string name="张三")
			:_name(name)
		{
			cout << "person()" << endl;
		}
		string& operator=(string& name)
		{
			_name = name;
		}
		~person()
		{
			cout << "~person()" << endl;
		}

	protected:
		string _name;
	};

	class student :public person
	{
	public:
		student(string name="张三", int age = 18, string address = "长沙")
			:person(name)
			,_age(age)
			,_address(address)
		{}
		void print()
		{
			cout << _name <<" "<< _age <<" "<< _address << endl;
		}
		~student()
		{
		}

	private:
		int _age;
		string _address;

	};
}
int main()
{
	xxw::student s;
	s.print();
	return 0;
}