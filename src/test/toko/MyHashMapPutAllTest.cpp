#include <string>

#include "toko/ds/MyHashMap.hpp"
#include "toko/testkit/T.hpp"

using toko::ds::MyHashMap;

TEST(MyHashMapPutAllTest, testPutAllMenyalinSemuaKunci) {
    MyHashMap<std::string, int> src;
    src.put("a", 1);
    src.put("b", 2);
    src.put("c", 3);

    MyHashMap<std::string, int> dst;
    dst.putAll(src);

    toko::testkit::assertEquals(static_cast<std::size_t>(3), dst.size());
    toko::testkit::assertTrue(dst.containsKey("a"), "kunci a harus tersalin");
    toko::testkit::assertTrue(dst.containsKey("b"), "kunci b harus tersalin");
    toko::testkit::assertTrue(dst.containsKey("c"), "kunci c harus tersalin");
    toko::testkit::assertEquals(1, *dst.get("a"));
    toko::testkit::assertEquals(2, *dst.get("b"));
    toko::testkit::assertEquals(3, *dst.get("c"));
}
