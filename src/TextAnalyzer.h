#pragma once

#include <QString>
#include <functional>
#include "OllamaClient.h"

/**
 * @brief Klasa realizujaca analize tekstu przy uzyciu modelu jezykowego.
 *
 * Odpowiada za przygotowanie zapytania do modelu oraz walidacje
 * tekstu wprowadzonego przez uzytkownika przed wyslaniem zapytania.
 */
class TextAnalyzer {
public:
    /**
     * @brief Konstruktor klasy TextAnalyzer.
     * @param client Wskaznik na obiekt OllamaClient do komunikacji z modelem.
     */
    explicit TextAnalyzer(OllamaClient* client);

    /**
     * @brief Wysyla tekst do analizy i zwraca wazne informacje.
     *
     * Metoda jest nieblokujaca - wynik pojawia sie asynchronicznie
     * przez wywolanie jednego z callbackow.
     *
     * @param tekst     Tekst wprowadzony przez uzytkownika do analizy.
     * @param model     Nazwa modelu Ollama.
     * @param onSuccess Funkcja wywolywana z wynikiem analizy.
     * @param onError   Funkcja wywolywana z komunikatem bledu.
     */
    void analizuj(const QString& tekst,
                  const QString& model,
                  std::function<void(const QString&)> onSuccess,
                  std::function<void(const QString&)> onError);

    /**
     * @brief Sprawdza czy tekst nadaje sie do analizy.
     * @param tekst Tekst do sprawdzenia.
     * @return Pusty QString jesli tekst jest poprawny,
     *         lub komunikat bledu jesli nie.
     */
    QString sprawdzTekst(const QString& tekst) const;

private:
    OllamaClient* m_client; ///< Klient do komunikacji z Ollama.

    /**
     * @brief Buduje prompt systemowy dla modelu.
     * @param tekst Tekst uzytkownika do analizy.
     * @return Gotowy prompt do wyslania do modelu.
     */
    QString zbudujPrompt(const QString& tekst) const;
};
