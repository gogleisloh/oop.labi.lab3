#ifndef FIGURE_HPP
#define FIGURE_HPP

#include <iostream>

class Figure {
public:
    virtual ~Figure() = default;
    
    virtual void calculateCenter() const = 0;
    
    virtual double area() const = 0;
    
    virtual void print(std::ostream& out) const = 0;
    
    virtual void read(std::istream& in) = 0;
    
    virtual operator double() const = 0;
    
    virtual Figure& operator=(const Figure& other) = 0;
    virtual Figure& operator=(Figure&& other) = 0;
    virtual bool operator==(const Figure& other) const = 0;
};

std::ostream& operator<<(std::ostream& out, const Figure& figure);
std::istream& operator>>(std::istream& in, Figure& figure);

#endif
