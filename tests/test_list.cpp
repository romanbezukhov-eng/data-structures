#include <list>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
#include <gtest/gtest.h>
#include "../include/TList.h"

namespace {

// обход вперёд через итераторы
std::vector<int> toVector(const TList<int>& list) {
  std::vector<int> out;
  for (auto it = list.begin(); it != list.end(); ++it) {
    out.push_back(*it);
  }
  return out;
}

std::vector<int> toVector(const std::list<int>& list) {
  return std::vector<int>(list.begin(), list.end());
}

// обход назад: от последнего к первому, проверяет prev-ссылки
std::vector<int> toVectorBackward(const TList<int>& list) {
  std::vector<int> out;
  if (list.empty()) {
    return out;
  }
  auto it = list.begin();
  for (size_t i = 1; i < list.size(); i++) {
    ++it;
  }
  for (size_t i = 0; i < list.size(); i++) {
    out.push_back(*it);
    if (i + 1 < list.size()) {
      --it;
    }
  }
  return out;
}

std::vector<int> toVectorBackward(const std::list<int>& list) {
  return std::vector<int>(list.rbegin(), list.rend());
}

}  // namespace

TEST(TList, can_create_empty_list)
{
  TList<int> list;

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(0u, list.size());
  EXPECT_TRUE(list.begin() == list.end());
}

TEST(TList, zero_count_constructor_makes_empty_list)
{
  TList<int> list(0, 5);

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(0u, list.size());
}

TEST(TList, filled_constructor_creates_n_equal_values)
{
  TList<int> list(3, 7);

  EXPECT_EQ((std::vector<int>{7, 7, 7}), toVector(list));
  EXPECT_EQ((std::vector<int>{7, 7, 7}), toVectorBackward(list));
}

TEST(TList, push_back_and_push_front_set_front_and_back)
{
  TList<int> list;
  list.push_back(2);
  list.push_front(1);
  list.push_back(3);

  EXPECT_EQ(1, list.front());
  EXPECT_EQ(3, list.back());
  EXPECT_EQ(3u, list.size());
  EXPECT_EQ((std::vector<int>{1, 2, 3}), toVector(list));
}

TEST(TList, throws_on_front_back_or_pop_of_empty_list)
{
  TList<int> list;

  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
  EXPECT_THROW(list.pop_back(), std::out_of_range);
}

TEST(TList, pop_back_to_empty_then_push_front_works)
{
  TList<int> list;
  list.push_back(1);
  list.pop_back();

  EXPECT_TRUE(list.empty());

  list.push_front(2);
  EXPECT_EQ(2, list.front());
  EXPECT_EQ(2, list.back());
  EXPECT_EQ((std::vector<int>{2}), toVectorBackward(list));
}

TEST(TList, pop_front_to_empty_then_push_back_works)
{
  TList<int> list;
  list.push_back(1);
  list.pop_front();

  EXPECT_TRUE(list.empty());

  list.push_back(2);
  EXPECT_EQ(2, list.front());
  EXPECT_EQ(2, list.back());
  EXPECT_EQ((std::vector<int>{2}), toVectorBackward(list));
}

TEST(TList, insert_in_middle_keeps_both_directions_correct)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();
  ++it;                               // на 2
  list.insert(it, 9);                 // перед 2

  EXPECT_EQ((std::vector<int>{1, 9, 2, 3}), toVector(list));
  EXPECT_EQ((std::vector<int>{3, 2, 9, 1}), toVectorBackward(list));
}

TEST(TList, insert_at_end_appends_element)
{
  TList<int> list;
  list.push_back(1);

  list.insert(list.end(), 5);

  EXPECT_EQ(5, list.back());
  EXPECT_EQ((std::vector<int>{5, 1}), toVectorBackward(list));
}

TEST(TList, insert_at_begin_becomes_new_front)
{
  TList<int> list;
  list.push_back(2);

  list.insert(list.begin(), 1);

  EXPECT_EQ(1, list.front());
  EXPECT_EQ((std::vector<int>{1, 2}), toVector(list));
  EXPECT_EQ((std::vector<int>{2, 1}), toVectorBackward(list));
}

