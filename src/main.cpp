/**
 * @file main.cpp
 * @brief Punkt wejsciowy aplikacji Analizator Tekstu.
 *
 * Aplikacja analizuje tekst wprowadzony przez uzytkownika
 * i wskazuje najwazniejsze informacje przy uzyciu lokalnego
 * modelu jezykowego Bielik dzialajacego przez serwer Ollama.
 *
 * Wymagania:
 * - Zainstalowany program Ollama (https://ollama.com)
 * - Pobrany model: ollama pull SpeakLeash/bielik-11b-v2.3-instruct:Q8_0
 */

#include <QApplication>
#include "MainWindow.h"

/**
 * @brief Glowna funkcja programu.
 * @param argc Liczba argumentow wiersza polecen.
 * @param argv Tablica argumentow wiersza polecen.
 * @return Kod wyjscia aplikacji.
 */
int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Analizator Tekstu");

    MainWindow okno;
    okno.show();

    return app.exec();
}
