#pragma once
#include "formatting/QtUiText.h"
#include <QStringList>
class QCoreApplication;
namespace ppm {
UiLanguage preferredUiLanguage(const QStringList &preferences);
void installUiTranslations(QCoreApplication &);
void installUiTranslations(QCoreApplication &, UiLanguage);
} // namespace ppm
