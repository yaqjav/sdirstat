#include "sourcedialog.h"
#include "utils/size_tools.h"
#include "scanning/scanner.h"

#include <cmath>

#include <QApplication>
#include <QFileDialog>
#include <QLabel>
#include <QWidget>
#include <QVBoxLayout>
#include <QtConcurrentRun>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QProgressBar>
#include <QScreen>
#include <QFileIconProvider>

void SourceDialog::showBadChoiceError(const bool choice, const bool folder)
{
    auto* notSelectedError = new QMessageBox(
        QMessageBox::Icon::Warning,
        "Błąd",
        "Nie wybrano opcji skanowania! Wybierz dysk, lub folder.",
        QMessageBox::Ok,
        this
    );

    if (choice == true)
        notSelectedError->setText(
            folder == false
                ? "Nie wybrano dysku! Wybierz dysk."
                : "Nie wybrano folderu! Wybierz folder."
        );

    notSelectedError->show();
}

SourceDialog::SourceDialog(QWidget* parent) : QDialog(parent)
{
    auto const rec = QApplication::screens().first()->geometry();
    auto const screenWidth = rec.width();

    setWindowTitle("Wybierz miejsce skanowania");
    resize(static_cast<int>(static_cast<double>(screenWidth) / 2.5), size().height());

    // layout
    auto* layout = new QVBoxLayout(this);
    auto* label = new QLabel("Wybierz miejsce skanowania");
    auto* radioChoiceDisk = new QRadioButton(this);
    radioChoiceDisk->setText("Dysk");

    diskTree = new QTreeWidget(this);
    diskTree->setColumnCount(5);
    diskTree->setHeaderLabels(
        {
            "Nazwa",
            "Pojemność",
            "Używane",
            "Używane/Pojemność",
            "Używane/Pojemność"
        }
    );

    // ReSharper disable once CppTooWideScope
    const QFileIconProvider iconProvider;
    QList<DiskInfo> disks = listDisks();
    for (const auto& [name, totalBytes, usedBytes] : disks)
    {
        const QString capacity = getSizeWithUnit(totalBytes, 1);
        const QString usedCapacity = getSizeWithUnit(usedBytes, 1);
        const int percent = totalBytes > 0 ? static_cast<int>(usedBytes * 100 / totalBytes) : 0;
        const QString usedPercentage = QString::number(percent) + "%";
        auto* wItem = new QTreeWidgetItem(
            diskTree,
            QStringList{
                name,
                capacity,
                usedCapacity,
                usedPercentage,
                ""
            }
        );

        wItem->setIcon(0, iconProvider.icon(QFileInfo(name)));

        auto* bar = new QProgressBar();
        bar->setRange(0, 100);
        bar->setValue(percent);
        diskTree->setItemWidget(wItem, 4, bar);
    }

    for (int col = 0; col < diskTree->columnCount(); ++col)
        diskTree->resizeColumnToContents(col);

    diskTree->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);

    auto* radioChoiceFolder = new QRadioButton(this);
    radioChoiceFolder->setText("Katalog");

    auto* sublayoutFolder = new QHBoxLayout();
    pathBox = new QLineEdit(this);
    pathBox->setPlaceholderText("Wybierz katalog skanowania");
    exploreButton = new QPushButton(this);
    exploreButton->setText("Przeglądaj");
    sublayoutFolder->addWidget(pathBox);
    sublayoutFolder->addWidget(exploreButton);

    auto* boxBottomLayout = new QHBoxLayout();
    cancelButton = new QPushButton(this);
    cancelButton->setText("Anuluj");
    okButton = new QPushButton(this);
    okButton->setText("Skanuj");
    boxBottomLayout->addWidget(cancelButton);
    boxBottomLayout->addWidget(okButton);

    // set default choices for disk and first one available
    radioChoiceDisk->setChecked(true);
    diskTree->topLevelItem(0)->setSelected(true);

    connect(
        cancelButton, &QPushButton::clicked, this, [this]
        {
            close();
        }
    );

    connect(
        okButton, &QPushButton::clicked, this, [this, radioChoiceDisk, radioChoiceFolder]
        {
            if (radioChoiceDisk->isChecked())
            {
                if (diskTree->selectedItems().empty())
                {
                    showBadChoiceError(true);
                    return;
                }
                chosenPath = diskTree->selectedItems().first()->text(0);
                accept();
            }
            else if (radioChoiceFolder->isChecked())
            {
                if (pathBox->text().isEmpty())
                {
                    showBadChoiceError(true, true);
                    return;
                }
                chosenPath = pathBox->text();
                accept();
            }
            else
            {
                showBadChoiceError();
            }
        }
    );

    connect(
        exploreButton, &QPushButton::clicked, this, [this, radioChoiceFolder, radioChoiceDisk]
        {
            const QString dir = QFileDialog::getExistingDirectory(
                this, "Wybierz katalog skanowania", pathBox->text()
            );
            if (!dir.isEmpty())
            {
                pathBox->setText(dir);
                radioChoiceDisk->setChecked(false);
                radioChoiceFolder->setChecked(true);
            }
        }
    );

    layout->addWidget(label);
    layout->addWidget(radioChoiceDisk);
    layout->addWidget(diskTree);
    layout->addWidget(radioChoiceFolder);
    layout->addLayout(sublayoutFolder);
    layout->addLayout(boxBottomLayout);

    const int maxH = QApplication::screens().first()->availableGeometry().height() * 8 / 10;
    resize(width(), qMin(QDialog::sizeHint().height(), maxH));
}

SourceDialog::~SourceDialog() = default;
