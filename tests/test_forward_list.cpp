#include <forward_list>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
#include <gtest/gtest.h>
#include "../include/TForwardList.h"

namespace {

std::vector<int> toVector(const TForwardList<int>& list) {
  std::vector<int> out;
  for (const int& x : list) {
    out.push_back(x);
  }
  return out;
}

std::vector<int> toVector(const std::forward_list<int>& list) {
  return std::vector<int>(list.begin(), list.end());
}

}  // namespace

TEST(TForwardList, can_create_empty_list)
{
  TForwardList<int> list;

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(0u, list.size());
  EXPECT_TRUE(list.begin() == list.end());
}

TEST(TForwardList, zero_count_constructor_makes_empty_list)
{
  TForwardList<int> list(0, 5);

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(0u, list.size());
}

TEST(TForwardList, filled_constructor_creates_n_equal_values)
{
  TForwardList<int> list(3, 7);

  EXPECT_EQ((std::vector<int>{7, 7, 7}), toVector(list));
}

TEST(TForwardList, push_front_puts_element_at_the_beginning)
{
  TForwardList<int> list;
  list.push_front(1);
  list.push_front(2);
  list.push_front(3);

  EXPECT_EQ(3, list.front());
  EXPECT_EQ(3u, list.size());
  EXPECT_EQ((std::vector<int>{3, 2, 1}), toVector(list));
}

TEST(TForwardList, throws_on_front_or_pop_front_of_empty_list)
{
  TForwardList<int> list;

  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(TForwardList, pop_front_removes_first_element)
{
  TForwardList<int> list;
  list.push_front(1);
  list.push_front(2);
  list.push_front(3);

  list.pop_front();

  EXPECT_EQ((std::vector<int>{2, 1}), toVector(list));
}

TEST(TForwardList, can_use_list_again_after_removing_last_element)
{
  TForwardList<int> list;
  list.push_front(1);
  list.pop_front();

  EXPECT_TRUE(list.empty());
  list.push_front(9);
  EXPECT_EQ((std::vector<int>{9}), toVector(list));
}

TEST(TForwardList, insert_after_puts_element_right_after_position)
{
  TForwardList<int> list;
  list.push_front(3);
  list.push_front(2);
  list.push_front(1);                 // [1 2 3]

  list.insert_after(list.begin(), 99);

  EXPECT_EQ((std::vector<int>{1, 99, 2, 3}), toVector(list));
}

TEST(TForwardList, insert_after_last_element_appends_to_the_end)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);                 // [1 2]

  auto it = list.begin();
  ++it;                               // на последний элемент
  list.insert_after(it, 9);

  EXPECT_EQ((std::vector<int>{1, 2, 9}), toVector(list));
}

TEST(TForwardList, insert_after_end_throws)
{
  TForwardList<int> list;

  EXPECT_THROW(list.insert_after(list.begin(), 1), std::out_of_range);
}

TEST(TForwardList, erase_after_removes_next_element_and_keeps_head)
{
  TForwardList<int> list;
  list.push_front(3);
  list.push_front(2);
  list.push_front(1);                 // [1 2 3]

  auto next = list.erase_after(list.begin());

  EXPECT_EQ((std::vector<int>{1, 3}), toVector(list));
  EXPECT_EQ(3, *next);
}

TEST(TForwardList, erase_after_second_to_last_returns_end)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);                 // [1 2]

  auto next = list.erase_after(list.begin());

  EXPECT_EQ((std::vector<int>{1}), toVector(list));
  EXPECT_TRUE(next == list.end());
}

TEST(TForwardList, erase_after_last_element_throws)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);                 // [1 2]

  auto it = list.begin();
  ++it;                               // на последний элемент, после него ничего нет

  EXPECT_THROW(list.erase_after(it), std::out_of_range);
  EXPECT_EQ((std::vector<int>{1, 2}), toVector(list));
}

TEST(TForwardList, erase_after_on_empty_list_throws)
{
  TForwardList<int> list;

  EXPECT_THROW(list.erase_after(list.begin()), std::out_of_range);
}

TEST(TForwardList, copied_list_has_same_elements)
{
  TForwardList<int> a;
  a.push_front(3);
  a.push_front(2);
  a.push_front(1);

  TForwardList<int> b(a);

  EXPECT_EQ(toVector(a), toVector(b));
}

TEST(TForwardList, copied_list_is_independent_from_source)
{
  TForwardList<int> a;
  a.push_front(2);
  a.push_front(1);

  TForwardList<int> b(a);
  b.push_front(0);
  b.pop_front();
  b.pop_front();

  EXPECT_EQ((std::vector<int>{1, 2}), toVector(a));
  EXPECT_EQ((std::vector<int>{2}), toVector(b));
}

TEST(TForwardList, copy_of_empty_list_is_empty)
{
  TForwardList<int> empty;
  TForwardList<int> copy(empty);

  EXPECT_TRUE(copy.empty());
}

TEST(TForwardList, can_assign_list_to_itself)
{
  TForwardList<int> list(2, 4);

  list = list;

  EXPECT_EQ((std::vector<int>{4, 4}), toVector(list));
}

