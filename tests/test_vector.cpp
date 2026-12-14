#include <cstddef>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "TVector.h"

TEST(TVector, can_create_default_vector)
{
  TVector<int> v;

  EXPECT_EQ(0u, v.size());
  EXPECT_TRUE(v.empty());
}

TEST(TVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TVector<int> v(5));
}

TEST(TVector, vector_with_value_is_filled_with_this_value)
{
  TVector<int> v(3, 7);

  EXPECT_EQ(3u, v.size());
  EXPECT_EQ(7, v[0]);
  EXPECT_EQ(7, v[1]);
  EXPECT_EQ(7, v[2]);
}

TEST(TVector, can_set_and_get_element)
{
  TVector<int> v(4);
  v[0] = 4;

  EXPECT_EQ(4, v[0]);
}

TEST(TVector, throws_when_at_with_too_large_index)
{
  TVector<int> v(5);

  EXPECT_THROW(v.at(5), std::out_of_range);
}

TEST(TVector, copied_vector_is_equal_to_source_one)
{
  TVector<int> v(5);
  for (int i = 0; i < 5; i++) {
    v[i] = i;
  }

  TVector<int> v1 = v;

  EXPECT_EQ(v.size(), v1.size());
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(v[i], v1[i]);
  }
}

TEST(TVector, copied_vector_has_its_own_memory)
{
  TVector<int> v(5);
  v[0] = 1;

  TVector<int> v1 = v;
  v1[0] = 999;

  EXPECT_NE(v[0], v1[0]);
}

TEST(TVector, can_assign_vector_to_itself)
{
  TVector<int> v(5);
  for (int i = 0; i < 5; i++) {
    v[i] = i;
  }

  v = v;

  EXPECT_EQ(0, v[0]);
  EXPECT_EQ(4, v[4]);
}

TEST(TVector, can_assign_vectors_of_different_size)
{
  TVector<int> v(5);
  TVector<int> v1(10);
  for (int i = 0; i < 10; i++) {
    v1[i] = i;
  }

  v = v1;

  EXPECT_EQ(10u, v.size());
  EXPECT_EQ(9, v[9]);
}

TEST(TVector, push_back_adds_element_to_the_end)
{
  TVector<int> v;
  v.push_back(1);
  v.push_back(2);

  EXPECT_EQ(2u, v.size());
  EXPECT_EQ(1, v.front());
  EXPECT_EQ(2, v.back());
}

TEST(TVector, push_back_grows_capacity_and_keeps_elements)
{
  TVector<int> v;
  for (int i = 0; i < 5; i++) {
    v.push_back(i);
  }

  EXPECT_EQ(5u, v.size());
  EXPECT_EQ(8u, v.getCapacity());
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(i, v[i]);
  }
}

TEST(TVector, pop_back_removes_last_element)
{
  TVector<int> v;
  v.push_back(1);
  v.push_back(2);

  v.pop_back();

  EXPECT_EQ(1u, v.size());
  EXPECT_EQ(1, v.back());
}

TEST(TVector, can_insert_in_the_middle)
{
  TVector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  v.insert(1, 99);

  EXPECT_EQ(4u, v.size());
  EXPECT_EQ(1, v[0]);
  EXPECT_EQ(99, v[1]);
  EXPECT_EQ(2, v[2]);
  EXPECT_EQ(3, v[3]);
}

TEST(TVector, can_insert_at_the_end_but_not_further)
{
  TVector<int> v(3, 0);

  EXPECT_NO_THROW(v.insert(3, 5));
  EXPECT_EQ(5, v.back());
  EXPECT_THROW(v.insert(10, 5), std::out_of_range);
}

TEST(TVector, can_erase_element)
{
  TVector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  v.erase(0);

  EXPECT_EQ(2u, v.size());
  EXPECT_EQ(2, v[0]);
  EXPECT_EQ(3, v[1]);
}

TEST(TVector, throws_when_erase_with_too_large_index)
{
  TVector<int> v(3);

  EXPECT_THROW(v.erase(3), std::out_of_range);
}

TEST(TVector, can_push_back_after_clear)
{
  TVector<int> v(3, 1);

  v.clear();
  v.push_back(5);

  EXPECT_EQ(1u, v.size());
  EXPECT_EQ(5, v[0]);
}

