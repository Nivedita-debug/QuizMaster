import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

// ── UI only — no logic here ───────────────────────────────────
Page {
    id: homePage
    title: "QuizMaster"
    backgroundColor: "#1a1a2e"
    leftBarItem: null

    ColumnLayout {
        anchors.centerIn: parent
        spacing: dp(30)
        width: parent.width * 0.8

        // Icon
        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: dp(100)
            height: dp(100)
            radius: dp(20)
            color: "#e94560"
            AppText {
                anchors.centerIn: parent
                text: "Q"
                color: "white"
                font.pixelSize: dp(48)
                font.bold: true
            }
        }

        // Title
        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: "QuizMaster"
            color: "#e94560"
            font.pixelSize: dp(36)
            font.bold: true
        }

        // Subtitle
        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: "Test your knowledge!"
            color: "#a8a8b3"
            font.pixelSize: dp(16)
        }

        Item { Layout.preferredHeight: dp(20) }

        // Start button — resets quiz state then navigates
        AppButton {
            Layout.fillWidth: true
            text: "Start Quiz"
            backgroundColor: "#e94560"
            textColor: "white"
            Layout.preferredHeight: dp(55)
            onClicked: {
                quizManager.resetQuiz()
                navStack.push(Qt.resolvedUrl("QuizScreen.qml"))
            }
        }
    }
}
