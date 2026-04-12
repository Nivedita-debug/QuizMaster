#pragma once

#include <QObject>
#include <QtTest>

class TstQuizQuestion : public QObject
{
    Q_OBJECT

private slots:
    void defaultValues();
    void assignAndRead();
    void correctIndexIsNegativeByDefault();
};
