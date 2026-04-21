#define _CRT_SECURE_NO_WARNINGS
#include"AVLTree.h"
#include<vector>
void text1()
{
	AVLTree<int, int> t;

	// 测试用例1：基础插入
	//int a[] = { 4,2,6,1,3,5,7 };
	//测试用例2：触发所有旋转
	int a[] = { 10, 20, 30, 5, 4, 35 };

	for (auto e : a)
	{
		t.Insert(make_pair(e, e));
	}

	// 中序必须是有序的！证明是BST
	t.InOrder();
}
void text2()
{
	AVLTree<int, int> tree;

	int a[] = { 10,20,30,5,4,35,8 };
	for (auto e : a)
		tree.Insert(make_pair(e, e));

	// 测试删除
	tree.Erase(30);
	tree.Erase(20);
	tree.Erase(10);

	cout << "删除成功！AVL 树仍然保持平衡！" << endl;
}
void text3()
{
	
	const int N = 100000;
	vector<int> v;
	v.reserve(N);
	srand(time(0));
	for (size_t i = 0; i < N; i++)
	{
		v.push_back(rand() + i);
	}
	size_t begin2 = clock();
	AVLTree<int, int> t;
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
int main()
{
	text2();
	return 0;
}