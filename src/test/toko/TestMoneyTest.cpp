#include <string>
#include <vector>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Money.hpp"
#include "toko/ds/AvlMap.hpp"
#include "toko/ds/MyQueue.hpp"
#include "toko/ds/MyStack.hpp"
#include "toko/sort/Sorter.hpp"
#include "toko/testkit/T.hpp"

static int cmpN(int a, int b) { return a < b ? -1 : (a > b ? 1 : 0); }

TEST(MoneyExtraTest, testNolDanRatusan) {
    toko::testkit::assertEquals(std::string("Rp0"), Money::format(0));
    toko::testkit::assertEquals(std::string("Rp500"), Money::format(500));
}

