#include <iostream>
#include <memory>

#include "Circle.hpp"
#include "ConsoleView.hpp"
#include "Document.hpp"
#include "DemoDocumentStorage.hpp"
#include "EditorController.hpp"
#include "Rectangle.hpp"

// Обработчики событий интерфейса собраны в одном файле с main.
void onNewDocument(EditorController& controller) {
    controller.newDocument();
}

void onImportDocument(EditorController& controller, const std::string& path) {
    controller.importDocument(path);
}

void onExportDocument(const EditorController& controller, const std::string& path) {
    controller.exportDocument(path);
}

void onAddCircle(EditorController& controller) {
    controller.addShape(std::make_unique<Circle>());
}

void onAddRectangle(EditorController& controller) {
    controller.addShape(std::make_unique<Rectangle>());
}

void onRemoveShape(EditorController& controller, std::size_t index) {
    if (!controller.removeShape(index)) {
        std::cout << "Shape index not found\n";
    }
}

int main() {
    // Модель и представление существуют дольше использующего их контроллера.
    Document document;
    ConsoleView view;
    DemoDocumentStorage storage;
    EditorController controller(document, view, storage);

    // Имитируем команды пользователя: контроллер меняет модель и обновляет вывод.
    onNewDocument(controller);
    onAddCircle(controller);
    onAddRectangle(controller);
    onExportDocument(controller, "drawing.txt");

    // Индексы начинаются с нуля: удаляем круг, прямоугольник остаётся.
    onRemoveShape(controller, 0);

    // Несуществующая позиция не должна изменять документ.
    onRemoveShape(controller, 99);

    // Демонстрационный импорт заменяет содержимое пустым документом.
    onImportDocument(controller, "example.txt");

    return 0;
}
