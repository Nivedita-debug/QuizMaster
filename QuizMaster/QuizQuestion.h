#ifndef QUIZQUESTION_H
#define QUIZQUESTION_H

#include <QString>
#include <QStringList>

struct QuizQuestion {
    QString     question;
    QStringList answers;
    int         correctIndex;
};

#endif // QUIZQUESTION_H
