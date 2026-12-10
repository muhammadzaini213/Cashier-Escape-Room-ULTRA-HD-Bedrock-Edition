#pragma once

#include <ctime>
#include <string>

#include "toko/Cart.hpp"
#include "toko/Catalog.hpp"
#include "toko/Item.hpp"
#include "toko/Money.hpp"

namespace toko {

/** Mencetak struk sebagai teks ASCII dengan pemisah baris "\n". */
class Receipt {
public:
    /** Tanggal dengan format YYYY-MM-DD, tanpa locale. */
    static std::string formatDate(int year, int month, int day) {
        std::string m = std::to_string(month);
        std::string d = std::to_string(day);
        if (m.size() < 2) m = "0" + m;
        if (d.size() < 2) d = "0" + d;
        return std::to_string(year) + "-" + m + "-" + d;
    }

    /** Tanggal hari ini (waktu setempat). */
    static std::string today() {
        std::time_t now = std::time(nullptr);
        const std::tm* t = std::localtime(&now);
        return formatDate(t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    }

    static std::string render(const Cart& cart, const Catalog& catalog) {
        return render(cart, catalog, today());
    }

    static std::string render(const Cart& cart, const Catalog& catalog, const std::string& date) {
        std::string s;
        s += "=== STRUK TOKO ===\n";
        s += "Tanggal: " + date + "\n";
        for (const std::string& sku : cart.linesMap().keys()) {
            int qty = *cart.linesMap().get(sku);
            const Item& it = catalog.find(sku);
            s += sku + " " + it.name + " " + std::to_string(qty) + " x " +
                 Money::format(it.price) + " = " + Money::format(it.price * qty) + "\n";
        }
        s += "Subtotal: " + Money::format(cart.subtotal()) + "\n";
        s += "TOTAL: " + Money::format(cart.total()) + "\n";
        return s;
    }
};

}  // namespace toko
