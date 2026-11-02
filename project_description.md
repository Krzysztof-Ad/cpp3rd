# Pociągi

## Wstęp
Rozwiązując to zadanie, studenci powinni poznać:
- definiowanie typów wyliczeniowych, aliasów `using`, klas;
- interfejs publiczny i prywatny klasy, składowe statyczne;
- konstruktory: bezargumentowy, jawny (`explicit`), kopiujący i przenoszący;
- r-referencje i operacje przyjmujące wyłącznie r-wartości;
- listy inicjujące;
- inicjowanie składowych, destruktor i czas życia obiektu;
- operatory przypisania kopiującego i przenoszącego;
- klasy, których obiektów nie można kopiować;
- niejawne konwersje typów za pomocą konstruktora i operatora konwersji;
- przeciążanie operatorów;
- użycie operatora `<=>`;
- czas życia obiektów tymczasowych i ich wiązanie z referencjami;
- referencje jako składowe klasy;
- zmienne statyczne i ich inicjowanie;
- użycie słów kluczowych `const`, `constexpr`, `constinit` i `inline`.

## Polecenie
Zadanie polega na zaimplementowaniu modułu `trains` pozwalającego na zestawianie składów pociągów z lokomotyw i wagonów stojących w zajezdni. W ramach tego modułu powinny być udostępnione następujące typy:
- `WagonType` – typ wyliczeniowy opisujący rodzaj wagonu;
- `WagonSeries` – klasa reprezentująca serię wagonów, czyli ich typ i liczbę miejsc;
- `Wagon` – klasa reprezentująca pojedynczy wagon o unikalnym numerze;
- `Locomotive` – klasa reprezentująca lokomotywę;
- `Train` – klasa reprezentująca skład pociągu, czyli lokomotywę z doczepionymi wagonami;
- `Depot` – klasa reprezentująca zajezdnię;
- `Dispatcher` – klasa reprezentująca dyżurnego ruchu, który zestawia składy z taboru zajezdni.

We wszystkich klasach operatory przypisania (`=`, `+=`) powinny dawać w wyniku referencję do obiektu, na rzecz którego zostały wywołane. Wszystkie liczby (numer wagonu, liczba miejsc, liczba wagonów i lokomotyw, uciąg, pojemność, wartości liczników) są typu `size_t`.

### Typ WagonType i klasa WagonSeries
Typ `WagonType` powinien uwzględniać jedynie następujące rodzaje wagonów: wagon pierwszej klasy (`FIRST_CLASS`), drugiej klasy (`SECOND_CLASS`), sypialny (`SLEEPER`) i restauracyjny (`DINING`). Nie powinno być możliwości niejawnej konwersji pomiędzy typem `WagonType` a liczbami całkowitymi.

Seria wagonu jest opisana typem wagonu oraz liczbą miejsc (typu `size_t`). Dwie serie są równe wtedy i tylko wtedy, gdy mają ten sam typ i tę samą liczbę miejsc. Seria standardowa danego typu ma kolejno 54, 80, 30 i 32 miejsca dla wagonów pierwszej klasy, drugiej klasy, sypialnych i restauracyjnych.

Klasa `WagonSeries` powinna udostępniać:
- jawne tworzenie serii z dwoma parametrami (kolejno typem wagonu i liczbą miejsc);
- tworzenie serii standardowej z jednym parametrem – typem wagonu; ten konstruktor powinien umożliwiać niejawną konwersję z typu `WagonType` na typ `WagonSeries`;
- tworzenie obiektu za pomocą domyślnego kopiowania oraz przenoszenia, a także domyślne operacje przypisania w wersji kopiującej i przenoszącej; nie powinno być natomiast możliwości tworzenia serii bez podania parametrów;
- metody `type` i `seats` dające odpowiednio typ wagonu i liczbę miejsc;
- sprawdzanie, czy dwie serie są równe (operatory `==` i `!=`); relacje `<`, `<=`, `>` oraz `>=` pomiędzy seriami nie powinny być dostępne;
- wypisywanie na strumień informacji o serii w postaci `[typ, miejsca: liczba]`, zachowując słownictwo z przykładu `trains_example.out`.

