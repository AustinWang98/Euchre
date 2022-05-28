// Project UID 1d9f47bfc76643019cfbf037641defe1

#include "Pack.h"
#include "unit_test_framework.h"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

TEST(test_pack_default_ctor) {
    Pack pack;
    Card first = pack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());
    pack.reset();
    Card stillfirst = pack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, stillfirst.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, stillfirst.get_suit());
    ASSERT_FALSE(pack.empty());
}

TEST(test_pack_nd_ctor_and_shuffle) {
    ifstream in("pack.in");
    assert(in.is_open());
    Pack readpack(in);
    ASSERT_FALSE(readpack.empty());
    Card first = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());
    Card second = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_TEN, second.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, second.get_suit());
    ASSERT_FALSE(readpack.empty());
    readpack.reset();
    Card stillfirst = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, stillfirst.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, stillfirst.get_suit());
    readpack.shuffle();
    Card firstaftershuffle = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_KING, firstaftershuffle.get_rank());
    ASSERT_EQUAL(Card::SUIT_CLUBS, firstaftershuffle.get_suit());
    Card secondaftershuffle = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_JACK, secondaftershuffle.get_rank());
    ASSERT_EQUAL(Card::SUIT_HEARTS, secondaftershuffle.get_suit());
    Card thirdaftershuffle = readpack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, thirdaftershuffle.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, thirdaftershuffle.get_suit());
}

// Add more tests here

TEST_MAIN()
