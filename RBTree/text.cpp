#define _CRT_SECURE_NO_WARNINGS
#include"RBTree.h"
#include<vector>
using namespace std;
void TestRBTree1()
{
	RBTree<int, int> t;
	// 常规的测试用例
	int a[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
	//int a[] = { 4, 2, 6, 1, 3, 5, 15, 7, 16, 14 };

	for (auto e : a)
	{
		if (e == 9)
		{
			int i = 0;
		}

		t.Insert({ e, e });

		cout << "Insert:" << e << "->";
		//t.InOrder();
		cout << t.IsBalanceTree() << endl;
	}
	t.InOrder();

	cout << t.IsBalanceTree() << endl;
}


// 插入一堆随机值，测试平衡，顺便测试一下高度和性能等
void TestRBTree2()
{
	const int N = 1000000;
	vector<int> v;
	v.reserve(N);
	srand(time(0));
	for (size_t i = 0; i < N; i++)
	{
		v.push_back(rand() + i);
	}

	size_t begin2 = clock();
	RBTree<int, int> t;
	for (auto e : v)
	{
		t.Insert(make_pair(e, e));
	}
	size_t end2 = clock();
	cout << "Insert:" << end2 - begin2 << endl;
	cout << t.IsBalanceTree() << endl;

	cout << "Height:" << t.Height() << endl;
	cout << "Size:" << t.Size() << endl;
	size_t begin1 = clock();
	// 确定在的值
	/*for (auto e : v)
	{
		t.Find(e);
	}*/

	// 随机值
	for (size_t i = 0; i < N; i++)
	{
		t.Find((rand() + i));
	}
	size_t end1 = clock();
	cout << "Find:" << end1 - begin1 << endl;
}
void TestRBTree3()
{
	RBTree<int, int> tree;

	// 插入测试
	int arr[] = { 10, 5, 15, 3, 7, 12, 18, 2, 4, 6, 8, 11, 13, 17, 19 };
	for (auto x : arr)
	{
		tree.Insert(make_pair(x, x));
	}

	cout << "中序遍历：";
	tree.InOrder();
	cout << "是否平衡：" << tree.IsBalanceTree() << endl;

	// 删除测试（各种场景全覆盖）
	tree.Erase(10);
	tree.Erase(5);
	tree.Erase(15);
	tree.Erase(3);
	tree.Erase(7);
	tree.Erase(12);

	cout << "删除后中序：";
	tree.InOrder();
	cout << "是否平衡：" << tree.IsBalanceTree() << endl;

	// 删光
	tree.Clear();
	cout << "清空后大小：" << tree.Size() << endl;
}
int main()
{
	TestRBTree3();

	return 0;
}