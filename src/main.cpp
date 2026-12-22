#include "ui/mainwindow.h"

#include <QApplication>
#include <QDir>
#include <QIcon>
#include <QMessageBox>

#include <windows.h>
#include <shlobj.h>

/**
 * @brief Grzeczna prośba do Windowsa o więcej władzy.
 *
 * Działający proces nie może sam sobie podnieść uprawnień, więc jedyna opcja to
 * odpalić drugą kopię przez UAC i zamknąć aktualną.
 *
 * @example static bool restartAsAdminIfWanted();
 *
 * @return true, gdy ruszyła kopia z uprawnieniami admina;
 *         false, gdy działamy jako zwykły user.
 */
static bool restartAsAdminIfWanted()
{
    if (IsUserAnAdmin()) return false;

    const auto reply = QMessageBox::question(
        nullptr,
        "SDirStat",
        "Uruchomić program jako administrator?\nBez tego część może zostać pominięta.",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply != QMessageBox::Yes) return false;

    //? Uruchom ponownie jako admin
    const QString exePath = QDir::toNativeSeparators(QApplication::applicationFilePath());
    const HINSTANCE result = ShellExecuteW(
        nullptr,
        L"runas", // to słowo wywołuje okno UAC
        reinterpret_cast<const wchar_t*>(exePath.utf16()),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );

    //? >32 to sukces for some reason
    return reinterpret_cast<INT_PTR>(result) > 32;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    if (restartAsAdminIfWanted()) return 0;

    MainWindow w;
    w.show();
    QApplication::setWindowIcon(QIcon(":/assets/sdirstat.png"));
    return QApplication::exec();
}