Należy zapewnić, żeby obiekt klasy `WagonSeries` mógł być używany w wyrażeniach stałych `constexpr`. W wyrażeniach stałych powinny też być dostępne wszystkie metody, które nie zmieniają globalnego stanu programu. Ponadto powinny być dostępne globalne stałe `STANDARD_FIRST_CLASS`, `STANDARD_SECOND_CLASS`, `STANDARD_SLEEPER` i `STANDARD_DINING`, inicjowane tylko podczas kompilowania, które reprezentują serie standardowe kolejnych typów wagonów. Każda z tych stałych powinna być jednym obiektem w całym programie, również wtedy, gdy plik `trains.h` jest dołączany w wielu jednostkach translacji.

### Klasa Wagon
Każdy zbudowany wagon ma unikalny numer typu `Wagon::unique_id_t`, który jest aliasem typu `size_t`. Wagony są numerowane kolejno, zaczynając od 1, w kolejności ich budowania. Numery nie są nigdy używane ponownie, nawet jeśli wagon o danym numerze już nie istnieje. Każdy wagon ma również swoją serię.

Obiekt klasy `Wagon` może być pusty, czyli nie reprezentować żadnego wagonu. Taki obiekt ma numer 0. Pusty jest obiekt utworzony bez parametrów oraz każdy obiekt, z którego przeniesiono wagon. Seria pustego obiektu nie jest określona (nie będzie sprawdzana).

Klasa `Wagon` powinna udostępniać:
- jawne tworzenie obiektu z jednym parametrem – serią wagonu; utworzenie obiektu buduje nowy wagon, który otrzymuje kolejny numer;
- tworzenie pustego obiektu bez podania parametrów;
- tworzenie obiektu przez kopiowanie, które buduje nowy wagon tej samej serii, z kolejnym numerem; kopia pustego obiektu jest pusta i nie powoduje zbudowania wagonu;
- tworzenie obiektu przez przenoszenie, które zachowuje numer i serię wagonu; obiekt, z którego przeniesiono wagon, staje się pusty;
- przypisanie kopiujące `a = b`, oznaczające przebudowę wagonu: po operacji obiekt `a` reprezentuje wagon tej samej serii co `b`, przy czym:
  - jeśli `a` i `b` nie są puste, to `a` zachowuje swój numer;
  - jeśli `a` jest pusty, a `b` nie jest pusty, to budowany jest nowy wagon z kolejnym numerem;
  - jeśli `b` jest pusty, to wagon reprezentowany przez `a` przestaje istnieć (`a` staje się pusty);
- przypisanie przenoszące `a = std::move(b)`, wagon reprezentowany dotąd przez `a` (o ile `a` nie był pusty) przestaje istnieć, `a` przejmuje numer i serię wagonu `b`, a `b` staje się pusty;
- metody `number` i `series` dające odpowiednio numer i serię wagonu;
- niejawną konwersję wagonu na jego serię (typ `WagonSeries`);
- jawną konwersję na typ `bool`, informującą, czy obiekt nie jest pusty;
- porównywanie wagonów (operatory `<=>` i `==`) według ich numerów;
- statyczną metodę `in_service` dającą liczbę istniejących wagonów, czyli niepustych obiektów klasy `Wagon`;
- statyczną metodę `ever_built` dającą liczbę wszystkich zbudowanych dotąd wagonów, czyli liczbę nadanych numerów;
- wypisywanie na strumień informacji o wagonie w postaci `Wagon nr numer [seria]` albo `Wagon pusty`, zgodnie z przykładem.

Przypisanie obiektu do samego siebie, zarówno kopiujące, jak i przenoszące, nie powinno zmieniać jego stanu.

Liczniki, na podstawie których działają metody `in_service` i `ever_built`, powinny być inicjowane podczas kompilowania.