TEST(TVector, throws_when_front_or_back_of_empty_vector)
{
  TVector<int> v;

  EXPECT_THROW(v.front(), std::out_of_range);
  EXPECT_THROW(v.back(), std::out_of_range);
}

TEST(TVector, can_read_vector)
{
  TVector<int> v;
  std::stringstream sstr;
  sstr << "1 2 3 4 5\n";

  sstr >> v;

  EXPECT_EQ(5u, v.size());
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(i + 1, v[i]);
  }
}

TEST(TVector, can_write_vector)
{
  TVector<int> v;
  for (int i = 1; i <= 5; i++) {
    v.push_back(i);
  }
  std::stringstream sstr;

  sstr << v;

  EXPECT_EQ("1 2 3 4 5 ", sstr.str());
}
// жесткие стресс тесты

TEST(TVector, hard_random_ops_match_std_vector)
{
  TVector<int> v;
  std::vector<int> ref;
  std::mt19937 rng(2024);

  for (int step = 0; step < 200000; step++) {
    int op = rng() % 100;

    if (op < 35) {                                  // push_back
      v.push_back(step);
      ref.push_back(step);
    } else if (op < 50) {                           // pop_back
      v.pop_back();
      if (!ref.empty()) {
        ref.pop_back();
      }
    } else if (op < 70) {                           // insert в случайную позицию
      size_t idx = rng() % (ref.size() + 1);
      v.insert(idx, step);
      ref.insert(ref.begin() + static_cast<std::ptrdiff_t>(idx), step);
    } else if (op < 90) {                           // erase из случайной позиции
      if (!ref.empty()) {
        size_t idx = rng() % ref.size();
        v.erase(idx);
        ref.erase(ref.begin() + static_cast<std::ptrdiff_t>(idx));
      }
    } else {                                        // чтение через at()
      if (!ref.empty()) {
        size_t idx = rng() % ref.size();
        ASSERT_EQ(ref[idx], v.at(idx)) << "step " << step;
      }
    }

    if (step % 5000 == 4999) {                      // периодически clear, потом снова используем вектор
      v.clear();
      ref.clear();
    }

    ASSERT_EQ(ref.size(), v.size()) << "step " << step;
    ASSERT_EQ(ref.empty(), v.empty()) << "step " << step;
    if (!ref.empty()) {
      ASSERT_EQ(ref.front(), v.front()) << "step " << step;
      ASSERT_EQ(ref.back(), v.back()) << "step " << step;
    }
    if (step % 97 == 0) {                           // полное сравнение содержимого
      for (size_t i = 0; i < ref.size(); i++) {
        ASSERT_EQ(ref[i], v[i]) << "step " << step << " index " << i;
      }
    }
  }
}

TEST(TVector, hard_push_back_million_values)
{
  TVector<int> v;
  for (int i = 0; i < 1000000; i++) {
    v.push_back(i);
  }

  ASSERT_EQ(1000000u, v.size());
  ASSERT_GE(v.getCapacity(), v.size());
  ASSERT_EQ(999999, v.back());
  for (int i = 0; i < 1000000; i++) {
    ASSERT_EQ(i, v[i]) << "index " << i;
  }
}

TEST(TVector, hard_capacity_is_power_of_two_and_not_less_than_size)
{
  TVector<int> v;
  for (int i = 0; i < 5000; i++) {
    v.push_back(i);
    size_t cap = v.getCapacity();
    ASSERT_GE(cap, v.size()) << "i " << i;
    ASSERT_EQ(0u, cap & (cap - 1)) << "capacity " << cap;
  }
}

TEST(TVector, hard_insert_at_front_10000_times)
{
  TVector<int> v;
  for (int i = 0; i < 10000; i++) {
    v.insert(0, i);
  }

  ASSERT_EQ(10000u, v.size());
  for (int i = 0; i < 10000; i++) {
    ASSERT_EQ(9999 - i, v[i]) << "index " << i;
  }
}

TEST(TVector, hard_erase_from_front_until_empty)
{
  TVector<int> v;
  for (int i = 0; i < 10000; i++) {
    v.push_back(i);
  }

  for (size_t i = 0; i < 10000; i++) {
    ASSERT_EQ(static_cast<int>(i), v.front()) << "i " << i;
    v.erase(0);
    ASSERT_EQ(10000 - i - 1, v.size()) << "i " << i;
  }
  ASSERT_TRUE(v.empty());
  ASSERT_THROW(v.front(), std::out_of_range);
}

