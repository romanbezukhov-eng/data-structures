#define DS_NO_MAIN // макрос DS_NO_MAIN убирает main из list_main.cpp только в тестовой сборке
#include "../tasks/list_main.cpp"

#include <vector>
#include <gtest/gtest.h>

namespace {

std::vector<int> toVector(const TForwardList<int>& list) {
  std::vector<int> out;
  for (const int& x : list) {
    out.push_back(x);
  }
  return out;
}

TForwardList<int> makeList(std::initializer_list<int> values) {
  std::vector<int> v(values);
  TForwardList<int> list;
  for (auto it = v.rbegin(); it != v.rend(); ++it) {
    list.push_front(*it);
  }
  return list;
}

}  // namespace

TEST(ReverseBlock, reverses_block_from_the_middle)
{
  TForwardList<int> list = makeList({1, 2, 3, 4, 5, 6, 7});

  reverseBlock(list, 2, 4);

  EXPECT_EQ((std::vector<int>{1, 5, 4, 3, 2, 6, 7}), toVector(list));
}

TEST(ReverseBlock, reverses_block_from_the_head)
{
  TForwardList<int> list = makeList({1, 2, 3, 4});

  reverseBlock(list, 1, 3);

  EXPECT_EQ((std::vector<int>{3, 2, 1, 4}), toVector(list));
}

TEST(ReverseBlock, reverses_block_up_to_the_end)
{
  TForwardList<int> list = makeList({1, 2, 3, 4, 5});

  reverseBlock(list, 3, 3);

  EXPECT_EQ((std::vector<int>{1, 2, 5, 4, 3}), toVector(list));
}

TEST(ReverseBlock, reverses_whole_list)
{
  TForwardList<int> list = makeList({1, 2, 3, 4, 5});

  reverseBlock(list, 1, 5);

  EXPECT_EQ((std::vector<int>{5, 4, 3, 2, 1}), toVector(list));
}

TEST(ReverseBlock, block_of_zero_or_one_changes_nothing)
{
  TForwardList<int> list = makeList({1, 2, 3});

  reverseBlock(list, 2, 1);
  reverseBlock(list, 2, 0);

  EXPECT_EQ((std::vector<int>{1, 2, 3}), toVector(list));
}

TEST(ReverseBlock, block_of_two_swaps_neighbours)
{
  TForwardList<int> list = makeList({1, 2, 3, 4});

  reverseBlock(list, 3, 2);

  EXPECT_EQ((std::vector<int>{1, 2, 4, 3}), toVector(list));
}

TEST(ReverseBlock, block_past_the_end_throws_and_keeps_list_valid)
{
  TForwardList<int> list = makeList({1, 2, 3});

  EXPECT_THROW(reverseBlock(list, 2, 5), std::out_of_range);
  EXPECT_EQ(3u, list.size());
  EXPECT_EQ(1, list.front());
}

TEST(ReverseBlock, position_zero_throws)
{
  TForwardList<int> list = makeList({1, 2, 3});

  EXPECT_THROW(reverseBlock(list, 0, 2), std::out_of_range);
  EXPECT_EQ((std::vector<int>{1, 2, 3}), toVector(list));
}

TEST(ReverseBlock, stress_big_list_middle_block)
{
  TForwardList<int> list;
  for (int i = 10000; i >= 1; i--) {
    list.push_front(i);
  }

  reverseBlock(list, 100, 5000);

  std::vector<int> v = toVector(list);
  ASSERT_EQ(10000u, v.size());
  EXPECT_EQ(99, v[98]);
  EXPECT_EQ(5099, v[99]);
  EXPECT_EQ(5098, v[100]);
  EXPECT_EQ(100, v[5098]);
  EXPECT_EQ(5100, v[5099]);
}
