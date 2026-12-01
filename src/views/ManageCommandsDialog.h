#pragma once
#include <QDialog>

class OrderModel;
class QTableView;
class QSortFilterProxyModel;
class QLineEdit;
class QPushButton;
class QEvent;

// VUE : tableau de gestion (modifier / supprimer)
class ManageCommandsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ManageCommandsDialog(OrderModel *model, QWidget *parent = nullptr);

signals:
    void editRequested(int row, const QString &number, const QString &reason);
    void deleteRequested(int row);

private slots:
    void onEdit();
    void onDelete();

private:
    void changeEvent(QEvent *event) override;
    void retranslateUi();
    int currentRow() const;
    OrderModel *m_model;
    QSortFilterProxyModel *m_proxyModel;
    QTableView *m_table;
    QLineEdit *m_search;
    QPushButton *m_editButton;
    QPushButton *m_deleteButton;
    QPushButton *m_closeButton;
};
