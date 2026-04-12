import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: intellectPage
    title: ""
    backgroundColor: "#0d0d1a"
    navigationBarHidden: true

    // Resolved once on entry so the screen stays stable
    readonly property string level:       quizManager.intellectLevel()
    readonly property string emoji:       quizManager.intellectEmoji()
    readonly property string description: quizManager.intellectDescription()
    readonly property string levelColor:  quizManager.intellectColor()
    readonly property int    stars:       quizManager.intellectStars()

    // ── Background gradient ───────────────────────────────────
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#0d0d1a" }
            GradientStop { position: 1.0; color: Qt.darker(intellectPage.levelColor, 4.0) }
        }
    }

    // ── Particle rings ────────────────────────────────────────
    Repeater {
        model: 10
        Item {
            property real angle: index * 36
            property real dist:  dp(110) + Math.random() * dp(60)
            x: intellectPage.width  / 2 + dist * Math.cos(angle * Math.PI / 180) - dp(6)
            y: intellectPage.height / 2 - dp(60) + dist * Math.sin(angle * Math.PI / 180) - dp(6)
            width: dp(12); height: dp(12)
            opacity: 0
            Rectangle {
                anchors.fill: parent
                radius: parent.width / 2
                color: intellectPage.levelColor
                opacity: 0.7
            }
            SequentialAnimation on opacity {
                running: true
                PauseAnimation   { duration: 300 + index * 60 }
                NumberAnimation  { from: 0; to: 0.9; duration: 400 }
                SequentialAnimation {
                    loops: Animation.Infinite
                    NumberAnimation { to: 0.2; duration: 900; easing.type: Easing.InOutSine }
                    NumberAnimation { to: 0.9; duration: 900; easing.type: Easing.InOutSine }
                }
            }
        }
    }

    // ── Main content ──────────────────────────────────────────
    Flickable {
        anchors.fill: parent
        contentHeight: contentCol.height + dp(60)
        contentWidth: width
        clip: true

        Column {
            id: contentCol
            width: parent.width
            spacing: 0

            Item { width: 1; height: dp(40) }

            // ── "YOUR INTELLECT LEVEL" label ──────────────────
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "YOUR INTELLECT LEVEL"
                color: "#555577"
                font.pixelSize: dp(11)
                font.bold: true
                opacity: 0
                NumberAnimation on opacity { from: 0; to: 1; duration: 600; running: true }
            }

            Item { width: 1; height: dp(30) }

            // ── Giant emoji ───────────────────────────────────
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: intellectPage.emoji
                font.pixelSize: dp(90)
                opacity: 0
                NumberAnimation on opacity { from: 0; to: 1; duration: 700; running: true }
                NumberAnimation on scale   { from: 0.3; to: 1.0; duration: 700; easing.type: Easing.OutBack; running: true }

                // Idle pulse — starts after the entrance animation finishes
                SequentialAnimation on scale {
                    running: true
                    PauseAnimation { duration: 700 }
                    SequentialAnimation {
                        loops: Animation.Infinite
                        NumberAnimation { to: 1.08; duration: 1200; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 1200; easing.type: Easing.InOutSine }
                    }
                }
            }

            Item { width: 1; height: dp(16) }

            // ── Level name ────────────────────────────────────
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: intellectPage.level
                color: intellectPage.levelColor
                font.pixelSize: dp(40)
                font.bold: true
                opacity: 0
                // delay not valid in Qt 5 — use SequentialAnimation + PauseAnimation
                SequentialAnimation on opacity {
                    running: true
                    PauseAnimation  { duration: 200 }
                    NumberAnimation { from: 0; to: 1; duration: 800 }
                }
            }

            Item { width: 1; height: dp(8) }

            // ── Star row ──────────────────────────────────────
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: dp(8)
                Repeater {
                    model: 6
                    Text {
                        property int starIndex: index
                        text: "★"
                        font.pixelSize: dp(28)
                        color: starIndex < intellectPage.stars ? "#f1c40f" : "#222240"
                        opacity: 0
                        SequentialAnimation on opacity {
                            running: true
                            PauseAnimation  { duration: 500 + starIndex * 130 }
                            NumberAnimation { from: 0; to: 1; duration: 300 }
                        }
                    }
                }
            }

            Item { width: 1; height: dp(28) }

            // ── Description card ──────────────────────────────
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                radius: dp(18)
                color: "#16162a"
                border.color: intellectPage.levelColor
                border.width: dp(1)
                height: descCol.height + dp(36)
                opacity: 0
                SequentialAnimation on opacity {
                    running: true
                    PauseAnimation  { duration: 600 }
                    NumberAnimation { from: 0; to: 1; duration: 700 }
                }

                Column {
                    id: descCol
                    anchors.centerIn: parent
                    width: parent.width - dp(40)
                    spacing: dp(12)

                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "What this means"
                        color: intellectPage.levelColor
                        font.pixelSize: dp(12)
                        font.bold: true
                    }

                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: parent.width
                        text: intellectPage.description
                        color: "#ccccee"
                        font.pixelSize: dp(14)
                        wrapMode: Text.WordWrap
                        horizontalAlignment: Text.AlignHCenter
                    }

                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: quizManager.score + " correct out of " + quizManager.totalQuestions
                        color: "#666688"
                        font.pixelSize: dp(12)
                    }
                }
            }

            Item { width: 1; height: dp(32) }

            // ── Intellect meter bar ───────────────────────────
            Column {
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                spacing: dp(8)

                AppText {
                    text: "INTELLECT METER"
                    color: "#444466"
                    font.pixelSize: dp(10)
                    font.bold: true
                }

                Rectangle {
                    width: parent.width; height: dp(14); radius: dp(7)
                    color: "#1e1e35"

                    Rectangle {
                        id: meterFill
                        height: parent.height; radius: parent.radius
                        color: intellectPage.levelColor
                        width: 0
                        SequentialAnimation on width {
                            running: true
                            PauseAnimation  { duration: 700 }
                            NumberAnimation {
                                from: 0
                                to: (quizManager.score / quizManager.totalQuestions) * meterFill.parent.width
                                duration: 1000
                                easing.type: Easing.OutCubic
                            }
                        }
                    }
                }

                Row {
                    width: parent.width
                    Repeater {
                        model: ["Beginner","Novice","Apprentice","Scholar","Expert","Master"]
                        AppText {
                            width: parent.width / 6
                            text: modelData
                            color: "#333355"
                            font.pixelSize: dp(8)
                            horizontalAlignment: Text.AlignHCenter
                            wrapMode: Text.NoWrap
                        }
                    }
                }
            }

            Item { width: 1; height: dp(32) }

            // ── Play Again button ─────────────────────────────
            Rectangle {
                id: playBtn
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                height: dp(56); radius: dp(28)
                color: "#e94560"
                opacity: 0
                SequentialAnimation on opacity {
                    running: true
                    PauseAnimation  { duration: 900 }
                    NumberAnimation { from: 0; to: 1; duration: 500 }
                }

                Row {
                    anchors.centerIn: parent
                    spacing: dp(10)
                    Text {
                        text: "▶"
                        color: "white"; font.pixelSize: dp(16)
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    AppText {
                        text: "Play Again"
                        color: "white"; font.pixelSize: dp(16); font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  playBtn.scale = 0.96
                    onReleased: {
                        playBtn.scale = 1.0
                        quizManager.resetQuiz()
                        navStack.pop(null)
                    }
                    onCanceled: playBtn.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 100 } }
            }

            Item { width: 1; height: dp(12) }

            // ── Home button ───────────────────────────────────
            Rectangle {
                id: homeBtn
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                height: dp(50); radius: dp(25)
                color: "transparent"
                border.color: "#333355"; border.width: dp(1)
                opacity: 0
                SequentialAnimation on opacity {
                    running: true
                    PauseAnimation  { duration: 1000 }
                    NumberAnimation { from: 0; to: 1; duration: 500 }
                }

                AppText {
                    anchors.centerIn: parent
                    text: "🏠  Home"
                    color: "#666688"; font.pixelSize: dp(15)
                }

                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  homeBtn.scale = 0.96
                    onReleased: {
                        homeBtn.scale = 1.0
                        navStack.pop(null)
                    }
                    onCanceled: homeBtn.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 100 } }
            }

            Item { width: 1; height: dp(40) }
        }
    }
}
