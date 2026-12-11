#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/testkit/T.hpp"

TEST(CartTest, testTotalTanpaDiskon) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    c.add(toko::Item("B2", "Minyak", 17500, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.add("B2", 1);
    toko::testkit::assertEquals(153500LL, cart.total());
}

TEST(CartTest, testUndoTambah) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    c.add(toko::Item("B2", "Minyak", 17500, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.undo();
    toko::testkit::assertEquals(0LL, cart.subtotal());
}
TEST(CartTest, testUndoTambahMenghapusBarisNol) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.undo();
    toko::testkit::assertTrue(cart.linesMap().size() == 0, "baris A1 harus terhapus setelah undo");
    toko::testkit::assertTrue(!cart.linesMap().get("A1").has_value(), "A1 tidak boleh tersisa berjumlah 0");
}

TEST(CartTest, testUndoTambahSebagianMenyisakanJumlahLama) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 5));
    toko::Cart cart(c);
    cart.add("A1", 2);
    cart.add("A1", 3);
    cart.undo();
    toko::testkit::assertEquals(2, *cart.linesMap().get("A1"));
}