TEST(TList, insert_into_empty_list_sets_front_and_back)
{
  TList<int> list;

  list.insert(list.end(), 5);

  EXPECT_EQ(5, list.front());
  EXPECT_EQ(5, list.back());
  EXPECT_EQ(1u, list.size());
  EXPECT_EQ((std::vector<int>{5}), toVectorBackward(list));
}

TEST(TList, erase_in_middle_relinks_neighbours)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();
  ++it;                               // на 2
  auto next = list.erase(it);

  EXPECT_EQ(3, *next);
  EXPECT_EQ((std::vector<int>{1, 3}), toVector(list));
  EXPECT_EQ((std::vector<int>{3, 1}), toVectorBackward(list));
}

TEST(TList, erase_last_element_returns_end_and_updates_back)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);

  auto it = list.begin();
  ++it;                               // на последний
  auto next = list.erase(it);

  EXPECT_TRUE(next == list.end());
  EXPECT_EQ(1, list.back());
  EXPECT_EQ((std::vector<int>{1}), toVectorBackward(list));
}

TEST(TList, erase_first_element_updates_front)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);

  list.erase(list.begin());

  EXPECT_EQ(2, list.front());
  EXPECT_EQ((std::vector<int>{2}), toVectorBackward(list));
}

TEST(TList, erase_only_element_makes_list_empty_and_reusable)
{
  TList<int> list;
  list.push_back(1);

  list.erase(list.begin());

  EXPECT_TRUE(list.empty());
  EXPECT_TRUE(list.begin() == list.end());

  list.push_back(4);
  EXPECT_EQ((std::vector<int>{4}), toVectorBackward(list));
}

TEST(TList, erase_end_throws)
{
  TList<int> list;
  list.push_back(1);

  EXPECT_THROW(list.erase(list.end()), std::out_of_range);
  EXPECT_EQ(1u, list.size());
}

TEST(TList, copied_list_has_same_elements_both_directions)
{
  TList<int> a;
  a.push_back(1);
  a.push_back(2);
  a.push_back(3);

  TList<int> b(a);

  EXPECT_EQ(toVector(a), toVector(b));
  EXPECT_EQ(toVectorBackward(a), toVectorBackward(b));
}

TEST(TList, copied_list_is_independent_from_source)
{
  TList<int> a;
  a.push_back(1);
  a.push_back(2);

  TList<int> b(a);
  b.pop_back();
  b.push_front(0);

  EXPECT_EQ((std::vector<int>{1, 2}), toVector(a));
  EXPECT_EQ((std::vector<int>{0, 1}), toVector(b));
}

TEST(TList, can_assign_list_to_itself)
{
  TList<int> list(2, 4);

  list = list;

  EXPECT_EQ((std::vector<int>{4, 4}), toVector(list));
  EXPECT_EQ((std::vector<int>{4, 4}), toVectorBackward(list));
}

TEST(TList, assigning_empty_list_clears_target)
{
  TList<int> a(3, 1);
  TList<int> empty;

  a = empty;

  EXPECT_TRUE(a.empty());
  a.push_back(5);
  EXPECT_EQ((std::vector<int>{5}), toVectorBackward(a));
}

TEST(TList, assignment_replaces_old_content)
{
  TList<int> a(2, 1);
  TList<int> b;
  b.push_back(7);
  b.push_back(8);
  b.push_back(9);

  a = b;

  EXPECT_EQ((std::vector<int>{7, 8, 9}), toVector(a));
  EXPECT_EQ((std::vector<int>{9, 8, 7}), toVectorBackward(a));
  EXPECT_EQ((std::vector<int>{7, 8, 9}), toVector(b));
}

TEST(TList, can_push_after_clear)
{
  TList<int> list(4, 1);

  list.clear();
  EXPECT_TRUE(list.empty());

  list.push_back(7);
  EXPECT_EQ((std::vector<int>{7}), toVectorBackward(list));
}

TEST(TList, postfix_increment_and_decrement_return_old_position)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);

  auto it = list.begin();
  auto old = it++;
  EXPECT_EQ(1, *old);
  EXPECT_EQ(2, *it);

  auto back = it--;
  EXPECT_EQ(2, *back);
  EXPECT_EQ(1, *it);
}

