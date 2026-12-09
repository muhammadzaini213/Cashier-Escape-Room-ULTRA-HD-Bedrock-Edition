#include <string>
#include <vector>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Money.hpp"
#include "toko/ds/AvlMap.hpp"
#include "toko/ds/MyQueue.hpp"
#include "toko/ds/MyStack.hpp"
#include "toko/sort/Sorter.hpp"
#include "toko/testkit/T.hpp"

static int cmpN(int a, int b) { return a < b ? -1 : (a > b ? 1 : 0); }

TEST(CartExtraTest, testDuaSku) {
    Catalog c;
    c.add(Item("A1", "Beras", 68500, 5));
    c.add(Item("B2", "Minyak", 17500, 5));
    Cart cart(c);
    cart.add("A1", 1); cart.add("B2", 1);
    toko::testkit::assertEquals(86000LL, cart.subtotal());
}

