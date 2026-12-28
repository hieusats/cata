#include <QCloseEvent>
#include <QComboBox>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFontInfo>
#include <QInputMethodEvent>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QShortcut>
#include <QVBoxLayout>
#include <memory>

namespace {
struct Language {
    QString code, nativeName, welcome, profile, intro, language, name, hint;
    QString finish, save, saved, failure, discardQuestion, discard, keep;
    Qt::LayoutDirection direction;
};

const Language languages[] = {
    {"en", "English", "Welcome to Cata", "Your profile", "These settings stay on this device.",
     "Language", "Display name", "Enter a name for this profile", "Finish setup", "Save changes",
     "Profile saved", "Could not save. Check the profile folder and available space.",
     "Discard the unsaved name?", "Discard", "Keep editing", Qt::LeftToRight},
    {"he", "עברית", "ברוכים הבאים ל־Cata", "הפרופיל שלך", "ההגדרות נשמרות במכשיר הזה בלבד.",
     "שפה", "שם תצוגה", "נא להזין שם לפרופיל", "סיום ההגדרה", "שמירת השינויים",
     "הפרופיל נשמר", "השמירה נכשלה. יש לבדוק את תיקיית הפרופיל ואת המקום הפנוי.",
     "לוותר על השם שלא נשמר?", "ויתור", "המשך עריכה", Qt::RightToLeft}
};

class NameField final : public QLineEdit {
    bool composing = false;
    QElapsedTimer committed;

    void inputMethodEvent(QInputMethodEvent *event) override {
        composing = !event->preeditString().isEmpty();
        if (!composing && !event->commitString().isEmpty())
            committed.start();
        else
            committed.invalidate();
        QLineEdit::inputMethodEvent(event);
    }

    void focusOutEvent(QFocusEvent *event) override {
        QLineEdit::focusOutEvent(event);
        composing = false;
        committed.invalidate();
    }

    bool event(QEvent *event) override {
        if (event->type() == QEvent::ShortcutOverride && composing) {
            event->accept();
            return true;
        }
        if (event->type() == QEvent::KeyPress) {
            auto *key = static_cast<QKeyEvent *>(event);
            const bool enter = key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter;
            const bool conversion = committed.isValid() && committed.elapsed() <= 50;
            committed.invalidate();
            if ((enter && (composing || conversion || key->isAutoRepeat())) ||
                (composing && (key->modifiers() & (Qt::ControlModifier | Qt::AltModifier)))) {
                event->accept();
                return true;
            }
        }
        return QLineEdit::event(event);
    }
};

class ProfileWindow final : public QWidget {
    const QString path;
    QString savedName;
    int savedLanguage = 0;
    QLabel *heading = new QLabel(this);
    QLabel *intro = new QLabel(this);
    QLabel *languageLabel = new QLabel(this);
    QComboBox *language = new QComboBox(this);
    QLabel *nameLabel = new QLabel(this);
    NameField *name = new NameField;
    QLabel *status = new QLabel(this);
    QPushButton *save = new QPushButton(this);

    const Language &copy() const { return languages[language->currentIndex()]; }

    void updateAction() {
        const auto text = name->text().trimmed();
        save->setEnabled(!text.isEmpty() && (text != savedName || savedLanguage != language->currentIndex()));
        status->clear();
    }

    void translate() {
        const auto &words = copy();
        setLayoutDirection(words.direction);
        setLocale(QLocale(words.code));
        heading->setText(savedName.isEmpty() ? words.welcome : words.profile);
        setWindowTitle(savedName.isEmpty() ? words.welcome : QStringLiteral("Cata · ") + words.profile);
        intro->setText(words.intro);
        languageLabel->setText(words.language);
        language->setAccessibleName(words.language);
        nameLabel->setText(words.name);
        name->setAccessibleName(words.name);
        name->setAccessibleDescription(words.hint);
        name->setPlaceholderText(words.hint);
        save->setText(savedName.isEmpty() ? words.finish : words.save);
        updateAction();
    }

    bool persist(const QString &confirmedName) {
        const QJsonObject data{{"version", 1}, {"language", copy().code}, {"name", confirmedName},
                               {"geometry", QString::fromLatin1(saveGeometry().toBase64())}};
        const auto bytes = QJsonDocument(data).toJson(QJsonDocument::Compact);
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
            status->setText(copy().failure);
            status->setFocus(Qt::OtherFocusReason);
            return false;
        }
        return true;
    }