### Klasa Locomotive
Lokomotywa ma oznaczenie (napis, np. `"EU07-005"`) oraz uciąg, czyli największą liczbę wagonów (typu `size_t`), którą może ciągnąć. Obiekt klasy `Locomotive` może być pusty, czyli nie reprezentować żadnej lokomotywy. Pusty obiekt ma puste oznaczenie i zerowy uciąg.

Klasa `Locomotive` powinna udostępniać:
- jawne tworzenie obiektu z dwoma parametrami (kolejno oznaczeniem i uciągiem); oznaczenie może być podane jako literał napisowy albo obiekt typu `std::string`, a lokomotywa przechowuje jego kopię; w przypadku podania pustego oznaczenia lokomotywa powinna otrzymać oznaczenie ` "?"`;
- tworzenie pustego obiektu bez podania parametrów;
- tworzenie obiektu przez przenoszenie oraz przypisanie przenoszące; obiekt, z którego przeniesiono lokomotywę, staje się pusty; lokomotywa reprezentowana dotąd przez obiekt, do którego przypisujemy, przestaje istnieć;
- brak możliwości kopiowania – zarówno tworzenia obiektu przez kopiowanie, jak i przypisania kopiującego;
- metody `designation` i `max_wagons` dające odpowiednio oznaczenie i uciąg lokomotywy;
- jawną konwersję na typ `bool`, informującą, czy obiekt nie jest pusty;
- wypisywanie na strumień informacji o lokomotywie w postaci `oznaczenie (uciąg: liczba)` albo `brak lokomotywy`, zgodnie z przykładem.

Przeniesienie lokomotywy do samej siebie nie powinno zmieniać jej stanu.

### Klasa Train
Skład tworzą lokomotywa oraz ciąg doczepionych do niej wagonów. Pojemność składu jest równa uciągowi jego lokomotywy. Skład bez lokomotywy (czyli z pustą lokomotywą) ma zerową pojemność. Do składu nie można doczepić pustego wagonu ani wagonu ponad pojemność składu.

Klasa `Train` powinna udostępniać:
- tworzenie pustego składu (bez lokomotywy i bez wagonów) bez podania parametrów;
- jawne tworzenie składu z lokomotywą, która jest do składu przenoszona, oraz opcjonalną listą wagonów podaną w nawiasach klamrowych; kopie wagonów z listy są doczepiane w kolejności ich podania, dopóki pozwala na to pojemność składu; wagony, które się nie mieszczą, są pomijane – konstruktor nie buduje ich kopii; puste wagony z listy są również pomijane i nie zajmują miejsca w składzie;
- tworzenie obiektu przez przenoszenie oraz przypisanie przenoszące; skład, z którego przeniesiono zawartość, nie ma lokomotywy ani wagonów;
- brak możliwości kopiowania składów;
- doczepienie na końcu składu wagonu za pomocą operatora `+=`; jeśli argument jest l-wartością, to doczepiana jest jego kopia (budowany jest nowy wagon); jeśli argument jest r-wartością, to doczepiany jest ten sam wagon (przenoszony); jeśli wagonu nie da się doczepić, to nic się nie dzieje, w szczególności żaden wagon nie jest budowany ani przenoszony;
- dostęp tylko do odczytu do wagonu na podanej pozycji za pomocą operatora `[]`, przy czym pozycje są numerowane od 0; wolno go używać tylko dla pozycji mniejszych niż liczba wagonów w składzie;
- metody `size`, `capacity` i `seats` dające odpowiednio liczbę wagonów, pojemność składu i łączną liczbę miejsc we wszystkich wagonach;
- metodę `locomotive` dającą dostęp tylko do odczytu do lokomotywy;
- jawną konwersję na typ `bool`, informującą, czy skład ma lokomotywę;
- wypisywanie na strumień informacji o składzie: najpierw w jednym wierszu napis `Skład:` i lokomotywa, a potem w osobnych wierszach kolejne wagony, każdy poprzedzony znakiem tabulacji, zgodnie z przykładem.

