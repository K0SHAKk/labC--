#pragma once

class Document;

// Представление: выводит документ в консоль, не владея им.
class ConsoleView {
public:
    void show(const Document& document) const;
};
