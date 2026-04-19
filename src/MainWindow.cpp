#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSplitter>
#include <QStatusBar>
#include <QScrollBar>

/**
 * @brief Konstruktor - tworzy obiekty logiki i ustawia interfejs.
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Analizator Tekstu");
    setMinimumSize(800, 550);

    m_client   = new OllamaClient(this);
    m_analyzer = new TextAnalyzer(m_client);

    ustawUI();
}

void MainWindow::ustawUI()
{
    QWidget* centralny = new QWidget(this);
    setCentralWidget(centralny);

    QVBoxLayout* ukladGlowny = new QVBoxLayout(centralny);
    ukladGlowny->setContentsMargins(12, 12, 12, 12);
    ukladGlowny->setSpacing(10);

    // -- Naglowek --
    QLabel* naglowek = new QLabel("Analizator Tekstu – wskazywanie waznych informacji", centralny);
    QFont czcionka = naglowek->font();
    czcionka.setPointSize(14);
    czcionka.setBold(true);
    naglowek->setFont(czcionka);
    ukladGlowny->addWidget(naglowek);

    // -- Pole nazwy modelu --
    QHBoxLayout* ukladModelu = new QHBoxLayout();
    QLabel* labelModel = new QLabel("Model Ollama:", centralny);
    m_model = new QLineEdit(centralny);
    m_model->setText("SpeakLeash/bielik-11b-v2.3-instruct:Q8_0");
    m_model->setPlaceholderText("Wpisz nazwe modelu, np. bielik");
    ukladModelu->addWidget(labelModel);
    ukladModelu->addWidget(m_model);
    ukladGlowny->addLayout(ukladModelu);

    // -- Splitter: tekst wejsciowy | wynik --
    QSplitter* splitter = new QSplitter(Qt::Horizontal, centralny);

    // Lewa strona - tekst wejsciowy
    QWidget* lewy = new QWidget(splitter);
    QVBoxLayout* ukladLewy = new QVBoxLayout(lewy);
    ukladLewy->setContentsMargins(0, 0, 0, 0);
    ukladLewy->addWidget(new QLabel("Tekst do analizy:", lewy));
    m_wejscie = new QTextEdit(lewy);
    m_wejscie->setPlaceholderText("Wklej lub wpisz tutaj tekst, ktory chcesz przeanalizowac...");
    ukladLewy->addWidget(m_wejscie);
    m_licznik = new QLabel("Znakow: 0 / 5000", lewy);
    ukladLewy->addWidget(m_licznik);
    splitter->addWidget(lewy);

    // Prawa strona - wynik
    QWidget* prawy = new QWidget(splitter);
    QVBoxLayout* ukladPrawy = new QVBoxLayout(prawy);
    ukladPrawy->setContentsMargins(0, 0, 0, 0);
    ukladPrawy->addWidget(new QLabel("Wynik analizy:", prawy));
    m_wynik = new QTextEdit(prawy);
    m_wynik->setReadOnly(true);
    m_wynik->setPlaceholderText("Tutaj pojawi sie wynik analizy...");
    ukladPrawy->addWidget(m_wynik);
    splitter->addWidget(prawy);

    splitter->setSizes({400, 400});
    ukladGlowny->addWidget(splitter, 1);

    // -- Pasek postepu --
    m_pasek = new QProgressBar(centralny);
    m_pasek->setRange(0, 0);
    m_pasek->setVisible(false);
    m_pasek->setMaximumHeight(6);
    ukladGlowny->addWidget(m_pasek);

    // -- Przyciski i status --
    QHBoxLayout* ukladDol = new QHBoxLayout();
    m_btnAnalizuj = new QPushButton("Analizuj", centralny);
    m_btnAnalizuj->setMinimumHeight(34);
    m_btnWyczysc  = new QPushButton("Wyczysc", centralny);
    m_status = new QLabel("", centralny);
    ukladDol->addWidget(m_btnAnalizuj);
    ukladDol->addWidget(m_btnWyczysc);
    ukladDol->addStretch();
    ukladDol->addWidget(m_status);
    ukladGlowny->addLayout(ukladDol);

    // -- Polaczenia sygnalow --
    connect(m_btnAnalizuj, &QPushButton::clicked, this, &MainWindow::onAnalizujKliknieto);
    connect(m_btnWyczysc,  &QPushButton::clicked, this, &MainWindow::onWyczyscKliknieto);

    connect(m_wejscie, &QTextEdit::textChanged, this, [this]() {
        int ile = m_wejscie->toPlainText().length();
        m_licznik->setText(QString("Znakow: %1 / 5000").arg(ile));
    });
}

void MainWindow::onAnalizujKliknieto()
{
    m_status->clear();
    m_wynik->clear();
    ustawLadowanie(true);

    QString tekst = m_wejscie->toPlainText();
    QString model = m_model->text().trimmed();

    if (model.isEmpty()) {
        m_status->setText("Blad: wpisz nazwe modelu.");
        ustawLadowanie(false);
        return;
    }

    m_analyzer->analizuj(
        tekst,
        model,
        [this](const QString& wynik) {
            ustawLadowanie(false);
            m_wynik->setPlainText(wynik);
            m_status->setText("Analiza zakonczona pomyslnie.");
        },
        [this](const QString& blad) {
            ustawLadowanie(false);
            m_status->setText("Blad: " + blad);
        }
    );
}

void MainWindow::onWyczyscKliknieto()
{
    m_wejscie->clear();
    m_wynik->clear();
    m_status->clear();
}

void MainWindow::ustawLadowanie(bool ladowanie)
{
    m_btnAnalizuj->setEnabled(!ladowanie);
    m_btnAnalizuj->setText(ladowanie ? "Analizowanie..." : "Analizuj");
    m_pasek->setVisible(ladowanie);
}
