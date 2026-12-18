#include "ConsoleView.hpp"

#include <iostream>

#include "Document.hpp"

void ConsoleView::show(const Document& document) const {
    std::cout << "Document state. Shapes: " << document.shapes().size() << '\n';
    // Для пустого документа выводим понятное сообщение вместо пустого списка.
    if (document.shapes().empty()) {
        std::cout << "  Document is empty.\n";
        return;
    }
    std::size_t index = 0;
    // Ссылка нужна, чтобы не копировать unique_ptr (копирование запрещено).
    // description() вызывает метод Circle или Rectangle через интерфейс Shape.
    for (const auto& shape : document.shapes()) {
        std::cout << "  [" << index++ << "] " << shape->description() << '\n';
    }
}
