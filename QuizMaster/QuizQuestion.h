#ifndef QUIZQUESTION_H
#define QUIZQUESTION_H

#include <QString>
#include <QStringList>

struct QuizQuestion {
    QString     question;
    QStringList answers;
    int         correctIndex;
    QString     category;   // "Animals" | "Countries" | "Personalities" | "Technology" | "Mixed"
};

#endif // QUIZQUESTION_H
