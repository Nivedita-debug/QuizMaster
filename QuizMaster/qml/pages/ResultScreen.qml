import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: resultPage
    title: ""
    backgroundColor: "#0d0d1a"
    leftBarItem: null
    navigationBarHidden: true

    // ── Starfield (same as HomeScreen) ────────────────────────
    Repeater {
        model: 30
        Rectangle {
            property real sz: Math.random() * dp(2.5) + dp(1)
            x:      Math.random() * resultPage.width
            y:      Math.random() * resultPage.height
            width:  sz; height: sz; radius: sz
            color:  "white"
            opacity: Math.random() * 0.5 + 0.1
            SequentialAnimation on opacity {
                running: true; loops: Animation.Infinite
                NumberAnimation { to: 0.05; duration: 1200 + Math.random()*2000 }
                NumberAnimation { to: 0.6;  duration: 1200 + Math.random()*2000 }
            }
        }
    }

    // ── Animated confetti on appear ───────────────────────────
    Repeater {
        model: 18
        Rectangle {
            property real sz:   Math.random() * dp(10) + dp(5)
            property string col: ["#e94560","#27ae60","#f39c12","#8e44ad","#2980b9","#e67e22"][Math.floor(Math.random()*6)]
            width:  sz; height: sz * 0.5; radius: dp(2)
            color:  col
            opacity: 0
            x:      Math.random() * resultPage.width
            y:      -dp(20)

            SequentialAnimation {
                running: true
                PauseAnimation  { duration: Math.random() * 600 }
                ParallelAnimation {
                    NumberAnimation on y       { to: resultPage.height * 0.6; duration: 1200; easing.type: Easing.OutQuad }
                    NumberAnimation on opacity { from: 1; to: 0; duration: 1200 }
                    RotationAnimation on rotation { to: Math.random()*360; duration: 1200 }
                }
            }
        }
    }

    // ── Content ───────────────────────────────────────────────
    ColumnLayout {
        anchors.centerIn: parent
        width: parent.width * 0.84
        spacing: dp(18)

        // ── Score ring ────────────────────────────────────────
        Item {
            Layout.alignment: Qt.AlignHCenter
            width:  dp(150)
            height: dp(150)

            // Outer ring
            Rectangle {
                anchors.fill: parent
                radius: dp(75)
                color: "transparent"
                border.color: quizManager.resultColor()
                border.width: dp(4)
                opacity: 0.35
            }

            // Filled circle
            Rectangle {
                anchors.centerIn: parent
                width:  dp(130)
                height: dp(130)
                radius: dp(65)
                color:  quizManager.resultColor()
                opacity: 0

                NumberAnimation on opacity {
                    from: 0; to: 1; duration: 700; running: true
                }

                SequentialAnimation on scale {
                    running: true
                    NumberAnimation { from: 0.5; to: 1.05; duration: 500; easing.type: Easing.OutBack }
                    NumberAnimation { to: 1.0;   duration: 200 }
                }

                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: dp(2)

                    AppText {
                        Layout.alignment: Qt.AlignHCenter
                        text: quizManager.score + "/" + quizManager.totalQuestions
                        color: "white"
                        font.pixelSize: dp(30)
                        font.bold: true
                    }
                    AppText {
                        Layout.alignment: Qt.AlignHCenter
                        text: "SCORE"
                        color: Qt.rgba(1,1,1,0.7)
                        font.pixelSize: dp(11)
                    }
                }
            }
        }

        // ── Result message ────────────────────────────────────
        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: quizManager.resultMessage()
            color: quizManager.resultColor()
            font.pixelSize: dp(28)
            font.bold: true
            opacity: 0
            NumberAnimation on opacity { from: 0; to: 1; duration: 900; running: true }
        }

        // ── Star rating ───────────────────────────────────────
        Row {
            Layout.alignment: Qt.AlignHCenter
            spacing: dp(6)
            Repeater {
                model: 5
                Text {
                    property bool filled: index < Math.round((quizManager.score / quizManager.totalQuestions) * 5)
                    text: "★"
                    color: filled ? "#f39c12" : "#333355"
                    font.pixelSize: dp(26)
                    opacity: 0
                    NumberAnimation on opacity {
                        from: 0; to: 1
                        duration: 400
                        running: true
                        // stagger each star
                        Component.onCompleted: {
                            this.delay = index * 150
                        }
                    }
                }
            }
        }

        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: "You answered " + quizManager.score + " out of "
                  + quizManager.totalQuestions + " correctly."
            color: "#888"
            font.pixelSize: dp(14)
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            width: parent.width
        }

        Item { Layout.preferredHeight: dp(6) }

        // ── Category breakdown ────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: dp(1)
            color: "#222244"
        }

        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: "PLAY AGAIN?"
            color: "#444466"
            font.pixelSize: dp(11)
            font.bold: true
        }

        // ── Play Again ────────────────────────────────────────
        Rectangle {
            id: playBtn
            Layout.fillWidth: true
            height: dp(56)
            radius: dp(28)
            color: "#e94560"

            AppText {
                anchors.centerIn: parent
                text: "▶  Play Again"
                color: "white"
                font.pixelSize: dp(17)
                font.bold: true
            }

            scale: 1.0
            MouseArea {
                anchors.fill: parent
                onPressed:  playBtn.scale = 0.96
                onReleased: {
                    playBtn.scale = 1.0
                    navStack.popAllExceptFirst()
                    navStack.push(Qt.resolvedUrl("QuizScreen.qml"))
                }
                onCanceled: playBtn.scale = 1.0
            }
            Behavior on scale { NumberAnimation { duration: 80 } }
        }

        // ── Home ──────────────────────────────────────────────
        Rectangle {
            id: homeBtn
            Layout.fillWidth: true
            height: dp(56)
            radius: dp(28)
            color: "#1e1e35"
            border.color: "#333355"
            border.width: dp(1)

            AppText {
                anchors.centerIn: parent
                text: "⌂  Home"
                color: "#aaa"
                font.pixelSize: dp(17)
            }

            scale: 1.0
            MouseArea {
                anchors.fill: parent
                onPressed:  homeBtn.scale = 0.96
                onReleased: { homeBtn.scale = 1.0; navStack.popAllExceptFirst() }
                onCanceled: homeBtn.scale = 1.0
            }
            Behavior on scale { NumberAnimation { duration: 80 } }
        }
    }
}