TEST(TVector, hard_copy_chain_is_deep)
{
  TVector<std::string> v;
  for (int i = 0; i < 100; i++) {
    v.push_back("item" + std::to_string(i));
  }

  TVector<std::string> prev = v;
  for (int round = 0; round < 500; round++) {
    TVector<std::string> next = prev;           // копия копии
    next[round % 100] = "changed" + std::to_string(round);
    prev = next;                                // присваивание
  }

  for (size_t i = 0; i < 100; i++) {
    ASSERT_EQ("item" + std::to_string(i), v[i]) << "index " << i;
    ASSERT_EQ("changed" + std::to_string(400 + i), prev[i]) << "index " << i;
  }
}

TEST(TVector, hard_assignment_of_random_sized_vectors)
{
  std::mt19937 rng(5);
  TVector<int> a;

  for (int round = 0; round < 2000; round++) {
    size_t n = rng() % 500;
    TVector<int> b(n, round);

    a = b;
    ASSERT_EQ(b.size(), a.size()) << "round " << round;
    for (size_t i = 0; i < n; i++) {
      ASSERT_EQ(round, a[i]) << "round " << round;
    }

    a = a;                                      // самоприсваивание
    ASSERT_EQ(n, a.size()) << "round " << round;

    if (n > 0) {
      a[0] = -1;                                // меняем копию, оригинал не должен измениться
      ASSERT_EQ(round, b[0]) << "round " << round;
    }
  }
}

TEST(TVector, hard_clear_and_reuse_many_times)
{
  TVector<int> v;
  for (int round = 0; round < 3000; round++) {
    size_t cnt = round % 200;
    for (size_t i = 0; i < cnt; i++) {
      v.push_back(round);
    }
    ASSERT_EQ(cnt, v.size()) << "round " << round;

    v.clear();
    ASSERT_TRUE(v.empty()) << "round " << round;
    ASSERT_EQ(1u, v.getCapacity()) << "round " << round;

    v.push_back(-round);
    ASSERT_EQ(1u, v.size()) << "round " << round;
    ASSERT_EQ(-round, v[0]) << "round " << round;
    v.clear();
  }
}

TEST(TVector, hard_out_of_range_operations_throw_and_keep_data)
{
  TVector<int> v;
  for (int i = 0; i < 10; i++) {
    v.push_back(i);
  }

  for (int i = 0; i < 1000; i++) {
    ASSERT_THROW(v.at(10), std::out_of_range);
    ASSERT_THROW(v.at(static_cast<size_t>(-1)), std::out_of_range);
    ASSERT_THROW(v.erase(10), std::out_of_range);
    ASSERT_THROW(v.erase(static_cast<size_t>(-1)), std::out_of_range);
    ASSERT_THROW(v.insert(11, 5), std::out_of_range);
  }

  ASSERT_EQ(10u, v.size());
  for (int i = 0; i < 10; i++) {
    ASSERT_EQ(i, v[i]) << "index " << i;
  }
}

TEST(TVector, hard_pop_back_on_empty_many_times_does_nothing)
{
  TVector<int> v;
  for (int i = 0; i < 1000; i++) {
    v.pop_back();
    ASSERT_EQ(0u, v.size());
    ASSERT_TRUE(v.empty());
  }

  v.push_back(7);
  EXPECT_EQ(1u, v.size());
  EXPECT_EQ(7, v.back());
}

TEST(TVector, hard_big_fill_constructor)
{
  TVector<int> v(1000000, 7);

  ASSERT_EQ(1000000u, v.size());
  ASSERT_GE(v.getCapacity(), v.size());
  long long sum = 0;
  for (size_t i = 0; i < v.size(); i++) {
    sum += v[i];
  }
  EXPECT_EQ(7000000LL, sum);
}

TEST(TVector, hard_read_and_write_10000_numbers)
{
  std::string line;
  for (int i = 0; i < 10000; i++) {
    line += std::to_string(i) + " ";
  }

  std::stringstream in(line + "\n");
  TVector<int> v;
  in >> v;

  ASSERT_EQ(10000u, v.size());
  EXPECT_EQ(0, v[0]);
  EXPECT_EQ(9999, v[9999]);

  std::stringstream out;
  out << v;
  EXPECT_EQ(line, out.str());
}
