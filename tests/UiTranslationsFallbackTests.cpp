#include "ui/UiTranslations.h"
#include <QApplication>
#include <QCoreApplication>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QSignalSpy>
#include <QTest>
#include <QTranslator>

// Deliberately link the production installer without its resource bundle to
// exercise a missing/corrupt catalog without a production-only test switch.
int qInitResources_ppm_brand() {
    return 1;
}

class UiTranslationsFallbackTests : public QObject {
    Q_OBJECT
private slots:
    void preferredLanguageFollowsOrderAndFallsBackToEnglish() {
        QCOMPARE(ppm::preferredUiLanguage({"ja-JP", "ko-KR", "en-US"}), ppm::UiLanguage::Korean);
        QCOMPARE(ppm::preferredUiLanguage({"en-GB", "ko-KR"}), ppm::UiLanguage::English);
        QCOMPARE(ppm::preferredUiLanguage({"fr-FR", "ja-JP"}), ppm::UiLanguage::English);
        QCOMPARE(ppm::preferredUiLanguage({}), ppm::UiLanguage::English);
    }
    void missingCatalogKeepsApplicationUsable() {
        QTest::ignoreMessage(QtWarningMsg,
                             "Cannot load the Korean Qt translation catalog; continuing with Qt's default language");
        ppm::installUiTranslations(*qApp, ppm::UiLanguage::Korean);
        QDialogButtonBox buttons(QDialogButtonBox::Close | QDialogButtonBox::Cancel);
        QCOMPARE(buttons.button(QDialogButtonBox::Close)->text(), QString("Close"));
        QSignalSpy rejected(&buttons, &QDialogButtonBox::rejected);
        buttons.button(QDialogButtonBox::Close)->click();
        QCOMPARE(rejected.count(), 1);
        QCOMPARE(QCoreApplication::translate("QPlatformTheme", "Discard"), QString("저장 안 함"));
        ppm::installUiTranslations(*qApp, ppm::UiLanguage::Korean);
        QCOMPARE(qApp->findChildren<QTranslator *>().size(), 2);
    }
};
QTEST_MAIN(UiTranslationsFallbackTests)
#include "UiTranslationsFallbackTests.moc"
