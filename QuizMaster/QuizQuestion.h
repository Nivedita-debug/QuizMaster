#ifndef QUIZQUESTION_H
#define QUIZQUESTION_H

#include <cstdint>
#include <QString>
#include <QStringList>

struct QuizQuestion {
    QString     question{};
    QStringList answers{};
    int32_t     correctIndex{-1};
    QString     category{};   // "Animals" | "Countries" | "Personalities" | "Technology" | "Mixed"
};

#endif // QUIZQUESTION_H
