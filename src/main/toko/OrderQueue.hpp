#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Receipt.hpp"
#include "toko/ds/MyQueue.hpp"

namespace toko {

/** Antrian struk yang menunggu dilayani (FIFO). */
class OrderQueue {
    ds::MyQueue<std::string> pending;

public:
    void submit(const Cart& cart, Catalog& catalog) {
        std::vector<std::string> skus = cart.linesMap().keys();
        for (const std::string& sku : skus) {
            auto q = cart.linesMap().get(sku);
            int qty = q ? *q : 0;
            if (qty < 0) throw std::invalid_argument("qty tidak valid");
            Item it = catalog.find(sku);
            if (qty > it.stock) throw std::invalid_argument("stok tidak cukup: " + sku);
        }
        std::string receipt = Receipt::render(cart, catalog);
        for (const std::string& sku : skus) {
            auto q = cart.linesMap().get(sku);
            int qty = q ? *q : 0;
            if (qty > 0) {
                Item it = catalog.find(sku);
                catalog.add(it.withStock(it.stock - qty));
            }
        }
        pending.enqueue(receipt);
    }

    std::string serve() { return pending.dequeue(); }

    std::size_t waiting() const { return pending.size(); }
};

}  // namespace toko
