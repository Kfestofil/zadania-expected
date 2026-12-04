#include <expected>
#include <iostream>
#include <string>

enum class BladRezerwacji {
    pustaNazwa,
    zlaGodzina,
    zlaLiczbaOsob,
    zaMalaSala,
};

struct Rezerwacja {
    std::string nazwa;
    int godzina;
    int liczba_osob;
};

std::expected<void, BladRezerwacji> sprawdz_godzine(int godzina) {
    // TODO: (a) dozwolone godziny to 8..20 wlacznie.
    //       Poza zakresem zwroc BladRezerwacji::zlaGodzina, w przeciwnym razie sukces bez wartosci.
    static_cast<void>(godzina); // usun te linie po implementacji
    return std::unexpected(BladRezerwacji::pustaNazwa);
}

std::expected<void, BladRezerwacji> sprawdz_uczestnikow(int liczba_osob, int pojemnosc_sali) {
    // TODO: (b) jezeli liczba_osob <= 0 -> BladRezerwacji::zlaLiczbaOsob.
    //       Jezeli liczba_osob > pojemnosc_sali -> BladRezerwacji::zaMalaSala.
    //       W przeciwnym razie zwroc sukces bez wartosci.
    static_cast<void>(liczba_osob);    // usun te linie po implementacji
    static_cast<void>(pojemnosc_sali); // usun te linie po implementacji
    return std::unexpected(BladRezerwacji::pustaNazwa);
}

std::expected<Rezerwacja, BladRezerwacji> utworz_rezerwacje(const std::string& nazwa,
                                                            int godzina,
                                                            int liczba_osob,
                                                            int pojemnosc_sali) {
    // TODO: (c) sprawdz po kolei:
    //       1) czy nazwa nie jest pusta (blad: pustaNazwa),
    //       2) sprawdz_godzine(godzina) - w razie bledu przekaz blad dalej,
    //       3) sprawdz_uczestnikow(liczba_osob, pojemnosc_sali) - przekaz blad dalej,
    //       4) zwroc Rezerwacja{nazwa, godzina, liczba_osob}.
    static_cast<void>(nazwa);          // usun te linie po implementacji
    static_cast<void>(godzina);        // usun te linie po implementacji
    static_cast<void>(liczba_osob);    // usun te linie po implementacji
    static_cast<void>(pojemnosc_sali); // usun te linie po implementacji
    return std::unexpected(BladRezerwacji::zlaLiczbaOsob);
}

std::string komunikat_bledu(BladRezerwacji blad) {
    // TODO: (d) zamien kazda wartosc BladRezerwacji na komunikat z tresci zadania.
    static_cast<void>(blad); // usun te linie po implementacji
    return "";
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
    sprawdz(sprawdz_godzine(8).has_value() && sprawdz_godzine(20).has_value(),
            "godziny graniczne 8 i 20 sa poprawne");

    const auto za_wczesnie = sprawdz_godzine(7);
    const auto za_pozno = sprawdz_godzine(21);
    sprawdz(!za_wczesnie && za_wczesnie.error() == BladRezerwacji::zlaGodzina &&
                !za_pozno && za_pozno.error() == BladRezerwacji::zlaGodzina,
            "godziny 7 i 21 -> zlaGodzina");

    sprawdz(sprawdz_uczestnikow(10, 10).has_value(), "10 osob w sali na 10 -> sukces");

    const auto brak_osob = sprawdz_uczestnikow(0, 10);
    sprawdz(!brak_osob && brak_osob.error() == BladRezerwacji::zlaLiczbaOsob,
            "0 osob -> zlaLiczbaOsob");

    const auto za_duzo = sprawdz_uczestnikow(12, 10);
    sprawdz(!za_duzo && za_duzo.error() == BladRezerwacji::zaMalaSala,
            "12 osob w sali na 10 -> zaMalaSala");

    const auto ok = utworz_rezerwacje("Planowanie", 10, 6, 10);
    if (ok) {
        std::cout << "Rezerwacja: " << ok->nazwa << ", godz. " << ok->godzina
                  << ", osoby: " << ok->liczba_osob << '\n';
    } else {
        std::cout << "Rezerwacja nieudana: " << komunikat_bledu(ok.error()) << '\n';
    }
    sprawdz(ok.has_value() && ok->nazwa == "Planowanie" && ok->godzina == 10 &&
                ok->liczba_osob == 6,
            "poprawna rezerwacja utworzona");

    const auto r_pusta = utworz_rezerwacje("", 10, 6, 10);
    sprawdz(!r_pusta && r_pusta.error() == BladRezerwacji::pustaNazwa,
            "pusta nazwa -> pustaNazwa");

    const auto r_godzina = utworz_rezerwacje("Standup", 22, 4, 10);
    sprawdz(!r_godzina && r_godzina.error() == BladRezerwacji::zlaGodzina,
            "propagacja bledu zlaGodzina");

    const auto r_sala = utworz_rezerwacje("Warsztaty", 14, 15, 10);
    sprawdz(!r_sala && r_sala.error() == BladRezerwacji::zaMalaSala,
            "propagacja bledu zaMalaSala");

    sprawdz(komunikat_bledu(BladRezerwacji::pustaNazwa) == "Nazwa spotkania nie moze byc pusta" &&
                komunikat_bledu(BladRezerwacji::zlaGodzina) ==
                    "Godzina musi byc w przedziale 8-20" &&
                komunikat_bledu(BladRezerwacji::zlaLiczbaOsob) ==
                    "Liczba uczestnikow musi byc dodatnia" &&
                komunikat_bledu(BladRezerwacji::zaMalaSala) ==
                    "Sala jest za mala dla tej liczby osob",
            "komunikat_bledu dla wszystkich wartosci enum");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
