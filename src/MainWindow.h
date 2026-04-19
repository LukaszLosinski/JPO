#pragma once

#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QProgressBar>

#include "OllamaClient.h"
#include "TextAnalyzer.h"

/**
 * @brief Glowne okno aplikacji.
 *
 * Zawiera pole do wpisania tekstu, pole z wynikiem analizy
 * oraz przycisk uruchamiajacy analize. Komunikuje sie z modelem
 * asynchronicznie - okno nie zamarza podczas oczekiwania.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Konstruktor glownego okna.
     * @param parent Obiekt nadrzedny Qt.
     */
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    /** @brief Uruchamia analize po kliknieciu przycisku. */
    void onAnalizujKliknieto();

    /** @brief Czysci pola tekstowe. */
    void onWyczyscKliknieto();

private:
    /**
     * @brief Tworzy i rozmieszcza elementy interfejsu.
     */
    void ustawUI();

    /**
     * @brief Wlacza lub wylacza stan ladowania (blokuje przycisk, pokazuje pasek).
     * @param ladowanie true = trwa analiza, false = analiza zakonczona.
     */
    void ustawLadowanie(bool ladowanie);

    // Obiekty logiki
    OllamaClient* m_client;   ///< Klient komunikacji z Ollama.
    TextAnalyzer* m_analyzer; ///< Analizator tekstu.

    // Elementy interfejsu
    QTextEdit*   m_wejscie;     ///< Pole do wpisania tekstu przez uzytkownika.
    QTextEdit*   m_wynik;       ///< Pole z wynikiem analizy.
    QLineEdit*   m_model;       ///< Pole z nazwa modelu Ollama.
    QPushButton* m_btnAnalizuj; ///< Przycisk uruchamiajacy analize.
    QPushButton* m_btnWyczysc;  ///< Przycisk czyszczacy pola.
    QLabel*      m_status;      ///< Etykieta z komunikatem bledu lub sukcesu.
    QProgressBar* m_pasek;      ///< Pasek postepu podczas analizy.
    QLabel*      m_licznik;     ///< Licznik znakow wpisanego tekstu.
};
