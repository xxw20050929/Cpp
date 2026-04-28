#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <random>
#include <chrono>
#include"HashTable.h"
// ============================================
// 测试代码
// ============================================

using namespace open_address;
using namespace Hash_bucket;

// 测试辅助宏
#define TEST_ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            std::cerr << "[FAIL] " << msg << " at line " << __LINE__ << std::endl; \
            return false; \
        } \
    } while(0)

#define TEST_PASS(name) std::cout << "[PASS] " << name << std::endl

// ==================== 开放寻址法测试 ====================

bool Test_OpenAddress_Basic()
{
    std::cout << "\n=== Test_OpenAddress_Basic ===" << std::endl;

    HashTable<int, std::string> ht;

    // 测试空表
    TEST_ASSERT(ht.Empty(), "New table should be empty");
    TEST_ASSERT(ht.Size() == 0, "New table size should be 0");
    TEST_ASSERT(ht.Find(1) == nullptr, "Find in empty table should return nullptr");

    // 测试插入
    TEST_ASSERT(ht.Insert({ 1, "one" }), "Insert 1 should succeed");
    TEST_ASSERT(ht.Size() == 1, "Size should be 1 after insert");
    TEST_ASSERT(!ht.Empty(), "Table should not be empty");

    // 测试重复插入
    TEST_ASSERT(!ht.Insert({ 1, "one" }), "Duplicate insert should fail");
    TEST_ASSERT(ht.Size() == 1, "Size should still be 1");

    // 测试查找
    auto* found = ht.Find(1);
    TEST_ASSERT(found != nullptr, "Find existing key should return non-null");
    TEST_ASSERT(found->_kv.second == "one", "Found value should be 'one'");
    TEST_ASSERT(ht.Find(2) == nullptr, "Find non-existing key should return null");

    // 测试删除
    TEST_ASSERT(ht.Erase(1), "Erase existing key should succeed");
    TEST_ASSERT(ht.Size() == 0, "Size should be 0 after erase");
    TEST_ASSERT(ht.Find(1) == nullptr, "Find after erase should return null");
    TEST_ASSERT(!ht.Erase(1), "Erase again should fail");

    TEST_PASS("Test_OpenAddress_Basic");
    return true;
}

bool Test_OpenAddress_MultipleInsert()
{
    std::cout << "\n=== Test_OpenAddress_MultipleInsert ===" << std::endl;

    HashTable<int, int> ht;
    const int N = 100;

    for (int i = 0; i < N; ++i)
    {
        TEST_ASSERT(ht.Insert({ i, i * 10 }), "Insert should succeed");
    }
    TEST_ASSERT(ht.Size() == N, "Size should be N after all inserts");

    // 验证所有元素
    for (int i = 0; i < N; ++i)
    {
        auto* found = ht.Find(i);
        TEST_ASSERT(found != nullptr, "Should find all inserted keys");
        TEST_ASSERT(found->_kv.second == i * 10, "Value should match");
    }

    // 验证不存在的键
    TEST_ASSERT(ht.Find(N) == nullptr, "Should not find non-existing key");
    TEST_ASSERT(ht.Find(-1) == nullptr, "Should not find negative key");

    TEST_PASS("Test_OpenAddress_MultipleInsert");
    return true;
}

bool Test_OpenAddress_DeleteAndReinsert()
{
    std::cout << "\n=== Test_OpenAddress_DeleteAndReinsert ===" << std::endl;

    HashTable<int, std::string> ht;

    // 插入元素
    ht.Insert({ 1, "first" });
    ht.Insert({ 2, "second" });
    ht.Insert({ 3, "third" });

    // 删除中间元素
    TEST_ASSERT(ht.Erase(2), "Erase middle element");

    // 确保其他元素仍可查找（测试DELETE状态不影响探测链）
    auto* found1 = ht.Find(1);
    auto* found3 = ht.Find(3);
    TEST_ASSERT(found1 != nullptr && found1->_kv.second == "first", "Find 1 after erase 2");
    TEST_ASSERT(found3 != nullptr && found3->_kv.second == "third", "Find 3 after erase 2");

    // 重新插入到删除位置
    TEST_ASSERT(ht.Insert({ 2, "second_new" }), "Reinsert at deleted position");
    auto* found2 = ht.Find(2);
    TEST_ASSERT(found2 != nullptr && found2->_kv.second == "second_new", "Find reinserted 2");

    // 再次删除并验证
    ht.Erase(1);
    ht.Erase(3);
    TEST_ASSERT(ht.Find(2) != nullptr, "Find 2 after erasing 1 and 3");

    TEST_PASS("Test_OpenAddress_DeleteAndReinsert");
    return true;
}

