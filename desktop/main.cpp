#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLockFile>
#include <QWidget>
#include <cerrno>
#include <iostream>
#include <memory>
#include <sys/stat.h>
#include <unistd.h>

#ifdef CATA_DESKTOP_TEST
#include <QAccessible>
#include <QComboBox>
#include <QGlyphRun>
#include <QInputMethodEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTextLayout>
#endif

std::unique_ptr<QWidget> createProfileWindow(const QString &path);

namespace {
bool privateDirectory(const QString &path) {
    if (!QDir::isAbsolutePath(path) || path != QDir::cleanPath(path) || path == "/")
        return false;
    const QFileInfo info(path);
    if (info.absoluteDir().canonicalPath() != info.absolutePath() || info.isSymLink())
        return false;
    const auto bytes = QFile::encodeName(path);
    if (::mkdir(bytes.constData(), 0700) != 0 && errno != EEXIST)
        return false;
    struct stat state{};
    return ::lstat(bytes.constData(), &state) == 0 && S_ISDIR(state.st_mode) &&
           state.st_uid == ::geteuid() && (state.st_mode & 0777) == 0700;
}

#ifdef CATA_DESKTOP_TEST
bool accessible(QWidget *widget, QAccessible::Role role, const QString &label) {
    auto *item = QAccessible::queryAccessibleInterface(widget);
    if (!item || item->role() != role || !widget->isVisible() || widget->focusPolicy() == Qt::NoFocus)
        return false;
    const auto name = item->text(QAccessible::Name);
    if (role != QAccessible::ComboBox)
        return name == label;

    const auto selection = qobject_cast<QComboBox *>(widget)->currentText();
    if (widget->accessibleName() != label || item->text(QAccessible::Value) != selection ||
        (name != selection && name != label))
        return false;
    for (const auto &[buddy, relation] : item->relations(QAccessible::Label)) {
        if (relation.testFlag(QAccessible::Label) && buddy->role() == QAccessible::StaticText &&
            buddy->text(QAccessible::Name) == label)
            return true;
    }
    return false;
}

bool readable(const QLabel &label) {
    if (label.text().isEmpty())
        return true;
    if (!label.isVisible() || !label.window()->rect().contains(label.geometry()))
        return false;
    QTextLayout text(label.text(), label.font());
    text.beginLayout();
    qreal height = 0;
    for (auto line = text.createLine(); line.isValid(); line = text.createLine()) {
        line.setLineWidth(label.width());
        if (line.naturalTextWidth() > label.width() || (!label.wordWrap() && height > 0)) {
            text.endLayout();
            return false;
        }
        height += line.height();
    }
    text.endLayout();
    for (const auto &run : text.glyphRuns()) {
        if (run.glyphIndexes().contains(0))
            return false;
    }
    return height > 0 && height <= label.height() + 1;
}

bool exercise(QWidget &window, const QString &action, const QString &image) {
    window.activateWindow();
    if (!QTest::qWaitForWindowExposed(&window) || !QTest::qWaitForWindowActive(&window))
        return false;
    auto *heading = window.findChild<QLabel *>("heading");
    auto *language = window.findChild<QComboBox *>("language");
    auto *name = window.findChild<QLineEdit *>("displayName");
    auto *save = window.findChild<QPushButton *>("confirm");
    auto *status = window.findChild<QLabel *>("status");
    if (!heading || !language || !name || !save || !status || !language->hasFocus())
        return false;

    const bool restored = action == "restore";
    const bool hebrew = restored || action == "hebrew";
    const QSize resized(window.minimumWidth() + 84, window.fontMetrics().height() * 27);
    if (!heading->isVisible() || save->isEnabled() ||
        (!restored && (!name->text().isEmpty() || heading->text() !=
            (hebrew ? "ברוכים הבאים ל־Cata" : "Welcome to Cata"))))
        return false;
    if (action == "rtl" || action == "save")
        QTest::keyClick(language, Qt::Key_Down);
    const bool rtl = hebrew || action == "rtl" || action == "save";
    if (window.isRightToLeft() != rtl || language->currentText() != (rtl ? "עברית" : "English") ||
        !accessible(language, QAccessible::ComboBox, rtl ? "שפה" : "Language") ||
        !accessible(name, QAccessible::EditableText, rtl ? "שם תצוגה" : "Display name") ||
        !accessible(save, QAccessible::Button, restored ? "שמירת השינויים" : rtl ? "סיום ההגדרה" : "Finish setup"))
        return false;
    if (!restored && heading->text() != (rtl ? "ברוכים הבאים ל־Cata" : "Welcome to Cata"))
        return false;
    if (restored && (window.size() != resized || name->text() != "Ada" || heading->text() != "הפרופיל שלך"))
        return false;

    if (action == "ime" || action == "save") {
        QTest::keyClick(language, Qt::Key_Tab);
        if (!name->hasFocus())
            return false;
        if (action == "ime") {
            QTest::keyClicks(name, "A");
            QInputMethodEvent preedit(QStringLiteral("shalom"), {});
            QApplication::sendEvent(name, &preedit);
            QTest::keyClick(name, Qt::Key_Return);
            QTest::keyClick(name, Qt::Key_W, Qt::ControlModifier);
            if (!window.isVisible() || name->text() != "A" || !status->text().isEmpty())
                return false;
            QSignalSpy edits(name, &QLineEdit::textEdited);
            QInputMethodEvent commit;
            commit.setCommitString(QStringLiteral("שלום"));
            QApplication::sendEvent(name, &commit);
            QTest::keyClick(name, Qt::Key_Return);
            if (edits.count() != 1 || name->text() != "Aשלום" || heading->text() != "Welcome to Cata" ||
                !save->isEnabled() || !status->text().isEmpty())
                return false;
        } else {
            QTest::keyClicks(name, "Ada");
            QTest::keyClick(name, Qt::Key_Backtab);
            if (!language->hasFocus())
                return false;
            QTest::keyClick(language, Qt::Key_Tab);
            QTest::keyClick(name, Qt::Key_Tab);
            if (!save->hasFocus())
                return false;
            QTest::keyClick(save, Qt::Key_Space);
            if (heading->text() != "הפרופיל שלך" || status->text() != "הפרופיל נשמר" || save->isEnabled())
                return false;
            window.resize(resized);
        }
    }

    QApplication::processEvents();
    for (auto *label : window.findChildren<QLabel *>()) {
        if (!readable(*label))
            return false;
    }
    if (save->width() < save->sizeHint().width() || (save->x() < name->geometry().center().x()) != rtl)
        return false;
    const auto pixels = window.grab();
    if (pixels.isNull() || pixels.width() < window.width() || pixels.height() < window.height())
        return false;
    if (!image.isEmpty()) {
        QFile capture(image);
        if (!capture.open(QIODevice::WriteOnly | QIODevice::NewOnly) || !pixels.save(&capture, "PNG") ||
            !capture.flush()) {
            std::cerr << "Choose a new PNG path in a writable directory.\n";
            return false;
        }
    }
    if (action == "ime") {
        QTest::keyClick(name, Qt::Key_Return);
        if (status->text() != "Profile saved" || name->text() != "Aשלום" || save->isEnabled())
            return false;
    }
    return true;
}
#endif
}

