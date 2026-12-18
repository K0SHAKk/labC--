#include "DemoDocumentStorage.hpp"

#include <iostream>

std::unique_ptr<Document> DemoDocumentStorage::load(const std::string& path) const {
    // Содержимое файла не читаем: возвращаем пустой демонстрационный документ.
    auto document = std::make_unique<Document>();
    std::cout << "[Demo] Import requested: " << path
              << " (returning an empty document; file not read)\n";
    return document;
}

void DemoDocumentStorage::save(const Document& document, const std::string& path) const {
    std::cout << "[Demo] Export requested: " << path
              << "; shapes: " << document.shapes().size()
              << " (file not written)\n";
}