bool Test_OpenAddress_StringKey()
{
    std::cout << "\n=== Test_OpenAddress_StringKey ===" << std::endl;

    HashTable<std::string, int> ht;

    ht.Insert({ "apple", 1 });
    ht.Insert({ "banana", 2 });
    ht.Insert({ "cherry", 3 });

    auto* found = ht.Find("banana");
    TEST_ASSERT(found != nullptr && found->_kv.second == 2, "Find string key");

    TEST_ASSERT(!ht.Insert({ "apple", 100 }), "Duplicate string insert should fail");

    ht.Erase("apple");
    TEST_ASSERT(ht.Find("apple") == nullptr, "Find after erase");
    TEST_ASSERT(ht.Find("cherry") != nullptr, "Other keys still exist");

    TEST_PASS("Test_OpenAddress_StringKey");
    return true;
}

bool Test_OpenAddress_Expansion()
{
    std::cout << "\n=== Test_OpenAddress_Expansion ===" << std::endl;

    HashTable<int, int> ht;

    // 插入足够多的元素触发扩容（初始容量为53，0.7*53≈37）
    const int N = 50;
    for (int i = 0; i < N; ++i)
    {
        TEST_ASSERT(ht.Insert({ i, i }), "Insert during expansion");
    }

    // 扩容后验证所有数据
    for (int i = 0; i < N; ++i)
    {
        auto* found = ht.Find(i);
        TEST_ASSERT(found != nullptr, "Find after expansion");
        TEST_ASSERT(found->_kv.second == i, "Value correct after expansion");
    }

    TEST_ASSERT(ht.Size() == N, "Size correct after expansion");

    TEST_PASS("Test_OpenAddress_Expansion");
    return true;
}

bool Test_OpenAddress_Collision()
{
    std::cout << "\n=== Test_OpenAddress_Collision ===" << std::endl;

    // 使用自定义哈希函数制造冲突
    struct BadHash {
        size_t operator()(const int& key) {
            return 0; // 所有键哈希到同一个位置
        }
    };

    HashTable<int, int, BadHash> ht;

    // 插入多个元素，它们都会发生冲突
    for (int i = 0; i < 20; ++i)
    {
        TEST_ASSERT(ht.Insert({ i, i * 100 }), "Insert with collision");
    }

    // 验证所有元素仍可查找
    for (int i = 0; i < 20; ++i)
    {
        auto* found = ht.Find(i);
        TEST_ASSERT(found != nullptr, "Find with collision");
        TEST_ASSERT(found->_kv.second == i * 100, "Value correct with collision");
    }

    // 删除一些元素
    ht.Erase(5);
    ht.Erase(10);
    ht.Erase(15);

    // 验证剩余元素
    for (int i = 0; i < 20; ++i)
    {
        auto* found = ht.Find(i);
        if (i == 5 || i == 10 || i == 15)
        {
            TEST_ASSERT(found == nullptr, "Deleted key should not be found");
        }
        else
        {
            TEST_ASSERT(found != nullptr, "Other keys should still exist");
        }
    }

    TEST_PASS("Test_OpenAddress_Collision");
    return true;
}

// ==================== 链地址法测试 ====================

bool Test_HashBucket_Basic()
{
    std::cout << "\n=== Test_HashBucket_Basic ===" << std::endl;

    Hashbucket<int, std::string> hb;

    // 测试空表
    TEST_ASSERT(hb.Empty(), "New bucket should be empty");
    TEST_ASSERT(hb.Size() == 0, "New bucket size should be 0");
    TEST_ASSERT(hb.Find(1) == nullptr, "Find in empty bucket");

    // 测试插入
    TEST_ASSERT(hb.Insert({ 1, "one" }), "Insert 1 should succeed");
    TEST_ASSERT(hb.Size() == 1, "Size should be 1");

    // 测试重复插入
    TEST_ASSERT(!hb.Insert({ 1, "one" }), "Duplicate insert should fail");

    // 测试查找
    auto* found = hb.Find(1);
    TEST_ASSERT(found != nullptr, "Find existing key");
    TEST_ASSERT(found->_kv.second == "one", "Value should be 'one'");

    // 测试删除
    TEST_ASSERT(hb.Erase(1), "Erase existing key");
    TEST_ASSERT(hb.Find(1) == nullptr, "Find after erase");
    TEST_ASSERT(!hb.Erase(1), "Erase again should fail");

    TEST_PASS("Test_HashBucket_Basic");
    return true;
}

