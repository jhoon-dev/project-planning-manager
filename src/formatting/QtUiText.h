#pragma once
#include <QCoreApplication>
#include <QFile>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QVariant>
#include <cstring>

namespace ppm {
enum class UiLanguage { Korean, English };

inline UiLanguage uiLanguage() {
    const auto *app = QCoreApplication::instance();
    return app && app->property("ppmEnglishUi").toBool() ? UiLanguage::English : UiLanguage::Korean;
}

inline const QHash<QByteArray, QByteArray> &englishUiCatalog() {
    static const auto messages = [] {
        QHash<QByteArray, QByteArray> result;
        QFile catalog(":/ppm/i18n/ppm_en.json");
        if (!catalog.open(QIODevice::ReadOnly))
            return result;
        const QJsonObject entries = QJsonDocument::fromJson(catalog.readAll()).object();
        for (auto it = entries.begin(); it != entries.end(); ++it)
            if (it.value().isString())
                result.insert(it.key().toUtf8(), it.value().toString().toUtf8());
        return result;
    }();
    return messages;
}

// Return UTF-8 text with the lifetime of the source literal or the immutable catalog.
inline const char *uiText(const char *source) {
    if (uiLanguage() != UiLanguage::English)
        return source;
    const auto &messages = englishUiCatalog();
    const auto entry = messages.constFind(QByteArray::fromRawData(source, qsizetype(std::strlen(source))));
    return entry == messages.cend() ? source : entry.value().constData();
}
} // namespace ppm
