#include "OrderModel.h"
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QStringConverter>

OrderModel::OrderModel(QObject *parent) : QAbstractTableModel(parent) {}

int OrderModel::rowCount(const QModelIndex &p) const { return p.isValid() ? 0 : m_orders.size(); }
int OrderModel::columnCount(const QModelIndex &p) const { return p.isValid() ? 0 : 3; }
void OrderModel::retranslate() { emit headerDataChanged(Qt::Horizontal, 0, 2); }

QVariant OrderModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole) return {};
    const Order &o = m_orders.at(index.row());
    switch (index.column()) {
    case 0: return o.number;
    case 1: return o.reason;
    case 2: return o.validationDate.isEmpty() ? QString()
                                               : QDateTime::fromString(o.validationDate, "yyyy-MM-dd HH:mm:ss")
                                                     .toString("HH:mm:ss");
    default: return {};
    }
}

QVariant OrderModel::headerData(int section, Qt::Orientation o, int role) const
{
    if (role != Qt::DisplayRole) return {};
    if (o == Qt::Horizontal) {
        switch (section) {
        case 0: return tr("N° commande");
        case 1: return tr("Motif d'escalade");
        case 2: return tr("Heure de saisie");
        default: return {};
        }
    }
    return section + 1;
}

QString OrderModel::escape(const QString &f)
{
    if (f.contains(';') || f.contains('"') || f.contains('\n') || f.contains('\r')) {
        QString e = f;
        e.replace('"', "\"\"");
        return '"' + e + '"';
    }
    return f;
}

bool OrderModel::startsWithFormulaCharacter(const QString &field)
{
    int first = 0;
    while (first < field.size() &&
           (field[first].isSpace() || field[first].category() == QChar::Other_Control))
        ++first;

    if (first == field.size()) return false;
    const QChar initial = field[first];
    return initial == u'=' || initial == u'+' || initial == u'-' || initial == u'@';
}

QString OrderModel::protectSpreadsheetFormula(const QString &field)
{
    if (field.startsWith(u'\'') || startsWithFormulaCharacter(field))
        return u'\'' + field;
    return field;
}

QString OrderModel::restoreSpreadsheetFormula(const QString &field)
{
    if (field.startsWith(u"''"))
        return field.mid(1);
    if (field.startsWith(u'\'') && startsWithFormulaCharacter(field.mid(1)))
        return field.mid(1);
    return field;
}

QVector<QStringList> OrderModel::parseCsv(const QString &text)
{
    QVector<QStringList> rows;
    QStringList row;
    QString field;
    bool inQuotes = false;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < text.size() && text[i + 1] == '"') { field += '"'; ++i; }
                else inQuotes = false;
            } else field += c;
        } else if (c == '"') inQuotes = true;
        else if (c == ';') { row << field; field.clear(); }
        else if (c == '\n' || c == '\r') {
            if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') ++i;
            row << field; field.clear();
            if (!(row.size() == 1 && row[0].isEmpty())) rows << row;
            row.clear();
        } else field += c;
    }
    if (!field.isEmpty() || !row.isEmpty()) { row << field; rows << row; }
    return rows;
}

