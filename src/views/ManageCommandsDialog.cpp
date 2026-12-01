#include "ManageCommandsDialog.h"
#include "models/OrderModel.h"
#include <QComboBox>
#include <QDialogButtonBox>
#include <QEvent>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QTableView>
#include <QVBoxLayout>

ManageCommandsDialog::ManageCommandsDialog(OrderModel *model, QWidget *parent)
    : QDialog(parent), m_model(model)
{
    setWindowTitle(tr("Gérer les commandes"));
    resize(560, 420);

    m_search = new QLineEdit;

    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_model);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxyModel->setFilterKeyColumn(-1);

    m_table = new QTableView;
    m_table->setModel(m_proxyModel);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setAlternatingRowColors(true);

    m_editButton = new QPushButton;
    m_deleteButton = new QPushButton;
    m_closeButton = new QPushButton;
    auto *btns = new QHBoxLayout;
    btns->addWidget(m_editButton);
    btns->addWidget(m_deleteButton);
    btns->addStretch();
    btns->addWidget(m_closeButton);

    auto *root = new QVBoxLayout(this);
    root->addWidget(m_search);
    root->addWidget(m_table);
    root->addLayout(btns);

    connect(m_editButton, &QPushButton::clicked, this, &ManageCommandsDialog::onEdit);
    connect(m_deleteButton, &QPushButton::clicked, this, &ManageCommandsDialog::onDelete);
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_table, &QTableView::doubleClicked, this, &ManageCommandsDialog::onEdit);
    connect(m_search, &QLineEdit::textChanged, m_proxyModel,
            &QSortFilterProxyModel::setFilterFixedString);
    retranslateUi();
}

void ManageCommandsDialog::changeEvent(QEvent *event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) retranslateUi();
}

void ManageCommandsDialog::retranslateUi()
{
    setWindowTitle(tr("Gérer les commandes"));
    m_search->setPlaceholderText(tr("Rechercher par numéro, motif ou heure…"));
    m_editButton->setText(tr("Modifier"));
    m_deleteButton->setText(tr("Supprimer"));
    m_closeButton->setText(tr("Fermer"));
}

int ManageCommandsDialog::currentRow() const
{
    const auto sel = m_table->selectionModel()->selectedRows();
    return sel.isEmpty() ? -1 : m_proxyModel->mapToSource(sel.first()).row();
}

void ManageCommandsDialog::onEdit()
{
    const int row = currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Modifier"), tr("Sélectionnez une commande."));
        return;
    }
    const Order o = m_model->orderAt(row);

    QDialog d(this);
    d.setWindowTitle(tr("Modifier la commande"));
    auto *form = new QFormLayout(&d);
    auto *num = new QLineEdit(o.number);
    auto *reason = new QComboBox;
    reason->addItems(m_model->reasons());
    int idx = reason->findText(o.reason);
    if (idx < 0) { reason->addItem(o.reason); idx = reason->count() - 1; }
    reason->setCurrentIndex(idx);
    form->addRow(tr("N° de commande :"), num);
    form->addRow(tr("Motif :"), reason);
    auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    bb->button(QDialogButtonBox::Ok)->setText(tr("OK"));
    bb->button(QDialogButtonBox::Cancel)->setText(tr("Annuler"));
    form->addRow(bb);
    connect(bb, &QDialogButtonBox::accepted, &d, &QDialog::accept);
    connect(bb, &QDialogButtonBox::rejected, &d, &QDialog::reject);

    if (d.exec() == QDialog::Accepted && !num->text().trimmed().isEmpty())
        emit editRequested(row, num->text().trimmed(), reason->currentText());
}

void ManageCommandsDialog::onDelete()
{
    const int row = currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Supprimer"), tr("Sélectionnez une commande."));
        return;
    }
    const Order o = m_model->orderAt(row);
    const auto r = QMessageBox::question(this, tr("Confirmation"),
                       tr("Supprimer la commande %1 ?").arg(o.number));
    if (r == QMessageBox::Yes) emit deleteRequested(row);
}
