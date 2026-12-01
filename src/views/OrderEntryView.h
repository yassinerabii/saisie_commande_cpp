#pragma once
#include <QWidget>
#include <QStringList>

class QLineEdit;
class QComboBox;
class QLabel;
class QPushButton;
class QEvent;

// VUE : saisie rapide des commandes
class OrderEntryView : public QWidget
{
    Q_OBJECT
public:
    explicit OrderEntryView(QWidget *parent = nullptr);
    void setReasons(const QStringList &reasons);
    void setCount(int n);
    void setLast(const QString &text);
    void focusInput();
    void resetAfterSuccessfulSubmit();

signals:
    void orderSubmitted(const QString &number, const QString &reason);
    void manageRequested();

private slots:
    void submit();

private:
    void changeEvent(QEvent *event) override;
    void retranslateUi();

    QLineEdit *m_number;
    QComboBox *m_reason;
    QLabel *m_count;
    QLabel *m_last;
    QLabel *m_numberLabel;
    QLabel *m_reasonLabel;
    QPushButton *m_submitButton;
    QPushButton *m_manageButton;
    int m_countValue = 0;
    QString m_lastText;
};
