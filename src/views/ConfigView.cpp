#include "ConfigView.h"
#include <QButtonGroup>
#include <QComboBox>
#include <QEvent>
#include <QFileDialog>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

QStringList ConfigView::palette()
{
    return {"#FFFFFF", "#FDE2E4", "#FFE5B4", "#FFF6B7", "#DFF5D8",
            "#D4F1F4", "#DDE6FF", "#E8DAFF", "#E5E5E5",
            "#FFF0F5", "#FFD6E0", "#FFC8A2", "#FFE0B2", "#FFF9C4",
            "#E6F4D7", "#C8E6C9", "#B2DFDB", "#B3E5FC", "#D7E3FC",
            "#C5CAE9", "#D1C4E9", "#E1BEE7", "#F3E5F5", "#F5F5F5",
            "#ECEFF1", "#D7CCC8", "#CFD8DC"};
}

ConfigView::ConfigView(QWidget *parent) : QWidget(parent)
{
    setObjectName("page");
    auto *root = new QVBoxLayout(this);
    m_heading = new QLabel;
    root->addWidget(m_heading);

    auto *form = new QFormLayout;

    m_language = new QComboBox;
    m_language->addItem(tr("Français"), QStringLiteral("fr"));
    m_language->addItem(tr("Anglais"), QStringLiteral("en"));
    m_languageLabel = new QLabel;
    form->addRow(m_languageLabel, m_language);

    m_csvEdit = new QLineEdit;
    m_csvButton = new QPushButton;
    auto *csvRow = new QHBoxLayout;
    csvRow->addWidget(m_csvEdit);
    csvRow->addWidget(m_csvButton);
    m_csvLabel = new QLabel;
    form->addRow(m_csvLabel, csvRow);

    m_reasonsEdit = new QLineEdit;
    m_reasonsButton = new QPushButton;
    auto *rRow = new QHBoxLayout;
    rRow->addWidget(m_reasonsEdit);
    rRow->addWidget(m_reasonsButton);
    m_reasonsLabel = new QLabel;
    form->addRow(m_reasonsLabel, rRow);

    m_titleEdit = new QLineEdit(tr("Saisie des commandes"));
    m_titleLabel = new QLabel;
    form->addRow(m_titleLabel, m_titleEdit);

    m_colors = new QButtonGroup(this);
    auto *colorGrid = new QGridLayout;
    colorGrid->setSpacing(6);
    const QStringList pal = palette();
    const QStringList colorNames = {
        tr("Blanc"), tr("Rose clair"), tr("Pêche"), tr("Jaune pâle"), tr("Vert clair"),
        tr("Turquoise clair"), tr("Bleu clair"), tr("Lavande"), tr("Gris clair"),
        tr("Rose très pâle"), tr("Rose"), tr("Saumon clair"), tr("Orange clair"),
        tr("Crème"), tr("Vert menthe"), tr("Vert pastel"), tr("Vert d’eau"),
        tr("Bleu ciel"), tr("Bleu pervenche"), tr("Indigo clair"), tr("Violet clair"),
        tr("Mauve clair"), tr("Lilas"), tr("Gris très clair"), tr("Gris bleuté"),
        tr("Taupe clair"), tr("Gris bleuté clair")
    };
    for (int i = 0; i < pal.size(); ++i) {
        auto *b = new QPushButton;
        b->setCheckable(true);
        b->setFixedSize(32, 32);
        b->setProperty("color", pal[i]);
        b->setToolTip(colorNames[i]);
        b->setStyleSheet(QString("QPushButton{background:%1;border:1px solid #888;border-radius:4px;}"
                                 "QPushButton:checked{border:3px solid #2b6cb0;}").arg(pal[i]));
        m_colors->addButton(b, i);
        colorGrid->addWidget(b, i / 9, i % 9);
        if (i == 0) b->setChecked(true);
    }
    auto *colorWidget = new QWidget;
    colorWidget->setLayout(colorGrid);
    m_colorLabel = new QLabel;
    form->addRow(m_colorLabel, colorWidget);

    root->addLayout(form);
    root->addStretch();

    m_startButton = new QPushButton;
    m_startButton->setDefault(true);
    root->addWidget(m_startButton, 0, Qt::AlignRight);

    connect(m_csvButton, &QPushButton::clicked, this, &ConfigView::browseCsv);
    connect(m_reasonsButton, &QPushButton::clicked, this, &ConfigView::browseReasons);
    connect(m_startButton, &QPushButton::clicked, this, &ConfigView::submit);
    connect(m_language, &QComboBox::currentIndexChanged, this, [this](int index) {
        emit languageChanged(m_language->itemData(index).toString());
    });
    retranslateUi();
}

