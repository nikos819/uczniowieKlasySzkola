#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

// 1. Klasa reprezentuj¹ca pojedynczego ucznia
class Uczen {
public:
    string imie;
    string nazwisko;
    string klasa;
    int nr;

    void wypisz() const {
        cout << "  Nr " << nr << ": " << imie << " " << nazwisko << "\n";
    }

    void wczytaj(istream& in) {
        in >> imie >> nazwisko >> klasa >> nr;
    }

    void zapisz(ostream& out) const {
        out << imie << " " << nazwisko << " " << klasa << " " << nr << "\n";
    }
};

// 2. Klasa reprezentuj¹ca grupê uczniów (np. konkretn¹ klasê w szkole)
class Grupa {
public:
    string nazwaKlasy;
    vector<Uczen> uczniowie;

    void wypisz() const {
        cout << "Klasa: " << nazwaKlasy << "\n";
        for (const auto& u : uczniowie) {
            u.wypisz();
        }
    }

    void wczytaj(istream& in) {
        int n;
        if (in >> nazwaKlasy >> n) {
            uczniowie.resize(n);
            for (int i = 0; i < n; ++i) {
                uczniowie[i].wczytaj(in);
            }
        }
    }

    // Zapisuje grupê w formacie z licznikiem uczniów (opcjonalnie) lub liniowo
    void zapisz(ostream& out) const {
        for (const auto& u : uczniowie) {
            u.zapisz(out);
        }
    }

    // Metoda pomocnicza do sortowania uczniów w grupie wed³ug nazwisk
    void sortujUczniow() {
        sort(uczniowie.begin(), uczniowie.end(), [](const Uczen& a, const Uczen& b) {
            return a.nazwisko < b.nazwisko;
        });
    }
};

// 3. Klasa reprezentuj¹ca ca³¹ szko³ê
class Szkola {
private:
    vector<Grupa> grupy;

public:
    // Wczytaj dane uczniów z pliku i od razu podziel na odpowiednie klasy
    void wczytajZPliku(const string& nazwaPliku) {
        ifstream plik(nazwaPliku);
        if (!plik.is_open()) {
            cerr << "Nie udalo sie otworzyc pliku: " << nazwaPliku << "\n";
            return;
        }

        Uczen temp;
        while (plik >> temp.imie >> temp.nazwisko >> temp.klasa >> temp.nr) {
            auto it = find_if(grupy.begin(), grupy.end(), [&](const Grupa& g) {
                return g.nazwaKlasy == temp.klasa;
            });

            if (it != grupy.end()) {
                it->uczniowie.push_back(temp);
            } else {
                Grupa nowaGrupa;
                nowaGrupa.nazwaKlasy = temp.klasa;
                nowaGrupa.uczniowie.push_back(temp);
                grupy.push_back(nowaGrupa);
            }
        }
        plik.close();
    }

    // Zapisz posortowane dane do pliku
    void zapiszDoPliku(const string& nazwaPliku) const {
        ofstream plik(nazwaPliku);
        if (!plik.is_open()) {
            cerr << "Nie udalo sie utworzyc pliku do zapisu: " << nazwaPliku << "\n";
            return;
        }

        for (const auto& grupa : grupy) {
            grupa.zapisz(plik);
        }
        plik.close();
        cout << "Zapisano posortowane dane do pliku: " << nazwaPliku << "\n";
    }

    // Posegreguj klasy (wed³ug nazwy/numeru) oraz uczniów (wed³ug nazwisk)
    void posortujDane() {
        // Sortowanie klas wed³ug nazwy (np. "3aLO" przed "4aLO")
        sort(grupy.begin(), grupy.end(), [](const Grupa& a, const Grupa& b) {
            return a.nazwaKlasy < b.nazwaKlasy;
        });

        // Sortowanie uczniów w ka¿dej klasie wed³ug nazwisk alfabetycznie
        for (auto& grupa : grupy) {
            grupa.sortujUczniow();
        }
    }

    // Wypisz wszystkie dane
    void wypiszWszystko() const {
        cout << "=== LISTA UCZNIOW W SZKOLE ===\n";
        for (const auto& grupa : grupy) {
            grupa.wypisz();
            cout << "\n";
        }
    }
};

int main() {
    Szkola mojaSzkola;
    mojaSzkola.wczytajZPliku("dane.txt");
    mojaSzkola.posortujDane();
    mojaSzkola.wypiszWszystko();

    // Zapisanie posortowanych danych do pliku wynikowego
    mojaSzkola.zapiszDoPliku("wynik.txt");

    return 0;
}
