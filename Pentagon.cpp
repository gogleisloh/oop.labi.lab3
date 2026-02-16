#include "Pentagon.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <algorithm>

Pentagon::Pentagon(const std::array<std::pair<double, double>, 5>& verts) 
    : vertices(verts) {}

Pentagon::Pentagon(const Pentagon& other) 
    : vertices(other.vertices) {}

Pentagon::Pentagon(Pentagon&& other) noexcept 
    : vertices(std::move(other.vertices)) {
    other.vertices.fill({0.0, 0.0});
}

Figure& Pentagon::operator=(const Figure& other) {
    const Pentagon* p = dynamic_cast<const Pentagon*>(&other);
    if (!p) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = *p;
}

Figure& Pentagon::operator=(Figure&& other) {
    Pentagon* p = dynamic_cast<Pentagon*>(&other);
    if (!p) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = std::move(*p);
}

Pentagon& Pentagon::operator=(const Pentagon& other) {
    if (this != &other) {
        vertices = other.vertices;
    }
    return *this;
}

Pentagon& Pentagon::operator=(Pentagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
        other.vertices.fill({0.0, 0.0});
    }
    return *this;
}

bool Pentagon::operator==(const Figure& other) const {
    const Pentagon* p = dynamic_cast<const Pentagon*>(&other);
    if (!p) return false;
    
    return *this == *p;
}

bool Pentagon::operator==(const Pentagon& other) const {
    for (int i = 0; i < 5; i++) {
        if (vertices[i] != other.vertices[i]) return false;
    }
    return true;
}

void Pentagon::calculateCenter() const {
    double x = 0, y = 0;
    for (const auto& v : vertices) {
        x += v.first;
        y += v.second;
    }
    std::cout << "Центр пятиугольника: (" 
              << std::fixed << std::setprecision(3)
              << x/5.0 << ", " << y/5.0 << ")" << std::endl;
}

double Pentagon::area() const {
    double sum = 0;
    for (size_t i = 0; i < 5; i++) {
        size_t j = (i + 1) % 5;
        sum += vertices[i].first * vertices[j].second - 
               vertices[j].first * vertices[i].second;
    }
    return std::abs(sum) / 2.0;
}

Pentagon::operator double() const {
    return area();
}

void Pentagon::print(std::ostream& out) const {
    out << std::fixed << std::setprecision(3);
    for (size_t i = 0; i < vertices.size(); i++) {
        out << vertices[i].first << " " << vertices[i].second;
        if (i < vertices.size() - 1) out << " ";
    }
}

void Pentagon::read(std::istream& in) {
    for (int i = 0; i < 5; i++) {
        if (!(in >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Ошибка чтения вершины " + std::to_string(i+1));
        }
    }
}
