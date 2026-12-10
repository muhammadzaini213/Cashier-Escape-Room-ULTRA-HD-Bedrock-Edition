#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/testkit/T.hpp"

TEST(CatalogTest, testIsEmptySaatDibuat) {
    toko::Catalog catalog;
    toko::testkit::assertEquals(true, catalog.isEmpty());
}

TEST(CatalogTest, testIsEmptySetelahTambahBarang) {
    toko::Catalog catalog;
    catalog.add(toko::Item("A1", "Beras", 68000, 5));
    toko::testkit::assertEquals(false, catalog.isEmpty());
}

TEST(CatalogTest, testIsEmptySetelahHapusBarangTerakhir) {
    toko::Catalog catalog;
    catalog.add(toko::Item("A1", "Beras", 68000, 5));
    catalog.remove("A1");
    toko::testkit::assertEquals(true, catalog.isEmpty());
}
