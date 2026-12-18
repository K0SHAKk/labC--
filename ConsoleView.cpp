#include "ConsoleView.hpp"

#include <iostream>

#include "Document.hpp"

void ConsoleView::show(const Document& document) const {
    std::cout << "Document:\n";
    for (const auto& shape : document.shapes()) {
        std::cout << "  " << shape->description() << '\n';
    }
}
