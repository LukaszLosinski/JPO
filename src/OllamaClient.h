#pragma once

#include <QString>
#include <QObject>
#include <QNetworkAccessManager>
#include <functional>

/**
 * @brief Klasa odpowiedzialna za komunikacje z serwerem Ollama przez REST API.
 *
 * Wysyla zapytania HTTP do lokalnie dzialajacego modelu jezykowego
 * i odbiera odpowiedzi w formacie JSON.
 */
class OllamaClient : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Konstruktor klasy OllamaClient.
     * @param parent Obiekt nadrzedny Qt.
     */
    explicit OllamaClient(QObject* parent = nullptr);

    /**
     * @brief Wysyla zapytanie do modelu jezykowego.
     * @param prompt   Tresc zapytania do modelu.
     * @param model    Nazwa modelu Ollama, np. "bielik".
     * @param onSuccess Funkcja wywolywana gdy model odpowie poprawnie.
     * @param onError   Funkcja wywolywana gdy wystapi blad.
     */
    void sendRequest(const QString& prompt,
                     const QString& model,
                     std::function<void(const QString&)> onSuccess,
                     std::function<void(const QString&)> onError);

private:
    QNetworkAccessManager* m_manager; ///< Obiekt do obslugi polaczen sieciowych.
};