TEST(TList, iterator_can_change_elements)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);

  for (auto it = list.begin(); it != list.end(); ++it) {
    *it *= 10;
  }

  EXPECT_EQ((std::vector<int>{10, 20}), toVector(list));
}

TEST(TList, iterator_arrow_gives_access_to_members)
{
  TList<std::string> list;
  list.push_back("hello");

  EXPECT_EQ(5u, list.begin()->size());
}

TEST(TList, const_list_gives_const_access_in_both_directions)
{
  TList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  const TList<int>& cl = list;

  static_assert(std::is_const<std::remove_reference_t<decltype(*cl.begin())>>::value,
                "const list must not give mutable access");

  EXPECT_EQ((std::vector<int>{3, 2, 1}), toVectorBackward(cl));
}

TEST(TList, can_write_list)
{
  TList<int> list(3, 4);
  std::stringstream sstr;

  sstr << list;

  EXPECT_EQ("4 4 4 ", sstr.str());
}

TEST(TList, works_with_string_elements)
{
  TList<std::string> list;
  list.push_back("b");
  list.push_front("a");
  list.push_back("c");

  std::stringstream sstr;
  sstr << list;
  EXPECT_EQ("a b c ", sstr.str());
}

// стресс тесты

TEST(TList, stress_test_random_operations_match_std_list)
{
  std::mt19937 rng(42);
  TList<int> mine;
  std::list<int> ref;

  for (int step = 0; step < 5000; step++) {
    int op = rng() % 6;
    int value = static_cast<int>(rng() % 1000);
    size_t size = ref.size();

    if (op == 0) {
      mine.push_front(value);
      ref.push_front(value);
    } else if (op == 1) {
      mine.push_back(value);
      ref.push_back(value);
    } else if (op == 2) {
      size_t k = rng() % (size + 1);   // от 0 до size включительно
      auto it = mine.begin();
      auto rit = ref.begin();
      for (size_t i = 0; i < k; i++) {
        ++it;
        ++rit;
      }
      mine.insert(it, value);
      ref.insert(rit, value);
    } else if (op == 3 && size > 0) {
      size_t k = rng() % size;
      auto it = mine.begin();
      auto rit = ref.begin();
      for (size_t i = 0; i < k; i++) {
        ++it;
        ++rit;
      }
      mine.erase(it);
      ref.erase(rit);
    } else if (op == 4 && size > 0) {
      mine.pop_back();
      ref.pop_back();
    } else if (op == 5 && size > 0) {
      mine.pop_front();
      ref.pop_front();
    }

    ASSERT_EQ(ref.size(), mine.size()) << "step " << step;
    ASSERT_EQ(toVector(ref), toVector(mine)) << "step " << step;
    ASSERT_EQ(toVectorBackward(ref), toVectorBackward(mine)) << "step " << step;
  }
}

TEST(TList, stress_test_many_push_back_and_pop_front)
{
  TList<int> list;
  const int n = 100000;

  for (int i = 0; i < n; i++) {
    list.push_back(i);
  }
  EXPECT_EQ(static_cast<size_t>(n), list.size());
  EXPECT_EQ(n - 1, list.back());

  for (int i = 0; i < n; i++) {
    ASSERT_EQ(i, list.front());
    list.pop_front();
  }
  EXPECT_TRUE(list.empty());
}

TEST(TList, stress_test_copy_of_big_list)
{
  TList<int> list;
  for (int i = 0; i < 20000; i++) {
    list.push_back(i);
  }

  TList<int> copy(list);
  list.clear();

  EXPECT_EQ(20000u, copy.size());
  EXPECT_EQ(19999, copy.back());
  EXPECT_EQ(19999, toVectorBackward(copy).front());
}

TEST(TList, no_memory_leaks)
{
  auto ptr = std::make_shared<int>(42); //std::shared_ptr автоматически подсчитывает количество владельцев объекта.

  {
    TList<std::shared_ptr<int>> list;
    for (int i = 0; i < 1000; i++)
      list.push_back(ptr);
  }

  EXPECT_EQ(1, ptr.use_count());
}
