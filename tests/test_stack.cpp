#include <cstddef>
#include <deque>
#include <random>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <gtest/gtest.h>
#include "TStack.h"

TEST(TStack, can_create_empty_stack)
{
    TStack<int> s;

    EXPECT_TRUE(s.empty());
    EXPECT_EQ(0u, s.size());
}

TEST(TStack, push_adds_element_on_top)
{
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(3, s.top());
    EXPECT_EQ(3u, s.size());
    EXPECT_FALSE(s.empty());
}

TEST(TStack, pop_removes_top_element)
{
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    s.pop();

    EXPECT_EQ(2, s.top());
    EXPECT_EQ(2u, s.size());
}

TEST(TStack, elements_come_out_in_reverse_order)
{
    TStack<int> s;
    for (int i = 0; i < 100; i++) {
        s.push(i);                       // заставляем вектор несколько раз расшириться
    }

    for (int i = 99; i >= 0; i--) {
        EXPECT_EQ(i, s.top());
        s.pop();
    }
    EXPECT_TRUE(s.empty());
}

TEST(TStack, throws_when_pop_or_top_on_empty_stack)
{
    TStack<int> s;

    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(TStack, can_read_top_of_const_stack)
{
    TStack<int> s;
    s.push(7);
    const TStack<int>& cs = s;

    EXPECT_EQ(7, cs.top());
}

TEST(TStack, can_push_after_clear)
{
    TStack<int> s;
    s.push(1);
    s.push(2);

    s.clear();

    EXPECT_TRUE(s.empty());
    s.push(7);
    EXPECT_EQ(7, s.top());
    EXPECT_EQ(1u, s.size());
}

TEST(TStack, works_with_std_deque_as_container)
{
    TStack<int, std::deque<int>> s;
    s.push(1);
    s.push(2);

    EXPECT_EQ(2, s.top());
    s.pop();
    EXPECT_EQ(1, s.top());
}

TEST(TStack, can_read_stack)
{
    TStack<int> s;
    std::stringstream sstr;
    sstr << "1 2 3\n";

    sstr >> s;

    EXPECT_EQ(3u, s.size());
    EXPECT_EQ(3, s.top());
}

TEST(TStack, can_write_stack)
{
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    std::stringstream sstr;

    sstr << s;

    EXPECT_EQ("1 2 3 ", sstr.str());
}
// жесткие стресс тесты

TEST(TStack, hard_random_ops_match_std_vector)
{
  TStack<int> s;
  std::vector<int> ref;
  std::mt19937 rng(31337);

  for (int step = 0; step < 300000; step++) {
    if (rng() % 100 < 55 || ref.empty()) {       // push
      s.push(step);
      ref.push_back(step);
    } else {                                     // pop
      s.pop();
      ref.pop_back();
    }

    if (step % 50000 == 49999) {                 // периодически clear
      s.clear();
      ref.clear();
    }

    ASSERT_EQ(ref.size(), s.size()) << "step " << step;
    ASSERT_EQ(ref.empty(), s.empty()) << "step " << step;
    if (!ref.empty()) {
      ASSERT_EQ(ref.back(), s.top()) << "step " << step;
    }
    if (step % 1009 == 0) {                      // полное сравнение содержимого
      std::stringstream expected, actual;
      for (int x : ref) {
        expected << x << " ";
      }
      actual << s;
      ASSERT_EQ(expected.str(), actual.str()) << "step " << step;
    }
  }
}

TEST(TStack, hard_million_push_then_pop_all)
{
  TStack<int> s;
  for (int i = 0; i < 1000000; i++) {
    s.push(i);
  }
  ASSERT_EQ(1000000u, s.size());
  ASSERT_EQ(999999, s.top());

  for (int i = 999999; i >= 0; i--) {
    ASSERT_EQ(i, s.top()) << "i " << i;
    s.pop();
  }
  ASSERT_TRUE(s.empty());
  ASSERT_THROW(s.top(), std::out_of_range);
}

TEST(TStack, hard_throws_on_empty_many_times_and_reuse)
{
  TStack<int> s;
  for (int round = 0; round < 500; round++) {
    ASSERT_THROW(s.pop(), std::out_of_range) << "round " << round;
    ASSERT_THROW(s.top(), std::out_of_range) << "round " << round;

    const TStack<int>& cs = s;
    ASSERT_THROW(cs.top(), std::out_of_range) << "round " << round;

    int k = round % 50;
    for (int i = 0; i < k; i++) {
      s.push(i);
    }
    for (int i = 0; i < k; i++) {
      s.pop();
    }
    ASSERT_TRUE(s.empty()) << "round " << round;

    s.push(round);                               // после исключений стек работает
    ASSERT_EQ(round, s.top()) << "round " << round;
    s.clear();
    ASSERT_TRUE(s.empty()) << "round " << round;
  }
}

TEST(TStack, hard_copies_and_assignments_are_independent)
{
  TStack<int> a;
  for (int i = 0; i < 10000; i++) {
    a.push(i);
  }

  TStack<int> b = a;                             // копия
  TStack<int> c;
  c.push(-1);
  c = a;                                         // присваивание поверх другого стека

  b.pop();
  b.push(-5);                                    // в b вершина -5, в a все без изменений
  c.pop();
  c.pop();                                       // в c на 2 элемента меньше

  ASSERT_EQ(10000u, a.size());
  ASSERT_EQ(9999, a.top());
  ASSERT_EQ(10000u, b.size());
  ASSERT_EQ(-5, b.top());
  ASSERT_EQ(9998u, c.size());
  ASSERT_EQ(9997, c.top());

  a = a;                                         // самоприсваивание
  ASSERT_EQ(10000u, a.size());
  ASSERT_EQ(9999, a.top());

  TStack<int> d;
  d.push(42);
  a = d;                                         // присваивание меньшего стека
  ASSERT_EQ(1u, a.size());
  EXPECT_EQ(42, a.top());
}
