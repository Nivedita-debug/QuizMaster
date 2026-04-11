import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: homePage
    title: ""
    backgroundColor: "#0d0d1a"
    leftBarItem: null
    navigationBarHidden: true

    // ── Starfield background ──────────────────────────────────
    Rectangle {
        anchors.fill: parent
        color: "#0d0d1a"
        Repeater {
            model: 40
            Rectangle {
                property real sz: Math.random() * dp(3) + dp(1)
                x: Math.random() * homePage.width
                y: Math.random() * homePage.height
                width: sz; height: sz; radius: sz
                color: "white"
                opacity: Math.random() * 0.5 + 0.1
                SequentialAnimation on opacity {
                    running: true; loops: Animation.Infinite
                    NumberAnimation { to: 0.05; duration: 1000 + Math.random()*2000; easing.type: Easing.InOutSine }
                    NumberAnimation { to: 0.6;  duration: 1000 + Math.random()*2000; easing.type: Easing.InOutSine }
                }
            }
        }
    }

    // ── Error screen if JSON failed to load ───────────────────
    Rectangle {
        anchors.fill: parent
        color: "#0d0d1a"
        visible: !quizManager.dataReady
        Column {
            anchors.centerIn: parent
            spacing: dp(16)
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "⚠ Failed to load quiz data"
                color: "#e74c3c"
                font.pixelSize: dp(18)
                font.bold: true
            }
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: quizManager.loadError
                color: "#888"
                font.pixelSize: dp(12)
                wrapMode: Text.WordWrap
                width: homePage.width * 0.8
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

    // ── Main content ──────────────────────────────────────────
    Flickable {
        anchors.fill: parent
        contentHeight: contentCol.height + dp(60)
        contentWidth:  width
        clip: true
        visible: quizManager.dataReady

        Column {
            id: contentCol
            width: parent.width
            spacing: 0

            // ── Hero ──────────────────────────────────────────
            Item {
                width: parent.width
                height: dp(270)

                // Glow ring
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: -dp(10)
                    width: dp(160); height: dp(160); radius: dp(80)
                    color: "transparent"
                    border.color: "#e94560"; border.width: dp(1)
                    opacity: 0.25
                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.15; duration: 1800; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 1800; easing.type: Easing.InOutSine }
                    }
                }

                // Logo
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: -dp(10)
                    width: dp(110); height: dp(110); radius: dp(55)
                    color: "#e94560"
                    opacity: 0
                    NumberAnimation on opacity { from: 0; to: 1; duration: 700; running: true }
                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.05; duration: 900; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 900; easing.type: Easing.InOutSine }
                    }
                    AppText {
                        anchors.centerIn: parent
                        text: "Q"; color: "white"
                        font.pixelSize: dp(52); font.bold: true
                    }
                }

                // Title
                Column {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: dp(12)
                    spacing: dp(4)
                    opacity: 0
                    NumberAnimation on opacity { from: 0; to: 1; duration: 900; running: true }
                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "QuizMaster"
                        color: "white"; font.pixelSize: dp(34); font.bold: true
                    }
                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "Challenge Your Mind!"
                        color: "#e94560"; font.pixelSize: dp(14)
                    }
                }
            }

            // ── Stats bar ─────────────────────────────────────
            Rectangle {
                width: parent.width * 0.82
                height: dp(44)
                anchors.horizontalCenter: parent.horizontalCenter
                radius: dp(22)
                color: "#1e1e35"
                border.color: "#2a2a45"; border.width: dp(1)

                Row {
                    anchors.centerIn: parent
                    spacing: dp(24)

                    // Questions count — from JSON
                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.totalQuestions
                            color: "#e94560"; font.pixelSize: dp(16); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Questions"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(28); color: "#2a2a45" }

                    // Categories count — from JSON
                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.categories.length
                            color: "#27ae60"; font.pixelSize: dp(16); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Categories"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(28); color: "#2a2a45" }

                    // Timer — from JSON
                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: quizManager.timerSeconds + "s"
                            color: "#f39c12"; font.pixelSize: dp(16); font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Per Q"; color: "#888"; font.pixelSize: dp(10)
                        }
                    }
                }
            }

            Item { width: 1; height: dp(22) }

            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "CATEGORIES"
                color: "#444466"; font.pixelSize: dp(11); font.bold: true
            }

            Item { width: 1; height: dp(10) }

            // ── Category cards — driven by quizManager.categories (JSON) ──
            Grid {
                anchors.horizontalCenter: parent.horizontalCenter
                columns: 2
                spacing: dp(10)
                width: parent.width * 0.88

                Repeater {
                    // quizManager.categories comes directly from parsed JSON
                    model: quizManager.categories

                    Rectangle {
                        property var cat: modelData
                        width:  (parent.width - dp(10)) / 2
                        height: dp(72)
                        radius: dp(14)
                        color:  cat.darkColor  || "#1a1a2e"
                        border.color: cat.color || "#e94560"
                        border.width: dp(1)

                        Row {
                            anchors.centerIn: parent
                            spacing: dp(10)
                            Text {
                                text: cat.emoji || "?"
                                font.pixelSize: dp(26)
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            Column {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: dp(3)
                                AppText {
                                    text: cat.name || ""
                                    color: "white"
                                    font.pixelSize: dp(13); font.bold: true
                                }
                                AppText {
                                    // description field comes from JSON
                                    text: cat.description || ""
                                    color: cat.color || "#888"
                                    font.pixelSize: dp(11)
                                }
                            }
                        }

                        scale: 1.0
                        MouseArea {
                            anchors.fill: parent
                            onPressed:  parent.scale = 0.95
                            onReleased: parent.scale = 1.0
                            onCanceled: parent.scale = 1.0
                        }
                        Behavior on scale { NumberAnimation { duration: 100 } }
                    }
                }
            }

            Item { width: 1; height: dp(28) }

            // ── Start button ──────────────────────────────────
            Rectangle {
                id: startBtn
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width * 0.82
                height: dp(58); radius: dp(29)
                color: "#e94560"

                Rectangle {
                    anchors.centerIn: parent
                    width: parent.width + dp(12); height: parent.height + dp(12)
                    radius: dp(35); color: "transparent"
                    border.color: "#e94560"; border.width: dp(1.5)
                    opacity: 0.4; z: -1
                    SequentialAnimation on opacity {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 0.05; duration: 1000; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 0.5;  duration: 1000; easing.type: Easing.InOutSine }
                    }
                }

                Row {
                    anchors.centerIn: parent
                    spacing: dp(10)
                    Text { text: "▶"; color: "white"; font.pixelSize: dp(16); anchors.verticalCenter: parent.verticalCenter }
                    AppText { text: "Start Quiz"; color: "white"; font.pixelSize: dp(18); font.bold: true; anchors.verticalCenter: parent.verticalCenter }
                }

                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  startBtn.scale = 0.96
                    onReleased: {
                        startBtn.scale = 1.0
                        quizManager.resetQuiz()
                        navStack.push(Qt.resolvedUrl("QuizScreen.qml"))
                    }
                    onCanceled: startBtn.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 100 } }
            }

            Item { width: 1; height: dp(30) }
        }
    }
}
