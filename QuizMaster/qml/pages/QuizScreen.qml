import Felgo 3.0
import QtQuick 2.0
import QtQuick.Layouts 1.3

Page {
    id: quizPage
    title: ""
    backgroundColor: "#0d0d1a"
    navigationBarHidden: true

    // ── Current category colours (from C++) ───────────────────
    property string catColor:  quizManager.categoryColor(quizManager.currentCategory)
    property string catEmoji:  quizManager.categoryEmoji(quizManager.currentCategory)
    property string catName:   quizManager.currentCategory

    // Update when question changes
    Connections {
        target: quizManager
        onCurrentIndexChanged: {
            quizPage.catColor = quizManager.categoryColor(quizManager.currentCategory)
            quizPage.catEmoji = quizManager.categoryEmoji(quizManager.currentCategory)
            quizPage.catName  = quizManager.currentCategory
        }
        onQuizFinished: {
            navStack.push(Qt.resolvedUrl("ResultScreen.qml"))
        }
    }

    // ── Correct-answer flash overlay ──────────────────────────
    Rectangle {
        id: flashOverlay
        anchors.fill: parent
        color: "#27ae60"
        opacity: 0
        z: 10
        NumberAnimation on opacity {
            id: flashAnim
            from: 0.25; to: 0
            duration: 500
            running: false
        }
    }

    // ── Background with subtle category tint ──────────────────
    Rectangle {
        anchors.fill: parent
        color: "#0d0d1a"

        // Faint top gradient tint matching category
        Rectangle {
            width:  parent.width
            height: parent.height * 0.45
            gradient: Gradient {
                GradientStop { position: 0.0; color: Qt.rgba(
                    parseInt(quizPage.catColor.slice(1,3),16)/255,
                    parseInt(quizPage.catColor.slice(3,5),16)/255,
                    parseInt(quizPage.catColor.slice(5,7),16)/255, 0.18) }
                GradientStop { position: 1.0; color: "transparent" }
            }

            Behavior on gradient {
                // smooth tint change between categories
            }
        }
    }

    // ── Main layout ───────────────────────────────────────────
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: dp(18)
        spacing: dp(10)

        // ── Top bar: back + progress + score ──────────────────
        RowLayout {
            Layout.fillWidth: true

            // Back button
            Rectangle {
                width: dp(36); height: dp(36); radius: dp(18)
                color: "#1e2d45"
                Text {
                    anchors.centerIn: parent
                    text: "←"
                    color: "white"
                    font.pixelSize: dp(18)
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: navStack.pop()
                }
            }

            Item { Layout.fillWidth: true }

            // Progress pill
            Rectangle {
                height: dp(30); radius: dp(15)
                color: "#1e2d45"
                width: progressText.width + dp(24)
                AppText {
                    id: progressText
                    anchors.centerIn: parent
                    text: (quizManager.currentIndex + 1) + " / " + quizManager.totalQuestions
                    color: "#ccc"
                    font.pixelSize: dp(13)
                }
            }

            Item { Layout.fillWidth: true }

            // Score pill
            Rectangle {
                height: dp(30); radius: dp(15)
                color: "#1e2d45"
                width: scoreText.width + dp(24)
                AppText {
                    id: scoreText
                    anchors.centerIn: parent
                    text: "⭐ " + quizManager.score
                    color: quizPage.catColor
                    font.pixelSize: dp(13)
                    font.bold: true
                }
            }
        }

        // ── Countdown bar ─────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: dp(6)
            radius: dp(3)
            color: "#1e2d45"

            Rectangle {
                width: parent.width * (quizManager.timeLeft / 15)
                height: parent.height
                radius: parent.radius
                color: quizManager.timeLeft > 8 ? quizPage.catColor
                     : quizManager.timeLeft > 4 ? "#f39c12"
                     :                            "#e74c3c"
                Behavior on width { NumberAnimation { duration: 850 } }
                Behavior on color { ColorAnimation { duration: 400 } }
            }
        }

        // ── Category banner ───────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: dp(40)
            radius: dp(10)
            color: Qt.rgba(
                parseInt(quizPage.catColor.slice(1,3),16)/255,
                parseInt(quizPage.catColor.slice(3,5),16)/255,
                parseInt(quizPage.catColor.slice(5,7),16)/255, 0.22)
            border.color: quizPage.catColor
            border.width: dp(1)

            Row {
                anchors.centerIn: parent
                spacing: dp(8)
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: quizPage.catEmoji
                    font.pixelSize: dp(18)
                }
                AppText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: quizPage.catName
                    color: quizPage.catColor
                    font.pixelSize: dp(14)
                    font.bold: true
                }
            }

            Behavior on border.color { ColorAnimation { duration: 500 } }
        }

        // ── Question card ─────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: dp(130)
            radius: dp(16)
            color: "#141428"
            border.color: quizPage.catColor
            border.width: dp(1)

            Behavior on border.color { ColorAnimation { duration: 500 } }

            AppText {
                anchors.centerIn: parent
                width: parent.width - dp(32)
                text: quizManager.currentQuestion
                color: "white"
                font.pixelSize: dp(17)
                font.bold: true
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
            }
        }

        // ── Answer buttons ────────────────────────────────────
        Repeater {
            model: quizManager.currentAnswers

            Rectangle {
                id: answerRect
                Layout.fillWidth: true
                Layout.preferredHeight: dp(56)
                radius: dp(12)
                color: (quizManager.answered || quizManager.selectedAnswer >= 0)
                       ? quizManager.answerColor(index)
                       : "#141428"
                border.color: (quizManager.answered || quizManager.selectedAnswer >= 0)
                              ? quizManager.answerColor(index)
                              : quizPage.catColor
                border.width: dp(1)

                Behavior on color       { ColorAnimation { duration: 350 } }
                Behavior on border.color{ ColorAnimation { duration: 350 } }

                Row {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: dp(16)
                    anchors.right: parent.right
                    anchors.rightMargin: dp(16)
                    spacing: dp(12)

                    // Answer letter badge A B C D
                    Rectangle {
                        width: dp(28); height: dp(28); radius: dp(14)
                        color: Qt.rgba(1,1,1,0.08)
                        anchors.verticalCenter: parent.verticalCenter
                        AppText {
                            anchors.centerIn: parent
                            text: ["A","B","C","D"][index]
                            color: "white"
                            font.pixelSize: dp(13)
                            font.bold: true
                        }
                    }

                    AppText {
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width - dp(44)
                        text: modelData
                        color: "white"
                        font.pixelSize: dp(14)
                        wrapMode: Text.WordWrap
                    }
                }

                // Press scale + correct flash
                scale: 1.0
                MouseArea {
                    anchors.fill: parent
                    onPressed:  answerRect.scale = 0.97
                    onReleased: {
                        answerRect.scale = 1.0
                        if (!quizManager.answered) {
                            if (index === quizManager.totalQuestions) return
                            // trigger flash only on correct
                            quizManager.selectAnswer(index)
                        }
                    }
                    onCanceled: answerRect.scale = 1.0
                }
                Behavior on scale { NumberAnimation { duration: 80 } }
            }
        }

        Item { Layout.fillHeight: true }

        // ── Timer text ────────────────────────────────────────
        AppText {
            Layout.alignment: Qt.AlignHCenter
            text: quizManager.timeLeft + "s"
            color: quizManager.timeLeft > 8 ? "#888"
                 : quizManager.timeLeft > 4 ? "#f39c12"
                 :                            "#e74c3c"
            font.pixelSize: dp(13)
        }
    }
}
