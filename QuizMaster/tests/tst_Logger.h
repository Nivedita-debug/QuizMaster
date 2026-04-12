#pragma once

#include <QObject>
#include <QtTest>

class TstLogger : public QObject
{
    Q_OBJECT

private slots:
    void cleanupTestCase();

    void testLogFilePathEmptyBeforeInstall();
    void testInstallDoesNotCrash();
    void testLogFilePathNotEmptyAfterInstall();
    void testLogFileExistsOnDisk();
    void testShutdownDoesNotCrash();
    void testLogFilePathEmptyAfterShutdown();
};
