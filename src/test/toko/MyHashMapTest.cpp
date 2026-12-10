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

TEST(MyHashMapTest, testKunciTidakAda) {
    MyHashMap<std::string, int> m;
    toko::testkit::assertTrue(!m.get("x").has_value(), "x seharusnya tidak ada");
    toko::testkit::assertTrue(!m.containsKey("x"), "x seharusnya tidak ada");
}

TEST(MyHashMapTest, testRemoveMemperbaruiUkuran) {
    MyHashMap<std::string, int> m;
    m.put("a", 1);
    m.put("b", 2);
    m.put("c", 3);
    toko::testkit::assertEquals(3, m.size());
    toko::testkit::assertEquals(2, *m.remove("b"));
    toko::testkit::assertEquals(2, m.size());
    toko::testkit::assertTrue(!m.remove("missing").has_value(), "kunci tidak ada");
    toko::testkit::assertEquals(2, m.size());
}
