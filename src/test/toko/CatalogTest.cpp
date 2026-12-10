#include "toko/Catalog.hpp"
#include "toko/testkit/T.hpp"

TEST(CatalogTest, removeReturnsWhetherSkuWasRemoved) {
    toko::Catalog catalog;
    toko::Item item("SKU-25", "Test item", 100, 2);
    catalog.add(item);
    toko::testkit::assertEquals(1, catalog.size());
    toko::testkit::assertTrue(!catalog.remove("missing"), "missing SKU should return false");
    toko::testkit::assertEquals(1, catalog.size());
    toko::testkit::assertTrue(catalog.remove("SKU-25"), "existing SKU should be removed");
    toko::testkit::assertEquals(0, catalog.size());
    toko::testkit::assertThrows<toko::NoSuchElement>([&] { catalog.find("SKU-25"); });
    toko::testkit::assertTrue(!catalog.remove("missing"), "missing SKU should return false");
    toko::testkit::assertEquals(0, catalog.size());
}