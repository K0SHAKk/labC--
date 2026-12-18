#include "DemoDocumentStorage.hpp"

#include <iostream>

std::unique_ptr<Document> DemoDocumentStorage::load(const std::string& path) const {
    // Содержимое файла не читаем: возвращаем пустой демонстрационный документ.
    auto document = std::make_unique<Document>();
    std::cout << "[Demo] Import from: " << path
              << ". File not read; current document replaced with an empty one.\n";
    // При возврате локального unique_ptr владение передаётся автоматически.
    // Ручной delete и std::move в return здесь не нужны.
    return document;
}

void DemoDocumentStorage::save(const Document& document, const std::string& path) const {
    // Только демонстрация экспорта: данные документа читаем, но файл не создаём.
    std::cout << "[Demo] Export to: " << path
              << ". Shapes to save: " << document.shapes().size()
              << ". File not written; document unchanged.\n";
}
