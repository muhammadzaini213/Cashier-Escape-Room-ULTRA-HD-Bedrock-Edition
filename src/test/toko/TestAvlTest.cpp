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

TEST(AvlExtraTest, testKeys) {
    toko::ds::AvlMap<int, int> m;
    for (int x : {5, 3, 8, 1, 4, 7, 9}) m.put(x, x);
    toko::testkit::assertTrue(m.keys() == std::vector<int>({1, 3, 4, 5, 7, 8, 9}), "keys");
}

