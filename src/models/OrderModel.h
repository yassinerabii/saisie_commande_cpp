#pragma once
#include <QAbstractTableModel>
#include <QStringList>
#include <QVector>
#include "Order.h"

// MODÈLE : données + persistance CSV (séparateur ';', UTF-8)
class OrderModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit OrderModel(QObject *parent = nullptr);

    // QAbstractTableModel
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation o, int role = Qt::DisplayRole) const override;

    // Configuration
    bool openCsv(const QString &path, QString *error = nullptr);      // crée ou reprend
    bool loadReasons(const QString &path, QString *error = nullptr);  // fichier .txt

    // Opérations (synchronisées avec le CSV)
    bool addOrder(const Order &order, QString *error = nullptr);
    bool updateOrder(int row, const Order &order, QString *error = nullptr);
    bool removeOrder(int row, QString *error = nullptr);
    void retranslate();

    // Accès
    const QStringList &reasons() const { return m_reasons; }
    Order orderAt(int row) const { return m_orders.at(row); }
    bool hasOrderNumber(const QString &number, int exceptRow = -1) const;
    int count() const { return m_orders.size(); }
    bool hasLast() const { return !m_orders.isEmpty(); }
    Order last() const { return m_orders.last(); }

signals:
    void summaryChanged();

private:
    bool saveAll(QString *error);
    bool saveAll(const QVector<Order> &orders, QString *error);
    static QString escape(const QString &field);
    static QString protectSpreadsheetFormula(const QString &field);
    static QString restoreSpreadsheetFormula(const QString &field);
    static bool startsWithFormulaCharacter(const QString &field);
    static QVector<QStringList> parseCsv(const QString &text);

    QVector<Order> m_orders;
    QStringList m_reasons;
    QString m_csvPath;
};
