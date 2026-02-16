#ifndef PENTAGON_HPP
#define PENTAGON_HPP

#include "Figure.hpp"
#include <array>
#include <utility>

class Pentagon : public Figure {
private:
    std::array<std::pair<double, double>, 5> vertices;
    
public:
    Pentagon(const std::array<std::pair<double, double>, 5>& verts);
    Pentagon() = default;
    
    Pentagon(const Pentagon& other);
    Pentagon(Pentagon&& other) noexcept;
    
    Figure& operator=(const Figure& other) override;
    Figure& operator=(Figure&& other) override;
    bool operator==(const Figure& other) const override;
    
    Pentagon& operator=(const Pentagon& other);
    Pentagon& operator=(Pentagon&& other) noexcept;
    bool operator==(const Pentagon& other) const;  
    
    void calculateCenter() const override;
    double area() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    
    operator double() const override;
};

#endif 
