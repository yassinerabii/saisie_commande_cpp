#pragma once
#include <QObject>
#include <QMainWindow>
#include <QStackedWidget>
#include "EnglishTranslator.h"
#include "models/OrderModel.h"

class ConfigView;
class OrderEntryView;

// CONTRÔLEUR : relie les vues et le modèle
class AppController : public QObject
{
    Q_OBJECT
public:
    explicit AppController(QObject *parent = nullptr);
    void start();

private slots:
    void onConfigured(const QString &csv, const QString &reasons,
                      const QString &title, const QString &color);
    void onOrderSubmitted(const QString &number, const QString &reason);
    void onManageRequested();
    void onLanguageChanged(const QString &languageCode);
    void refreshSummary();

private:
    OrderModel m_model;
    QMainWindow m_window;
    EnglishTranslator m_translator;
    QStackedWidget *m_stack;
    ConfigView *m_config;
    OrderEntryView *m_entry;
    bool m_translatorInstalled = false;
};
