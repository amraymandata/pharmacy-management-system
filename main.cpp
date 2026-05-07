#include <QApplication>
#include <QFont>
#include <QIcon>

#include "index.h"
#include "ui/CashierService.h"
#include "ui/MainWindow.h"
#include "ui/PharmacyTheme.h"

int main(int argc, char *argv[])
{
    CashierService service;
    service.ensureDataFiles();
    loadAllIndexes();

    QApplication app(argc, argv);

    /* ── global font ─────────────────────────────────────── */
    QFont appFont("Segoe UI", 10);
    appFont.setStyleStrategy(QFont::PreferAntialias);
    app.setFont(appFont);

    /* ── global theme ────────────────────────────────────── */
    app.setStyleSheet(PharmacyTheme::globalStyleSheet());

    /* ── window icon ─────────────────────────────────────── */
    app.setWindowIcon(QIcon(PharmacyTheme::resolveLogoPath()));

    MainWindow window;
    window.show();

    const int exitCode = app.exec();
    saveAllIndexes();
    return exitCode;
}
