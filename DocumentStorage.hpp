#pragma once

#include <memory>
#include <string>

#include "Document.hpp"

// Интерфейс загрузки и сохранения; конкретный формат определит наследник.
class DocumentStorage {
public:
    virtual ~DocumentStorage() = default;

    // Возвращает владение загруженным документом; при ошибке бросает исключение.
    virtual std::unique_ptr<Document> load(const std::string& path) const = 0;

    // Сохраняет документ, не изменяя его; при ошибке бросает исключение.
    virtual void save(const Document& document, const std::string& path) const = 0;
};
