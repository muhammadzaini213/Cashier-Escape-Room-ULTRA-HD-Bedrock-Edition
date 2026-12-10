#pragma once

#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Receipt.hpp"
#include "toko/ds/MyQueue.hpp"

namespace toko {

/** Antrian struk yang menunggu dilayani (FIFO). */
class OrderQueue {
    ds::MyQueue<std::string> pending;
    std::size_t servedCount = 0;

public:
    void submit(const Cart& cart, const Catalog& catalog) {
        pending.enqueue(Receipt::render(cart, catalog));
    }

    std::string serve() {
        std::string receipt = pending.dequeue();
        ++servedCount;
        return receipt;
    }

    std::size_t waiting() const { return pending.size(); }

    /** Jumlah struk yang sudah dilayani. */
    std::size_t served() const { return servedCount; }
};

}  // namespace toko
