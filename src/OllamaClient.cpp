#include "OllamaClient.h"

#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QUrl>

/**
 * @brief Konstruktor - tworzy menedzera polaczen sieciowych.
 */
OllamaClient::OllamaClient(QObject* parent)
    : QObject(parent)
    , m_manager(new QNetworkAccessManager(this))
{}

void OllamaClient::sendRequest(const QString& prompt,
                               const QString& model,
                               std::function<void(const QString&)> onSuccess,
                               std::function<void(const QString&)> onError)
{
    // Budowanie zapytania JSON zgodnie z API Ollama
    QJsonObject json;
    json["model"]  = model;
    json["prompt"] = prompt;
    json["stream"] = false;

    QNetworkRequest request(QUrl("http://localhost:11434/api/generate"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QByteArray dane = QJsonDocument(json).toJson(QJsonDocument::Compact);
    QNetworkReply* reply = m_manager->post(request, dane);

    // Timeout - jesli model nie odpowie w 90 sekund, przerywamy
    QTimer* timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->start(300000);

    connect(timer, &QTimer::timeout, this, [reply, onError, timer]() {
        timer->deleteLater();
        if (reply->isRunning()) {
            reply->abort();
            onError("Przekroczono czas oczekiwania na odpowiedz modelu (90s).");
        }
    });

    connect(reply, &QNetworkReply::finished, this, [reply, onSuccess, onError, timer]() {
        timer->stop();
        timer->deleteLater();

        // Sprawdzamy czy wystapil blad sieciowy
        if (reply->error() != QNetworkReply::NoError) {
            if (reply->error() == QNetworkReply::OperationCanceledError) {
                onError("Przekroczono czas oczekiwania na odpowiedz modelu (90s).");
            } else {
                onError("Blad polaczenia z Ollama: " + reply->errorString() +
                        "\nSprawdz czy Ollama jest uruchomiona.");
            }
            reply->deleteLater();
            return;
        }

        // Parsujemy odpowiedz JSON
        QByteArray odpowiedz = reply->readAll();
        reply->deleteLater();

        QJsonParseError blad;
        QJsonDocument doc = QJsonDocument::fromJson(odpowiedz, &blad);

        if (blad.error != QJsonParseError::NoError) {
            onError("Blad parsowania odpowiedzi serwera.");
            return;
        }

        QString tekst = doc.object().value("response").toString().trimmed();

        if (tekst.isEmpty()) {
            onError("Model zwrocil pusta odpowiedz. Sprobuj ponownie.");
            return;
        }

        onSuccess(tekst);
    });
}
