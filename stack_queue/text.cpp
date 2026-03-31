#define _CRT_SECURE_NO_WARNINGS
#include"queue.h"
#include"stack.h"
void text1()
{
	//xxw::stack<int, std::list<int>> st;
	xxw::stack<int> st;
	st.push(1);
	st.push(2);
	st.push(3);
	st.push(4);
	st.push(5);
	std::cout << st.size() << std::endl;
	while (!st.empty())
	{
		std::cout << st.top() << " ";
		st.pop();
	}
	std::cout << std::endl;
}
void text2()
{
	/*xxw::queue<int, std::list<int>> st;*/
	xxw::queue<int> st;
	st.push(1);
	st.push(2);
	st.push(3);
	st.push(4);
	st.push(5);
	std::cout << st.size() << std::endl;
	while (!st.empty())
	{
		std::cout << st.front() << " ";
		st.pop();
	}
	std::cout << std::endl;
}
int main()
{
	text2();
	return 0;
}