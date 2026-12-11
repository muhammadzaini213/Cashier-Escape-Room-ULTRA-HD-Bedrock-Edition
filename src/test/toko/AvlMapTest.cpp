#include <vector>

#include "toko/ds/AvlMap.hpp"
#include "toko/testkit/T.hpp"

using toko::ds::AvlMap;

TEST(AvlMapTest, testKeysTerurut) {
    AvlMap<int, std::string> m;
    for (int i = 1; i <= 7; ++i) m.put(i, "v" + std::to_string(i));
    toko::testkit::assertTrue(m.keys() == std::vector<int>{1, 2, 3, 4, 5, 6, 7}, "keys harus menaik");
    toko::testkit::assertEquals(7, m.size());
}

TEST(AvlMapTest, testRemove) {
    AvlMap<int, std::string> m;
    for (int i = 1; i <= 5; ++i) m.put(i, "v" + std::to_string(i));
    toko::testkit::assertEquals("v3", *m.remove(3));
    toko::testkit::assertEquals(4, m.size());
    toko::testkit::assertTrue(m.keys() == std::vector<int>{1, 2, 4, 5}, "keys setelah hapus");
}

TEST(AvlMapTest, testOverwriteTidakMenambahSize) {
    AvlMap<std::string, int> m;
    m.put("A1", 2);
    m.put("B2", 1);
    m.put("A1", 5);
    toko::testkit::assertEquals(2, m.size());
    toko::testkit::assertEquals(5, *m.get("A1"));
    toko::testkit::assertEquals(1, *m.get("B2"));
}
