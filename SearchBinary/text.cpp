#define _CRT_SECURE_NO_WARNINGS
#include"SearchBinaryTree.h"
int main()
{
	int a[] = { 8,3,1,10,6,4,7,14,13 };
	BStree<int> tree;
	for (auto& e : a)
	{
		tree.Insert(e);
	}
	tree.InOrder();
	tree.Erase(3);
	tree.InOrder();


	tree.Erase(8);
	tree.InOrder();
	for (auto& e : a)
	{
		tree.Erase(e);
	}
	return 0;
}