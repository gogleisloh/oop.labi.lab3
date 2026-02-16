#include "Hexagon.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <algorithm>

Hexagon::Hexagon(const std::array<std::pair<double, double>, 6>& verts) 
    : vertices(verts) {}

Hexagon::Hexagon(const Hexagon& other) 
    : vertices(other.vertices) {}

Hexagon::Hexagon(Hexagon&& other) noexcept 
    : vertices(std::move(other.vertices)) {
    other.vertices.fill({0.0, 0.0});
}

Figure& Hexagon::operator=(const Figure& other) {
    const Hexagon* h = dynamic_cast<const Hexagon*>(&other);
    if (!h) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = *h;
}

Figure& Hexagon::operator=(Figure&& other) {
    Hexagon* h = dynamic_cast<Hexagon*>(&other);
    if (!h) {
        vertices.fill({0.0, 0.0});
        return *this;
    }
    return *this = std::move(*h);
}

Hexagon& Hexagon::operator=(const Hexagon& other) {
    if (this != &other) {
        vertices = other.vertices;
    }
    return *this;
}

Hexagon& Hexagon::operator=(Hexagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
        other.vertices.fill({0.0, 0.0});
    }
    return *this;
}

bool Hexagon::operator==(const Hexagon& other) const {
    for (int i = 0; i < 6; i++) {
        if (vertices[i] != other.vertices[i]) return false;
    }
    return true;
}

bool Hexagon::operator==(const Figure& other) const {
    const Hexagon* h = dynamic_cast<const Hexagon*>(&other);
    if (!h) return false;
    return *this == *h;
}

void Hexagon::calculateCenter() const {
    double x = 0, y = 0;
    for (const auto& v : vertices) {
        x += v.first;
        y += v.second;
    }
    std::cout << "Центр шестиугольника: (" 
              << std::fixed << std::setprecision(3)
              << x/6.0 << ", " << y/6.0 << ")" << std::endl;
}

double Hexagon::area() const {
    double sum = 0;
    for (size_t i = 0; i < 6; i++) {
        size_t j = (i + 1) % 6;
        sum += vertices[i].first * vertices[j].second - 
               vertices[j].first * vertices[i].second;
    }
    return std::abs(sum) / 2.0;
}

Hexagon::operator double() const {
    return area();
}

void Hexagon::print(std::ostream& out) const {
    out << std::fixed << std::setprecision(3);
    for (size_t i = 0; i < vertices.size(); i++) {
        out << vertices[i].first << " " << vertices[i].second;
        if (i < vertices.size() - 1) out << " ";
    }
}

void Hexagon::read(std::istream& in) {
    for (int i = 0; i < 6; i++) {
        if (!(in >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Ошибка чтения вершины " + std::to_string(i+1));
        }
    }
}
