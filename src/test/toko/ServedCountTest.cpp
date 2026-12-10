#include <sstream>
#include <string>

#include "toko/Main.hpp"
#include "toko/testkit/T.hpp"

static std::string jalankanServed(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    toko::Main::run(in, out);
    return out.str();
}

TEST(ServedCountTest, testMenuMenampilkanJumlahDilayani) {
    std::string out = jalankanServed("2\n1\n1\n7\n8\n0\n");
    toko::testkit::assertTrue(out.find("Dilayani: 0") != std::string::npos, "awal harus Dilayani: 0");
    toko::testkit::assertTrue(out.find("Dilayani: 1") != std::string::npos, "setelah dilayani harus Dilayani: 1");
}

TEST(ServedCountTest, testAntrianKosongTidakMenambahDilayani) {
    std::string out = jalankanServed("8\n0\n");
    toko::testkit::assertTrue(out.find("Dilayani: 1") == std::string::npos, "antrian kosong tidak boleh menambah hitungan");
}