    void closeEvent(QCloseEvent *event) override {
        if (name->text().trimmed() != savedName) {
            QMessageBox box(QMessageBox::Question, windowTitle(), copy().discardQuestion,
                            QMessageBox::NoButton, this);
            auto *discard = box.addButton(copy().discard, QMessageBox::DestructiveRole);
            box.setDefaultButton(box.addButton(copy().keep, QMessageBox::RejectRole));
            box.exec();
            if (box.clickedButton() != discard) {
                event->ignore();
                return;
            }
        }
        if (!persist(savedName))
            event->ignore();
    }

    void keyPressEvent(QKeyEvent *key) override {
        if (save->hasFocus() && (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter))
            save->click();
        else
            QWidget::keyPressEvent(key);
    }

public:
    explicit ProfileWindow(const QString &file) : path(file) {
        heading->setObjectName("heading");
        intro->setObjectName("intro");
        language->setObjectName("language");
        name->setObjectName("displayName");
        save->setObjectName("confirm");
        status->setObjectName("status");
        languageLabel->setBuddy(language);
        nameLabel->setBuddy(name);
        for (const auto &words : languages)
            language->addItem(words.nativeName, words.code);
        name->setMaxLength(80);
        intro->setWordWrap(true);
        status->setWordWrap(true);
        status->setFocusPolicy(Qt::ClickFocus);
        auto titleFont = font();
        titleFont.setBold(true);
        titleFont.setPointSizeF(fontInfo().pointSizeF() * 1.65);
        heading->setFont(titleFont);
        auto labelFont = font();
        labelFont.setWeight(QFont::DemiBold);
        languageLabel->setFont(labelFont);
        nameLabel->setFont(labelFont);

        const int unit = fontMetrics().height();
        QWidget *controls[] = {language, name, save};
        for (auto *control : controls)
            control->setMinimumHeight(2 * unit);
        save->setMinimumWidth(9 * unit);
        save->setDefault(true);
        auto *layout = new QVBoxLayout(this);
        layout->setContentsMargins(2 * unit, 2 * unit, 2 * unit, 2 * unit);
        layout->setSpacing(unit / 3);
        layout->addWidget(heading);
        layout->addWidget(intro);
        layout->addSpacing(unit);
        layout->addWidget(languageLabel);
        layout->addWidget(language);
        layout->addSpacing(unit / 2);
        layout->addWidget(nameLabel);
        layout->addWidget(name);
        layout->addSpacing(unit);
        layout->addStretch();
        auto *footer = new QHBoxLayout;
        footer->setSpacing(unit);
        footer->addWidget(status, 1);
        footer->addWidget(save);
        layout->addLayout(footer);
        setMinimumWidth(26 * unit);
        for (const auto &key : {QStringLiteral("Ctrl+W"), QStringLiteral("Ctrl+Q")}) {
            auto *shortcut = new QShortcut(QKeySequence(key), this);
            connect(shortcut, &QShortcut::activated, this, &QWidget::close);
        }
        setTabOrder(language, name);
        setTabOrder(name, save);
        language->setFocus();

        connect(language, &QComboBox::currentIndexChanged, this, &ProfileWindow::translate);
        connect(name, &QLineEdit::textChanged, this, &ProfileWindow::updateAction);
        connect(name, &QLineEdit::returnPressed, save, &QPushButton::click);
        connect(save, &QPushButton::clicked, this, [this] {
            const auto text = name->text().trimmed();
            if (!persist(text))
                return;
            savedName = text;
            savedLanguage = language->currentIndex();
            name->setText(text);
            translate();
            status->setText(copy().saved);
            name->setFocus();
        });
    }

    bool restore() {
        QFileInfo info(path);
        if (info.isSymLink())
            return false;
        if (info.exists()) {
            QFile file(path);
            if (!info.isFile() || info.size() > 16384 || !file.open(QIODevice::ReadOnly))
                return false;
            const auto data = QJsonDocument::fromJson(file.readAll()).object();
            savedName = data.value("name").toString();
            savedLanguage = language->findData(data.value("language").toString());
            const auto geometry = QByteArray::fromBase64(data.value("geometry").toString().toLatin1(),
                                                        QByteArray::AbortOnBase64DecodingErrors);
            if (file.error() != QFile::NoError || data.value("version").toInt() != 1 ||
                !data.value("name").isString() || savedName.size() > name->maxLength() ||
                savedName.trimmed() != savedName || savedLanguage < 0 || !restoreGeometry(geometry))
                return false;
        } else {
            savedLanguage = QLocale::system().language() == QLocale::Hebrew ? 1 : 0;
        }
        language->setCurrentIndex(savedLanguage);
        name->setText(savedName);
        translate();
        if (!info.exists())
            resize(30 * fontMetrics().height(), sizeHint().height());
        return true;
    }
};
}

std::unique_ptr<QWidget> createProfileWindow(const QString &path) {
    auto window = std::make_unique<ProfileWindow>(path);
    if (!window->restore())
        return {};
    return window;
}
