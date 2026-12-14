#include <cstddef>
#include <deque>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <gtest/gtest.h>
#include "TQueue.h"

TEST(TQueue, can_create_empty_queue)
{
  TQueue<int> q;

  EXPECT_TRUE(q.empty());
  EXPECT_EQ(0u, q.size());
}

TEST(TQueue, can_create_queue_with_zero_capacity_and_push)
{
  TQueue<int> q(0);

  ASSERT_NO_THROW(q.push(1));
  EXPECT_EQ(1, q.front());
}

TEST(TQueue, push_adds_element_to_the_back)
{
  TQueue<int> q;
  q.push(1);
  q.push(2);

  EXPECT_EQ(1, q.front());
  EXPECT_EQ(2, q.back());
  EXPECT_EQ(2u, q.size());
}

TEST(TQueue, pop_removes_element_from_the_front)
{
  TQueue<int> q;
  q.push(1);
  q.push(2);
  q.push(3);

  q.pop();

  EXPECT_EQ(2, q.front());
  EXPECT_EQ(3, q.back());
  EXPECT_EQ(2u, q.size());
}

TEST(TQueue, throws_when_pop_front_or_back_on_empty_queue)
{
  TQueue<int> q;

  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(TQueue, ring_wraps_around)
{
  TQueue<int> q;                     // 4 ячейки
  for (int i = 1; i <= 4; i++) {
    q.push(i);
  }
  q.pop();
  q.pop();
  q.push(5);                         // пишется в начало массива
  q.push(6);

  EXPECT_EQ(4u, q.size());
  EXPECT_EQ(3, q.front());
  EXPECT_EQ(6, q.back());
}

TEST(TQueue, grows_and_keeps_order)
{
  TQueue<int> q;
  for (int i = 1; i <= 5; i++) {     // пятый элемент не влезает в 4 ячейки
    q.push(i);
  }

  EXPECT_EQ(5u, q.size());
  EXPECT_EQ(1, q.front());
  EXPECT_EQ(5, q.back());
}

TEST(TQueue, grows_when_ring_is_wrapped)
{
  TQueue<int> q;
  for (int i = 1; i <= 4; i++) {
    q.push(i);
  }
  q.pop();
  q.pop();
  q.push(5);
  q.push(6);                         // кольцо полно, head = 2
  q.push(7);                         // перепаковка

  int expected[] = {3, 4, 5, 6, 7};
  for (int x : expected) {
    EXPECT_EQ(x, q.front());
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(TQueue, can_push_after_clear)
{
  TQueue<int> q;
  q.push(1);
  q.push(2);

  q.clear();

  EXPECT_TRUE(q.empty());
  q.push(7);
  EXPECT_EQ(7, q.front());
}

TEST(TQueue, copied_queue_is_independent)
{
  TQueue<int> a;
  a.push(1);
  a.push(2);

  TQueue<int> b = a;
  b.pop();

  EXPECT_EQ(2u, a.size());
  EXPECT_EQ(1, a.front());
  EXPECT_EQ(1u, b.size());
}

TEST(TQueue, works_with_std_deque_as_container)
{
  TQueue<int, std::deque<int>> q;
  for (int i = 1; i <= 5; i++) {
    q.push(i);
  }

  EXPECT_EQ(1, q.front());
  EXPECT_EQ(5, q.back());
}

TEST(TQueue, can_read_queue)
{
  TQueue<int> q;
  std::stringstream sstr;
  sstr << "1 2 3\n";

  sstr >> q;

  EXPECT_EQ(3u, q.size());
  EXPECT_EQ(1, q.front());
  EXPECT_EQ(3, q.back());
}

TEST(TQueue, write_prints_elements_in_queue_order)
{
  TQueue<int> q;
  for (int i = 1; i <= 4; i++) {
    q.push(i);
  }
  q.pop();
  q.pop();
  q.push(5);
  q.push(6);
  std::stringstream sstr;

  sstr << q;

  EXPECT_EQ("3 4 5 6 ", sstr.str());
}

// стресс тесты

TEST(TQueue, stress_test_1) {
  TQueue<int> q;
  for (int i = 0; i < 50; i++) {
    q.push(i);
  }

  EXPECT_EQ(50, q.size());
  EXPECT_EQ(0, q.front());
  EXPECT_EQ(49, q.back());

  for (int i = 0; i < 10; i++) {
    q.pop();
  }

  for (int i = 50; i < 1000; i++) {
    q.push(i);
  }

  EXPECT_EQ(1000-10, q.size());
  EXPECT_EQ(10, q.front());
  EXPECT_EQ(999, q.back());

  for (int i = 10; i < 1000; i++) {
    int a = q.front();
    q.pop();
    EXPECT_EQ(a, i);
  }
}

TEST(TQueue, stress_test_2) {
  TQueue<int> q;
  int w1 = 100000;
  for (int i = 0; i < w1; i++) {
    q.push(i);
  }

  EXPECT_EQ(w1, q.size());
  EXPECT_EQ(0, q.front());
  EXPECT_EQ(w1-1, q.back());

  int w2 = 5000;
  for (int i = 0; i < w2; i++) {
    q.pop();
  }

  EXPECT_EQ(w1-w2, q.size());
  EXPECT_EQ(w2, q.front());
  EXPECT_EQ(w1-1, q.back());

  for (int i = w1; i < w1*3; i++) {
    q.push(i);
  }

  EXPECT_EQ(w1-w2+w1*2, q.size());
  EXPECT_EQ(w2, q.front());
  EXPECT_EQ(w1*3-1, q.back());
}

TEST(TQueue, char_as_a_type)
{
  TQueue<char> q;
  for (int i = 0; i < 50; i++) {
    q.push((i%10) + '0');
  }
  EXPECT_EQ(50, q.size());
  EXPECT_EQ('0', q.front());
  EXPECT_EQ('9', q.back());
}

TEST(TQueue, string_as_a_type) {
  TQueue<std::string> q;
  for (int i = 0; i < 50; i++) {
    std::string s = "number is: " + std::to_string(i);
    q.push(s);
  }
  EXPECT_EQ(50, q.size());
  EXPECT_EQ("number is: 0", q.front());
  EXPECT_EQ("number is: 49", q.back());

  q.pop();
  EXPECT_EQ(49, q.size());
  EXPECT_EQ("number is: 1", q.front());
  EXPECT_EQ("number is: 49", q.back());

  for (int i = 0; i < 10 ; i++) {
    q.pop();
  }

  EXPECT_EQ(39, q.size());
  EXPECT_EQ("number is: 11", q.front());
  EXPECT_EQ("number is: 49", q.back());
}

// жесткие стресс тесты

TEST(TQueue, hard_random_ops_match_std_deque)
{
  TQueue<int> q;
  std::deque<int> ref;
  std::mt19937 rng(12345);
  int next = 0;

  for (int step = 0; step < 300000; step++) {
    if (rng() % 100 < 55 || ref.empty()) {
      q.push(next);
      ref.push_back(next);
      next++;
    } else {
      q.pop();
      ref.pop_front();
    }

    ASSERT_EQ(ref.size(), q.size()) << "step " << step;
    ASSERT_EQ(ref.empty(), q.empty()) << "step " << step;
    if (!ref.empty()) {
      ASSERT_EQ(ref.front(), q.front()) << "step " << step;
      ASSERT_EQ(ref.back(), q.back()) << "step " << step;
    }
    if (step % 5000 == 0) {
      std::stringstream expected, actual;
      for (int x : ref) {
        expected << x << " ";
      }
      actual << q;
      ASSERT_EQ(expected.str(), actual.str()) << "step " << step;
    }
  }
}

TEST(TQueue, hard_random_ops_with_deque_container_match_std_deque)
{
  TQueue<int, std::deque<int>> q;
  std::deque<int> ref;
  std::mt19937 rng(4242);
  int next = 0;

  for (int step = 0; step < 200000; step++) {
    if (rng() % 100 < 50 || ref.empty()) {
      q.push(next);
      ref.push_back(next);
      next++;
    } else {
      q.pop();
      ref.pop_front();
    }

    ASSERT_EQ(ref.size(), q.size()) << "step " << step;
    if (!ref.empty()) {
      ASSERT_EQ(ref.front(), q.front()) << "step " << step;
      ASSERT_EQ(ref.back(), q.back()) << "step " << step;
    }
  }
}

TEST(TQueue, hard_random_small_queue_with_empty_pops)
{
  TQueue<int> q;
  std::deque<int> ref;
  std::mt19937 rng(777);
  int next = 0;

  for (int step = 0; step < 300000; step++) {
    int op = rng() % 3;
    if (op == 0) {
      q.push(next);
      ref.push_back(next);
      next++;
    } else if (op == 1) {
      if (ref.empty()) {
        ASSERT_THROW(q.pop(), std::out_of_range) << "step " << step;
      } else {
        q.pop();
        ref.pop_front();
      }
    } else {
      if (ref.empty()) {
        ASSERT_THROW(q.front(), std::out_of_range) << "step " << step;
        ASSERT_THROW(q.back(), std::out_of_range) << "step " << step;
      } else {
        ASSERT_EQ(ref.front(), q.front()) << "step " << step;
        ASSERT_EQ(ref.back(), q.back()) << "step " << step;
      }
    }
    ASSERT_EQ(ref.size(), q.size()) << "step " << step;
  }
}

TEST(TQueue, hard_ring_wraps_million_times_with_three_elements)
{
  TQueue<int> q;
  for (int i = 0; i < 3; i++) {
    q.push(i);
  }
  int next = 3;
  int expectedFront = 0;

  for (int step = 0; step < 1000000; step++) {
    ASSERT_EQ(3u, q.size()) << "step " << step;
    ASSERT_EQ(expectedFront, q.front()) << "step " << step;
    q.pop();
    expectedFront++;
    q.push(next);
    next++;
  }

  EXPECT_EQ(3u, q.size());
  EXPECT_EQ(expectedFront, q.front());
  EXPECT_EQ(next - 1, q.back());
}

TEST(TQueue, hard_growth_with_moved_head_keeps_order)
{
  TQueue<int> q;
  std::deque<int> ref;
  int next = 0;

  for (int round = 1; round <= 40; round++) {
    size_t popCount = ref.size() / 3;          // сдвигаем head, чтобы кольцо не начиналось с 0
    for (size_t i = 0; i < popCount; i++) {
      q.pop();
      ref.pop_front();
    }

    int pushCount = round * 7 + 1;             // при записи кольцо несколько раз растет
    for (int i = 0; i < pushCount; i++) {
      q.push(next);
      ref.push_back(next);
      next++;
    }

    ASSERT_EQ(ref.size(), q.size()) << "round " << round;
    std::stringstream expected, actual;
    for (int x : ref) {
      expected << x << " ";
    }
    actual << q;
    ASSERT_EQ(expected.str(), actual.str()) << "round " << round;
  }
}

TEST(TQueue, hard_constructor_with_many_initial_capacities)
{
  for (size_t n = 0; n < 200; n++) {
    TQueue<int> q(n);
    ASSERT_TRUE(q.empty()) << "n " << n;

    for (int i = 0; i < 300; i++) {
      q.push(i);
    }
    ASSERT_EQ(300u, q.size()) << "n " << n;
    ASSERT_EQ(0, q.front()) << "n " << n;
    ASSERT_EQ(299, q.back()) << "n " << n;

    for (int i = 0; i < 300; i++) {
      ASSERT_EQ(i, q.front()) << "n " << n;
      q.pop();
    }
    ASSERT_TRUE(q.empty()) << "n " << n;
  }
}

TEST(TQueue, hard_clear_many_times_then_reuse)
{
  TQueue<int> q;
  std::mt19937 rng(7);

  for (int round = 0; round < 2000; round++) {
    int cnt = rng() % 300;
    for (int i = 0; i < cnt; i++) {
      q.push(round * 1000 + i);
    }
    if (cnt > 0) {
      ASSERT_EQ(round * 1000, q.front()) << "round " << round;
      ASSERT_EQ(round * 1000 + cnt - 1, q.back()) << "round " << round;
    }

    q.clear();
    ASSERT_TRUE(q.empty()) << "round " << round;
    ASSERT_EQ(0u, q.size()) << "round " << round;
    ASSERT_THROW(q.front(), std::out_of_range) << "round " << round;

    q.push(-round);
    ASSERT_EQ(1u, q.size()) << "round " << round;
    ASSERT_EQ(-round, q.front()) << "round " << round;
    ASSERT_EQ(-round, q.back()) << "round " << round;
    q.pop();
  }
}

TEST(TQueue, hard_copy_and_assign_of_wrapped_queue)
{
  TQueue<int> a;
  for (int i = 0; i < 6; i++) {
    a.push(i);                                  // 0 1 2 3 4 5
  }
  a.pop();
  a.pop();
  a.pop();                                      // 3 4 5
  a.push(6);
  a.push(7);                                    // 3 4 5 6 7, кольцо перекручено

  TQueue<int> b = a;                            // копия
  TQueue<int> c;
  c.push(100);
  c.push(101);
  c = a;                                        // присваивание поверх другой очереди

  a.pop();
  a.push(8);                                    // 4 5 6 7 8

  std::stringstream sa, sb, sc;
  sa << a;
  sb << b;
  sc << c;
  EXPECT_EQ("4 5 6 7 8 ", sa.str());
  EXPECT_EQ("3 4 5 6 7 ", sb.str());
  EXPECT_EQ("3 4 5 6 7 ", sc.str());

  a = a;                                        // самоприсваивание не должно ломать очередь
  EXPECT_EQ(5u, a.size());
  EXPECT_EQ(4, a.front());
  EXPECT_EQ(8, a.back());
}

TEST(TQueue, hard_million_elements_push_then_drain)
{
  TQueue<int> q;
  for (int i = 0; i < 1000000; i++) {
    q.push(i);
  }
  ASSERT_EQ(1000000u, q.size());
  ASSERT_EQ(0, q.front());
  ASSERT_EQ(999999, q.back());

  for (int i = 0; i < 1000000; i++) {
    ASSERT_EQ(i, q.front()) << "i " << i;
    q.pop();
  }
  ASSERT_TRUE(q.empty());
}

TEST(TQueue, hard_throws_on_empty_many_times_and_still_works)
{
  TQueue<int> q;

  for (int i = 0; i < 1000; i++) {
    ASSERT_THROW(q.pop(), std::out_of_range);
    ASSERT_THROW(q.front(), std::out_of_range);
    ASSERT_THROW(q.back(), std::out_of_range);
  }

  for (int i = 1; i <= 5; i++) {
    q.push(i);
  }
  for (int i = 0; i < 5; i++) {
    q.pop();
  }
  ASSERT_TRUE(q.empty());
  ASSERT_THROW(q.pop(), std::out_of_range);

  q.push(42);
  EXPECT_EQ(42, q.front());
  EXPECT_EQ(42, q.back());
}

TEST(TQueue, hard_strings_random_lengths_match_std_deque)
{
  TQueue<std::string> q;
  std::deque<std::string> ref;
  std::mt19937 rng(99);

  for (int step = 0; step < 50000; step++) {
    if (rng() % 2 == 0 || ref.empty()) {
      std::string s(rng() % 50, static_cast<char>('a' + step % 26));
      q.push(s);
      ref.push_back(s);
    } else {
      q.pop();
      ref.pop_front();
    }

    ASSERT_EQ(ref.size(), q.size()) << "step " << step;
    if (!ref.empty()) {
      ASSERT_EQ(ref.front(), q.front()) << "step " << step;
      ASSERT_EQ(ref.back(), q.back()) << "step " << step;
    }
  }
}

TEST(TQueue, hard_read_and_write_10000_numbers)
{
  std::string line;
  for (int i = 0; i < 10000; i++) {
    line += std::to_string(i) + " ";
  }

  std::stringstream in(line + "\n");
  TQueue<int> q;
  in >> q;

  ASSERT_EQ(10000u, q.size());
  EXPECT_EQ(0, q.front());
  EXPECT_EQ(9999, q.back());

  std::stringstream out;
  out << q;
  EXPECT_EQ(line, out.str());
}
