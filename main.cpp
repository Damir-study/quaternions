#include <iostream>
#include <cmath>
#include "quaternion.h"

void print_vector(const char* name, const vector& v) {
    std::cout << name << " = ("
              << v.get_x() << ", "
              << v.get_y() << ", "
              << v.get_z() << ")\n";
}

bool close(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

bool check_vector(const vector& v, double x, double y, double z, double eps = 1e-9) {
    return close(v.get_x(), x, eps) &&
           close(v.get_y(), y, eps) &&
           close(v.get_z(), z, eps);
}

int main() {
    const double PI = std::acos(-1.0);

    try {
        // Тест 1
        // a = (1,0,0), ось вращения = (0,0,1), угол = 90 градусов
        // Ожидается: (0,1,0)
        vector a(1, 0, 0);
        vector v(0, 0, 1);
        vector r1 = a.rotate(v, PI / 2.0);

        std::cout << "TEST 1\n";
        print_vector("rotated", r1);
        std::cout << "expected = (0, 1, 0)\n";
        std::cout << (check_vector(r1, 0, 1, 0, 1e-6) ? "PASS\n\n" : "FAIL\n\n");


        // Тест 2
        // Поворот (1,0,0) вокруг z на 180 градусов
        // Ожидается: (-1,0,0)
        vector r2 = a.rotate(v, PI);

        std::cout << "TEST 2\n";
        print_vector("rotated", r2);
        std::cout << "expected = (-1, 0, 0)\n";
        std::cout << (check_vector(r2, -1, 0, 0, 1e-6) ? "PASS\n\n" : "FAIL\n\n");


        // Тест 3
        // Поворот (0,1,0) вокруг x на 90 градусов
        // Ожидается: (0,0,1)
        vector b(0, 1, 0);
        vector axis_x(1, 0, 0);
        vector r3 = b.rotate(axis_x, PI / 2.0);

        std::cout << "TEST 3\n";
        print_vector("rotated", r3);
        std::cout << "expected = (0, 0, 1)\n";
        std::cout << (check_vector(r3, 0, 0, 1, 1e-6) ? "PASS\n\n" : "FAIL\n\n");


        // Тест 4
        // Поворот на 0 градусов должен оставить вектор без изменений
        vector c(2, -3, 5);
        vector axis_y(0, 1, 0);
        vector r4 = c.rotate(axis_y, 0.0);

        std::cout << "TEST 4\n";
        print_vector("rotated", r4);
        std::cout << "expected = (2, -3, 5)\n";
        std::cout << (check_vector(r4, 2, -3, 5, 1e-6) ? "PASS\n\n" : "FAIL\n\n");

        // Тест 5
        // поворот (1,0,0) вокруг оси (2,2,2) на 120 градусов
        // Ожидается: (0,1,0)
        vector d(1, 0, 0);
        vector axis_diag(2, 2, 2);
        vector r5 = d.rotate(axis_diag, 2.0 * PI / 3.0);

        std::cout << "TEST 5\n";
        print_vector("rotated", r5);
        std::cout << "expected = (0, 1, 0)\n";
        std::cout << (check_vector(r5, 0, 1, 0, 1e-6) ? "PASS\n\n" : "FAIL\n\n");

    }
    catch (const std::exception& e) {
        std::cerr << "EXCEPTION: " << e.what() << "\n";
    }

    return 0;
}