void ConfigView::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) retranslateUi();
}

void ConfigView::retranslateUi()
{
    m_heading->setText(tr("<h2>Configuration</h2>"));
    m_languageLabel->setText(tr("Langue :"));
    m_language->setItemText(0, tr("Français"));
    m_language->setItemText(1, tr("Anglais"));
    m_csvButton->setText(tr("Parcourir…"));
    m_csvLabel->setText(tr("Fichier CSV de sortie :"));
    m_reasonsButton->setText(tr("Parcourir…"));
    m_reasonsLabel->setText(tr("Fichier des motifs (.txt) :"));
    m_titleLabel->setText(tr("Titre de la fenêtre :"));
    m_colorLabel->setText(tr("Couleur de fond :"));
    m_startButton->setText(tr("Démarrer"));

    const QStringList colorNames = {
        tr("Blanc"), tr("Rose clair"), tr("Pêche"), tr("Jaune pâle"), tr("Vert clair"),
        tr("Turquoise clair"), tr("Bleu clair"), tr("Lavande"), tr("Gris clair"),
        tr("Rose très pâle"), tr("Rose"), tr("Saumon clair"), tr("Orange clair"),
        tr("Crème"), tr("Vert menthe"), tr("Vert pastel"), tr("Vert d’eau"),
        tr("Bleu ciel"), tr("Bleu pervenche"), tr("Indigo clair"), tr("Violet clair"),
        tr("Mauve clair"), tr("Lilas"), tr("Gris très clair"), tr("Gris bleuté"),
        tr("Taupe clair"), tr("Gris bleuté clair")
    };
    for (int i = 0; i < colorNames.size(); ++i)
        m_colors->button(i)->setToolTip(colorNames[i]);

    if (m_titleEdit->text() == QStringLiteral("Saisie des commandes") ||
        m_titleEdit->text() == QStringLiteral("Order entry"))
        m_titleEdit->setText(tr("Saisie des commandes"));
}

void ConfigView::browseCsv()
{
    // Dialogue "enregistrer" : créer un nouveau fichier ou reprendre un existant
    const QString p = QFileDialog::getSaveFileName(this, tr("Fichier CSV"), m_csvEdit->text(),
                                                   tr("CSV (*.csv)"), nullptr,
                                                   QFileDialog::DontConfirmOverwrite);
    if (!p.isEmpty()) m_csvEdit->setText(p.endsWith(".csv", Qt::CaseInsensitive) ? p : p + ".csv");
}

void ConfigView::browseReasons()
{
    const QString p = QFileDialog::getOpenFileName(this, tr("Fichier des motifs"),
                                                   m_reasonsEdit->text(), tr("Texte (*.txt)"));
    if (!p.isEmpty()) m_reasonsEdit->setText(p);
}

void ConfigView::submit()
{
    if (m_csvEdit->text().isEmpty() || m_reasonsEdit->text().isEmpty()) {
        QMessageBox::warning(this, tr("Configuration"),
                             tr("Veuillez choisir le fichier CSV et le fichier des motifs."));
        return;
    }
    const QString color = m_colors->checkedButton()->property("color").toString();
    const QString title = m_titleEdit->text().trimmed();
    emit configured(m_csvEdit->text(), m_reasonsEdit->text(),
                    title.isEmpty() ? tr("Saisie des commandes") : title, color);
}
