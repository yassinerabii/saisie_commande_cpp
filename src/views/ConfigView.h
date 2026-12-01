#pragma once
#include <QWidget>
#include <QStringList>

class QLineEdit;
class QButtonGroup;
class QComboBox;
class QLabel;
class QPushButton;
class QEvent;

// VUE : configuration initiale
class ConfigView : public QWidget
{
    Q_OBJECT
public:
    explicit ConfigView(QWidget *parent = nullptr);
    static QStringList palette();

signals:
    void languageChanged(const QString &languageCode);
    void configured(const QString &csvPath, const QString &reasonsPath,
                    const QString &title, const QString &color);

private slots:
    void browseCsv();
    void browseReasons();
    void submit();

private:
    void changeEvent(QEvent *event) override;
    void retranslateUi();

    QLineEdit *m_csvEdit;
    QLineEdit *m_reasonsEdit;
    QLineEdit *m_titleEdit;
    QComboBox *m_language;
    QButtonGroup *m_colors;
    QLabel *m_heading;
    QLabel *m_csvLabel;
    QLabel *m_reasonsLabel;
    QLabel *m_titleLabel;
    QLabel *m_colorLabel;
    QLabel *m_languageLabel;
    QPushButton *m_csvButton;
    QPushButton *m_reasonsButton;
    QPushButton *m_startButton;
};
