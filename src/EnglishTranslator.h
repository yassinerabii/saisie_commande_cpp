#pragma once

#include <QTranslator>

class EnglishTranslator : public QTranslator
{
public:
    bool isEmpty() const override { return false; }
    QString translate(const char *context, const char *sourceText,
                      const char *disambiguation = nullptr, int n = -1) const override;
    void setEnglish(bool english) { m_english = english; }

private:
    bool m_english = false;
};
