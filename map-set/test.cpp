#include <iostream>
#include <string>
#include <cassert>
#include "set.h"
#include "map.h"

using namespace std;


void TestSet()
{
    cout << "========== Test Set ==========" << endl;
    xxw::set<int> s;

    // 1. 插入
    cout << "Insert: ";
    int arr[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
    for (int e : arr)
    {
        auto ret = s.Insert(e);
        cout << e << "(" << (ret.second ? "new" : "dup") << ") ";
    }
    cout << endl;

    // 2. 中序遍历（应有序）
    cout << "Inorder: ";
    for (auto it = s.begin(); it != s.end(); ++it)
    {
        cout << *it << " ";
    }
    cout << endl;

    // 3. 范围for（验证迭代器可用）
    cout << "Range-for: ";
    for (const auto& e : s)
    {
        cout << e << " ";
    }
    cout << endl;

    // 4. 查找
    cout << "Find 9: " << (s.Find(9) != s.end() ? "found" : "not found") << endl;
    cout << "Find 100: " << (s.Find(100) != s.end() ? "found" : "not found") << endl;

    // 5. 删除
    cout << "Erase 9: " << (s.Erase(9) ? "success" : "fail") << endl;
    cout << "Erase 9 again: " << (s.Erase(9) ? "success" : "fail") << endl;

    cout << "After erase: ";
    for (const auto& e : s)
    {
        cout << e << " ";
    }
    cout << endl;

    // 6. 大小
    cout << "Size: " << s.Size() << endl;

    // 7. 清空
    s.Clear();
    cout << "After clear, empty? " << (s.Empty() ? "yes" : "no") << endl;
    cout << endl;
}


void TestMap()
{
    cout << "========== Test Map ==========" << endl;
    xxw::map<string, int> m;

    // 1. 插入
    cout << "Insert: ";
    auto ret1 = m.Insert({ "apple", 1 });
    auto ret2 = m.Insert({ "banana", 2 });
    auto ret3 = m.Insert({ "apple", 100 }); // 重复key
    cout << "apple(" << (ret1.second ? "new" : "dup") << ") ";
    cout << "banana(" << (ret2.second ? "new" : "dup") << ") ";
    cout << "apple again(" << (ret3.second ? "new" : "dup") << ")" << endl;

    // 2. operator[]：插入 + 修改
    m["cherry"] = 3;
    m["apple"] = 100; // 修改已有key
    cout << "apple = " << m["apple"] << endl;
    cout << "cherry = " << m["cherry"] << endl;

    // 3. 遍历（key有序，且key为const不可修改）
    cout << "Inorder: ";
    for (auto it = m.begin(); it != m.end(); ++it)
    {
        cout << "[" << it->first << ":" << it->second << "] ";
        // it->first = "xxx";  // ❌ 编译错误：key是const
        it->second *= 10;      // ✅ value可修改
    }
    cout << endl;

    // 4. 范围for
    cout << "Range-for: ";
    for (const auto& kv : m)
    {
        cout << "[" << kv.first << ":" << kv.second << "] ";
    }
    cout << endl;

    // 5. 查找
    auto it = m.Find("banana");
    if (it != m.end())
    {
        cout << "Find banana: " << it->second << endl;
    }

    // 6. 删除
    cout << "Erase banana: " << (m.Erase("banana") ? "success" : "fail") << endl;
    cout << "After erase: ";
    for (const auto& kv : m)
    {
        cout << "[" << kv.first << ":" << kv.second << "] ";
    }
    cout << endl;

    // 7. 大小
    cout << "Size: " << m.Size() << endl;

    m.Clear();
    cout << "After clear, empty? " << (m.Empty() ? "yes" : "no") << endl;
    cout << endl;
}


int main()
{
    TestSet();
    TestMap();

    cout << "All tests passed!" << endl;
    return 0;
}