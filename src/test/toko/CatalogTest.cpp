#include <string>
#include <vector>

#include "toko/Catalog.hpp"
#include "toko/testkit/T.hpp"

using toko::Catalog;
using toko::Item;

TEST(CatalogTest, testSortedByPriceMenaik) {
    Catalog c;
    c.add(Item("A1", "Beras 5kg", 68000, 20));
    c.add(Item("B2", "Minyak 1L", 17500, 30));
    c.add(Item("C3", "Gula 1kg", 17500, 25));

    std::vector<Item> out = c.sortedByPrice();
    toko::testkit::assertEquals(static_cast<std::size_t>(3), out.size());

    // Harga menaik: termurah lebih dulu.
    toko::testkit::assertEquals(static_cast<long long>(17500), out[0].price);
    toko::testkit::assertEquals(static_cast<long long>(17500), out[1].price);
    toko::testkit::assertEquals(static_cast<long long>(68000), out[2].price);

    // Harga sama diurutkan berdasarkan SKU menaik.
    toko::testkit::assertEquals(std::string("B2"), out[0].sku);
    toko::testkit::assertEquals(std::string("C3"), out[1].sku);
}
