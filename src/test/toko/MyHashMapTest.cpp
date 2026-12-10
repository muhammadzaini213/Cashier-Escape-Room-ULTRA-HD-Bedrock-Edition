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

TEST(MyHashMapTest, testResizeMempertahankanSemuaEntriDalamBucket) {
    MyHashMap<int, int> m;
    m.put(0, 10);
    m.put(4, 40);
    m.put(1, 11);
    m.put(2, 22);
    toko::testkit::assertEquals(10, *m.get(0));
    toko::testkit::assertEquals(40, *m.get(4));
    toko::testkit::assertEquals(11, *m.get(1));
    toko::testkit::assertEquals(22, *m.get(2));
}
