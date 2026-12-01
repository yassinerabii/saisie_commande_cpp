#include "AppController.h"
#include "views/ConfigView.h"
#include "views/OrderEntryView.h"
#include "views/ManageCommandsDialog.h"
#include <QApplication>
#include <QDateTime>
#include <QEvent>
#include <QMessageBox>

AppController::AppController(QObject *parent) : QObject(parent)
{
    m_stack = new QStackedWidget;
    m_config = new ConfigView;
    m_entry = new OrderEntryView;
    connect(m_config, &ConfigView::languageChanged,
            this, &AppController::onLanguageChanged);
    m_stack->addWidget(m_config);
    m_stack->addWidget(m_entry);
    m_window.setCentralWidget(m_stack);
    m_window.setWindowTitle(tr("Gestion des commandes"));
    m_window.resize(640, 420);

    connect(m_config, &ConfigView::configured, this, &AppController::onConfigured);
    connect(m_entry, &OrderEntryView::orderSubmitted, this, &AppController::onOrderSubmitted);
    connect(m_entry, &OrderEntryView::manageRequested, this, &AppController::onManageRequested);
    connect(&m_model, &OrderModel::summaryChanged, this, &AppController::refreshSummary);
}

void AppController::start() { m_window.show(); }

void AppController::onConfigured(const QString &csv, const QString &reasons,
                                 const QString &title, const QString &color)
{
    QString err;
    if (!m_model.loadReasons(reasons, &err)) {
        QMessageBox::critical(&m_window, tr("Erreur"), tr("Motifs : %1").arg(err));
        return;
    }
    if (!m_model.openCsv(csv, &err)) {
        QMessageBox::critical(&m_window, tr("Erreur"), tr("CSV : %1").arg(err));
        return;
    }
    m_window.setWindowTitle(title);
    m_window.setStyleSheet(QString("QMainWindow, QStackedWidget, QWidget#page { background:%1; }").arg(color));
    m_entry->setReasons(m_model.reasons());
    refreshSummary();
    m_stack->setCurrentWidget(m_entry);
    m_entry->focusInput();
}

void AppController::onOrderSubmitted(const QString &number, const QString &reason)
{
    if (m_model.hasOrderNumber(number))
        QMessageBox::information(&m_window, tr("Commande déjà enregistrée"),
                                 tr("Cette commande existe déjà."));

    QString err;
    if (!m_model.addOrder({number, reason}, &err)) {
        QMessageBox::critical(&m_window, tr("Erreur"), tr("Enregistrement impossible : %1").arg(err));
        return;
    }
    m_entry->resetAfterSuccessfulSubmit();
}

void AppController::onLanguageChanged(const QString &languageCode)
{
    const bool useEnglish = languageCode == QStringLiteral("en");
    m_translator.setEnglish(useEnglish);
    if (useEnglish && !m_translatorInstalled)
        m_translatorInstalled = qApp->installTranslator(&m_translator);
    else if (!useEnglish && m_translatorInstalled) {
        qApp->removeTranslator(&m_translator);
        m_translatorInstalled = false;
    } else {
        const auto widgets = QApplication::allWidgets();
        for (QWidget *widget : widgets) {
            QEvent event(QEvent::LanguageChange);
            QApplication::sendEvent(widget, &event);
        }
    }
    m_model.retranslate();
    m_window.setWindowTitle(tr("Gestion des commandes"));
    refreshSummary();
}

void AppController::onManageRequested()
{
    ManageCommandsDialog dlg(&m_model, &m_window);
    connect(&dlg, &ManageCommandsDialog::editRequested, this,
            [this, &dlg](int row, const QString &n, const QString &r) {
                QString err;
                if (!m_model.updateOrder(row, {n, r}, &err))
                    QMessageBox::critical(&dlg, tr("Erreur"), err);
            });
    connect(&dlg, &ManageCommandsDialog::deleteRequested, this,
            [this, &dlg](int row) {
                QString err;
                if (!m_model.removeOrder(row, &err))
                    QMessageBox::critical(&dlg, tr("Erreur"), err);
            });
    dlg.exec();
    m_entry->focusInput();
}

void AppController::refreshSummary()
{
    m_entry->setCount(m_model.count());
    if (m_model.hasLast()) {
        const Order o = m_model.last();
        const QDateTime validationDate =
            QDateTime::fromString(o.validationDate, "yyyy-MM-dd HH:mm:ss");
        const QString entryTime = validationDate.isValid()
                                      ? validationDate.toString("HH:mm:ss")
                                      : tr("indisponible");
        m_entry->setLast(tr("Dernière commande : %1 — %2 — %3")
                             .arg(o.number, o.reason, entryTime));
    } else {
        m_entry->setLast(tr("Aucune commande enregistrée."));
    }
}