bool Test_HashBucket_MultipleInsert()
{
    std::cout << "\n=== Test_HashBucket_MultipleInsert ===" << std::endl;

    Hashbucket<int, int> hb;
    const int N = 200;

    for (int i = 0; i < N; ++i)
    {
        TEST_ASSERT(hb.Insert({ i, i * 10 }), "Insert should succeed");
    }
    TEST_ASSERT(hb.Size() == N, "Size should be N");

    for (int i = 0; i < N; ++i)
    {
        auto* found = hb.Find(i);
        TEST_ASSERT(found != nullptr, "Should find all keys");
        TEST_ASSERT(found->_kv.second == i * 10, "Value should match");
    }

    TEST_PASS("Test_HashBucket_MultipleInsert");
    return true;
}

bool Test_HashBucket_StringKey()
{
    std::cout << "\n=== Test_HashBucket_StringKey ===" << std::endl;

    Hashbucket<std::string, int> hb;

    hb.Insert({ "hello", 1 });
    hb.Insert({ "world", 2 });
    hb.Insert({ "hash", 3 });
    hb.Insert({ "table", 4 });

    auto* found = hb.Find("hash");
    TEST_ASSERT(found != nullptr && found->_kv.second == 3, "Find string key");

    hb.Erase("world");
    TEST_ASSERT(hb.Find("world") == nullptr, "After erase");
    TEST_ASSERT(hb.Find("hello") != nullptr, "Other keys exist");

    TEST_PASS("Test_HashBucket_StringKey");
    return true;
}

bool Test_HashBucket_Expansion()
{
    std::cout << "\n=== Test_HashBucket_Expansion ===" << std::endl;

    Hashbucket<int, int> hb;

    // 插入超过初始容量的元素触发扩容（初始53，负载因子1.0）
    const int N = 100;
    for (int i = 0; i < N; ++i)
    {
        TEST_ASSERT(hb.Insert({ i, i }), "Insert during expansion");
    }

    for (int i = 0; i < N; ++i)
    {
        auto* found = hb.Find(i);
        TEST_ASSERT(found != nullptr, "Find after expansion");
        TEST_ASSERT(found->_kv.second == i, "Value correct after expansion");
    }

    TEST_PASS("Test_HashBucket_Expansion");
    return true;
}

bool Test_HashBucket_Collision()
{
    std::cout << "\n=== Test_HashBucket_Collision ===" << std::endl;

    struct BadHash {
        size_t operator()(const int& key) {
            return 0;
        }
    };

    Hashbucket<int, int, BadHash> hb;

    // 所有元素哈希到同一个桶
    for (int i = 0; i < 30; ++i)
    {
        TEST_ASSERT(hb.Insert({ i, i * 100 }), "Insert with collision");
    }

    // 验证查找
    for (int i = 0; i < 30; ++i)
    {
        auto* found = hb.Find(i);
        TEST_ASSERT(found != nullptr, "Find with collision");
        TEST_ASSERT(found->_kv.second == i * 100, "Value correct");
    }

    // 删除头节点
    TEST_ASSERT(hb.Erase(29), "Erase head node");
    TEST_ASSERT(hb.Find(29) == nullptr, "Head node deleted");

    // 删除中间节点
    TEST_ASSERT(hb.Erase(15), "Erase middle node");
    TEST_ASSERT(hb.Find(15) == nullptr, "Middle node deleted");

    // 删除尾节点
    TEST_ASSERT(hb.Erase(0), "Erase tail node");
    TEST_ASSERT(hb.Find(0) == nullptr, "Tail node deleted");

    // 验证剩余元素
    for (int i = 0; i < 30; ++i)
    {
        if (i == 0 || i == 15 || i == 29) continue;
        TEST_ASSERT(hb.Find(i) != nullptr, "Other keys exist");
    }

    TEST_PASS("Test_HashBucket_Collision");
    return true;
}

bool Test_HashBucket_MemorySafety()
{
    std::cout << "\n=== Test_HashBucket_MemorySafety ===" << std::endl;

    // 测试构造函数和析构函数（通过创建和销毁大量对象）
    for (int round = 0; round < 10; ++round)
    {
        Hashbucket<int, int> hb;
        for (int i = 0; i < 100; ++i)
        {
            hb.Insert({ i, i });
        }
        // 作用域结束自动调用析构函数
    }

    // 测试插入后删除所有元素
    {
        Hashbucket<int, int> hb;
        for (int i = 0; i < 50; ++i)
        {
            hb.Insert({ i, i });
        }
        for (int i = 0; i < 50; ++i)
        {
            hb.Erase(i);
        }
        TEST_ASSERT(hb.Empty(), "Should be empty after erasing all");
    }

    TEST_PASS("Test_HashBucket_MemorySafety");
    return true;
}

