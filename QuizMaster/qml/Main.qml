import Felgo 3.0
import QtQuick 2.0
import QuizApp 1.0
import "pages"

App {
    // licenseKey: "<generate one from https://felgo.com/licenseKey>"

    // Single QuizManager instance shared across all screens
    QuizManager {
        id: quizManager
    }

    NavigationStack {
        id: navStack
        initialPage: HomeScreen { }
    }
}
