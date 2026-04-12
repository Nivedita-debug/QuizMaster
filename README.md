# 🧠 QuizMaster

> A cross-platform quiz app built with **Felgo (Qt/QML)** featuring a six-tier Intellect Level ranking system and animated UI.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Tech Stack](#tech-stack)
- [Project Structure](#project-structure)
- [Intellect Level System](#intellect-level-system)
- [Getting Started](#getting-started)
- [Architecture](#architecture)
- [Key Classes](#key-classes)
- [Unit Testing](#unit-testing)
- [Known Limitations](#known-limitations)
- [Tutorial](#tutorial)

---

## 📖 Overview

**QuizMaster** is a quiz app that challenges users across multiple knowledge domains. After completing a quiz, it reveals the user's **Intellect Level** — from Beginner to Grandmaster — with smooth animations and a star-rating system.

Built with clean **C++ logic / QML presentation** separation and **MISRA C++:2023** compliant backend code.

---

## ✨ Features

| Feature | Description |
|---|---|
| 🎯 Multi-category Quiz | Questions across Science, History, Tech, and more |
| 🏆 Intellect Level System | 6-tier ranking from Beginner → Grandmaster |
| ⭐ Star Rating | 1–6 stars based on score percentage |
| 🎨 Animated UI | Score circle, particle effects, screen transitions |
| 📊 Result Screen | Accuracy stats with animated reveal |
| ✅ Unit Tests | QTest + `QSignalSpy` for async signal verification |

---

## 🛠️ Tech Stack

| Component | Details |
|---|---|
| Framework | **Felgo SDK 3.x** |
| Qt | **Qt 5.15.2** |
| Compiler | **MinGW 32-bit** (Windows) / Clang (macOS) |
| Language (UI) | **QML** |
| Language (Logic) | **C++17** (MISRA C++:2023 compliant) |
| Build System | **qmake** |
| Testing | **QTest** + **QSignalSpy** |

---

## 📁 Project Structure

```
QuizMaster/
├── QuizMaster.pro          # qmake project file
├── main.cpp                # Application entry point
├── src/
│   ├── QuizQuestion.h      # Data model struct
│   ├── Logger.h / .cpp     # Singleton logger
│   ├── QuizManager.h       # Core quiz logic (Q_PROPERTY / Q_INVOKABLE)
│   └── QuizManager.cpp     # State machine, scoring, Intellect Level calc
├── qml/
│   ├── main.qml            # App root — NavigationStack
│   ├── HomeScreen.qml      # Welcome screen
│   ├── QuizScreen.qml      # Questions + answer buttons
│   ├── ResultScreen.qml    # Animated score circle + stars
│   └── IntellectScreen.qml # Intellect Level reveal + particles
├── resources/
│   ├── questions.json      # Quiz question bank
│   └── images/             # Icons and trophy assets
└── tests/
    ├── tst_quizmanager.cpp
    └── tst_logger.cpp
```

---

## 🏅 Intellect Level System

| Score | Level | Stars | Colour |
|---|---|---|---|
| 100% | 🏆 **Grandmaster** | ⭐⭐⭐⭐⭐⭐ | Gold |
| ≥ 80% | 🥇 **Expert** | ⭐⭐⭐⭐⭐ | Green |
| ≥ 60% | 📚 **Scholar** | ⭐⭐⭐⭐ | Blue |
| ≥ 40% | 🎯 **Apprentice** | ⭐⭐⭐ | Purple |
| ≥ 20% | 🌱 **Novice** | ⭐⭐ | Orange |
| < 20% | 🐣 **Beginner** | ⭐ | Red |

---

## 🚀 Getting Started

### Prerequisites

- [Felgo SDK 3.x](https://felgo.com/download)
- Qt 5.15.2 with MinGW 32-bit toolchain (bundled with Felgo)
- Qt Creator (recommended)

### Build & Run

```bash
# Open QuizMaster.pro in Qt Creator, then:
# Build → Build Project  (Ctrl+B)
# Build → Run            (Ctrl+R)

# Or via command line:
qmake QuizMaster.pro
mingw32-make        # Windows
make                # macOS / Linux
```

### Run Tests

```bash
cd tests/
qmake tst_quizmanager.pro && make
./tst_quizmanager -v2
```

---

## 🏗️ Architecture

```
┌──────────────────────────────────────────┐
│           QML Layer (UI)                 │
│  Home → Quiz → Result → IntellectScreen  │
├──────────────────────────────────────────┤
│        QuizManager (C++ Backend)         │
│  Q_PROPERTY bindings + Q_INVOKABLE calls │
├──────────────────────────────────────────┤
│  Logger (singleton) | QuizQuestion (struct) │
└──────────────────────────────────────────┘
```

- All game state lives in `QuizManager` (C++)
- QML screens are purely reactive — bind to properties and respond to signals
- No business logic in QML files

---

## 🔑 Key Classes

### `QuizQuestion`
```cpp
struct QuizQuestion {
    QString     question;
    QStringList options;
    int32_t     correctIndex;  // MISRA Rule 6.9.2 — fixed-width type
    QString     category;
    int32_t     difficulty;
};
```

### `QuizManager`
```cpp
class QuizManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentIndexChanged)
    Q_PROPERTY(int score        READ score        NOTIFY scoreChanged)

public:
    Q_INVOKABLE void startQuiz(int questionCount);
    Q_INVOKABLE void submitAnswer(int selectedIndex); // use int, not int32_t
    Q_INVOKABLE void resetQuiz();
};
```

---

## 🧪 Unit Testing

```cpp
void tst_QuizManager::testSubmitAnswer() {
    QuizManager manager;
    manager.startQuiz(5);

    QSignalSpy spy(&manager, &QuizManager::scoreChanged);
    manager.submitAnswer(0);

    QVERIFY(spy.wait(1000));   // wait up to 1000ms for signal
    QCOMPARE(spy.count(), 1);
}
```

---

## ⚠️ Known Limitations

| Issue | Fix |
|---|---|
| `Q_INVOKABLE` rejects `int32_t` | Use `int` in all `Q_INVOKABLE` signatures |
| `NumberAnimation` has no `delay` in Qt 5 | Use `SequentialAnimation` + `PauseAnimation` |
| Felgo built-in `navigationStack` ID conflicts | Always declare explicit `id: navStack` |
| Async signals missed in tests | Use `QSignalSpy::wait(ms)` instead of direct `QCOMPARE` |

---

## 📚 Tutorial

Full step-by-step developer tutorial on Google Docs:

👉 **[Building QuizMaster with Felgo – A Complete Tutorial](https://docs.google.com/document/d/1D2DeNuN6eFWwqEIdSlUxSzoF37SN1usYCGQ-lmRlr8Q/edit)**

---

<div align="center">
Built with ❤️ using <strong>Felgo + Qt + QML</strong>
</div>
