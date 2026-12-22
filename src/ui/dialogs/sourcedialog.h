#pragma once

#include <QDialog>
#include <QRadioButton>
#include <QTreeWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QDialogButtonBox>

class SourceDialog : public QDialog
{
public:
    explicit SourceDialog(QWidget* parent = nullptr);
    ~SourceDialog() override;

    /**
     * @brief Oddaje ścieżkę, którą użytkownik wybrał w dialogu (dysk albo katalog).
     *
     * Dialog sam niczego nie skanuje, bo nie ma dostępu do scanWatcher ani paska
     * statusu (to pola MainWindow). Dlatego tylko zapamiętuje wybór, a okno główne
     * odczytuje go tą metodą po zamknięciu dialogu.
     *
     * @example
     * SourceDialog dialog(this);
     * if (dialog.exec() == QDialog::Accepted)
     *     QString path = dialog.selectedPath();
     *
     * //? 1. Po kliknięciu "OK" lambda zapisuje wybór do chosenPath
     * //? 2. Okno główne wywołuje selectedPath() i uruchamia skan
     *
     * @return wybrana ścieżka, pusta jeśli dialog zamknięto bez zatwierdzenia
     */
    [[nodiscard]] QString selectedPath() const { return chosenPath; }
private:
    QString chosenPath;
    QRadioButton* choiceRadio{};
    QTreeWidget* diskTree = nullptr;
    QLineEdit* pathBox = nullptr;
    QPushButton* exploreButton = nullptr;
    QPushButton* okButton = nullptr;
    QPushButton* cancelButton = nullptr;
    QDialogButtonBox* confirmButtons{};

    void showBadChoiceError(bool choice = false, bool folder = false) ;
};
