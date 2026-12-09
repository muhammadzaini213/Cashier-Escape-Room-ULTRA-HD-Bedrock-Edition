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

TEST(StackExtraTest, testLifo) {
    toko::ds::MyStack<int> s;
    s.push(1); s.push(2); s.push(3);
    toko::testkit::assertEquals(3, s.pop());
    toko::testkit::assertEquals(2, s.pop());
}