### Klasa Depot i zajezdnia główna
Zajezdnia przechowuje lokomotywy i wagony w kolejności ich przybycia. Nowo przybyłe lokomotywy i wagony trafiają zawsze na koniec. Puste lokomotywy i puste wagony nie są do zajezdni przyjmowane.

Klasa `Depot` powinna udostępniać:
- tworzenie pustej zajezdni bez podania parametrów;
- brak możliwości kopiowania zajezdni;
- przyjęcie do zajezdni za pomocą operatora `+=` lokomotywy albo wagonu, które są do zajezdni przenoszone; zajezdnia przyjmuje istniejący tabor, więc przyjęcie kopii wagonu (czyli zbudowanie go w zajezdni) nie powinno być możliwe;
- wydanie z zajezdni pierwszej lokomotywy (metoda `release_locomotive`); jeśli w zajezdni nie ma lokomotyw, wynikiem jest pusty obiekt `Locomotive`;
- wydanie z zajezdni pierwszego wagonu podanej serii (metoda `release_wagon`); pozostałe wagony zachowują swoją kolejność; jeśli w zajezdni nie ma wagonu tej serii, wynikiem jest pusty obiekt `Wagon`; wydawane lokomotywy i wagony są z zajezdni przenoszone, a nie kopiowane;
- metodę `locomotives` dającą liczbę lokomotyw w zajezdni;
- metodę `wagons` dającą liczbę wagonów w zajezdni, a w wersji z parametrem będącym serią – liczbę wagonów tej serii w zajezdni.

Oprócz tego powinna być dostępna globalna funkcja `main_depot` dająca referencję do zajezdni głównej. Zajezdnia główna powinna być tworzona przy pierwszym wywołaniu tej funkcji, a nie wcześniej. Na początku stoją w niej lokomotywy `"EU07-001"` (uciąg 8) i `"EP09-020"` (uciąg 12) oraz osiem wagonów serii standardowych, budowanych w kolejności: jeden wagon pierwszej klasy, cztery wagony drugiej klasy, dwa wagony sypialne i jeden wagon restauracyjny.

### Klasa Dispatcher
Dyżurny ruchu obsługuje jedną zajezdnię, ale jej nie przechowuje – wszystkie jego operacje działają na tej zajezdni. Klasa `Dispatcher` powinna udostępniać:
- jawne tworzenie dyżurnego obsługującego podaną zajezdnię; w przypadku niepodania parametru dyżurny obsługuje zajezdnię główną; nie powinno być możliwości utworzenia dyżurnego obsługującego obiekt tymczasowy;
- tworzenie obiektu przez kopiowanie – kopia obsługuje tę samą zajezdnię; przypisanie jednego dyżurnego do drugiego nie powinno być możliwe;
- metodę `yard` dającą dostęp tylko do odczytu do obsługiwanej zajezdni;
- metodę `assemble` zestawiającą skład; parametrami są seria wagonów i żądana liczba wagonów; dyżurny zabiera z zajezdni pierwszą lokomotywę, a następnie przenosi do składu wagony podanej serii w kolejności ich przybycia do zajezdni, aż skład osiągnie żądaną liczbę wagonów, zapełni się albo zabraknie wagonów tej serii; jeśli w zajezdni nie ma żadnej lokomotywy, to wynikiem jest pusty skład, a zajezdnia się nie zmienia.

Zestawionych składów nie odstawia się z powrotem do zajezdni – gdy skład przestaje istnieć, przestają istnieć także jego lokomotywa i wagony.

## Wymagania formalne
Oczekiwane rozwiązanie powinno korzystać z kontenerów i metod udostępnianych przez standardową bibliotekę C++. Należy przy tym pamiętać, że kopiowanie wagonów ma w tym zadaniu widoczne skutki – buduje nowe wagony. Kontener nie może więc kopiować przechowywanych wagonów, gdy wstawiamy do niego kolejne elementy. Uwaga: `std::vector`, powiększając swój bufor, przenosi elementy tylko wtedy, gdy ich konstruktor przenoszący jest oznaczony jako `noexcept`, a w przeciwnym przypadku, o ile da się je kopiować, kopiuje je. Szczegóły poznamy przy omawianiu wyjątków. W tym zadaniu nie wymagamy oznaczania metod jako `noexcept`. Lepiej więc wybrać kontener, który przy wstawianiu na końcu nie przemieszcza elementów już w nim przechowywanych.

