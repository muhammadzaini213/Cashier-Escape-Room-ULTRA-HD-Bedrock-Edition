#include <sstream>
#include <string>

#include "toko/Main.hpp"
#include "toko/testkit/T.hpp"

static std::string jalankanQuit(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    toko::Main::run(in, out);
    return out.str();
}

TEST(MainQuitTest, testQKeluarDariMenu) {
    std::string out = jalankanQuit("q\nabc\n");
    toko::testkit::assertTrue(out.find("Pilihan tidak valid.") == std::string::npos,
                              "q harus keluar, bukan dianggap tidak valid");
}

TEST(MainQuitTest, testQBesarDanSpasiJugaKeluar) {
    std::string out = jalankanQuit("  Q \nabc\n");
    toko::testkit::assertTrue(out.find("Pilihan tidak valid.") == std::string::npos,
                              "Q (huruf besar) harus keluar");
}

TEST(MainQuitTest, testMenuMenyebutQ) {
    std::string out = jalankanQuit("0\n");
    toko::testkit::assertTrue(out.find("0. Keluar (atau q)") != std::string::npos,
                              "menu harus menyebut q");
}
