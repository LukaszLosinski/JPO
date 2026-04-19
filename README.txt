================================================================
ANALIZATOR TEKSTU - Projekt JPO 2025/2026
================================================================

OPIS
----
Program analizuje tekst wprowadzony przez uzytkownika
i wskazuje najwazniejsze informacje w nim zawarte.
Korzysta z lokalnego modelu jezykowego Bielik przez Ollama.

================================================================
WYMAGANIA
================================================================

1. Qt 6.5 lub nowszy
   https://www.qt.io/download-open-source

2. CMake 3.16 lub nowszy (dolaczony do Qt Installer)

3. Ollama
   https://ollama.com/download

4. Model Bielik - zainstaluj przez wiersz polecen:
   ollama pull SpeakLeash/bielik-11b-v2.3-instruct:Q8_0

================================================================
URUCHOMIENIE
================================================================

1. Ollama uruchamia sie automatycznie przy starcie Windows.
   Jesli nie - wpisz w cmd: ollama serve

2. Otworz Qt Creator i wybierz:
   File -> Open File or Project -> CMakeLists.txt

3. Wybierz kit: Desktop Qt 6.x MinGW 64-bit

4. Zbuduj projekt: Ctrl+B

5. Uruchom: Ctrl+R

================================================================
UZYCIE
================================================================

1. W polu "Model Ollama" wpisz nazwe modelu.
   Sprawdz dostepne modele komenda: ollama list

2. W lewym polu wpisz lub wklej tekst do analizy.

3. Kliknij przycisk "Analizuj".

4. Poczekaj na wynik (moze to zajac maksymalnie 5 minut).

5. Wynik pojawi sie w prawym polu.

================================================================
URUCHOMIENIE TESTOW
================================================================

Po zbudowaniu projektu w Qt Creator:
- Lewy panel -> zakladka "Tests" -> Run All

Lub z wiersza polecen (w folderze build):
  ctest --output-on-failure

Lub recznie:
  .\testy.exe

================================================================
GENEROWANIE DOKUMENTACJI
================================================================

1. Zainstaluj Doxygen: https://www.doxygen.nl/download.html

2. W Qt Creator: Build -> wybierz target "doc"

3. Dokumentacja pojawi sie w: build/docs/html/index.html

================================================================
STRUKTURA PROJEKTU
================================================================

src/
  main.cpp          - punkt wejsciowy programu
  OllamaClient.h/cpp - komunikacja z serwerem Ollama
  TextAnalyzer.h/cpp - logika analizy tekstu
  MainWindow.h/cpp   - interfejs graficzny
tests/
  testy.cpp          - testy jednostkowe
docs/
  Doxyfile.in        - konfiguracja dokumentacji
CMakeLists.txt       - skrypt budowania
README.txt           - ten plik
requirements.txt     - lista wymagan
