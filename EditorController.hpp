#pragma once

#include <cstddef>
#include <memory>
#include <string>

#include "Shape.hpp"

class Document;
class ConsoleView;
class DocumentStorage;

// Связывает команды пользователя, модель документа и представление.
class EditorController {
public:
    EditorController(Document& document, const ConsoleView& view,
                     const DocumentStorage& storage);
    void newDocument();
    void importDocument(const std::string& path);
    void exportDocument(const std::string& path) const;
    void addShape(std::unique_ptr<Shape> shape);
    bool removeShape(std::size_t index);

private:
    Document& document_;
    const ConsoleView& view_;
    const DocumentStorage& storage_;
};
