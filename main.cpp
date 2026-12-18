#include <iostream>
#include <memory>

#include "Circle.hpp"
#include "ConsoleView.hpp"
#include "Document.hpp"
#include "DemoDocumentStorage.hpp"
#include "EditorController.hpp"
#include "Rectangle.hpp"

// Обработчики событий интерфейса собраны в одном файле с main.
// Это обычные функции, имитирующие нажатия кнопок. Обработчик передаёт команду
// контроллеру, но не обращается напрямую к списку фигур документа.
void onNewDocument(EditorController& controller) {
    std::cout << "\n[Command] Create a new empty document.\n";
    controller.newDocument();
}

void onImportDocument(EditorController& controller, const std::string& path) {
    std::cout << "\n[Command] Import document from: " << path << '\n';
    controller.importDocument(path);
}

void onExportDocument(const EditorController& controller, const std::string& path) {
    // Для экспорта достаточно const-ссылки: состояние контроллера не меняется.
    std::cout << "\n[Command] Export document to: " << path << '\n';
    controller.exportDocument(path);
}

void onAddCircle(EditorController& controller) {
    std::cout << "\n[Command] Add a circle.\n";
    // make_unique создаёт объект и сразу связывает его с умным указателем.
    // unique_ptr<Circle> преобразуется в unique_ptr<Shape> с передачей владения.
    controller.addShape(std::make_unique<Circle>());
}

void onAddRectangle(EditorController& controller) {
    std::cout << "\n[Command] Add a rectangle.\n";
    controller.addShape(std::make_unique<Rectangle>());
}

void onRemoveShape(EditorController& controller, std::size_t index) {
    std::cout << "\n[Command] Remove shape at index " << index << ".\n";
    if (!controller.removeShape(index)) {
        std::cout << "Shape not found. Document unchanged.\n";
    }
}

int main() {
    // Модель, представление и хранилище существуют дольше контроллера.
    // Локальные объекты уничтожаются в порядке, обратном порядку создания.
    Document document;
    ConsoleView view;
    DemoDocumentStorage storage;
    EditorController controller(document, view, storage);

    // Имитируем команды пользователя: контроллер меняет модель и обновляет вывод.
    // Меню и настоящий GUI в этом архитектурном макете не реализуются.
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

    std::cout << "\nDemo completed.\n";
    return 0;
}
