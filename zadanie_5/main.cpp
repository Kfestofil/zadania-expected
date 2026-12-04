#include <cstddef>
#include <expected>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class BladSesji {
    pustyUzytkownik,
    zlyLimit,
    nieaktywna,
    brakSesji,
    duplikatId,
};

class Sesja {
    int id_;
    std::string uzytkownik_;
    int limit_zadan_;
    bool aktywna_{true};

public:
    Sesja(int id, std::string uzytkownik, int limit_zadan)
        : id_(id), uzytkownik_(std::move(uzytkownik)), limit_zadan_(limit_zadan) {}

    Sesja(const Sesja&) = delete;
    Sesja& operator=(const Sesja&) = delete;
    Sesja(Sesja&&) = default;
    Sesja& operator=(Sesja&&) = default;

    int id() const { return id_; }
    const std::string& uzytkownik() const { return uzytkownik_; }
    int limit_zadan() const { return limit_zadan_; }
    bool aktywna() const { return aktywna_; }
    void zamknij() { aktywna_ = false; }
    void ustaw_limit(int nowy_limit) { limit_zadan_ = nowy_limit; }
};

std::expected<std::unique_ptr<Sesja>, BladSesji> utworz_sesje(int id,
                                                              std::string uzytkownik,
                                                              int limit_zadan) {
    // TODO: (a) jezeli uzytkownik.empty() -> BladSesji::pustyUzytkownik.
    //       Jezeli limit_zadan <= 0 -> BladSesji::zlyLimit.
    //       Inaczej zwroc std::make_unique<Sesja>(id, std::move(uzytkownik), limit_zadan).
    static_cast<void>(id);          // usun te linie po implementacji
    static_cast<void>(uzytkownik);  // usun te linie po implementacji
    static_cast<void>(limit_zadan); // usun te linie po implementacji
    return std::unexpected(BladSesji::brakSesji);
}

std::expected<std::unique_ptr<Sesja>, BladSesji> zwieksz_limit(std::unique_ptr<Sesja> sesja,
                                                               int delta) {
    // TODO: (b) jezeli !sesja || !sesja->aktywna() -> BladSesji::nieaktywna.
    //       Jezeli sesja->limit_zadan() + delta <= 0 -> BladSesji::zlyLimit.
    //       Inaczej zaktualizuj limit i zwroc sesje.
    static_cast<void>(sesja); // usun te linie po implementacji
    static_cast<void>(delta); // usun te linie po implementacji
    return std::unexpected(BladSesji::brakSesji);
}

std::expected<std::unique_ptr<Sesja>, BladSesji> przygotuj_sesje(int id,
                                                                 std::string uzytkownik,
                                                                 int limit_zadan,
                                                                 int bonus) {
    // TODO: (c) polacz utworz_sesje(...) z zwieksz_limit(..., bonus) przez .and_then(...).
    //       Pamietaj o std::move dla std::unique_ptr (typ niekopiowalny).
    static_cast<void>(id);          // usun te linie po implementacji
    static_cast<void>(uzytkownik);  // usun te linie po implementacji
    static_cast<void>(limit_zadan); // usun te linie po implementacji
    static_cast<void>(bonus);       // usun te linie po implementacji
    return std::unexpected(BladSesji::brakSesji);
}

class RejestrSesji {
    std::vector<std::unique_ptr<Sesja>> sesje_;

public:
    std::size_t liczba_sesji() const { return sesje_.size(); }

    std::expected<void, BladSesji> dodaj(std::expected<std::unique_ptr<Sesja>, BladSesji> kandydat) {
        // TODO: (d) jezeli !kandydat -> przekaz blad dalej.
        //       Jezeli !(*kandydat) (pusty unique_ptr) -> BladSesji::nieaktywna.
        //       Jezeli w sesje_ istnieje juz sesja o tym samym id() -> BladSesji::duplikatId.
        //       Inaczej przenies wskaznik do sesje_ przez std::move(*kandydat) i zwroc {}.
        static_cast<void>(kandydat); // usun te linie po implementacji
        return std::unexpected(BladSesji::brakSesji);
    }

