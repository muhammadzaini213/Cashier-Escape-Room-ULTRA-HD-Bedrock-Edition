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

TEST(SorterTest, testReverse) {
    std::vector<int> genap{1, 2, 3, 4};
    Sorter::reverse(genap);
    toko::testkit::assertTrue(genap == std::vector<int>{4, 3, 2, 1}, "reverse genap");

    std::vector<int> ganjil{10, 20, 30, 40, 50};
    Sorter::reverse(ganjil);
    toko::testkit::assertTrue(ganjil == std::vector<int>{50, 40, 30, 20, 10}, "reverse ganjil");

    std::vector<int> kosong;
    Sorter::reverse(kosong);
    toko::testkit::assertTrue(kosong.empty(), "reverse kosong");
}
