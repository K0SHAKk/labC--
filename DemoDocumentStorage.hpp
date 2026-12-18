#pragma once

#include "DocumentStorage.hpp"

// Демонстрационный макет: сообщает о вызовах, не обращаясь к файлам.
class DemoDocumentStorage : public DocumentStorage {
public:
    std::unique_ptr<Document> load(const std::string& path) const override;
    void save(const Document& document, const std::string& path) const override;
};
