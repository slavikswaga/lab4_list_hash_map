#include "list.hpp"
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