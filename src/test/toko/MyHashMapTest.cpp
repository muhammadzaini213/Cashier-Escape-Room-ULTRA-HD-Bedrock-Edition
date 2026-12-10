#include "toko/ds/MyHashMap.hpp"
#include "toko/testkit/T.hpp"

#include <functional>
#include <string>
#include <vector>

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

#include <functional>
#include <string>
#include <vector>

namespace {
std::vector<std::string> collidingKeys() {
    std::vector<std::string> keys;
    const auto bucket = std::hash<std::string>{}("collision-0") & 0x7fffffffu;
    for (int i = 0; keys.size() < 3; ++i) {
        std::string key = "collision-" + std::to_string(i);
        if ((std::hash<std::string>{}(key) & 0x7fffffffu) % 4 == bucket % 4) keys.push_back(key);
    }
    return keys;
}
}  // namespace

TEST(MyHashMapTest, removeSingleKeyUpdatesSize) {
    MyHashMap<std::string, int> m;
    m.put("only", 7);
    toko::testkit::assertEquals(7, *m.remove("only"));
    toko::testkit::assertEquals(0, m.size());
    toko::testkit::assertTrue(!m.get("only").has_value(), "key removed");
}

TEST(MyHashMapTest, removeHeadPreservesCollisionChain) {
    auto keys = collidingKeys();
    MyHashMap<std::string, int> m;
    for (int i = 0; i < 3; ++i) m.put(keys[i], i);
    m.remove(keys[2]);
    toko::testkit::assertTrue(m.get(keys[0]).has_value() && m.get(keys[1]).has_value(), "remaining keys retrievable");
    toko::testkit::assertEquals(2, m.size());
}

TEST(MyHashMapTest, removeMiddlePreservesCollisionChain) {
    auto keys = collidingKeys();
    MyHashMap<std::string, int> m;
    for (int i = 0; i < 3; ++i) m.put(keys[i], i);
    m.remove(keys[1]);
    toko::testkit::assertTrue(m.get(keys[0]).has_value() && m.get(keys[2]).has_value(), "nodes around removed key retrievable");
    toko::testkit::assertEquals(2, m.size());
}

TEST(MyHashMapTest, removeLastPreservesCollisionChain) {
    auto keys = collidingKeys();
    MyHashMap<std::string, int> m;
    for (int i = 0; i < 3; ++i) m.put(keys[i], i);
    m.remove(keys[0]);
    toko::testkit::assertTrue(m.get(keys[1]).has_value() && m.get(keys[2]).has_value(), "earlier nodes retrievable");
    toko::testkit::assertEquals(2, m.size());
}

TEST(MyHashMapTest, removeMissingLeavesMapUnchanged) {
    MyHashMap<std::string, int> m;
    m.put("present", 1);
    toko::testkit::assertTrue(!m.remove("missing").has_value(), "missing key returns empty");
    toko::testkit::assertEquals(1, m.size());
    toko::testkit::assertEquals(1, *m.get("present"));
}