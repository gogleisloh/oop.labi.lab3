#include <gtest/gtest.h>
#include <sstream>
#include <cmath>
#include <typeinfo>
#include "Pentagon.hpp"
#include "Hexagon.hpp"
#include "Octagon.hpp"

std::array<std::pair<double, double>, 5> createRegularPentagon(double cx = 0.0, double cy = 0.0, double r = 1.0) {
    std::array<std::pair<double, double>, 5> verts;
    for (int i = 0; i < 5; i++) {
        double angle = 2.0 * M_PI * i / 5.0;
        verts[i] = {cx + r * std::cos(angle), cy + r * std::sin(angle)};
    }
    return verts;
}

std::array<std::pair<double, double>, 6> createRegularHexagon(double cx = 0.0, double cy = 0.0, double r = 1.0) {
    std::array<std::pair<double, double>, 6> verts;
    for (int i = 0; i < 6; i++) {
        double angle = 2.0 * M_PI * i / 6.0;
        verts[i] = {cx + r * std::cos(angle), cy + r * std::sin(angle)};
    }
    return verts;
}

std::array<std::pair<double, double>, 8> createRegularOctagon(double cx = 0.0, double cy = 0.0, double r = 1.0) {
    std::array<std::pair<double, double>, 8> verts;
    for (int i = 0; i < 8; i++) {
        double angle = 2.0 * M_PI * i / 8.0;
        verts[i] = {cx + r * std::cos(angle), cy + r * std::sin(angle)};
    }
    return verts;
}


TEST(PentagonTest, DefaultConstructor) {
    Pentagon p;
    SUCCEED();
}

TEST(PentagonTest, ConstructorWithVertices) {
    auto verts = createRegularPentagon(0.0, 0.0, 2.0);
    Pentagon p(verts);
    
    EXPECT_GT(p.area(), 0);
}

TEST(PentagonTest, AreaCalculation) {
    auto verts = createRegularPentagon(0.0, 0.0, 1.0);
    Pentagon p(verts);
    
    double expected = 2.377641290737884;
    EXPECT_NEAR(p.area(), expected, 1e-6);
}

TEST(PentagonTest, OperatorDouble) {
    auto verts = createRegularPentagon(0.0, 0.0, 1.0);
    Pentagon p(verts);
    
    double area1 = p.area();
    double area2 = static_cast<double>(p);
    double area3 = p; 
    EXPECT_NEAR(area1, area2, 1e-9);
    EXPECT_NEAR(area1, area3, 1e-9);
}

TEST(PentagonTest, ReadAndWriteOperators) {
    std::stringstream ss;
    for (int i = 0; i < 5; i++) {
        ss << i << " " << i << " ";
    }
    
    Pentagon p;
    EXPECT_NO_THROW(ss >> p);
    
    std::stringstream out;
    out << p;
    std::string output = out.str();
    
    EXPECT_FALSE(output.empty());
}

TEST(PentagonTest, CalculateCenterOutput) {
    auto verts = createRegularPentagon(5.0, 3.0, 2.0);
    Pentagon p(verts);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    p.calculateCenter();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    EXPECT_TRUE(output.find("Центр") != std::string::npos);
    EXPECT_TRUE(output.find("5.000") != std::string::npos);  
    EXPECT_TRUE(output.find("3.000") != std::string::npos);  
}

TEST(PentagonTest, CopyConstructorAndAssignment) {
    auto verts = createRegularPentagon(1.0, 2.0, 3.0);
    Pentagon p1(verts);
    Pentagon p2 = p1;  
    
    EXPECT_TRUE(p1 == p2);
    
    Pentagon p3;
    p3 = p1;  
    EXPECT_TRUE(p1 == p3);
}

TEST(PentagonTest, MoveOperations) {
    auto verts = createRegularPentagon(1.0, 2.0, 3.0);
    Pentagon p1(verts);
    Pentagon p2 = std::move(p1);  
    
    Pentagon p3(verts);
    EXPECT_TRUE(p2 == p3);
    
    Pentagon p4;
    p4 = std::move(p2);  
    EXPECT_TRUE(p3 == p4);
}

TEST(PentagonTest, EqualityOperator) {
    auto verts1 = createRegularPentagon(0.0, 0.0, 1.0);
    auto verts2 = createRegularPentagon(0.0, 0.0, 1.0);
    auto verts3 = createRegularPentagon(1.0, 1.0, 2.0);
    
    Pentagon p1(verts1);
    Pentagon p2(verts2);
    Pentagon p3(verts3);
    
    EXPECT_TRUE(p1 == p2);   
    EXPECT_FALSE(p1 == p3);  
}


TEST(HexagonTest, BasicArea) {
    auto verts = createRegularHexagon(0.0, 0.0, 1.0);
    Hexagon h(verts);
    
    double expected = 2.598076211353316;
    EXPECT_NEAR(h.area(), expected, 1e-6);
}

