#include "Document.hpp"

#include <stdexcept>
#include <utility>

void Document::clear() {
    shapes_.clear();
}

void Document::addShape(std::unique_ptr<Shape> shape) {
    if (!shape) {
        throw std::invalid_argument("Cannot add an empty shape");
    }
    shapes_.push_back(std::move(shape));
}

bool Document::removeShape(std::size_t index) {
    if (index >= shapes_.size()) {
        return false;
    }
    shapes_.erase(shapes_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

const std::vector<std::unique_ptr<Shape>>& Document::shapes() const {
    return shapes_;
}
