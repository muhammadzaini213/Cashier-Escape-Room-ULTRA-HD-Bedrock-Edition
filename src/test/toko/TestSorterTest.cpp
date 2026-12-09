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

TEST(SorterExtraTest, testSelection) {
    std::vector<int> a{5, 4, 3, 2, 1};
    Sorter::selectionSort(a, cmpN);
    toko::testkit::assertTrue(a == std::vector<int>({1, 2, 3, 4, 5}), "selection");
}

