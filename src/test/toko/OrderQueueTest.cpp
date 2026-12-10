#include <sstream>
#include <stdexcept>
#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Main.hpp"
#include "toko/OrderQueue.hpp"
#include "toko/testkit/T.hpp"

TEST(OrderQueueTest, testCheckoutMengurangiStok) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 10));
    c.add(toko::Item("B2", "Minyak", 17500, 5));
    toko::Cart cart(c);
    cart.add("A1", 3);
    cart.add("B2", 2);

    toko::OrderQueue orders;
    orders.submit(cart, c);

    toko::testkit::assertEquals(7, c.find("A1").stock);
    toko::testkit::assertEquals(3, c.find("B2").stock);
    toko::testkit::assertEquals(static_cast<std::size_t>(1), orders.waiting());
}

TEST(OrderQueueTest, testCheckoutHabisStokJadiNol) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 4));
    toko::Cart cart(c);
    cart.add("A1", 4);

    toko::OrderQueue orders;
    orders.submit(cart, c);

    toko::testkit::assertEquals(0, c.find("A1").stock);
}

TEST(OrderQueueTest, testCheckoutStokTidakCukupAtomik) {
    toko::Catalog c;
    c.add(toko::Item("A1", "Beras", 68000, 10));
    c.add(toko::Item("B2", "Minyak", 17500, 2));
    toko::Cart cart(c);
    cart.add("A1", 3);
    cart.add("B2", 5);

    toko::OrderQueue orders;
    toko::testkit::assertThrows<std::invalid_argument>([&] { orders.submit(cart, c); });

    toko::testkit::assertEquals(10, c.find("A1").stock);
    toko::testkit::assertEquals(2, c.find("B2").stock);
    toko::testkit::assertEquals(static_cast<std::size_t>(0), orders.waiting());
}

TEST(OrderQueueTest, testCheckoutMenuMenolakStokKurangSetelahCheckoutPertama) {
    std::istringstream in("2\n3\n25\n7\n2\n3\n10\n7\n0\n");
    std::ostringstream out;
    toko::Main::run(in, out);
    std::string text = out.str();

    toko::testkit::assertTrue(text.find("Struk masuk antrian (1 menunggu).") != std::string::npos,
                              "checkout pertama harus berhasil");
    toko::testkit::assertTrue(text.find("Error:") != std::string::npos,
                              "checkout kedua harus gagal karena stok kurang");
    toko::testkit::assertTrue(text.find("2 menunggu") == std::string::npos,
                              "antrian tidak boleh bertambah saat stok kurang");
}
