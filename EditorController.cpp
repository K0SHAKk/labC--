#include "EditorController.hpp"

#include <utility>
#include <stdexcept>

#include "ConsoleView.hpp"
#include "Document.hpp"
#include "DocumentStorage.hpp"

EditorController::EditorController(Document& document, const ConsoleView& view,
                                   const DocumentStorage& storage)
    : document_(document), view_(view), storage_(storage) {
}

void EditorController::importDocument(const std::string& path) {
    auto loadedDocument = storage_.load(path);
    if (!loadedDocument) {
        throw std::runtime_error("Storage returned an empty document pointer");
    }
    // Заменяем содержимое модели, сохраняя сам объект и ссылки на него.
    document_ = std::move(*loadedDocument);
    view_.show(document_);
}

void EditorController::exportDocument(const std::string& path) const {
    storage_.save(document_, path);
}

void EditorController::newDocument() {
    document_.clear();
    view_.show(document_);
}

void EditorController::addShape(std::unique_ptr<Shape> shape) {
    document_.addShape(std::move(shape));
    view_.show(document_);
}

bool EditorController::removeShape(std::size_t index) {
    if (!document_.removeShape(index)) {
        return false;
    }
    view_.show(document_);
    return true;
}
