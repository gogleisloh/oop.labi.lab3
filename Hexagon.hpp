#ifndef HEXAGON_HPP
#define HEXAGON_HPP

#include "Figure.hpp"
#include <array>
#include <utility>

class Hexagon : public Figure {
private:
    std::array<std::pair<double, double>, 6> vertices;
    
public:
    Hexagon(const std::array<std::pair<double, double>, 6>& verts);
    Hexagon() = default;
    
    Hexagon(const Hexagon& other);
    Hexagon(Hexagon&& other) noexcept;
    
    Figure& operator=(const Figure& other) override;
    Figure& operator=(Figure&& other) override;
    bool operator==(const Figure& other) const override;
    
    Hexagon& operator=(const Hexagon& other);
    Hexagon& operator=(Hexagon&& other) noexcept;
    bool operator==(const Hexagon& other) const;
    
    void calculateCenter() const override;
    double area() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    
    operator double() const override;
};

#endif 
