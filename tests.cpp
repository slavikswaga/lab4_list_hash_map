#include "list.hpp"
#include "hash_map.hpp"
#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <stdexcept>

TEST(ListTest, EmptyAndSize)
{
    DoubleLinkedList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);


    list.push_back(1);

    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 1u);
}

TEST(ListTest, FrontBackThrowOnEmpty)
{
    DoubleLinkedList<int> list;

    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(ListTest, PushFrontBackAndFrontBack)
{
    DoubleLinkedList<int> list;

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);

    list.push_front(0);
    EXPECT_EQ(list.front(), 0);
    EXPECT_EQ(list.back(), 3);
    EXPECT_EQ(list.size(), 4u);
}

TEST(ListTest, PopFrontBack)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_front();
    EXPECT_EQ(list.front(), 2);
    EXPECT_EQ(list.size(), 2u);

    list.pop_back();
    EXPECT_EQ(list.back(), 2);
    EXPECT_EQ(list.size(), 1u);

    list.pop_back();
    EXPECT_TRUE(list.empty());

    // pop на пустом не должен падать
    EXPECT_NO_THROW(list.pop_front());
    EXPECT_NO_THROW(list.pop_back());
    EXPECT_TRUE(list.empty());
}

TEST(ListTest, GetAtAndSubscript)
{
    DoubleLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    EXPECT_EQ(list.getAt(0), 10);
    EXPECT_EQ(list.getAt(1), 20);
    EXPECT_EQ(list.getAt(2), 30);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);

    EXPECT_THROW(list.getAt(3), std::out_of_range);
    EXPECT_THROW(list[3], std::out_of_range);
}

TEST(ListTest, Insert)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(3);

    list.insert(1, 2);   // вставка в середину

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.getAt(0), 1);
    EXPECT_EQ(list.getAt(1), 2);
    EXPECT_EQ(list.getAt(2), 3);

    list.insert(0, 0);   // вставка в начало
    EXPECT_EQ(list.front(), 0);
    EXPECT_EQ(list.size(), 4u);

    list.insert(list.size(), 4); // вставка в конец
    EXPECT_EQ(list.back(), 4);
    EXPECT_EQ(list.size(), 5u);
}

TEST(ListTest, Erase)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.erase(1);   // удалить 2

    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.getAt(0), 1);
    EXPECT_EQ(list.getAt(1), 3);

    list.erase(0);
    EXPECT_EQ(list.front(), 3);
    EXPECT_EQ(list.size(), 1u);

    list.erase(0);
    EXPECT_TRUE(list.empty());

    EXPECT_THROW(list.erase(0), std::out_of_range);
}

TEST(ListTest, Clear)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.clear();

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);

    list.push_back(4);
    EXPECT_EQ(list.front(), 4);
    EXPECT_EQ(list.back(), 4);
    EXPECT_EQ(list.size(), 1u);
}

TEST(ListTest, Iterators)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();

    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list.end());

    auto last = list.end();
    --last;
    EXPECT_EQ(*last, 3);
    --last;
    EXPECT_EQ(*last, 2);
    --last;
    EXPECT_EQ(*last, 1);
}

TEST(ListTest, ConstIterators)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    const auto& c = list;

    auto it = c.cbegin();

    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, c.cend());

    auto last = c.cend();
    --last;
    EXPECT_EQ(*last, 3);
}

TEST(ListTest, CopyConstructor)
{
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);

    DoubleLinkedList<int> b(a);

    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(b.back(), 2);

    b.front() = 100;

    EXPECT_EQ(a.front(), 1);
    EXPECT_EQ(b.front(), 100);
}

TEST(HashMapTest, EmptyAndSize)
{
    Hash_map<int, int> map;

    EXPECT_TRUE(map.empty());
    EXPECT_EQ(map.size(), 0u);
    EXPECT_EQ(map.bucket_count(), 4u);

    map.insert(1, 10);

    EXPECT_FALSE(map.empty());
    EXPECT_EQ(map.size(), 1u);
}

TEST(HashMapTest, InsertAndFind)
{
    Hash_map<int, int> map;

    map.insert(1, 10);
    map.insert(2, 20);

    EXPECT_EQ(map.size(), 2u);

    auto it1 = map.find(1);
    ASSERT_NE(it1, map.end());
    EXPECT_EQ(it1->first, 1);
    EXPECT_EQ(it1->second, 10);

    auto it2 = map.find(2);
    ASSERT_NE(it2, map.end());
    EXPECT_EQ(it2->second, 20);

    EXPECT_EQ(map.find(3), map.end());
}

TEST(HashMapTest, InsertExistingKeyDoesNotOverwrite)
{
    Hash_map<int, int> map;

    map.insert(1, 10);
    map.insert(1, 20);

    EXPECT_EQ(map.size(), 1u);
    EXPECT_EQ(map.at(1), 10);
}

TEST(HashMapTest, AtThrowsOnMissingKey)
{
    Hash_map<int, int> map;

    EXPECT_THROW(map.at(1), std::out_of_range);

    map[1] = 10;
    EXPECT_EQ(map.at(1), 10);
    EXPECT_THROW(map.at(2), std::out_of_range);
}

TEST(HashMapTest, Count)
{
    Hash_map<int, int> map;

    EXPECT_EQ(map.count(1), 0u);

    map[1] = 10;
    EXPECT_EQ(map.count(1), 1u);
    EXPECT_EQ(map.count(2), 0u);
}

TEST(HashMapTest, Erase)
{
    Hash_map<int, int> map;

    map[1] = 10;
    map[2] = 20;

    EXPECT_TRUE(map.erase(1));
    EXPECT_EQ(map.size(), 1u);
    EXPECT_EQ(map.count(1), 0u);
    EXPECT_EQ(map.at(2), 20);

    EXPECT_FALSE(map.erase(1));
    EXPECT_EQ(map.size(), 1u);

    EXPECT_TRUE(map.erase(2));
    EXPECT_TRUE(map.empty());
}

TEST(HashMapTest, LoadFactorAndMaxLoadFactor)
{
    Hash_map<int, int> map;

    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 1.5f);
    EXPECT_FLOAT_EQ(map.load_factor(), 0.0f);

    map[1] = 10;

    EXPECT_GT(map.load_factor(), 0.0f);
    EXPECT_LE(map.load_factor(), map.get_max_load_factor());

    map.set_max_load_factor(0.5f);
    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 0.5f);

    map.set_max_load_factor(-1.0f);
    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 0.5f);
}

TEST(HashMapTest, ReserveAndRehash)
{
    Hash_map<int, int> map;
    map.set_max_load_factor(1.0f);

    map.reserve(10);
    EXPECT_GE(map.bucket_count(), 10u);

    map.rehash(32);
    EXPECT_EQ(map.bucket_count(), 32u);

    map[1] = 10;
    map[2] = 20;

    map.rehash(64);
    EXPECT_EQ(map.bucket_count(), 64u);
    EXPECT_EQ(map.at(1), 10);
    EXPECT_EQ(map.at(2), 20);
}