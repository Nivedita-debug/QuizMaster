import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

// ── UI only — reads result data from QuizManager (C++) ───────
Page {
    id: resultPage
    title: "Result"
    backgroundColor: "#1a1a2e"
    leftBarItem: null

    ColumnLayout {
        anchors.centerIn: parent
        spacing: dp(25)
        width: parent.width * 0.8

        // ── Score circle ──────────────────────────────────────
        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: dp(130)
            height: dp(130)
            radius: dp(65)
            // color logic delegated to C++
            color: quizManager.resultColor()

            ColumnLayout {
                anchors.centerIn: parent
                spacing: dp(4)
                AppText {
                    Layout.alignment: Qt.AlignHCenter
                    text: quizManager.score + "/" + quizManager.totalQuestions
                    color: "white"
                    font.pixelSize: dp(32)
                    font.bold: true
                }
                AppText {
                    Layout.alignment: Qt.AlignHCenter
                    text: "Score"
                    color: "white"
                    font.pixelSize: dp(13)
                }
            }
        }

        // ── Result message ────────────────────────────────────
        AppText {
            Layout.alignment: Qt.AlignHCenter
            // message logic delegated to C++
            text: quizManager.resultMessage()
            color: quizManager.resultColor()
            font.pixelSize: dp(26)
            font.bold: true
        }

        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: "You answered " + quizManager.score + " out of "
                  + quizManager.totalQuestions + " correctly."
            color: "#a8a8b3"
            font.pixelSize: dp(15)
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            width: parent.width
        }

        Item { Layout.preferredHeight: dp(10) }

        // ── Play Again ────────────────────────────────────────
        AppButton {
            Layout.fillWidth: true
            text: "Play Again"
            backgroundColor: "#e94560"
            textColor: "white"
            Layout.preferredHeight: dp(55)
            onClicked: {
                navStack.popAllExceptFirst()
                navStack.push(Qt.resolvedUrl("QuizScreen.qml"))
            }
        }

        // ── Home ──────────────────────────────────────────────
        AppButton {
            Layout.fillWidth: true
            text: "Home"
            backgroundColor: "#16213e"
            textColor: "white"
            Layout.preferredHeight: dp(55)
            onClicked: navStack.popAllExceptFirst()
        }
    }
}
