#include "ui/UiTranslations.h"
#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QResource>
#include <QTranslator>
#include <string_view>

static void initializeTranslationResources() {
    Q_INIT_RESOURCE(ppm_brand);
}

namespace {
// Preserve the explicit save decision wording on top of Qt's complete catalog.
class SaveDecisionTranslation final : public QTranslator {
public:
    using QTranslator::QTranslator;
    bool isEmpty() const override {
        return false;
    }
    QString translate(const char *context, const char *source, const char *, int) const override {
        if (!context || !source)
            return {};
        if ((std::string_view(context) == "QCocoaTheme" && std::string_view(source) == "Don't Save") ||
            (std::string_view(context) == "QPlatformTheme" && std::string_view(source) == "Discard"))
            return QString::fromUtf8("저장 안 함");
        return {};
    }
};
} // namespace
namespace ppm {
UiLanguage preferredUiLanguage(const QStringList &preferences) {
    for (const auto &name : preferences) {
        const auto language = QLocale(name).language();
        if (language == QLocale::Korean)
            return UiLanguage::Korean;
        if (language == QLocale::English)
            return UiLanguage::English;
    }
    return UiLanguage::English;
}

void installUiTranslations(QCoreApplication &app) {
    installUiTranslations(app, preferredUiLanguage(QLocale::system().uiLanguages()));
}

void installUiTranslations(QCoreApplication &app, UiLanguage language) {
    if (app.property("ppmEnglishUi").isValid())
        return;
    initializeTranslationResources();
    app.setProperty("ppmEnglishUi", language == UiLanguage::English);
    if (language == UiLanguage::English) {
        if (englishUiCatalog().isEmpty())
            qWarning("Cannot load the English PPM translation catalog; continuing with source text");
        return;
    }
    auto *translator = new QTranslator(&app);
    // A compatible replacement catalog next to the executable takes precedence.
    const auto directory = QDir(QCoreApplication::applicationDirPath()).filePath("translations");
    if (translator->load("qtbase_ko", directory) || translator->load(":/ppm/i18n/qtbase_ko.qm"))
        app.installTranslator(translator);
    else
        qWarning("Cannot load the Korean Qt translation catalog; continuing with Qt's default language");
    app.installTranslator(new SaveDecisionTranslation(&app));
}
} // namespace ppm