TEST(TForwardList, assigning_empty_list_clears_target)
{
  TForwardList<int> a(3, 1);
  TForwardList<int> empty;

  a = empty;

  EXPECT_TRUE(a.empty());
}

TEST(TForwardList, assignment_replaces_old_content)
{
  TForwardList<int> a(2, 1);
  TForwardList<int> b;
  b.push_front(9);
  b.push_front(8);
  b.push_front(7);

  a = b;

  EXPECT_EQ((std::vector<int>{7, 8, 9}), toVector(a));
  EXPECT_EQ((std::vector<int>{7, 8, 9}), toVector(b));
}

TEST(TForwardList, can_push_after_clear)
{
  TForwardList<int> list(4, 1);

  list.clear();
  EXPECT_TRUE(list.empty());

  list.push_front(7);
  EXPECT_EQ((std::vector<int>{7}), toVector(list));
}

TEST(TForwardList, postfix_increment_returns_old_position)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);

  auto it = list.begin();
  auto old = it++;

  EXPECT_EQ(1, *old);
  EXPECT_EQ(2, *it);
}

TEST(TForwardList, iterator_can_change_elements)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);

  for (auto it = list.begin(); it != list.end(); ++it) {
    *it += 10;
  }

  EXPECT_EQ((std::vector<int>{11, 12}), toVector(list));
}

TEST(TForwardList, iterator_arrow_gives_access_to_members)
{
  TForwardList<std::string> list;
  list.push_front("hello");

  EXPECT_EQ(5u, list.begin()->size());
}

TEST(TForwardList, const_list_gives_const_access_only)
{
  TForwardList<int> list;
  list.push_front(2);
  list.push_front(1);
  const TForwardList<int>& cl = list;

  static_assert(std::is_const<std::remove_reference_t<decltype(*cl.begin())>>::value,
                "const list must not give mutable access");

  int sum = 0;
  for (auto it = cl.begin(); it != cl.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(3, sum);
}

TEST(TForwardList, can_write_list)
{
  TForwardList<int> list(3, 4);
  std::stringstream sstr;

  sstr << list;

  EXPECT_EQ("4 4 4 ", sstr.str());
}

TEST(TForwardList, works_with_string_elements)
{
  TForwardList<std::string> list;
  list.push_front("world");
  list.push_front("hello");
  list.insert_after(list.begin(), "big");

  std::stringstream sstr;
  sstr << list;
  EXPECT_EQ("hello big world ", sstr.str());
}

// стресс тесты

TEST(TForwardList, stress_test_random_operations_match_std_forward_list)
{
  std::mt19937 rng(42);
  TForwardList<int> mine;
  std::forward_list<int> ref;
  size_t size = 0;

  for (int step = 0; step < 5000; step++) {
    int op = rng() % 4;
    int value = static_cast<int>(rng() % 1000);

    if (op == 0 || size == 0) {
      mine.push_front(value);
      ref.push_front(value);
      size++;
    } else if (op == 1) {
      size_t k = rng() % size;
      auto it = mine.begin();
      auto rit = ref.begin();
      for (size_t i = 0; i < k; i++) {
        ++it;
        ++rit;
      }
      mine.insert_after(it, value);
      ref.insert_after(rit, value);
      size++;
    } else if (op == 2 && size >= 2) {
      size_t k = rng() % (size - 1);
      auto it = mine.begin();
      auto rit = ref.begin();
      for (size_t i = 0; i < k; i++) {
        ++it;
        ++rit;
      }
      mine.erase_after(it);
      ref.erase_after(rit);
      size--;
    } else if (op == 3) {
      mine.pop_front();
      ref.pop_front();
      size--;
    }

    ASSERT_EQ(size, mine.size()) << "step " << step;
    ASSERT_EQ(toVector(ref), toVector(mine)) << "step " << step;
  }
}

TEST(TForwardList, stress_test_many_push_and_pop)
{
  TForwardList<int> list;
  const int n = 100000;

  for (int i = 0; i < n; i++) {
    list.push_front(i);
  }
  EXPECT_EQ(static_cast<size_t>(n), list.size());
  EXPECT_EQ(n - 1, list.front());

  for (int i = n - 1; i >= 0; i--) {
    ASSERT_EQ(i, list.front());
    list.pop_front();
  }
  EXPECT_TRUE(list.empty());
}

TEST(TForwardList, stress_test_copy_of_big_list)
{
  TForwardList<int> list;
  for (int i = 0; i < 20000; i++) {
    list.push_front(i);
  }

  TForwardList<int> copy(list);
  list.clear();

  EXPECT_EQ(20000u, copy.size());
  EXPECT_EQ(19999, copy.front());
}

TEST(TForwardList, no_memory_leaks)
{
  auto ptr = std::make_shared<int>(42); //std::shared_ptr автоматически подсчитывает количество владельцев объекта 42.

  {
    TForwardList<std::shared_ptr<int>> list;
    for (int i = 0; i < 1000; i++)
      list.push_front(ptr);
  }

  EXPECT_EQ(1, ptr.use_count());
}
