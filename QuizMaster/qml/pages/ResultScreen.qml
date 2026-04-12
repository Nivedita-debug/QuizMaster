import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: resultPage
    title: ""
    backgroundColor: "#0d0d1a"
    navigationBarHidden: true

    // ── Starfield background ──────────────────────────────────
    Rectangle {
        anchors.fill: parent
        color: "#0d0d1a"
        Repeater {
            model: 35
            Rectangle {
                property real sz: Math.random() * dp(3) + dp(1)
                x: Math.random() * resultPage.width
                y: Math.random() * resultPage.height
                width: sz; height: sz; radius: sz
                color: "white"
                opacity: Math.random() * 0.4 + 0.1
                SequentialAnimation on opacity {
                    running: true; loops: Animation.Infinite
                    NumberAnimation { to: 0.05; duration: 1200 + Math.random()*2000; easing.type: Easing.InOutSine }
                    NumberAnimation { to: 0.5;  duration: 1200 + Math.random()*2000; easing.type: Easing.InOutSine }
                }
            }
        }
    }

    Flickable {
        anchors.fill: parent
        contentHeight: mainCol.height + dp(60)
        contentWidth: width
        clip: true

        Column {
            id: mainCol
            width: parent.width
            spacing: 0

            Item { width: 1; height: dp(32) }

            // ── Animated score circle ─────────────────────────
            Item {
                width: parent.width
                height: dp(190)

                // Glow ring
                Rectangle {
                    anchors.centerIn: parent
                    width: dp(168); height: dp(168); radius: dp(84)
                    color: "transparent"
                    border.color: quizManager.intellectColor()
                    border.width: dp(2)
                    opacity: 0.3
                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.12; duration: 1600; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 1600; easing.type: Easing.InOutSine }
                    }
                }

                // Score circle
                Rectangle {
                    anchors.centerIn: parent
                    width: dp(140); height: dp(140); radius: dp(70)
                    color: "#1a1a2e"
                    border.color: quizManager.intellectColor()
                    border.width: dp(3)
                    opacity: 0
                    NumberAnimation on opacity { from: 0; to: 1; duration: 600; running: true }
                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.04; duration: 1000; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 1000; easing.type: Easing.InOutSine }
                    }

                    Column {
                        anchors.centerIn: parent
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.score + "/" + quizManager.totalQuestions
                            color: "white"
                            font.pixelSize: dp(32)
                            font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "SCORE"
                            color: "#888"
                            font.pixelSize: dp(11)
                        }
                    }
                }
            }

            // ── Result message ────────────────────────────────
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: quizManager.resultMessage()
                color: quizManager.resultColor()
                font.pixelSize: dp(22)
                font.bold: true
                opacity: 0
                NumberAnimation on opacity { from: 0; to: 1; duration: 800; running: true }
            }

            Item { width: 1; height: dp(18) }

            // ── Star rating row ───────────────────────────────
            // delay not valid in Qt 5 — use SequentialAnimation + PauseAnimation
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: dp(6)

                Repeater {
                    model: 6
                    Text {
                        id: starText
                        property int starIndex: index
                        text: "★"
                        font.pixelSize: dp(24)
                        color: starIndex < quizManager.intellectStars() ? "#f1c40f" : "#2a2a45"
                        opacity: 0
                        SequentialAnimation on opacity {
                            running: true
                            PauseAnimation  { duration: starIndex * 120 }
                            NumberAnimation { from: 0; to: 1; duration: 300 }
                        }
                    }
                }
            }

            Item { width: 1; height: dp(22) }

            // ── Stats row ─────────────────────────────────────
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.88
                height: dp(64)
                radius: dp(14)
                color: "#1e1e35"
                border.color: "#2a2a45"; border.width: dp(1)

                Row {
                    anchors.centerIn: parent
                    spacing: dp(28)

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.score
                            color: "#27ae60"; font.pixelSize: dp(20); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Correct"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(36); color: "#2a2a45" }

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.totalQuestions - quizManager.score
                            color: "#e74c3c"; font.pixelSize: dp(20); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Wrong"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(36); color: "#2a2a45" }

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: Math.round(quizManager.score / quizManager.totalQuestions * 100) + "%"
                            color: quizManager.resultColor(); font.pixelSize: dp(20); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Accuracy"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }
                }
            }

            Item { width: 1; height: dp(24) }

            // ── View Intellect Profile ────────────────────────
            Rectangle {
                id: intellectBtn
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                height: dp(56); radius: dp(28)
                color: quizManager.intellectColor()

                Rectangle {
                    anchors.centerIn: parent
                    width: parent.width + dp(10); height: parent.height + dp(10)
                    radius: dp(33); color: "transparent"
                    border.color: quizManager.intellectColor(); border.width: dp(1.5)
                    opacity: 0.4; z: -1
                    SequentialAnimation on opacity {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 0.05; duration: 900; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 0.5;  duration: 900; easing.type: Easing.InOutSine }
                    }
                }

                Row {
                    anchors.centerIn: parent
                    spacing: dp(10)
                    Text {
                        text: quizManager.intellectEmoji()
                        font.pixelSize: dp(20)
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    AppText {
                        text: "View Intellect Profile"
                        color: "white"; font.pixelSize: dp(16); font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  intellectBtn.scale = 0.96
                    onReleased: {
                        intellectBtn.scale = 1.0
                        // navStack is the NavigationStack id defined in Main.qml
                        navStack.push(Qt.resolvedUrl("IntellectScreen.qml"))
                    }
                    onCanceled: intellectBtn.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 100 } }
            }

            Item { width: 1; height: dp(14) }

            // ── Play Again ────────────────────────────────────
            Rectangle {
                id: playAgainBtn
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                height: dp(56); radius: dp(28)
                color: "#1e1e35"
                border.color: "#e94560"; border.width: dp(1.5)

                Row {
                    anchors.centerIn: parent
                    spacing: dp(10)
                    Text {
                        text: "▶"
                        color: "#e94560"; font.pixelSize: dp(16)
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    AppText {
                        text: "Play Again"
                        color: "#e94560"; font.pixelSize: dp(16); font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  playAgainBtn.scale = 0.96
                    onReleased: {
                        playAgainBtn.scale = 1.0
                        quizManager.resetQuiz()
                        navStack.pop(null)
                    }
                    onCanceled: playAgainBtn.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 100 } }
            }

            Item { width: 1; height: dp(30) }
        }
    }
}
