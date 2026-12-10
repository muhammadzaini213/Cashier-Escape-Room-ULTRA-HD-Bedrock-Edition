#include "toko/ds/MyQueue.hpp"
#include "toko/testkit/T.hpp"

TEST(MyQueueReuseTest, testEnqueueSetelahPernahKosongTetapFifo) {
    toko::ds::MyQueue<int> q;
    q.enqueue(1);
    toko::testkit::assertEquals(1, q.dequeue());
    q.enqueue(2);
    q.enqueue(3);
    toko::testkit::assertEquals(2, q.size());
    toko::testkit::assertEquals(2, q.dequeue());
    toko::testkit::assertEquals(3, q.dequeue());
    toko::testkit::assertTrue(q.isEmpty(), "antrian harus kosong lagi");
}