bool OrderModel::openCsv(const QString &path, QString *error)
{
    beginResetModel();
    m_orders.clear();
    m_csvPath = path;
    bool ok = true;

    if (QFileInfo::exists(path)) {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            if (error) *error = f.errorString();
            ok = false;
        } else {
            QTextStream in(&f);
            in.setEncoding(QStringConverter::Utf8);
            const auto rows = parseCsv(in.readAll());
            int numberColumn = 0;
            int reasonColumn = 1;
            int dateColumn = -1;
            if (!rows.isEmpty()) {
                QStringList header = rows[0];
                if (!header.isEmpty() && header[0].startsWith(QChar(0xFEFF)))
                    header[0].remove(0, 1);
                for (int column = 0; column < header.size(); ++column) {
                    const QString name = header[column].trimmed().toLower();
                    if (name == "num_commande") numberColumn = column;
                    else if (name == "motif") reasonColumn = column;
                    else if (name == "date_validation") dateColumn = column;
                }
            }
            for (int i = 1; i < rows.size(); ++i) {
                const QStringList &row = rows[i];
                if (row.size() <= qMax(numberColumn, reasonColumn)) continue;
                const QString date = dateColumn >= 0 && dateColumn < row.size()
                                         ? row[dateColumn] : QString();
                m_orders.push_back({restoreSpreadsheetFormula(row[numberColumn]),
                                    restoreSpreadsheetFormula(row[reasonColumn]),
                                    restoreSpreadsheetFormula(date)});
            }
            if (!saveAll(error)) ok = false;
        }
    } else {
        ok = saveAll(error);                            // création automatique
    }
    endResetModel();
    emit summaryChanged();
    return ok;
}

bool OrderModel::loadReasons(const QString &path, QString *error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error) *error = f.errorString();
        return false;
    }
    QTextStream in(&f);
    in.setEncoding(QStringConverter::Utf8);
    m_reasons.clear();
    while (!in.atEnd()) {
        const QString l = in.readLine().trimmed();
        if (!l.isEmpty()) m_reasons << l;
    }
    if (m_reasons.isEmpty()) {
        if (error) *error = tr("Le fichier des motifs est vide.");
        return false;
    }
    return true;
}

bool OrderModel::saveAll(QString *error)
{
    return saveAll(m_orders, error);
}

bool OrderModel::saveAll(const QVector<Order> &orders, QString *error)
{
    QFile f(m_csvPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        if (error) *error = f.errorString();
        return false;
    }
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);
    out.setGenerateByteOrderMark(true);                 // pour Excel
    out << "nombre_commande;num_commande;motif;date_validation\n";
    for (int i = 0; i < orders.size(); ++i) {
        const Order &o = orders[i];
        out << i + 1 << ';' << escape(protectSpreadsheetFormula(o.number)) << ';'
            << escape(protectSpreadsheetFormula(o.reason)) << ';'
            << escape(protectSpreadsheetFormula(o.validationDate)) << '\n';
    }
    return true;
}

bool OrderModel::hasOrderNumber(const QString &number, int exceptRow) const
{
    const QString normalizedNumber = number.trimmed();
    for (int row = 0; row < m_orders.size(); ++row) {
        if (row != exceptRow &&
            m_orders[row].number.trimmed().compare(normalizedNumber, Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}

bool OrderModel::addOrder(const Order &order, QString *error)
{
    Order savedOrder = order;
    if (savedOrder.validationDate.isEmpty())
        savedOrder.validationDate = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    const int row = m_orders.size();
    QVector<Order> updatedOrders = m_orders;
    updatedOrders.push_back(savedOrder);
    if (!saveAll(updatedOrders, error)) return false;

    beginInsertRows({}, row, row);
    m_orders.push_back(savedOrder);
    endInsertRows();
    emit summaryChanged();
    return true;
}

bool OrderModel::updateOrder(int row, const Order &order, QString *error)
{
    if (row < 0 || row >= m_orders.size()) return false;
    const Order old = m_orders[row];
    Order updatedOrder = order;
    updatedOrder.validationDate = old.validationDate;
    m_orders[row] = updatedOrder;
    if (!saveAll(error)) { m_orders[row] = old; return false; }
    emit dataChanged(index(row, 0), index(row, 1));
    emit summaryChanged();
    return true;
}

bool OrderModel::removeOrder(int row, QString *error)
{
    if (row < 0 || row >= m_orders.size()) return false;
    const Order old = m_orders[row];
    beginRemoveRows({}, row, row);
    m_orders.removeAt(row);
    endRemoveRows();
    if (!saveAll(error)) {
        beginInsertRows({}, row, row);
        m_orders.insert(row, old);
        endInsertRows();
        return false;
    }
    emit summaryChanged();
    return true;
}
