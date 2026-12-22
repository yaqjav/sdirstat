#include "demo_tree.h"
#include <functional>

/**
 * @brief Buduje sztuczne drzewo plików do projektowania GUI, zanim skaner będzie gotowy.
 *
 * Dzięki temu widok drzewa można ułożyć na stałych danych, a później podmienić
 * wywołanie `makeDemoTree()` na prawdziwy wynik skanu. Struktura jest ta sama,
 * więc GUI nie zauważy różnicy.
 *
 * @example std::shared_ptr<FileNode> root = makeDemoTree();
 *
 * @return korzeń drzewa ("C:/Demo") z kilkoma folderami, podfolderami i plikami
 */
std::shared_ptr<FileNode> makeDemoTree()
{
    //? 1. Dwa małe pomocniki do dokładania plików i folderów
    auto dir = [](const std::shared_ptr<FileNode>& parent, const QString& name)
    {
        auto node = std::make_shared<FileNode>();
        node->name = name;
        node->path = parent->path + "/" + name;
        node->isDir = true;
        parent->children.append(node);
        return node;
    };
    auto file = [](const std::shared_ptr<FileNode>& parent, const QString& name, const qint64 size)
    {
        auto node = std::make_shared<FileNode>();
        node->name = name;
        node->path = parent->path + "/" + name;
        node->sizeBytes = size;
        node->fileCount = 1;
        parent->children.append(node);
    };

    //? 2. Ręcznie ułożone dane (różne rozmiary, żeby paski procentowe wyglądały ciekawie)
    auto root = std::make_shared<FileNode>();
    root->name = "Demo";
    root->path = "C:/Demo";
    root->isDir = true;

    const auto documents = dir(root, "Dokumenty");
    file(documents, "CV.pdf", 240'000);
    file(documents, "Umowa.docx", 85'000);
    const auto studies = dir(documents, "Studia");
    file(studies, "Cpp_notatki.txt", 12'000);
    file(studies, "Projekt.zip", 48'000'000);

    const auto photos = dir(root, "Zdjecia");
    file(photos, "Wakacje_001.jpg", 4'200'000);
    file(photos, "Wakacje_002.jpg", 3'900'000);
    file(photos, "Rodzina.png", 7'500'000);
    dir(photos, "Puste");

    const auto games = dir(root, "Gry");
    file(games, "gra.exe", 150'000'000);
    file(games, "zapis.sav", 2'000'000);

    file(root, "readme.txt", 1'500);
    file(root, "film.mkv", 1'400'000'000);

    //? 3. Rozmiary i liczniki folderów liczymy od dołu, tak jak zrobi to prawdziwy skaner
    std::function<void(const std::shared_ptr<FileNode>&)> sum = [&sum](const std::shared_ptr<FileNode>& node)
    {
        if (!node->isDir) return;
        for (const auto& child : node->children)
        {
            sum(child);
            node->sizeBytes += child->sizeBytes;
            node->fileCount += child->fileCount;
        }
    };
    sum(root);

    return root;
}
