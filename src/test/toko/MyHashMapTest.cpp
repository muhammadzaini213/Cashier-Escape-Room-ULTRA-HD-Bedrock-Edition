#include "toko/ds/MyHashMap.hpp"
#include "toko/testkit/T.hpp"

using toko::ds::MyHashMap;

TEST(MyHashMapTest, testPutGet) {
    MyHashMap<std::string, int> m;
    m.put("a", 1);
    m.put("b", 2);
    toko::testkit::assertEquals(1, *m.get("a"));
    toko::testkit::assertEquals(2, *m.get("b"));
    toko::testkit::assertEquals(2, m.size());
}

TEST(MyHashMapTest, testOverwriteMengembalikanNilaiLama) {
    MyHashMap<std::string, int> m;
    m.put("a", 1);
    toko::testkit::assertEquals(1, *m.put("a", 5));
    toko::testkit::assertEquals(5, *m.get("a"));
    toko::testkit::assertEquals(1, m.size());
}

TEST(MyHashMapTest, testRemoveDiTengahRantaiBucket) {
    MyHashMap<int, int> m;
    m.put(1, 100);
    m.put(5, 500);  // satu bucket dengan 1 dan 9 (1 % 4 == 5 % 4 == 9 % 4)
    m.put(9, 900);

    toko::testkit::assertEquals(500, *m.remove(5));

    toko::testkit::assertTrue(!m.get(5).has_value(), "kunci yang dihapus harus hilang");
    toko::testkit::assertTrue(m.get(1).has_value(), "kunci sebelum node yang dihapus harus tetap ada");
    toko::testkit::assertTrue(m.get(9).has_value(), "kunci setelah node yang dihapus harus tetap ada");
    toko::testkit::assertEquals(100, *m.get(1));
    toko::testkit::assertEquals(900, *m.get(9));
    toko::testkit::assertEquals(2, m.size());
}

TEST(MyHashMapTest, testKunciTidakAda) {
    MyHashMap<std::string, int> m;
    toko::testkit::assertTrue(!m.get("x").has_value(), "x seharusnya tidak ada");
    toko::testkit::assertTrue(!m.containsKey("x"), "x seharusnya tidak ada");
}
