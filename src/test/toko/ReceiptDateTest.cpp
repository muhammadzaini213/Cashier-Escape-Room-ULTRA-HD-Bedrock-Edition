#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Receipt.hpp"
#include "toko/testkit/T.hpp"

TEST(ReceiptDateTest, testStrukMemuatBarisTanggal) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    cart.add("A1", 1);
    std::string s = toko::Receipt::render(cart, c);
    toko::testkit::assertTrue(s.find("Tanggal: ") != std::string::npos, "struk harus memuat baris Tanggal");
}

TEST(ReceiptDateTest, testFormatTanggalDuaDigit) {
    toko::testkit::assertEquals("2026-01-05", toko::Receipt::formatDate(2026, 1, 5));
    toko::testkit::assertEquals("2026-12-10", toko::Receipt::formatDate(2026, 12, 10));
}

TEST(ReceiptDateTest, testTanggalDiBawahJudul) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    std::string s = toko::Receipt::render(cart, c, "2026-12-10");
    toko::testkit::assertTrue(s.rfind("=== STRUK TOKO ===\nTanggal: 2026-12-10\nA1 Beras 2 x ", 0) == 0,
                              "baris tanggal harus tepat di bawah judul");
    toko::testkit::assertTrue(s.find("TOTAL: Rp136.000\n") != std::string::npos, "total tidak boleh berubah");
}
