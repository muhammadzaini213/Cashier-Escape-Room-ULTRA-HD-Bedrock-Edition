#include <sstream>
#include <string>

#include "toko/Main.hpp"
#include "toko/testkit/T.hpp"

TEST(MainMenuBantuanTest, testPerintahBantuanMenampilkanDaftarMenu) {
    std::istringstream in("bantuan\n0\n");
    std::ostringstream out;
    toko::Main::run(in, out);
    std::string text = out.str();
    toko::testkit::assertTrue(text.find("=== BANTUAN MENU ===") != std::string::npos,
                              "harus menampilkan header bantuan menu");
    toko::testkit::assertTrue(text.find("Pilihan tidak valid.") == std::string::npos,
                              "perintah bantuan tidak boleh dianggap pilihan tidak valid");
}

TEST(MainMenuBantuanTest, testPerintahBantuanTidakPekaHurufBesar) {
    std::istringstream in("  BANTUAN  \n0\n");
    std::ostringstream out;
    toko::Main::run(in, out);
    std::string text = out.str();
    toko::testkit::assertTrue(text.find("=== BANTUAN MENU ===") != std::string::npos,
                              "perintah BANTUAN dengan spasi harus tetap dikenali");
}
