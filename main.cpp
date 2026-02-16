#include <iostream>
#include "Pentagon.hpp"
#include "Hexagon.hpp"
#include "Octagon.hpp"
#include "Figure.hpp"

double totalArea(Figure** figures, size_t count) {
    double sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += static_cast<double>(*figures[i]);
    }
    return sum;
}

void removeFigure(Figure** figures, size_t& count, size_t index) {
    if (index < count) {
        delete figures[index];
        for (size_t i = index; i < count - 1; i++) {
            figures[i] = figures[i + 1];
        }
        count--;
        std::cout << "Фигура удалена. Осталось: " << count << "\n";
    }
}

int main() {
    const size_t MAX_FIGURES = 100;
    Figure* figures[MAX_FIGURES];
    size_t count = 0;
    
    std::cout << "=== Лабораторная работа 3 ===\n";
    std::cout << "Вариант 14: Пятиугольник, Шестиугольник, Восьмиугольник\n\n";
    
    // Ввод фигур
    std::cout << "Сколько фигур создать?: ";
    std::cin >> count;
    if (count > MAX_FIGURES) count = MAX_FIGURES;
    
    for (size_t i = 0; i < count; i++) {
        std::cout << "\nФигура " << i + 1 << ":\n";
        std::cout << "1 - Пятиугольник (10 чисел)\n";
        std::cout << "2 - Шестиугольник (12 чисел)\n";
        std::cout << "3 - Восьмиугольник (16 чисел)\n";
        std::cout << "Выберите тип: ";
        
        int type;
        std::cin >> type;
        
        Figure* figure = nullptr;
        
        try {
            switch (type) {
                case 1: figure = new Pentagon(); break;
                case 2: figure = new Hexagon(); break;
                case 3: figure = new Octagon(); break;
                default: 
                    std::cout << "Неверный тип, создаю пятиугольник\n";
                    figure = new Pentagon();
            }
            
            std::cout << "Введите координаты вершин: ";
            std::cin >> *figure;
            figures[i] = figure;
            std::cout << "Фигура добавлена\n";
            
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
            delete figure;
            i--; // Повторить ввод
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }
    }
    
    // Вывод всех фигур
    std::cout << "\n=== Все фигуры ===\n";
    for (size_t i = 0; i < count; i++) {
        std::cout << "\nФигура " << i << ":\n";
        std::cout << "Вершины: " << *figures[i] << "\n";
        figures[i]->calculateCenter();
        std::cout << "Площадь: " << static_cast<double>(*figures[i]) << "\n";
    }
    
    // Общая площадь
    std::cout << "\n=== Общая площадь ===\n";
    std::cout << "Общая площадь: " << totalArea(figures, count) << "\n";
    
    // Удаление фигуры
    std::cout << "\n=== Удаление фигуры ===\n";
    std::cout << "Введите индекс для удаления (0-" << count-1 << "): ";
    size_t index;
    std::cin >> index;
    
    removeFigure(figures, count, index);
    
    // Вывод после удаления
    std::cout << "\n=== После удаления ===\n";
    std::cout << "Осталось фигур: " << count << "\n";
    std::cout << "Новая общая площадь: " << totalArea(figures, count) << "\n";
    
    // Очистка памяти
    for (size_t i = 0; i < count; i++) {
        delete figures[i];
    }
    
    std::cout << "\nПрограмма завершена\n";
    return 0;
}
