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

TEST(MyHashMapTest, testKeysSortedMengikutiComparator) {
    MyHashMap<std::string, int> m;
    m.put("c", 3);
    m.put("a", 1);
    m.put("b", 2);
    auto asc = m.keysSorted([](const std::string& x, const std::string& y) { return x < y; });
    toko::testkit::assertTrue(asc == std::vector<std::string>{"a", "b", "c"},
                              "keysSorted harus urut menaik sesuai comparator");
    auto desc = m.keysSorted([](const std::string& x, const std::string& y) { return x > y; });
    toko::testkit::assertTrue(desc == std::vector<std::string>{"c", "b", "a"},
                              "keysSorted harus urut menurun sesuai comparator");
}
