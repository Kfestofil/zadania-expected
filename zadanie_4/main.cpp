#include <cstddef>
#include <expected>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

enum class BladKonfig {
    brakSeparatora,
    pustyKlucz,
    pustaWartosc,
    blednyBool,
    blednaLiczba,
    pozaZakresem,
};

struct Wpis {
    std::string klucz;
    std::string wartosc;
};

// Gotowa funkcja ze "starej" biblioteki zglaszajaca bledy wyjatkami - NIE MODYFIKUJ.
int parsuj_int_legacy(const std::string& tekst) {
    if (tekst.empty()) {
        throw std::invalid_argument("pusty napis");
    }
    std::size_t start = 0;
    if (tekst[0] == '-') {
        if (tekst.size() == 1) {
            throw std::invalid_argument("sam znak minus");
        }
        start = 1;
    }
    for (std::size_t i = start; i < tekst.size(); ++i) {
        if (tekst[i] < '0' || tekst[i] > '9') {
            throw std::invalid_argument("niedozwolony znak");
        }
    }
    std::size_t przetworzone = 0;
    const int wynik = std::stoi(tekst, &przetworzone);
    if (przetworzone != tekst.size()) {
        throw std::invalid_argument("nadmiarowe znaki");
    }
    return wynik;
}

std::expected<Wpis, BladKonfig> podziel_linie(const std::string& linia) {
    // TODO: (a) podziel linie w miejscu pierwszego znaku '='.
    //       Brak '=' -> brakSeparatora; pusty klucz -> pustyKlucz;
    //       pusta wartosc -> pustaWartosc; inaczej zwroc Wpis{klucz, wartosc}.
    static_cast<void>(linia); // usun te linie po implementacji
    return std::unexpected(BladKonfig::blednyBool);
}

std::expected<bool, BladKonfig> parsuj_flage(const std::string& wartosc) {
    // TODO: (b) "true" -> true, "false" -> false, kazdy inny napis -> blednyBool.
    static_cast<void>(wartosc); // usun te linie po implementacji
    return std::unexpected(BladKonfig::brakSeparatora);
}

std::expected<bool, BladKonfig> wczytaj_flage(const std::string& linia) {
    // TODO: (c) polacz podziel_linie(linia) i parsuj_flage uzywajac .and_then(...).
    static_cast<void>(linia); // usun te linie po implementacji
    return std::unexpected(BladKonfig::brakSeparatora);
}

std::string opisz_flage(const std::expected<bool, BladKonfig>& wynik) {
    // TODO: (c) uwaga na expected<bool, E>: najpierw sprawdz stan (!wynik -> "BLAD"),
    //       a potem wartosc (*wynik -> "WLACZONA", !*wynik -> "WYLACZONA").
    static_cast<void>(wynik); // usun te linie po implementacji
    return "";
}

std::expected<int, BladKonfig> parsuj_port(const std::string& wartosc) {
    // TODO: (d) wywolaj parsuj_int_legacy(wartosc) w try/catch:
    //       std::invalid_argument -> BladKonfig::blednaLiczba,
    //       std::out_of_range     -> BladKonfig::pozaZakresem.
    //       Sprawdz, czy port miesci sie w 1..65535 (inaczej BladKonfig::pozaZakresem).
    static_cast<void>(wartosc); // usun te linie po implementacji
    return std::unexpected(BladKonfig::brakSeparatora);
}

int wczytaj_port_lub_domyslny(const std::string& linia, int domyslny_port) {
    // TODO: (e) polacz podziel_linie(linia) z parsuj_port przez .and_then(...)
    //       i zakoncz .value_or(domyslny_port).
    static_cast<void>(linia);         // usun te linie po implementacji
    static_cast<void>(domyslny_port); // usun te linie po implementacji
    return -1;
}