W tym zadaniu nie oceniamy efektywności operacji na zajezdni, takich jak wyszukiwanie wagonów danej serii. Ważniejsze są poprawność i czytelność rozwiązania.

Należy ukryć przed światem zewnętrznym wszystkie zmienne globalne i funkcje pomocnicze nienależące do wyspecyfikowanego interfejsu modułu, na przykład w przestrzeni nazw `trains_details`.

Rozwiązanie powinno zawierać jedynie plik nagłówkowy `trains.h`. Plik ten należy umieścić w Moodle. Rozwiązanie będzie kompilowane na maszynie students poleceniem:
```bash
g++ -Wall -Wextra -O2 -std=c++23 *.cpp
```

## Ocenianie rozwiązania

### Ocena automatyczna
Za testy automatyczne zostanie przyznana ocena z przedziału od 0 do 6 punktów. Za błędną nazwę pliku lub umieszczenie w Moodle zbędnych plików zostanie odjęty 1 punkt. Za ostrzeżenia wypisywane przez kompilator zostanie odjęty 1 punkt. Rozwiązanie będzie sprawdzane za pomocą programu valgrind. Nie ma punktów ułamkowych.

### Ocena jakości kodu
Ocena jakości kodu jest z przedziału od 0 do 4 punktów. Nie ma punktów ułamkowych. Odejmujemy punkty za:
- brzydkie formatowanie kodu (niepoprawne wstawianie spacji, wcięć, odstępów, brak komentarzy, magiczne stałe itd.);
- nieprawidłowe, niedostateczne używanie `const`, `constexpr`, `constinit` lub `inline`, o ile testy tego nie wykryły;
- zły dobór typu lub kontenera, brak nazw typów, niewiele mówiące nazwy typów i zmiennych;
- rozwlekłą lub nieelegancką strukturę programu, rozpatrywanie zbyt wielu warunków brzegowych, powtarzanie kodu;
- korzystanie z wejścia-wyjścia dostarczanego przez bibliotekę C zamiast ze strumieni;
- nieuzasadnione przekazywanie funkcjom przez wartość dużych obiektów i niepotrzebne kopiowanie obiektów;
- deklarowanie składowych lub metod jako `public`, gdy wystarczyłoby `private` lub `protected`, nadużywanie relacji `friend`;
- niezgodność publicznego interfejsu klas z treścią zadania;
- brak użycia tam, gdzie jest to wymagane, operatora `<=>`, definiowanie zbyt wielu operatorów, zbyt wielu lub zbyt małej liczby wersji operatorów;
- brak użycia listy inicjującej w konstruktorze;
- wprowadzanie sztucznych ograniczeń na rozmiar danych;
- nieusuwanie lub nieefektywne usuwanie niepotrzebnych już danych;
- brak header guard;
- nieukrycie przed światem zewnętrznym wszystkich zmiennych globalnych i funkcji pomocniczych nienależących do wyspecyfikowanego interfejsu modułu;
- użycie `typedef` zamiast `using`;
- inne znalezione i niewymienione w powyższych kryteriach błędy i niezgodności z treścią zadania lub odpowiedziami udzielonymi na forum, a niewykryte przez testy automatyczne;
- niezastosowanie się do uwag udzielonych w poprzednich zadaniach.

Nie wymagamy jeszcze prawidłowego oznaczania metod niezgłaszających wyjątków.

## Przykłady użycia
Przykłady użycia modułu `trains` znajdują się w pliku `trains_example.cpp`. Przykładowe dane wyjściowe programu `trains_example` znajdują się w pliku `trains_example.out`. Przykłady te są integralną częścią specyfikacji zadania.

Kompilowanie przykładu:
```bash
g++ -Wall -Wextra -O2 -std=c++23 trains_example.cpp -o trains_example
```