int main(int argc, char **argv) {
    ::umask(0077);
    QApplication app(argc, argv);
    app.setApplicationName("cata-desktop");
    app.setApplicationDisplayName("Cata");
    const auto args = app.arguments();
    QString directory;
#ifdef CATA_DESKTOP_TEST
    std::unique_ptr<QTemporaryDir> fixture;
    const bool measure = args.size() == 2 && args.at(1) == "--measure";
    QString action, image;
    if (measure) {
        fixture = std::make_unique<QTemporaryDir>();
        if (!fixture->isValid())
            return 5;
        directory = fixture->path();
        action = "setup";
        std::cout << "ready" << std::endl;
        std::string request;
        if (!std::getline(std::cin, request) || request != "go")
            return 2;
    } else {
        const QStringList choices{"setup", "rtl", "hebrew", "ime", "save", "restore"};
        if ((args.size() != 4 && args.size() != 5) || args.at(1) != "--profile" || !choices.contains(args.at(3))) {
            std::cerr << "Use --profile DIR setup|rtl|hebrew|ime|save|restore [PNG] or --measure\n";
            return 2;
        }
        directory = args.at(2);
        action = args.at(3);
        image = args.value(4);
    }
#else
    if (args.size() != 3 || args.at(1) != "--profile") {
        std::cerr << "Use cata-desktop --profile /absolute/private/directory\n";
        return 2;
    }
    directory = args.at(2);
#endif
    if (!privateDirectory(directory)) {
        std::cerr << "Use a private profile directory with mode 0700 under an existing trusted parent.\n";
        return 5;
    }
    QLockFile lock(directory + "/desktop.lock");
    lock.setStaleLockTime(0);
    if (!lock.tryLock()) {
        std::cerr << "Cannot lock this profile. Close other windows using it and check permissions.\n";
        return 5;
    }
    auto window = createProfileWindow(directory + "/window.json");
    if (!window) {
        std::cerr << "Cannot read window.json. Choose a new profile or restore a valid snapshot.\n";
        return 5;
    }
    window->show();
#ifdef CATA_DESKTOP_TEST
    if (!exercise(*window, action, image)) {
        std::cerr << "Window check failed: " << action.toStdString() << '\n';
        return 1;
    }
    if (measure)
        std::cout << "done 1 0 setup.en" << std::endl;
    auto *focus = QApplication::focusWidget();
    if (!focus)
        return 1;
    QTest::keyClick(focus, Qt::Key_W, Qt::ControlModifier);
    if (window->isVisible())
        return 1;
    if (!measure)
        std::cout << action.toStdString() << " passed\n";
    return 0;
#else
    return app.exec();
#endif
}
