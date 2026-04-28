#include <iostream>
#include <string>
#include <cassert>
#include "Myunordered_set.h"

using namespace std;

void test_basic_insert_find()
{
    cout << "=== test_basic_insert_find ===" << endl;
    Myunordered_set<int> s;

    // 插入
    auto [it1, ok1] = s.insert(10);
    assert(ok1 == true);
    assert(*it1 == 10);

    auto [it2, ok2] = s.insert(20);
    assert(ok2 == true);

    auto [it3, ok3] = s.insert(10);  // 重复插入
    assert(ok3 == false);
    assert(it3 == it1);  // 返回已存在的迭代器

    // 查找
    auto fit = s.find(10);
    assert(fit != s.end());
    assert(*fit == 10);

    auto fit2 = s.find(99);
    assert(fit2 == s.end());

    assert(s.size() == 2);
    assert(!s.empty());

    cout << "PASS" << endl;
}

void test_erase()
{
    cout << "=== test_erase ===" << endl;
    Myunordered_set<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    s.insert(4);
    s.insert(5);

    assert(s.size() == 5);

    // 删除存在的元素
    bool erased = s.erase(3);
    assert(erased == true);
    assert(s.size() == 4);
    assert(s.find(3) == s.end());

    // 删除不存在的元素
    erased = s.erase(99);
    assert(erased == false);
    assert(s.size() == 4);

    cout << "PASS" << endl;
}

void test_iterator()
{
    cout << "=== test_iterator ===" << endl;
    Myunordered_set<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);
    s.insert(40);
    s.insert(50);

    // 遍历计数
    int count = 0;
    for (auto it = s.begin(); it != s.end(); ++it)
    {
        ++count;
        // 验证取到的值在合理范围
        int val = *it;
        assert(val == 10 || val == 20 || val == 30 || val == 40 || val == 50);
    }
    assert(count == 5);

    // 范围for
    count = 0;
    for (const auto& val : s)
    {
        ++count;
    }
    assert(count == 5);

    cout << "PASS" << endl;
}

void test_string()
{
    cout << "=== test_string ===" << endl;
    Myunordered_set<string> s;
    s.insert("hello");
    s.insert("world");
    s.insert("hash");
    s.insert("bucket");

    assert(s.size() == 4);
    assert(s.find("hello") != s.end());
    assert(s.find("notexist") == s.end());

    s.erase("world");
    assert(s.size() == 3);
    assert(s.find("world") == s.end());

    cout << "PASS" << endl;
}

void test_copy()
{
    cout << "=== test_copy ===" << endl;
    Myunordered_set<int> s1;
    s1.insert(1);
    s1.insert(2);
    s1.insert(3);

    // 拷贝构造
    Myunordered_set<int> s2(s1);
    assert(s2.size() == 3);
    assert(s2.find(1) != s2.end());
    assert(s2.find(2) != s2.end());
    assert(s2.find(3) != s2.end());

    // 拷贝赋值
    Myunordered_set<int> s3;
    s3.insert(100);
    s3 = s1;
    assert(s3.size() == 3);
    assert(s3.find(1) != s3.end());
    assert(s3.find(100) == s3.end());  // 旧数据被覆盖

    // 验证 s1 不受影响
    assert(s1.size() == 3);

    cout << "PASS" << endl;
}

void test_move()
{
    cout << "=== test_move ===" << endl;
    Myunordered_set<int> s1;
    s1.insert(1);
    s1.insert(2);
    s1.insert(3);

    // 移动构造
    Myunordered_set<int> s2(std::move(s1));
    assert(s2.size() == 3);
    assert(s2.find(1) != s2.end());

    // 移动赋值
    Myunordered_set<int> s3;
    s3.insert(100);
    s3 = std::move(s2);
    assert(s3.size() == 3);
    assert(s3.find(1) != s3.end());
    assert(s3.find(100) == s3.end());

    cout << "PASS" << endl;
}

void test_rehash()
{
    cout << "=== test_rehash ===" << endl;
    Myunordered_set<int> s;

    // 插入大量元素触发多次扩容
    for (int i = 0; i < 1000; ++i)
    {
        auto [it, ok] = s.insert(i);
        assert(ok == true);
    }

    assert(s.size() == 1000);

    // 验证所有元素都可查找
    for (int i = 0; i < 1000; ++i)
    {
        auto it = s.find(i);
        assert(it != s.end());
        assert(*it == i);
    }

    // 验证不存在的元素找不到
    assert(s.find(1001) == s.end());
    assert(s.find(-1) == s.end());

    cout << "PASS" << endl;
}

void test_clear()
{
    cout << "=== test_clear ===" << endl;
    Myunordered_set<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);

    s.clear();
    assert(s.empty());
    assert(s.size() == 0);
    assert(s.find(1) == s.end());

    // 清空后仍可正常使用
    s.insert(10);
    assert(s.size() == 1);
    assert(s.find(10) != s.end());

    cout << "PASS" << endl;
}

void test_stress()
{
    cout << "=== test_stress ===" << endl;
    Myunordered_set<int> s;

    // 大量插入
    for (int i = 0; i < 10000; ++i)
    {
        s.insert(i);
    }
    assert(s.size() == 10000);

    // 大量查找
    for (int i = 0; i < 10000; ++i)
    {
        assert(s.find(i) != s.end());
    }

    // 大量删除
    for (int i = 0; i < 10000; ++i)
    {
        assert(s.erase(i) == true);
    }
    assert(s.empty());

    cout << "PASS" << endl;
}

int main()
{
    test_basic_insert_find();
    test_erase();
    test_iterator();
    test_string();
    test_copy();
    test_move();
    test_rehash();
    test_clear();
    test_stress();

    cout << "\n========================" << endl;
    cout << "All tests passed!" << endl;
    cout << "========================" << endl;

    return 0;
}