#include <expected>
#include <iostream>
#include <string>

enum class BladKuponu {
    pustaKwota,
    nieznanyKod,
    zaMalaKwota,
};

std::expected<int, BladKuponu> sprawdz_kwote(int kwota) {
    // TODO: (a) dla kwota <= 0 zwroc BladKuponu::pustaKwota, w przeciwnym razie kwota.
    static_cast<void>(kwota); // usun te linie po implementacji
    return std::unexpected(BladKuponu::nieznanyKod);
}

std::expected<int, BladKuponu> zastosuj_kupon(int kwota, const std::string& kod) {
    // TODO: (b) "START10" -> kwota * 90 / 100.
    //       "VIP25" -> jezeli kwota < 200 to BladKuponu::zaMalaKwota, inaczej kwota * 75 / 100.
    //       Inny kod -> BladKuponu::nieznanyKod.
    static_cast<void>(kwota); // usun te linie po implementacji
    static_cast<void>(kod);   // usun te linie po implementacji
    return std::unexpected(BladKuponu::pustaKwota);
}

std::expected<std::string, BladKuponu> podsumowanie_zamowienia(int kwota, const std::string& kod) {
    // TODO: (c) polacz sprawdz_kwote(kwota) i zastosuj_kupon(..., kod) przez .and_then(...),
    //       a wynik zamien przez .transform(...) na "Do zaplaty: " + std::to_string(cena) + " zl".
    //       Nie pisz recznych instrukcji if.
    static_cast<void>(kwota); // usun te linie po implementacji
    static_cast<void>(kod);   // usun te linie po implementacji
    return "";
}

std::expected<int, BladKuponu> cena_z_korekta(int kwota, const std::string& kod) {
    // TODO: (d) uruchom sprawdz_kwote(kwota).and_then(...) z zastosuj_kupon,
    //       a nastepnie uzyj .or_else(...):
    //       - dla BladKuponu::pustaKwota przekaz ten blad dalej,
    //       - dla pozostalych bledow zwroc oryginalna kwote (bez rabatu).
    //       Wskazowka: podaj jawny typ zwracany lambdy -> std::expected<int, BladKuponu>.
    static_cast<void>(kwota); // usun te linie po implementacji
    static_cast<void>(kod);   // usun te linie po implementacji
    return std::unexpected(BladKuponu::nieznanyKod);
}

std::expected<int, std::string> przetlumacz_blad(const std::expected<int, BladKuponu>& wynik) {
    // TODO: (e) uzyj .transform_error(...), aby zamienic BladKuponu na napis z tresci zadania,
    //       nie zmieniajac poprawnej wartosci.
    static_cast<void>(wynik); // usun te linie po implementacji
    return std::unexpected("");
}

// ---------------------------------------------------------------------------
// Testy - NIE MODYFIKUJ
// ---------------------------------------------------------------------------
namespace {
int zaliczone = 0;
int wszystkie = 0;

void sprawdz(bool warunek, const std::string& opis) {
    ++wszystkie;
    if (warunek) {
        ++zaliczone;
    }
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << '\n';
}
} // namespace

int main() {
    const auto p1 = podsumowanie_zamowienia(100, "START10");
    if (p1) {
        std::cout << "Zamowienie 100 / START10: " << *p1 << '\n';
    }
    sprawdz(p1.has_value() && *p1 == "Do zaplaty: 90 zl", "100 + START10 -> Do zaplaty: 90 zl");

    const auto p2 = podsumowanie_zamowienia(200, "VIP25");
    sprawdz(p2.has_value() && *p2 == "Do zaplaty: 150 zl", "200 + VIP25 -> Do zaplaty: 150 zl");

    const auto p3 = podsumowanie_zamowienia(150, "VIP25");
    sprawdz(!p3 && p3.error() == BladKuponu::zaMalaKwota, "150 + VIP25 -> zaMalaKwota");

    const auto p4 = podsumowanie_zamowienia(100, "BRAK");
    sprawdz(!p4 && p4.error() == BladKuponu::nieznanyKod, "100 + BRAK -> nieznanyKod");

    const auto p5 = podsumowanie_zamowienia(0, "BRAK");
    sprawdz(!p5 && p5.error() == BladKuponu::pustaKwota,
            "0 + BRAK -> pustaKwota (blad pierwszego kroku zatrzymuje lancuch)");

    const auto k1 = cena_z_korekta(200, "VIP25");
    sprawdz(k1.has_value() && *k1 == 150, "korekta przy poprawnym VIP25 zachowuje rabat 150");

    const auto k2 = cena_z_korekta(100, "BRAK");
    sprawdz(k2.has_value() && *k2 == 100, "korekta przy nieznanym kodzie zwraca 100");

    const auto k3 = cena_z_korekta(150, "VIP25");
    sprawdz(k3.has_value() && *k3 == 150, "korekta przy za malej kwocie dla VIP25 zwraca 150");

    const auto k4 = cena_z_korekta(-20, "START10");
    sprawdz(!k4 && k4.error() == BladKuponu::pustaKwota,
            "korekta przy kwocie <= 0 zachowuje blad pustaKwota");

    const auto t_ok = przetlumacz_blad(k1);
    sprawdz(t_ok.has_value() && *t_ok == 150, "transform_error dla sukcesu zachowuje wartosc 150");

    const auto t1 = przetlumacz_blad(std::unexpected(BladKuponu::pustaKwota));
    const auto t2 = przetlumacz_blad(std::unexpected(BladKuponu::nieznanyKod));
    const auto t3 = przetlumacz_blad(std::unexpected(BladKuponu::zaMalaKwota));
    sprawdz(!t1 && t1.error() == "Kwota musi byc dodatnia" &&
                !t2 && t2.error() == "Nieznany kod kuponu" &&
                !t3 && t3.error() == "Za mala kwota dla kuponu VIP25",
            "transform_error tlumaczy wszystkie bledy na napisy");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
