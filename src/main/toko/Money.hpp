#pragma once

#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace toko {

/** Uang selalu dalam rupiah bulat (long long). Tidak memakai locale. */
class Money {
public:
    static std::string format(long long rupiah) {
        long long n = rupiah < 0 ? -rupiah : rupiah;
        std::string s;
        while (n >= 1000) {
            long long g = n % 1000;
            std::string part = std::to_string(g);
            if (g < 10) part = "00" + part;
            else if (g < 100) part = "0" + part;
            s = "." + part + s;
            n /= 1000;
        }
        s = std::to_string(n) + s;
        return (rupiah < 0 ? "-Rp" : "Rp") + s;
    }

    /**
     * Mengurai teks harga seperti "1.500", "1500", "1.500,50", atau "1500,5".
     * Hasilnya dalam sen (1 rupiah = 100 sen). Melempar invalid_argument jika format salah.
     */
    static long long parse(const std::string& text) {
        std::size_t comma = text.find(',');
        std::string whole = comma == std::string::npos ? text : text.substr(0, comma);
        std::string frac = comma == std::string::npos ? "" : text.substr(comma + 1);

        if (comma != std::string::npos && (frac.empty() || frac.size() > 2)) {
            throw std::invalid_argument("desimal harus 1-2 digit setelah koma");
        }
        for (char ch : frac) {
            if (ch < '0' || ch > '9') throw std::invalid_argument("desimal tidak valid");
        }

        // Titik hanya boleh sebagai pemisah ribuan: grup pertama bebas, grup berikutnya tepat 3 digit.
        std::string digits;
        std::size_t start = 0;
        bool first = true;
        while (true) {
            std::size_t dot = whole.find('.', start);
            std::string group = whole.substr(start, dot == std::string::npos ? std::string::npos : dot - start);
            if (group.empty() || (!first && group.size() != 3)) {
                throw std::invalid_argument("pemisah ribuan tidak valid");
            }
            for (char ch : group) {
                if (ch < '0' || ch > '9') throw std::invalid_argument("harga harus angka");
            }
            digits += group;
            if (dot == std::string::npos) break;
            start = dot + 1;
            first = false;
        }

        if (digits.size() > 15) throw std::invalid_argument("harga terlalu besar");
        if (frac.size() == 1) frac += '0';

        long long rupiah = std::stoll(digits);
        long long sen = frac.empty() ? 0 : std::stoll(frac);
        return rupiah * 100 + sen;
    }

    /** Memformat jumlah dalam sen. Sen nol tidak ditampilkan. Contoh: 150050 -> "Rp1.500,50". */
    static std::string formatSen(long long sen) {
        long long abs = sen < 0 ? -sen : sen;
        long long rupiah = abs / 100;
        long long cent = abs % 100;
        std::string s = format(rupiah);
        if (cent > 0) s += cent < 10 ? ",0" + std::to_string(cent) : "," + std::to_string(cent);
        return (sen < 0 ? "-" : "") + s;
    }
};

}  // namespace toko
