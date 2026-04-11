import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: homePage
    title: ""
    backgroundColor: "#0d0d1a"
    leftBarItem: null
    navigationBarHidden: true      // full-screen immersive home

    // ── Category data ─────────────────────────────────────────
    property var categories: [
        { emoji: "🐾", name: "Animals",       color: "#e67e22", dark: "#7d3c00" },
        { emoji: "🌍", name: "Countries",      color: "#27ae60", dark: "#0d4f2e" },
        { emoji: "👤", name: "Personalities",  color: "#8e44ad", dark: "#4a1a6e" },
        { emoji: "🤖", name: "Technology",     color: "#2980b9", dark: "#0d3a5c" },
        { emoji: "🧠", name: "Mixed",          color: "#e94560", dark: "#6b1726" }
    ]

    // ── Starfield background ──────────────────────────────────
    Rectangle {
        anchors.fill: parent
        color: "#0d0d1a"

        Repeater {
            model: 40
            Rectangle {
                property real startX: Math.random() * homePage.width
                property real startY: Math.random() * homePage.height
                property real sz:     Math.random() * dp(3) + dp(1)
                x:      startX
                y:      startY
                width:  sz
                height: sz
                radius: sz
                color:  "white"
                opacity: Math.random() * 0.6 + 0.1

                SequentialAnimation on opacity {
                    running: true; loops: Animation.Infinite
                    NumberAnimation { to: 0.1; duration: 1000 + Math.random()*2000; easing.type: Easing.InOutSine }
                    NumberAnimation { to: 0.7; duration: 1000 + Math.random()*2000; easing.type: Easing.InOutSine }
                }
            }
        }
    }

    // ── Scrollable content ────────────────────────────────────
    Flickable {
        anchors.fill: parent
        contentHeight: contentCol.height + dp(60)
        contentWidth: width
        clip: true

        Column {
            id: contentCol
            width: parent.width
            spacing: 0

            // ── Hero section ──────────────────────────────────
            Item {
                width: parent.width
                height: dp(280)

                // Glowing circle behind logo
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: -dp(10)
                    width:  dp(160)
                    height: dp(160)
                    radius: dp(80)
                    color:  "transparent"
                    border.color: "#e94560"
                    border.width: dp(1)
                    opacity: 0.25

                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.15; duration: 1800; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 1800; easing.type: Easing.InOutSine }
                    }
                }

                // Logo circle
                Rectangle {
                    id: logoCircle
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: -dp(10)
                    width:  dp(110)
                    height: dp(110)
                    radius: dp(55)
                    color:  "#e94560"
                    opacity: 0

                    Text {
                        anchors.centerIn: parent
                        text: "Q"
                        color: "white"
                        font.pixelSize: dp(52)
                        font.bold: true
                    }

                    SequentialAnimation on scale {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 1.05; duration: 900; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 1.0;  duration: 900; easing.type: Easing.InOutSine }
                    }

                    NumberAnimation on opacity {
                        from: 0; to: 1; duration: 700; running: true
                    }
                }

                // Title
                Column {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: dp(12)
                    spacing: dp(4)
                    opacity: 0

                    NumberAnimation on opacity {
                        from: 0; to: 1; duration: 900; running: true
                    }

                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "QuizMaster"
                        color: "#ffffff"
                        font.pixelSize: dp(34)
                        font.bold: true
                    }

                    AppText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "Challenge Your Mind!"
                        color: "#e94560"
                        font.pixelSize: dp(14)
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
                border.color: "#2a2a45"
                border.width: dp(1)

                Row {
                    anchors.centerIn: parent
                    spacing: dp(24)

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "15"
                            color: "#e94560"
                            font.pixelSize: dp(16)
                            font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Questions"
                            color: "#888"
                            font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(28); color: "#2a2a45" }

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "5"
                            color: "#27ae60"
                            font.pixelSize: dp(16)
                            font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Categories"
                            color: "#888"
                            font.pixelSize: dp(10)
                        }
                    }

                    Rectangle { width: dp(1); height: dp(28); color: "#2a2a45" }

                    Column {
                        spacing: dp(2)
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "15s"
                            color: "#f39c12"
                            font.pixelSize: dp(16)
                            font.bold: true
                        }
                        AppText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: "Per Q"
                            color: "#888"
                            font.pixelSize: dp(10)
                        }
                    }
                }
            }

            Item { width: 1; height: dp(22) }

            // ── Section label ─────────────────────────────────
            AppText {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "CATEGORIES"
                color: "#444466"
                font.pixelSize: dp(11)
                font.bold: true
            }

            Item { width: 1; height: dp(10) }

            // ── Category cards grid ───────────────────────────
            Grid {
                anchors.horizontalCenter: parent.horizontalCenter
                columns: 2
                spacing: dp(10)
                width:   parent.width * 0.88

                Repeater {
                    model: homePage.categories

                    Rectangle {
                        width:  (parent.width - dp(10)) / 2
                        height: dp(72)
                        radius: dp(14)
                        color:  modelData.dark
                        border.color: modelData.color
                        border.width: dp(1)

                        // Skip last item if odd count — center it
                        visible: index < homePage.categories.length

                        Row {
                            anchors.centerIn: parent
                            spacing: dp(10)

                            Text {
                                text: modelData.emoji
                                font.pixelSize: dp(28)
                                anchors.verticalCenter: parent.verticalCenter
                            }

                            Column {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: dp(2)
                                AppText {
                                    text: modelData.name
                                    color: "white"
                                    font.pixelSize: dp(13)
                                    font.bold: true
                                }
                                AppText {
                                    text: modelData.name === "Animals"       ? "2 questions" :
                                          modelData.name === "Countries"     ? "4 questions" :
                                          modelData.name === "Personalities" ? "4 questions" :
                                          modelData.name === "Technology"    ? "2 questions" : "3 questions"
                                    color: modelData.color
                                    font.pixelSize: dp(11)
                                }
                            }
                        }

                        // Press scale effect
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
                width:  parent.width * 0.82
                height: dp(58)
                radius: dp(29)
                color:  "#e94560"

                // Outer glow pulse
                Rectangle {
                    anchors.centerIn: parent
                    width:  parent.width + dp(12)
                    height: parent.height + dp(12)
                    radius: dp(35)
                    color:  "transparent"
                    border.color: "#e94560"
                    border.width: dp(1.5)
                    opacity: 0.4
                    z: -1
                    SequentialAnimation on opacity {
                        running: true; loops: Animation.Infinite
                        NumberAnimation { to: 0.05; duration: 1000; easing.type: Easing.InOutSine }
                        NumberAnimation { to: 0.5;  duration: 1000; easing.type: Easing.InOutSine }
                    }
                }

                Row {
                    anchors.centerIn: parent
                    spacing: dp(10)
                    Text {
                        text: "▶"
                        color: "white"
                        font.pixelSize: dp(16)
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    AppText {
                        text: "Start Quiz"
                        color: "white"
                        font.pixelSize: dp(18)
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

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
