import Felgo 3.0
import QtQuick 2.0
import QuizApp 1.0
import "pages"

App {
    // licenseKey: "<generate one from https://felgo.com/licenseKey>"

    QuizManager {
        id: quizManager
    }

    // ── Handle quiz completion here where navStack is always in scope ──
    Connections {
        target: quizManager
        onQuizFinished: {
            navStack.push(Qt.resolvedUrl("pages/ResultScreen.qml"))
        }
    }

    NavigationStack {
        id: navStack
        initialPage: HomeScreen { }
    }
}