std::expected<std::vector<int>, BladKonfig> wczytaj_liste_portow(
    const std::vector<std::string>& linie) {
    // TODO: (f) dla kazdej linii odczytaj port przez podziel_linie + parsuj_port.
    //       Przy pierwszym bledzie przerwij i przekaz blad dalej.
    static_cast<void>(linie); // usun te linie po implementacji
    return std::unexpected(BladKonfig::blednyBool);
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
    const auto w_ok = podziel_linie("host=localhost");
    sprawdz(w_ok.has_value() && w_ok->klucz == "host" && w_ok->wartosc == "localhost",
            "podziel_linie(\"host=localhost\")");

    const auto w_multi = podziel_linie("token=abc=123");
    sprawdz(w_multi.has_value() && w_multi->klucz == "token" && w_multi->wartosc == "abc=123",
            "podziel_linie dzieli na pierwszym '='");

    const auto w_brak = podziel_linie("bez_separatora");
    const auto w_klucz = podziel_linie("=wartosc");
    const auto w_wart = podziel_linie("klucz=");
    sprawdz(!w_brak && w_brak.error() == BladKonfig::brakSeparatora &&
                !w_klucz && w_klucz.error() == BladKonfig::pustyKlucz &&
                !w_wart && w_wart.error() == BladKonfig::pustaWartosc,
            "podziel_linie wykrywa brak '=', pusty klucz i pusta wartosc");

    const auto f_true = wczytaj_flage("debug=true");
    const auto f_false = wczytaj_flage("debug=false");
    const auto f_err = wczytaj_flage("debug=tak");
    std::cout << "Flagi: true->" << opisz_flage(f_true)
              << ", false->" << opisz_flage(f_false)
              << ", tak->" << opisz_flage(f_err) << '\n';

    sprawdz(f_true.has_value() && *f_true == true && opisz_flage(f_true) == "WLACZONA",
            "debug=true -> sukces, true, WLACZONA");
    sprawdz(f_false.has_value() && *f_false == false && opisz_flage(f_false) == "WYLACZONA",
            "debug=false -> sukces (has_value == true), false, WYLACZONA");
    sprawdz(!f_err && f_err.error() == BladKonfig::blednyBool && opisz_flage(f_err) == "BLAD",
            "debug=tak -> blednyBool, BLAD");

    const auto p_ok = parsuj_port("8080");
    const auto p_txt = parsuj_port("80abc");
    const auto p_zero = parsuj_port("0");
    const auto p_high = parsuj_port("70000");
    const auto p_overflow = parsuj_port("99999999999999999999");
    sprawdz(p_ok.has_value() && *p_ok == 8080, "parsuj_port(\"8080\") = 8080");
    sprawdz(!p_txt && p_txt.error() == BladKonfig::blednaLiczba,
            "parsuj_port(\"80abc\") -> blednaLiczba");
    sprawdz(!p_zero && p_zero.error() == BladKonfig::pozaZakresem &&
                !p_high && p_high.error() == BladKonfig::pozaZakresem &&
                !p_overflow && p_overflow.error() == BladKonfig::pozaZakresem,
            "porty 0, 70000 i przepelnienie -> pozaZakresem");

    sprawdz(wczytaj_port_lub_domyslny("http=80", 8080) == 80 &&
                wczytaj_port_lub_domyslny("http=bledny", 8080) == 8080,
            "wczytaj_port_lub_domyslny zwraca 80 lub domyslny 8080");

    const auto lista_ok = wczytaj_liste_portow({"http=80", "https=443", "api=8080"});
    sprawdz(lista_ok.has_value() && *lista_ok == std::vector<int>{80, 443, 8080},
            "wczytaj_liste_portow -> {80, 443, 8080}");

    const auto lista_pusta = wczytaj_liste_portow({});
    sprawdz(lista_pusta.has_value() && lista_pusta->empty(),
            "wczytaj_liste_portow({}) -> pusty wektor");

    const auto lista_err = wczytaj_liste_portow({"http=80", "zla_linia", "api=abc"});
    sprawdz(!lista_err && lista_err.error() == BladKonfig::brakSeparatora,
            "wczytaj_liste_portow przerywa na pierwszym bledzie (brakSeparatora)");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
