#pragma once

#include <QString>
#include <QList>
#include <memory>

/**
 * @brief Jeden węzeł drzewa plików: plik albo folder.
 *
 * Folder trzyma dzieci w `children`, plik ma tę listę pustą. Rozmiar folderu to
 * suma rozmiarów wszystkiego, co jest w środku, żeby GUI mogło od razu go pokazać
 * bez liczenia przy każdym rozwinięciu.
 *
 * @example
 * auto node = std::make_shared<FileNode>();
 * node->name = "Dokumenty";
 * node->isDir = true;
 */
struct FileNode
{
    QString name; // sama nazwa, np. "Dokumenty"
    QString path; // pełna ścieżka, np. "C:/Users/Kuba/Dokumenty"
    bool isDir = false;
    qint64 sizeBytes = 0; // plik: jego rozmiar, folder: suma dzieci
    qint64 fileCount = 0; // plik: 1, folder: liczba plików w środku
    QList<std::shared_ptr<FileNode>> children;
};
