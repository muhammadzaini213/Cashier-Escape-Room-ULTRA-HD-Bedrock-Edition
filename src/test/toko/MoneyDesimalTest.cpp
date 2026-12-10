#include <stdexcept>
#include <string>

#include "toko/Money.hpp"
#include "toko/testkit/T.hpp"

using toko::Money;

TEST(MoneyDesimalTest, testParseDenganDesimal) {
    toko::testkit::assertEquals(150050LL, Money::parse("1.500,50"));
}
TEST(MoneyDesimalTest, testParseTanpaTitik) {
    toko::testkit::assertEquals(150000LL, Money::parse("1500"));
}
TEST(MoneyDesimalTest, testParseSatuDigitDesimal) {
    toko::testkit::assertEquals(150050LL, Money::parse("1500,5"));
}
TEST(MoneyDesimalTest, testParseTolakTitikDesimal) {
    toko::testkit::assertThrows<std::invalid_argument>([] { Money::parse("1.50"); });
}
TEST(MoneyDesimalTest, testParseTolakDesimalTigaDigit) {
    toko::testkit::assertThrows<std::invalid_argument>([] { Money::parse("1500,505"); });
}
TEST(MoneyDesimalTest, testParseTolakHuruf) {
    toko::testkit::assertThrows<std::invalid_argument>([] { Money::parse("Rp1.500"); });
}
TEST(MoneyDesimalTest, testFormatSenDenganDesimal) {
    toko::testkit::assertEquals(std::string("Rp1.500,50"), Money::formatSen(150050));
}
TEST(MoneyDesimalTest, testFormatSenBulat) {
    toko::testkit::assertEquals(std::string("Rp1.500"), Money::formatSen(150000));
}
TEST(MoneyDesimalTest, testFormatSenDesimalKecil) {
    toko::testkit::assertEquals(std::string("Rp0,05"), Money::formatSen(5));
}