    std::expected<std::reference_wrapper<Sesja>, BladSesji> znajdz(int id) {
        // TODO: (e) wyszukaj sesje o podanym id i zwroc std::ref(*s).
        //       Gdy brak takiej sesji -> BladSesji::brakSesji.
        static_cast<void>(id); // usun te linie po implementacji
        return std::unexpected(BladSesji::duplikatId);
    }
};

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
    auto s1 = utworz_sesje(1, "ala", 10);
    sprawdz(s1.has_value() && *s1 != nullptr && (*s1)->id() == 1 &&
                (*s1)->uzytkownik() == "ala" && (*s1)->limit_zadan() == 10,
            "utworz_sesje(1, \"ala\", 10) tworzy poprawna sesje");

    const auto s_pusta = utworz_sesje(2, "", 10);
    sprawdz(!s_pusta && s_pusta.error() == BladSesji::pustyUzytkownik,
            "pusta nazwa uzytkownika -> pustyUzytkownik");

    const auto s_limit = utworz_sesje(2, "jan", 0);
    sprawdz(!s_limit && s_limit.error() == BladSesji::zlyLimit,
            "limit <= 0 -> zlyLimit");

    if (s1.has_value() && *s1 != nullptr) {
        auto s1_po = zwieksz_limit(std::move(*s1), 5);
        sprawdz(s1.has_value() && *s1 == nullptr && s1_po.has_value() && *s1_po != nullptr &&
                    (*s1_po)->limit_zadan() == 15,
                "przeniesienie unique_ptr zostawia expected w stanie sukcesu z nullptr, limit = 15");

        (*s1_po)->zamknij();
        const auto s1_zamknieta = zwieksz_limit(std::move(*s1_po), 5);
        sprawdz(!s1_zamknieta && s1_zamknieta.error() == BladSesji::nieaktywna,
                "zwieksz_limit dla zamknietej sesji -> nieaktywna");
    } else {
        sprawdz(false,
                "przeniesienie unique_ptr zostawia expected w stanie sukcesu z nullptr, limit = 15");
        sprawdz(false, "zwieksz_limit dla zamknietej sesji -> nieaktywna");
    }

    const auto p_ok = przygotuj_sesje(10, "ola", 5, 3);
    sprawdz(p_ok.has_value() && *p_ok != nullptr && (*p_ok)->limit_zadan() == 8,
            "przygotuj_sesje(10, \"ola\", 5, 3) -> limit 8");

    const auto p_err1 = przygotuj_sesje(11, "", 5, 3);
    sprawdz(!p_err1 && p_err1.error() == BladSesji::pustyUzytkownik,
            "przygotuj_sesje z pustym uzytkownikiem -> pustyUzytkownik");

    const auto p_err2 = przygotuj_sesje(12, "ola", 5, -10);
    sprawdz(!p_err2 && p_err2.error() == BladSesji::zlyLimit,
            "przygotuj_sesje z nowym limitem <= 0 -> zlyLimit");

    RejestrSesji rejestr;
    const auto d1 = rejestr.dodaj(przygotuj_sesje(1, "ala", 5, 5));
    sprawdz(d1.has_value() && rejestr.liczba_sesji() == 1, "dodanie poprawnej sesji (id=1)");

    const auto d_err = rejestr.dodaj(utworz_sesje(2, "", 5));
    sprawdz(!d_err && d_err.error() == BladSesji::pustyUzytkownik && rejestr.liczba_sesji() == 1,
            "dodaj propaguje blad pustyUzytkownik");

    const auto d_dup = rejestr.dodaj(utworz_sesje(1, "jan", 3));
    sprawdz(!d_dup && d_dup.error() == BladSesji::duplikatId && rejestr.liczba_sesji() == 1,
            "dodaj wykrywa duplikat id");

    std::expected<std::unique_ptr<Sesja>, BladSesji> pusty_wsk = std::unique_ptr<Sesja>{};
    const auto d_null = rejestr.dodaj(std::move(pusty_wsk));
    sprawdz(!d_null && d_null.error() == BladSesji::nieaktywna && rejestr.liczba_sesji() == 1,
            "dodaj odrzuca pusty unique_ptr jako nieaktywna");

    const auto znaleziona = rejestr.znajdz(1);
    if (znaleziona) {
        std::cout << "Znaleziona sesja: id=" << znaleziona->get().id()
                  << ", uzytkownik=" << znaleziona->get().uzytkownik()
                  << ", limit=" << znaleziona->get().limit_zadan() << '\n';
        znaleziona->get().zamknij();
    }
    const auto ponownie = rejestr.znajdz(1);
    sprawdz(znaleziona.has_value() && ponownie.has_value() &&
                &znaleziona->get() == &ponownie->get() && !ponownie->get().aktywna(),
            "znajdz(1) zwraca referencje do oryginalu (modyfikacja widoczna ponownie)");

    const auto brak = rejestr.znajdz(999);
    sprawdz(!brak && brak.error() == BladSesji::brakSesji, "znajdz(999) -> brakSesji");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
