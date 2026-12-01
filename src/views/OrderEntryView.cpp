#include "OrderEntryView.h"
#include <QComboBox>
#include <QEvent>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

OrderEntryView::OrderEntryView(QWidget *parent) : QWidget(parent)
{
    setObjectName("page");
    auto *root = new QVBoxLayout(this);

    m_count = new QLabel;
    m_count->setStyleSheet("font-size:20px;font-weight:bold;");
    root->addWidget(m_count);

    auto *form = new QFormLayout;
    m_number = new QLineEdit;
    m_number->setPlaceholderText(tr("Numéro de commande puis Entrée"));
    m_number->setStyleSheet("font-size:18px;padding:6px;");
    m_numberLabel = new QLabel;
    form->addRow(m_numberLabel, m_number);

    m_reason = new QComboBox;
    m_reasonLabel = new QLabel;
    form->addRow(m_reasonLabel, m_reason);
    root->addLayout(form);

    m_submitButton = new QPushButton;
    root->addWidget(m_submitButton);

    m_last = new QLabel;
    root->addWidget(m_last);
    root->addStretch();

    m_manageButton = new QPushButton;
    root->addWidget(m_manageButton, 0, Qt::AlignRight);

    connect(m_number, &QLineEdit::returnPressed, this, &OrderEntryView::submit);
    connect(m_submitButton, &QPushButton::clicked, this, &OrderEntryView::submit);
    connect(m_manageButton, &QPushButton::clicked, this, &OrderEntryView::manageRequested);
    retranslateUi();
}

void OrderEntryView::setReasons(const QStringList &r) { m_reason->clear(); m_reason->addItems(r); }
void OrderEntryView::setCount(int n)
{
    m_countValue = n;
    m_count->setText(tr("Commandes validées : %1").arg(n));
}
void OrderEntryView::setLast(const QString &t)
{
    m_lastText = t;
    m_last->setText(t);
}
void OrderEntryView::focusInput() { m_number->setFocus(); }

void OrderEntryView::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) retranslateUi();
}

void OrderEntryView::retranslateUi()
{
    m_number->setPlaceholderText(tr("Numéro de commande puis Entrée"));
    m_numberLabel->setText(tr("N° de commande :"));
    m_reasonLabel->setText(tr("Motif d'escalade :"));
    m_submitButton->setText(tr("Valider"));
    m_manageButton->setText(tr("Gérer les commandes…"));
    setCount(m_countValue);
    m_last->setText(m_lastText);
}
void OrderEntryView::resetAfterSuccessfulSubmit()
{
    m_number->clear();
    m_reason->setCurrentIndex(0);
    m_number->setFocus();
}

void OrderEntryView::submit()
{
    const QString n = m_number->text().trimmed();
    if (n.isEmpty()) return;
    emit orderSubmitted(n, m_reason->currentText());
}
