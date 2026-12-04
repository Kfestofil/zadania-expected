# `std::expected` (C++23) – zadania laboratoryjne

**Standard:** C++23 (`<expected>`)  
**CMake:** ≥ 3.16 (lub bezpośrednia kompilacja pojedynczego pliku `.cpp`)  
**Materiały:** [`std-expected_materialy`](https://github.com/l3chster/std-expected_materialy)

| Folder      | Poziom         | Temat                                                        | Rozdziały z materiałów |
| ----------- | -------------- | ------------------------------------------------------------ | ---------------------- |
| `zadanie_1` | Najprostsze #1 | Podział budżetu projektu (podstawy, `value_or`, leniwy fallback) | Rozdz. 2               |
| `zadanie_2` | Najprostsze #2 | Rezerwacja sali konferencyjnej (`enum class`, `expected<void, E>`) | Rozdz. 3, 4, 6         |
| `zadanie_3` | Konkretne      | Kupony rabatowe w sklepie (`and_then`, `transform`, `or_else`, `transform_error`) | Rozdz. 5               |
| `zadanie_4` | Praktyczne #1  | Parser konfiguracji aplikacji (`expected<bool, E>`, wyjątki) | Rozdz. 1, 2, 5, 6, 7   |
| `zadanie_5` | Praktyczne #2  | Menedżer sesji roboczych (`unique_ptr`, `std::move`, `reference_wrapper`) | Rozdz. 1, 4, 5, 6, 7   |

## Jak pracować

Każdy folder (`zadanie_1` … `zadanie_5`) zawiera niezależny projekt z `CMakeLists.txt` i `main.cpp`. Szkielet kompiluje się od razu. Uzupełniasz miejsca oznaczone `// TODO:` i usuwasz linie `static_cast<void>(...); // usun te linie po implementacji`. Kodu w sekcji `Testy - NIE MODYFIKUJ` nie zmieniaj. Zadanie jest gotowe, gdy program wypisuje `Wynik: N/N`.

### Budowanie przez CMake

Pojedyncze zadanie:

```bash
cd zadanie_1
cmake -S . -B build
cmake --build build
./build/zadanie_1          # Windows (Visual Studio): .\build\Debug\zadanie_1.exe
                           # Windows (MinGW):         .\build\zadanie_1.exe
```

Możesz także otworzyć główny katalog repozytorium jako jeden projekt CMake (zbuduje wszystkie pięć celów `zadanie_1` … `zadanie_5`). Na Windowsie z MSYS2/MinGW dodaj przy pierwszym poleceniu generator `-G "MinGW Makefiles"` (lub `-G Ninja`).

### Kompilacja bez CMake (jeden plik)

Każdy plik `main.cpp` jest w pełni samodzielny i nie korzysta z zewnętrznych bibliotek:

```bash
g++ -std=c++23 -Wall -Wextra zadanie_1/main.cpp -o zadanie_1
./zadanie_1
```

Na Windowsie z MSVC (`Developer Command Prompt`):

```powershell
cl /std:c++latest /EHsc /W4 /utf-8 zadanie_1\main.cpp
```

### Zgodność ze starszym kompilatorem

Zadania korzystają wyłącznie ze standardowego nagłówka `<expected>` oraz podstaw C++ (bez innych nowości C++23 takich jak `<print>`, `<format>` czy nowe adaptery zakresów), aby zminimalizować wymagania środowiskowe:

- **Zadania 1–2** (podstawy i `expected<void, E>`): wystarczą **GCC ≥ 12.1**, **Clang ≥ 16**, **MSVC ≥ 19.33 (VS 2022 17.3)** lub **Apple Clang ≥ 16**.
- **Zadania 3–5** (operacje monadyczne `and_then`, `transform`, `or_else`, `transform_error`): wymagają **GCC ≥ 13** (lub 12.2+), **Clang ≥ 17**, **MSVC ≥ 19.36 (VS 2022 17.6)** lub **Apple Clang ≥ 16**.

Pliki `CMakeLists.txt` podczas konfiguracji sprawdzają wsparcie dla `<expected>` i w razie starszego kompilatora wyświetlają jasny komunikat. Jeśli masz w systemie kilka kompilatorów, wskaż nowszy flagą:

```bash
cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-13
```

Jeśli nie masz lokalnie kompilatora z obsługą C++23 `<expected>`, możesz wkleić cały plik `main.cpp` bezpośrednio do [Compiler Explorer (`godbolt.org`)](https://godbolt.org/), ustawić `-std=c++23` i uruchomić testy w przeglądarce.

---

## Zadanie 1 – Podział budżetu projektu

**Poziom:** Najprostsze #1

Zespół projektowy dzieli całkowity budżet (w złotych) po równo między uczestników. Operacja może się nie powieść, gdy budżet jest ujemny albo liczba osób jest niedodatnia. Dodatkowo potrzebujemy bezpiecznego formatowania wyniku oraz wartości domyślnej — raz liczonej od razu, a raz dopiero w przypadku błędu.

Uzupełnij w `zadanie_1/main.cpp`:

- **(a)** `przydziel_na_osobe(budzet, osoby)`: zwróć `std::expected<int, std::string>`:
  - najpierw sprawdź, czy `budzet < 0` — jeśli tak, zwróć `std::unexpected("Budzet nie moze byc ujemny")`,
  - następnie sprawdź, czy `osoby <= 0` — jeśli tak, zwróć `std::unexpected("Liczba osob musi byc dodatnia")`,
  - w przeciwnym razie zwróć wynik dzielenia całkowitego `budzet / osoby` (budżet `0` jest poprawny).
- **(b)** `opisz_wynik(wynik)`: sprawdź stan `wynik` przed odczytem:
  - w stanie sukcesu zwróć `"Przydzial: " + std::to_string(*wynik) + " zl"`,
  - w stanie błędu zwróć `"Blad: " + wynik.error()`.
- **(c)** `przydziel_lub_domyslny(budzet, osoby, domyslny)`: wywołaj `przydziel_na_osobe(budzet, osoby)` i zwróć wynik z użyciem `.value_or(domyslny)`.
- **(d)** `przydziel_leniwie(budzet, osoby, oblicz_domyslny)`: wywołaj `przydziel_na_osobe(budzet, osoby)`. Jeśli operacja się udała, zwróć wynik **bez wywoływania** `oblicz_domyslny()`. Funkcję `oblicz_domyslny()` uruchom tylko wtedy, gdy wystąpił błąd.
  _Wskazówka:_ pamiętaj z rozdziału 2 notatki, że argument `.value_or(oblicz_domyslny())` jest obliczany zawsze, nawet przy sukcesie — tutaj użyj warunku (`if` lub operatora `?:`).

**Oczekiwane wyjście:**

```text
Przyklad 1: Przydzial: 250 zl
Przyklad 2: Blad: Liczba osob musi byc dodatnia
[OK]   1000 / 4 = 250
[OK]   budzet 0 / 3 = 0 (poprawny wynik)
[OK]   ujemny budzet -> odpowiedni komunikat
[OK]   0 osob -> odpowiedni komunikat
[OK]   ujemny budzet i 0 osob -> najpierw sprawdzany budzet
[OK]   opisz_wynik dla sukcesu
[OK]   opisz_wynik dla bledu
[OK]   value_or dla sukcesu zwraca 200
[OK]   value_or dla bledu zwraca 100
[OK]   przydziel_leniwie przy sukcesie nie wywoluje funkcji domyslnej
[OK]   przydziel_leniwie przy bledzie wywoluje funkcje domyslna raz
Wynik: 11/11
```

---

## Zadanie 2 – Rezerwacja sali konferencyjnej

**Poziom:** Najprostsze #2

System rezerwacji sal rozdziela logikę sprawdzania danych od przygotowywania komunikatów dla użytkownika. Funkcje sprawdzające zwracają typ błędu `enum class BladRezerwacji` zamiast gotowych zdań. Tam, gdzie walidacja nie tworzy nowej wartości, używamy `std::expected<void, BladRezerwacji>`.

Uzupełnij w `zadanie_2/main.cpp`:

- **(a)** `sprawdz_godzine(godzina)`: dozwolone godziny rozpoczęcia to `8..20` włącznie. Dla wartości spoza przedziału zwróć `std::unexpected(BladRezerwacji::zlaGodzina)`, a w przeciwnym razie sukces bez wartości (`return {};`).
- **(b)** `sprawdz_uczestnikow(liczba_osob, pojemnosc_sali)`:
  - jeśli `liczba_osob <= 0`, zwróć `BladRezerwacji::zlaLiczbaOsob`,
  - jeśli `liczba_osob > pojemnosc_sali`, zwróć `BladRezerwacji::zaMalaSala`,
  - w przeciwnym razie zwróć sukces bez wartości.
- **(c)** `utworz_rezerwacje(nazwa, godzina, liczba_osob, pojemnosc_sali)`:
  - najpierw sprawdź, czy `nazwa` nie jest pusta (błąd: `BladRezerwacji::pustaNazwa`),
  - następnie wywołaj `sprawdz_godzine(godzina)` i w razie błędu przekaż go dalej (`return std::unexpected(...);`),
  - następnie wywołaj `sprawdz_uczestnikow(liczba_osob, pojemnosc_sali)` i w razie błędu przekaż go dalej,
  - gdy wszystkie kontrole się powiodą, zwróć `Rezerwacja{nazwa, godzina, liczba_osob}`.
- **(d)** `komunikat_bledu(blad)`: zamień wartości `BladRezerwacji` na dokładne opisy:
  - `pustaNazwa` → `"Nazwa spotkania nie moze byc pusta"`
  - `zlaGodzina` → `"Godzina musi byc w przedziale 8-20"`
  - `zlaLiczbaOsob` → `"Liczba uczestnikow musi byc dodatnia"`
  - `zaMalaSala` → `"Sala jest za mala dla tej liczby osob"`

**Oczekiwane wyjście:**

```text
[OK]   godziny graniczne 8 i 20 sa poprawne
[OK]   godziny 7 i 21 -> zlaGodzina
[OK]   10 osob w sali na 10 -> sukces
[OK]   0 osob -> zlaLiczbaOsob
[OK]   12 osob w sali na 10 -> zaMalaSala
Rezerwacja: Planowanie, godz. 10, osoby: 6
[OK]   poprawna rezerwacja utworzona
[OK]   pusta nazwa -> pustaNazwa
[OK]   propagacja bledu zlaGodzina
[OK]   propagacja bledu zaMalaSala
[OK]   komunikat_bledu dla wszystkich wartosci enum
Wynik: 10/10
```

---

## Zadanie 3 – Kupony rabatowe w sklepie

**Poziom:** Konkretne

Koszyk w sklepie internetowym przechodzi przez kilka kroków: sprawdzenie poprawności kwoty, naliczenie rabatu z kuponu oraz sformatowanie podsumowania. Zamiast pisać powtarzające się bloki `if (!wynik) return std::unexpected(...);`, połącz kroki operacjami monadycznymi: `and_then`, `transform`, `or_else` i `transform_error`.

Uzupełnij w `zadanie_3/main.cpp`:

- **(a)** `sprawdz_kwote(kwota)`: jeśli `kwota <= 0`, zwróć `BladKuponu::pustaKwota`; w przeciwnym razie zwróć `kwota`.
- **(b)** `zastosuj_kupon(kwota, kod)`:
  - dla `"START10"` zwróć `kwota * 90 / 100`,
  - dla `"VIP25"`: jeśli `kwota < 200`, zwróć `BladKuponu::zaMalaKwota`; w przeciwnym razie zwróć `kwota * 75 / 100`,
  - dla każdego innego kodu zwróć `BladKuponu::nieznanyKod`.
- **(c)** `podsumowanie_zamowienia(kwota, kod)`: połącz `sprawdz_kwote(kwota)` z `zastosuj_kupon(..., kod)` za pomocą `.and_then(...)`, a następnie zamień poprawną cenę na napis `"Do zaplaty: " + std::to_string(cena) + " zl"` za pomocą `.transform(...)`. Nie pisz ręcznych instrukcji `if`.
- **(d)** `cena_z_korekta(kwota, kod)`: w sklepie błędny kupon nie musi anulować zakupu, ale niepoprawna kwota (`<= 0`) nadal jest błędem krytycznym. Uruchom `sprawdz_kwote(kwota).and_then(...)` z `zastosuj_kupon`, a następnie użyj `.or_else(...)`:
  - gdy błąd to `BladKuponu::pustaKwota`, przekaż go dalej (`return std::unexpected(blad);`),
  - dla pozostałych błędów (`nieznanyKod`, `zaMalaKwota`) odzyskaj oryginalną `kwota` bez rabatu.
  _Wskazówka:_ w lambdzie przekazywanej do `.or_else(...)` podaj jawnie typ zwracany `-> std::expected<int, BladKuponu>`, aby obie gałęzie `return` miały ten sam typ.
- **(e)** `przetlumacz_blad(wynik)`: użyj `.transform_error(...)`, aby zamienić `BladKuponu` na napis, pozostawiając poprawną wartość bez zmian:
  - `pustaKwota` → `"Kwota musi byc dodatnia"`
  - `nieznanyKod` → `"Nieznany kod kuponu"`
  - `zaMalaKwota` → `"Za mala kwota dla kuponu VIP25"`

**Oczekiwane wyjście:**

```text
Zamowienie 100 / START10: Do zaplaty: 90 zl
[OK]   100 + START10 -> Do zaplaty: 90 zl
[OK]   200 + VIP25 -> Do zaplaty: 150 zl
[OK]   150 + VIP25 -> zaMalaKwota
[OK]   100 + BRAK -> nieznanyKod
[OK]   0 + BRAK -> pustaKwota (blad pierwszego kroku zatrzymuje lancuch)
[OK]   korekta przy poprawnym VIP25 zachowuje rabat 150
[OK]   korekta przy nieznanym kodzie zwraca 100
[OK]   korekta przy za malej kwocie dla VIP25 zwraca 150
[OK]   korekta przy kwocie <= 0 zachowuje blad pustaKwota
[OK]   transform_error dla sukcesu zachowuje wartosc 150
[OK]   transform_error tlumaczy wszystkie bledy na napisy
Wynik: 11/11
```

---

## Zadanie 4 – Parser konfiguracji aplikacji

**Poziom:** Praktyczne #1

Aplikacja wczytuje ustawienia z linii tekstowych w formacie `"klucz=wartosc"` (np. `"debug=false"`, `"http=80"`). Nowy moduł używa `std::expected`, ale do parsowania liczb korzysta z gotowej funkcji `parsuj_int_legacy` ze starszej biblioteki, która zgłasza błędy wyjątkami (`std::invalid_argument` oraz `std::out_of_range`).

Uzupełnij w `zadanie_4/main.cpp`:

- **(a)** `podziel_linie(linia)`: znajdź **pierwszy** znak `'='` (`linia.find('=')`):
  - brak `'='` → `BladKonfig::brakSeparatora`,
  - pusty klucz przed `'='` → `BladKonfig::pustyKlucz`,
  - pusta wartość po `'='` → `BladKonfig::pustaWartosc`,
  - w przeciwnym razie zwróć `Wpis{klucz, wartosc}`.
- **(b)** `parsuj_flage(wartosc)`: dla `"true"` zwróć `true`, dla `"false"` zwróć `false`, dla każdego innego napisu zwróć `BladKonfig::blednyBool`.
- **(c)** `wczytaj_flage(linia)` oraz `opisz_flage(wynik)`:
  - `wczytaj_flage`: połącz `podziel_linie(linia)` z `parsuj_flage` za pomocą `.and_then(...)`,
  - `opisz_flage`: dla stanu błędu zwróć `"BLAD"`, dla sukcesu z `true` zwróć `"WLACZONA"`, dla sukcesu z `false` zwróć `"WYLACZONA"`.
  _Uwaga:_ w `std::expected<bool, E>` sprawdzenie `if (wynik)` oznacza powodzenie operacji, a nie wartość `true` — pamiętaj o rozdziale 7 notatki.
- **(d)** `parsuj_port(wartosc)`: wywołaj dostarczoną funkcję `parsuj_int_legacy(wartosc)` wewnątrz `try/catch`:
  - `std::invalid_argument` zamień na `BladKonfig::blednaLiczba`,
  - `std::out_of_range` zamień na `BladKonfig::pozaZakresem`,
  - jeśli wczytana liczba leży poza przedziałem `1..65535` włącznie, zwróć `BladKonfig::pozaZakresem`,
  - w przeciwnym razie zwróć numer portu.
- **(e)** `wczytaj_port_lub_domyslny(linia, domyslny_port)`: połącz `podziel_linie(linia)` z `parsuj_port` przez `.and_then(...)` i zakończ `.value_or(domyslny_port)`.
- **(f)** `wczytaj_liste_portow(linie)`: przejdź po wszystkich liniach z wektora i dla każdej odczytaj port (przez `podziel_linie` i `parsuj_port`). Przy pierwszym napotkanym błędzie natychmiast przerwij i przekaż ten błąd dalej. Dla pustego wektora zwróć pusty `std::vector<int>`.

**Oczekiwane wyjście:**

```text
[OK]   podziel_linie("host=localhost")
[OK]   podziel_linie dzieli na pierwszym '='
[OK]   podziel_linie wykrywa brak '=', pusty klucz i pusta wartosc
Flagi: true->WLACZONA, false->WYLACZONA, tak->BLAD
[OK]   debug=true -> sukces, true, WLACZONA
[OK]   debug=false -> sukces (has_value == true), false, WYLACZONA
[OK]   debug=tak -> blednyBool, BLAD
[OK]   parsuj_port("8080") = 8080
[OK]   parsuj_port("80abc") -> blednaLiczba
[OK]   porty 0, 70000 i przepelnienie -> pozaZakresem
[OK]   wczytaj_port_lub_domyslny zwraca 80 lub domyslny 8080
[OK]   wczytaj_liste_portow -> {80, 443, 8080}
[OK]   wczytaj_liste_portow({}) -> pusty wektor
[OK]   wczytaj_liste_portow przerywa na pierwszym bledzie (brakSeparatora)
Wynik: 13/13
```

---

## Zadanie 5 – Menedżer sesji roboczych

**Poziom:** Praktyczne #2

Klasa `Sesja` reprezentuje niekopiowalny zasób przechowywany przez `std::unique_ptr<Sesja>`. Zamiast rzucać wyjątki z konstruktora, sesje tworzy funkcja fabrykująca zwracająca `std::expected<std::unique_ptr<Sesja>, BladSesji>`. Rejestr przejmuje własność sesji przez przeniesienie (`std::move`), a przy wyszukiwaniu zwraca dostęp do istniejącego obiektu bez kopiowania za pomocą `std::expected<std::reference_wrapper<Sesja>, BladSesji>` (w C++23 `std::expected<T&, E>` nie jest dozwolony).

Uzupełnij w `zadanie_5/main.cpp`:

- **(a)** `utworz_sesje(id, uzytkownik, limit_zadan)`:
  - jeśli `uzytkownik.empty()`, zwróć `BladSesji::pustyUzytkownik`,
  - jeśli `limit_zadan <= 0`, zwróć `BladSesji::zlyLimit`,
  - w przeciwnym razie zwróć `std::make_unique<Sesja>(id, std::move(uzytkownik), limit_zadan)`.
- **(b)** `zwieksz_limit(sesja, delta)`:
  - jeśli `!sesja || !sesja->aktywna()`, zwróć `BladSesji::nieaktywna`,
  - jeśli `sesja->limit_zadan() + delta <= 0`, zwróć `BladSesji::zlyLimit`,
  - w przeciwnym razie ustaw nowy limit metodą `ustaw_limit(...)` i zwróć `sesja`.
- **(c)** `przygotuj_sesje(id, uzytkownik, limit_zadan, bonus)`: połącz `utworz_sesje(...)` z `zwieksz_limit(..., bonus)` używając `.and_then(...)`. Pamiętaj o przeniesieniu `std::unique_ptr<Sesja>` (`std::move`), ponieważ jest to typ niekopiowalny (rozdział 7 notatki).
- **(d)** `RejestrSesji::dodaj(kandydat)`:
  - jeśli `!kandydat`, przekaż błąd dalej (`return std::unexpected(kandydat.error());`),
  - jeśli `!*kandydat` (obiekt `expected` jest w stanie sukcesu, ale zawiera pusty `unique_ptr`, np. po wcześniejszym przeniesieniu), zwróć `BladSesji::nieaktywna`,
  - jeśli w `sesje_` istnieje już sesja o tym samym `id()`, zwróć `BladSesji::duplikatId`,
  - w przeciwnym razie przejmij własność przez `sesje_.push_back(std::move(*kandydat));` i zwróć sukces bez wartości (`return {};`).
- **(e)** `RejestrSesji::znajdz(id)`: wyszukaj sesję o podanym `id` i zwróć `std::ref(*s)` (opakowując referencję w `std::reference_wrapper<Sesja>`). Jeśli takiej sesji nie ma, zwróć `BladSesji::brakSesji`.

**Oczekiwane wyjście:**

```text
[OK]   utworz_sesje(1, "ala", 10) tworzy poprawna sesje
[OK]   pusta nazwa uzytkownika -> pustyUzytkownik
[OK]   limit <= 0 -> zlyLimit
[OK]   przeniesienie unique_ptr zostawia expected w stanie sukcesu z nullptr, limit = 15
[OK]   zwieksz_limit dla zamknietej sesji -> nieaktywna
[OK]   przygotuj_sesje(10, "ola", 5, 3) -> limit 8
[OK]   przygotuj_sesje z pustym uzytkownikiem -> pustyUzytkownik
[OK]   przygotuj_sesje z nowym limitem <= 0 -> zlyLimit
[OK]   dodanie poprawnej sesji (id=1)
[OK]   dodaj propaguje blad pustyUzytkownik
[OK]   dodaj wykrywa duplikat id
[OK]   dodaj odrzuca pusty unique_ptr jako nieaktywna
Znaleziona sesja: id=1, uzytkownik=ala, limit=10
[OK]   znajdz(1) zwraca referencje do oryginalu (modyfikacja widoczna ponownie)
[OK]   znajdz(999) -> brakSesji
Wynik: 14/14
```
