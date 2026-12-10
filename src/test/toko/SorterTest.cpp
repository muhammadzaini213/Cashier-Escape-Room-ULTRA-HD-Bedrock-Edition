#include <vector>

#include "toko/sort/Sorter.hpp"
#include "toko/testkit/T.hpp"

using toko::sort::Sorter;

TEST(SorterTest, testMergeSortAngka) {
    std::vector<int> a{5, 2, 9, 1, 7};
    Sorter::mergeSort(a, [](int x, int y) { return x < y ? -1 : (x > y ? 1 : 0); });
    toko::testkit::assertTrue(a == std::vector<int>{1, 2, 5, 7, 9}, "merge sort");
}

TEST(SorterTest, testBubbleSortAngka) {
    std::vector<int> a{3, 1, 2};
    Sorter::bubbleSort(a, [](int x, int y) { return x < y ? -1 : (x > y ? 1 : 0); });
    toko::testkit::assertTrue(a == std::vector<int>{1, 2, 3}, "bubble sort");
}

struct ItemStabil {
    int key;
    int id;
};

TEST(SorterTest, testBubbleSortStabil) {
    std::vector<ItemStabil> a{{2, 1}, {1, 2}, {2, 3}};
    Sorter::bubbleSort(a, [](const ItemStabil& x, const ItemStabil& y) {
        return x.key < y.key ? -1 : (x.key > y.key ? 1 : 0);
    });
    toko::testkit::assertEquals(1, a[1].id);
    toko::testkit::assertEquals(3, a[2].id);
}
