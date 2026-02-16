#include "Octagon.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <algorithm>

Octagon::Octagon(const std::array<std::pair<double, double>, 8>& verts) 
    : vertices(verts) {}

Octagon::Octagon(const Octagon& other) 
    : vertices(other.vertices) {}

Octagon::Octagon(Octagon&& other) noexcept 
    : vertices(std::move(other.vertices)) {
    other.vertices.fill({0.0, 0.0});
}

Figure& Octagon::operator=(const Figure& other) {
    const Octagon* o = dynamic_cast<const Octagon*>(&other);
    if (!o) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = *o;
}

Figure& Octagon::operator=(Figure&& other) {
    Octagon* o = dynamic_cast<Octagon*>(&other);
    if (!o) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = std::move(*o);
}

Octagon& Octagon::operator=(const Octagon& other) {
    if (this != &other) {
        vertices = other.vertices;
    }
    return *this;
}

Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
        other.vertices.fill({0.0, 0.0});
    }
    return *this;
}

bool Octagon::operator==(const Octagon& other) const {
    for (int i = 0; i < 8; i++) {
        if (vertices[i] != other.vertices[i]) return false;
    }
    return true;
}

bool Octagon::operator==(const Figure& other) const {
    const Octagon* o = dynamic_cast<const Octagon*>(&other);
    if (!o) return false;
    return *this == *o;
}

void Octagon::calculateCenter() const {
    double x = 0, y = 0;
    for (const auto& v : vertices) {
        x += v.first;
        y += v.second;
    }
    std::cout << "Центр восьмиугольника: (" 
              << std::fixed << std::setprecision(3)
              << x/8.0 << ", " << y/8.0 << ")" << std::endl;
}

double Octagon::area() const {
    double sum = 0;
    for (size_t i = 0; i < 8; i++) {
        size_t j = (i + 1) % 8;
        sum += vertices[i].first * vertices[j].second - 
               vertices[j].first * vertices[i].second;
    }
    return std::abs(sum) / 2.0;
}

Octagon::operator double() const {
    return area();
}

void Octagon::print(std::ostream& out) const {
    out << std::fixed << std::setprecision(3);
    for (size_t i = 0; i < vertices.size(); i++) {
        out << vertices[i].first << " " << vertices[i].second;
        if (i < vertices.size() - 1) out << " ";
    }
}

void Octagon::read(std::istream& in) {
    for (int i = 0; i < 8; i++) {
        if (!(in >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Ошибка чтения вершины " + std::to_string(i+1));
        }
    }
}
