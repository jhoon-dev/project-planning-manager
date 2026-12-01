#pragma once
#include "formatting/DiagnosticText.h"
#include "formatting/QtUiText.h"
#include <QString>
namespace ppm {
inline std::string diagnosticArgument(const QString &value) {
    return value.toUtf8().toStdString();
}
inline QString qErrorText(const std::exception &error) {
    const auto language =
        uiLanguage() == UiLanguage::English ? DiagnosticLanguage::English : DiagnosticLanguage::Korean;
    return QString::fromStdString(errorText(error, language));
}
inline QString qDiagnosticText(const Diagnostic &diagnostic) {
    const auto language =
        uiLanguage() == UiLanguage::English ? DiagnosticLanguage::English : DiagnosticLanguage::Korean;
    return QString::fromStdString(formatDiagnostic(diagnostic, language));
}
} // namespace ppm
