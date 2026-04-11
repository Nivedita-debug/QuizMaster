import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

// ── UI only — all logic lives in QuizManager (C++) ───────────
Page {
    id: quizPage
    title: "QuizMaster"
    backgroundColor: "#1a1a2e"

    // Navigate to result screen when C++ signals quiz is done
    Connections {
        target: quizManager
        onQuizFinished: {
            navStack.push(Qt.resolvedUrl("ResultScreen.qml"))
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: dp(20)
        spacing: dp(15)

        // ── Progress + Score row ──────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            AppText {
                text: (quizManager.currentIndex + 1) + " / " + quizManager.totalQuestions
                color: "#a8a8b3"
                font.pixelSize: dp(14)
            }
            Item { Layout.fillWidth: true }
            AppText {
                text: "Score: " + quizManager.score
                color: "#e94560"
                font.pixelSize: dp(14)
                font.bold: true
            }
        }

        // ── Countdown timer bar ───────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: dp(8)
            radius: dp(4)
            color: "#16213e"
            Rectangle {
                width: parent.width * (quizManager.timeLeft / 15)
                height: parent.height
                radius: parent.radius
                color: quizManager.timeLeft > 5 ? "#27ae60" : "#e74c3c"
                Behavior on width { NumberAnimation { duration: 900 } }
            }
        }

        // ── Question box ──────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: dp(140)
            color: "#16213e"
            radius: dp(12)
            AppText {
                anchors.centerIn: parent
                width: parent.width - dp(32)
                text: quizManager.currentQuestion
                color: "white"
                font.pixelSize: dp(18)
                font.bold: true
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
            }
        }

        // ── Answer buttons ────────────────────────────────────
        Repeater {
            model: quizManager.currentAnswers
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: dp(58)
                radius: dp(10)
                // Reference answered + selectedAnswer so QML re-evaluates
                // when either property changes, then calls C++ for the color
                color: (quizManager.answered || quizManager.selectedAnswer >= 0)
                       ? quizManager.answerColor(index)
                       : "#16213e"
                border.color: "#0f3460"
                border.width: dp(1)
                Behavior on color { ColorAnimation { duration: 300 } }

                AppText {
                    anchors.centerIn: parent
                    text: modelData
                    color: "white"
                    font.pixelSize: dp(16)
                }
                MouseArea {
                    anchors.fill: parent
                    // answer selection delegated to C++
                    onClicked: quizManager.selectAnswer(index)
                }
            }
        }

        Item { Layout.fillHeight: true }
    }
}
