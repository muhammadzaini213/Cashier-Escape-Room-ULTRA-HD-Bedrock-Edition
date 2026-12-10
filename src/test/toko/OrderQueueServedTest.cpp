#include <sstream>
#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Errors.hpp"
#include "toko/Item.hpp"
#include "toko/Main.hpp"
#include "toko/OrderQueue.hpp"
#include "toko/testkit/T.hpp"

TEST(OrderQueueServedTest, testHitungStrukDilayani) {
    toko::Catalog catalog;
    catalog.add(toko::Item("A1", "Beras 5kg", 68000, 10));
    toko::Cart cart(catalog);
    cart.add("A1", 1);

    toko::OrderQueue queue;
    toko::testkit::assertEquals(static_cast<std::size_t>(0), queue.served());

    queue.submit(cart, catalog);
    queue.submit(cart, catalog);
    queue.serve();
    toko::testkit::assertEquals(static_cast<std::size_t>(1), queue.served());

    queue.serve();
    toko::testkit::assertEquals(static_cast<std::size_t>(2), queue.served());

    toko::testkit::assertThrows<toko::NoSuchElement>([&]() { queue.serve(); });
    toko::testkit::assertEquals(static_cast<std::size_t>(2), queue.served());
}

TEST(OrderQueueServedTest, testMenuMenampilkanJumlahDilayani) {
    std::istringstream in("2\n1\n1\n7\n8\n0\n");
    std::ostringstream out;
    toko::Main::run(in, out);
    std::string text = out.str();
    toko::testkit::assertTrue(text.find("Dilayani: 0") != std::string::npos,
                              "status awal harus menampilkan Dilayani: 0");
    toko::testkit::assertTrue(text.find("Dilayani: 1") != std::string::npos,
                              "setelah layani antrian harus menampilkan Dilayani: 1");
} 