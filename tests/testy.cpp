#include <QtTest/QtTest>
#include "TextAnalyzer.h"
#include "OllamaClient.h"

/**
 * @brief Klasa zawierajaca testy jednostkowe aplikacji.
 *
 * Testuje walidacje tekstu w klasie TextAnalyzer
 * bez wysylania rzeczywistych zapytan do serwera Ollama.
 */
class Testy : public QObject {
    Q_OBJECT

private:
    OllamaClient* m_client;
    TextAnalyzer* m_analyzer;

private slots:

    /**
     * @brief Inicjalizacja przed kazdym testem.
     */
    void init() {
        m_client   = new OllamaClient();
        m_analyzer = new TextAnalyzer(m_client);
    }

    /**
     * @brief Sprzatanie po kazdym tescie.
     */
    void cleanup() {
        delete m_analyzer;
        delete m_client;
    }

    /**
     * @brief Sprawdza czy pusty tekst jest odrzucany.
     */
    void testPustyTekst() {
        QString blad = m_analyzer->sprawdzTekst("");
        QVERIFY(!blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy tekst ze spacji jest odrzucany.
     */
    void testTekstSameSpacie() {
        QString blad = m_analyzer->sprawdzTekst("     ");
        QVERIFY(!blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy zbyt krotki tekst jest odrzucany.
     */
    void testZaKrotki() {
        QString blad = m_analyzer->sprawdzTekst("Krotki");
        QVERIFY(!blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy tekst o minimalnej dlugosci jest akceptowany.
     */
    void testMinimalnyPoprawny() {
        // Dokladnie 20 znakow - powinno przejsc
        QString blad = m_analyzer->sprawdzTekst("12345678901234567890");
        QVERIFY(blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy normalny tekst jest akceptowany.
     */
    void testNormalnyTekst() {
        QString blad = m_analyzer->sprawdzTekst(
            "To jest przykladowy tekst do analizy, ktory ma wystarczajaca dlugosc.");
        QVERIFY(blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy zbyt dlugi tekst jest odrzucany.
     */
    void testZaDlugi() {
        QString dlugi(6000, 'a');
        QString blad = m_analyzer->sprawdzTekst(dlugi);
        QVERIFY(!blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy tekst o dlugosci granicznej (5000) jest akceptowany.
     */
    void testGraniczna5000() {
        QString tekst(5000, 'a');
        QString blad = m_analyzer->sprawdzTekst(tekst);
        QVERIFY(blad.isEmpty());
    }

    /**
     * @brief Sprawdza czy tekst o dlugosci 5001 jest odrzucany.
     */
    void testGraniczna5001() {
        QString tekst(5001, 'a');
        QString blad = m_analyzer->sprawdzTekst(tekst);
        QVERIFY(!blad.isEmpty());
    }
};

QTEST_MAIN(Testy)
#include "testy.moc"
