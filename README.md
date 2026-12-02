# System Zarządzania Uczniami w C++

Projekt w języku C++ realizujący strukturę klas do zarządzania danymi uczniów, grup/klas oraz całej szkoły. Program wczytuje dane z pliku tekstowego, sortuje je według zdefiniowanych kryteriów i zapisuje wyniki.

## Funkcjonalności

- **Struktura klasowa:**
  - `Uczen`: Przechowuje imię, nazwisko, klasę oraz numer ucznia. Zawiera metody do wczytywania, wypisywania i zapisywania danych.
  - `Grupa`: Zarządza wektorem uczniów należących do jednej klasy, umożliwia ich sortowanie alfabetycznie według nazwisk.
  - `Szkola`: Zarządza całą kolekcją grup, odpowiada za wczytywanie danych z pliku, sortowanie klas według nazwy oraz zapis posortowanych wyników.
- **Automatyczne sortowanie:**
  - Klasy (grupy) są sortowane rosnąco według ich nazw.
  - Uczniowie wewnątrz każdej klasy są sortowani alfabetycznie według nazwisk.
- **Obsługa plików:** Wczytywanie surowych danych z pliku wejściowego oraz zapis uporządkowanej struktury do pliku wynikowego.

## Struktura danych (`dane.txt`)

Plik wejściowy powinien zawierać dane w następującym formacie (każdy wiersz to jeden uczeń):

```text
imie nazwisko klasa nr