// ==================== 性能对比测试 ====================

void PerformanceTest()
{
    std::cout << "\n========================================" << std::endl;
    std::cout << "=== Performance Comparison Test ===" << std::endl;
    std::cout << "========================================" << std::endl;

    const int N = 10000;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, N * 10);

    std::vector<int> keys;
    for (int i = 0; i < N; ++i)
    {
        keys.push_back(dis(gen));
    }

    // 开放寻址法性能测试
    {
        HashTable<int, int> ht;

        auto start = std::chrono::high_resolution_clock::now();
        for (int key : keys)
        {
            ht.Insert({ key, key });
        }
        auto insert_end = std::chrono::high_resolution_clock::now();

        for (int key : keys)
        {
            ht.Find(key);
        }
        auto find_end = std::chrono::high_resolution_clock::now();

        for (int key : keys)
        {
            ht.Erase(key);
        }
        auto erase_end = std::chrono::high_resolution_clock::now();

        auto insert_ms = std::chrono::duration_cast<std::chrono::microseconds>(insert_end - start).count();
        auto find_ms = std::chrono::duration_cast<std::chrono::microseconds>(find_end - insert_end).count();
        auto erase_ms = std::chrono::duration_cast<std::chrono::microseconds>(erase_end - find_end).count();

        std::cout << "\n[Open Address]" << std::endl;
        std::cout << "  Insert " << N << " items: " << insert_ms << " us" << std::endl;
        std::cout << "  Find " << N << " items: " << find_ms << " us" << std::endl;
        std::cout << "  Erase " << N << " items: " << erase_ms << " us" << std::endl;
    }

    // 链地址法性能测试
    {
        Hashbucket<int, int> hb;

        auto start = std::chrono::high_resolution_clock::now();
        for (int key : keys)
        {
            hb.Insert({ key, key });
        }
        auto insert_end = std::chrono::high_resolution_clock::now();

        for (int key : keys)
        {
            hb.Find(key);
        }
        auto find_end = std::chrono::high_resolution_clock::now();

        for (int key : keys)
        {
            hb.Erase(key);
        }
        auto erase_end = std::chrono::high_resolution_clock::now();

        auto insert_ms = std::chrono::duration_cast<std::chrono::microseconds>(insert_end - start).count();
        auto find_ms = std::chrono::duration_cast<std::chrono::microseconds>(find_end - insert_end).count();
        auto erase_ms = std::chrono::duration_cast<std::chrono::microseconds>(erase_end - find_end).count();

        std::cout << "\n[Hash Bucket]" << std::endl;
        std::cout << "  Insert " << N << " items: " << insert_ms << " us" << std::endl;
        std::cout << "  Find " << N << " items: " << find_ms << " us" << std::endl;
        std::cout << "  Erase " << N << " items: " << erase_ms << " us" << std::endl;
    }
}

// ==================== 主函数 ====================

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << "    HashTable Test Suite" << std::endl;
    std::cout << "========================================" << std::endl;

    int pass_count = 0;
    int total_count = 0;

    // 开放寻址法测试
    total_count++; if (Test_OpenAddress_Basic()) pass_count++;
    total_count++; if (Test_OpenAddress_MultipleInsert()) pass_count++;
    total_count++; if (Test_OpenAddress_DeleteAndReinsert()) pass_count++;
    total_count++; if (Test_OpenAddress_StringKey()) pass_count++;
    total_count++; if (Test_OpenAddress_Expansion()) pass_count++;
    total_count++; if (Test_OpenAddress_Collision()) pass_count++;

    // 链地址法测试
    total_count++; if (Test_HashBucket_Basic()) pass_count++;
    total_count++; if (Test_HashBucket_MultipleInsert()) pass_count++;
    total_count++; if (Test_HashBucket_StringKey()) pass_count++;
    total_count++; if (Test_HashBucket_Expansion()) pass_count++;
    total_count++; if (Test_HashBucket_Collision()) pass_count++;
    total_count++; if (Test_HashBucket_MemorySafety()) pass_count++;

    // 性能测试
    PerformanceTest();

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << pass_count << "/" << total_count << " passed" << std::endl;
    std::cout << "========================================" << std::endl;

    return (pass_count == total_count) ? 0 : 1;
}