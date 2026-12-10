#include <cstddef>
#include <stdexcept>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/testkit/T.hpp"

TEST(CartZeroTest, testTambahJumlahNolDiterima) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    cart.add("A1", 0);
    toko::testkit::assertEquals(0LL, cart.subtotal());
    toko::testkit::assertEquals(static_cast<std::size_t>(0), cart.linesMap().size());
}

TEST(CartZeroTest, testTambahJumlahNegatifDitolak) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    toko::testkit::assertThrows<std::invalid_argument>([&] { cart.add("A1", -1); });
}
