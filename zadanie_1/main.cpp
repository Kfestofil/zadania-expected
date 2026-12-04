#include <expected>
#include <iostream>
#include <string>

std::expected<int, std::string> przydziel_na_osobe(int budzet, int osoby) {
    // TODO: (a) jezeli budzet < 0, zwroc blad "Budzet nie moze byc ujemny".
    // TODO: (a) jezeli osoby <= 0, zwroc blad "Liczba osob musi byc dodatnia".
    // TODO: (a) w przeciwnym razie zwroc budzet / osoby.
    static_cast<void>(budzet); // usun te linie po implementacji
    static_cast<void>(osoby);  // usun te linie po implementacji
    return std::unexpected("Nie zaimplementowano");
}

std::string opisz_wynik(const std::expected<int, std::string>& wynik) {
    // TODO: (b) najpierw sprawdz stan wyniku;
    //       dla sukcesu zwroc "Przydzial: " + std::to_string(*wynik) + " zl",
    //       dla bledu zwroc "Blad: " + wynik.error().
    static_cast<void>(wynik); // usun te linie po implementacji
    return "";
}

int przydziel_lub_domyslny(int budzet, int osoby, int domyslny) {
    // TODO: (c) wywolaj przydziel_na_osobe(budzet, osoby) i uzyj value_or(domyslny).
    static_cast<void>(budzet);   // usun te linie po implementacji
    static_cast<void>(osoby);    // usun te linie po implementacji
    static_cast<void>(domyslny); // usun te linie po implementacji
    return -1;
}

template <typename F>
int przydziel_leniwie(int budzet, int osoby, F&& oblicz_domyslny) {
    // TODO: (d) wywolaj przydziel_na_osobe(budzet, osoby);
    //       funkcje oblicz_domyslny() wywolaj TYLKO w razie bledu
    //       (nie uzywaj value_or(oblicz_domyslny()), bo argument oblicza sie zawsze).
    static_cast<void>(budzet);          // usun te linie po implementacji
    static_cast<void>(osoby);           // usun te linie po implementacji
    static_cast<void>(oblicz_domyslny); // usun te linie po implementacji
    return -1;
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
    const auto ok = przydziel_na_osobe(1000, 4);
    const auto zero_osob = przydziel_na_osobe(500, 0);
    std::cout << "Przyklad 1: " << opisz_wynik(ok) << '\n';
    std::cout << "Przyklad 2: " << opisz_wynik(zero_osob) << '\n';

    sprawdz(ok.has_value() && *ok == 250, "1000 / 4 = 250");

    const auto zerowy = przydziel_na_osobe(0, 3);
    sprawdz(zerowy.has_value() && *zerowy == 0, "budzet 0 / 3 = 0 (poprawny wynik)");

    const auto ujemny = przydziel_na_osobe(-50, 2);
    sprawdz(!ujemny.has_value() && ujemny.error() == "Budzet nie moze byc ujemny",
            "ujemny budzet -> odpowiedni komunikat");

    sprawdz(!zero_osob.has_value() && zero_osob.error() == "Liczba osob musi byc dodatnia",
            "0 osob -> odpowiedni komunikat");

    const auto oba_zle = przydziel_na_osobe(-10, 0);
    sprawdz(!oba_zle.has_value() && oba_zle.error() == "Budzet nie moze byc ujemny",
            "ujemny budzet i 0 osob -> najpierw sprawdzany budzet");

    sprawdz(opisz_wynik(ok) == "Przydzial: 250 zl", "opisz_wynik dla sukcesu");
    sprawdz(opisz_wynik(zero_osob) == "Blad: Liczba osob musi byc dodatnia",
            "opisz_wynik dla bledu");

    sprawdz(przydziel_lub_domyslny(600, 3, 100) == 200, "value_or dla sukcesu zwraca 200");
    sprawdz(przydziel_lub_domyslny(600, 0, 100) == 100, "value_or dla bledu zwraca 100");

    int wywolania = 0;
    const auto domyslna_funkcja = [&wywolania]() {
        ++wywolania;
        return 100;
    };
    const int leniwy_ok = przydziel_leniwie(600, 3, domyslna_funkcja);
    sprawdz(leniwy_ok == 200 && wywolania == 0,
            "przydziel_leniwie przy sukcesie nie wywoluje funkcji domyslnej");

    const int leniwy_blad = przydziel_leniwie(600, 0, domyslna_funkcja);
    sprawdz(leniwy_blad == 100 && wywolania == 1,
            "przydziel_leniwie przy bledzie wywoluje funkcje domyslna raz");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
