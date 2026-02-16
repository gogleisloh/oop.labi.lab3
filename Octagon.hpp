#ifndef OCTAGON_HPP
#define OCTAGON_HPP

#include "Figure.hpp"
#include <array>
#include <utility>

class Octagon : public Figure {
private:
    std::array<std::pair<double, double>, 8> vertices;
    
public:
    Octagon(const std::array<std::pair<double, double>, 8>& verts);
    Octagon() = default;
    
    Octagon(const Octagon& other);
    Octagon(Octagon&& other) noexcept;
    
    // Виртуальные операторы
    Figure& operator=(const Figure& other) override;
    Figure& operator=(Figure&& other) override;
    bool operator==(const Figure& other) const override;
    
    // Невиртуальные операторы
    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;
    bool operator==(const Octagon& other) const;  
    
    void calculateCenter() const override;
    double area() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    
    operator double() const override;
};

#endif 
