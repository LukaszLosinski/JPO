#include "TextAnalyzer.h"

/**
 * @brief Konstruktor - zapamietuje wskaznik na klienta Ollama.
 */
TextAnalyzer::TextAnalyzer(OllamaClient* client)
    : m_client(client)
{}

QString TextAnalyzer::zbudujPrompt(const QString& tekst) const
{
    return "Przeanalizuj ponizszy tekst i wskaż najwazniejsze informacje w nim zawarte. "
           "Wypisz je jako krotka lista punktow. Odpowiadaj po polsku.\n\n"
           "Tekst do analizy:\n" + tekst;
}

void TextAnalyzer::analizuj(const QString& tekst,
                             const QString& model,
                             std::function<void(const QString&)> onSuccess,
                             std::function<void(const QString&)> onError)
{
    // Najpierw sprawdzamy czy tekst jest poprawny
    QString blad = sprawdzTekst(tekst);
    if (!blad.isEmpty()) {
        onError(blad);
        return;
    }

    // Wysylamy zapytanie do modelu
    m_client->sendRequest(zbudujPrompt(tekst), model, onSuccess, onError);
}

QString TextAnalyzer::sprawdzTekst(const QString& tekst) const
{
    if (tekst.trimmed().isEmpty())
        return "Pole tekstowe jest puste. Wpisz tekst do analizy.";

    if (tekst.trimmed().length() < 20)
        return "Tekst jest zbyt krotki. Podaj co najmniej 20 znakow.";

    if (tekst.length() > 5000)
        return "Tekst jest zbyt dlugi. Maksymalna dlugosc to 5000 znakow.";

    return "";
}