TEST(HexagonTest, OperatorDouble) {
    auto verts = createRegularHexagon(0.0, 0.0, 2.0);
    Hexagon h(verts);
    
    double area1 = h.area();
    double area2 = static_cast<double>(h);
    
    EXPECT_NEAR(area1, area2, 1e-9);
}

TEST(HexagonTest, ReadFromStream) {
    std::stringstream ss;
    auto verts = createRegularHexagon(0.0, 0.0, 1.0);
    for (const auto& v : verts) {
        ss << v.first << " " << v.second << " ";
    }
    
    Hexagon h;
    EXPECT_NO_THROW(ss >> h);
    EXPECT_GT(h.area(), 0);
}

TEST(HexagonTest, CalculateCenter) {
    auto verts = createRegularHexagon(3.0, 4.0, 1.0);
    Hexagon h(verts);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    h.calculateCenter();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    EXPECT_TRUE(output.find("Центр") != std::string::npos);
    EXPECT_TRUE(output.find("3.000") != std::string::npos);
    EXPECT_TRUE(output.find("4.000") != std::string::npos);
}


TEST(OctagonTest, BasicArea) {
    auto verts = createRegularOctagon(0.0, 0.0, 1.0);
    Octagon o(verts);
    
    double expected = 2.8284271247461903;
    EXPECT_NEAR(o.area(), expected, 1e-6);
}

TEST(OctagonTest, ReadAndWrite) {
    std::stringstream ss;
    auto verts = createRegularOctagon(0.0, 0.0, 1.0);
    for (const auto& v : verts) {
        ss << v.first << " " << v.second << " ";
    }
    
    Octagon o;
    EXPECT_NO_THROW(ss >> o);
    
    std::stringstream out;
    out << o;
    EXPECT_FALSE(out.str().empty());
}

TEST(OctagonTest, OperatorDouble) {
    auto verts = createRegularOctagon(0.0, 0.0, 1.5);
    Octagon o(verts);
    
    double area1 = o.area();
    double area2 = static_cast<double>(o);
    
    EXPECT_NEAR(area1, area2, 1e-9);
}


TEST(PolymorphismTest, FigurePointerOperations) {
    const size_t N = 3;
    Figure* figures[N];
    
    figures[0] = new Pentagon(createRegularPentagon(0, 0, 1));
    figures[1] = new Hexagon(createRegularHexagon(1, 1, 2));
    figures[2] = new Octagon(createRegularOctagon(2, 2, 3));
    
    for (size_t i = 0; i < N; i++) {
        EXPECT_GT(static_cast<double>(*figures[i]), 0);
        
        std::stringstream out;
        out << *figures[i];
        EXPECT_FALSE(out.str().empty());
        
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        figures[i]->calculateCenter();
        std::cout.rdbuf(old);
        EXPECT_TRUE(buffer.str().find("Центр") != std::string::npos);
    }
    
    double total = 0;
    for (size_t i = 0; i < N; i++) {
        total += static_cast<double>(*figures[i]);
    }
    EXPECT_GT(total, 0);
    
    for (size_t i = 0; i < N; i++) {
        delete figures[i];
    }
}

TEST(PolymorphismTest, OperatorInputThroughBasePointer) {
    Figure* fig = new Pentagon();
    std::stringstream ss;
    
    auto verts = createRegularPentagon(0, 0, 1);
    for (const auto& v : verts) {
        ss << v.first << " " << v.second << " ";
    }
    
    EXPECT_NO_THROW(ss >> *fig);
    EXPECT_GT(static_cast<double>(*fig), 0);
    
    delete fig;
}


TEST(ExceptionTest, PentagonIncompleteRead) {
    Pentagon p;
    std::stringstream ss("0 0 1 0 1 1"); 
    
    EXPECT_ANY_THROW(ss >> p);
    EXPECT_TRUE(ss.fail());
}

TEST(ExceptionTest, HexagonIncompleteRead) {
    Hexagon h;
    std::stringstream ss("0 0 1 0 1 1 0 1"); 
    
    EXPECT_ANY_THROW(ss >> h);
    EXPECT_TRUE(ss.fail());
}

TEST(ExceptionTest, OctagonIncompleteRead) {
    Octagon o;
    std::stringstream ss("0 0 1 0 1 1 0 1 2 0"); 
    EXPECT_ANY_THROW(ss >> o);
    EXPECT_TRUE(ss.fail());
}

TEST(ExceptionTest, CrossTypeAssignment) {
    auto pent_verts = createRegularPentagon(0, 0, 1);
    auto hex_verts = createRegularHexagon(0, 0, 1);
    
    Pentagon p(pent_verts);
    Hexagon h(hex_verts);
    
    EXPECT_THROW(p = h, std::bad_cast);
    EXPECT_THROW(h = p, std::bad_cast);
}

TEST(ExceptionTest, InvalidStreamState) {
    Pentagon p;
    std::stringstream ss;
    
    ss.setstate(std::ios::failbit);
    
    EXPECT_ANY_THROW(ss >> p);
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
