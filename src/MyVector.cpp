//CS372 Midterm Exam Question 2
//Authored by: Jayson Hamilton
//Assisted by: Chatgpt and Replit

#include <iostream>
#include "MyVector.hpp"

int main() {
    Vector v;
    for (int i = 1; i <= 5; ++i) v.push_back(i);

    // range-based for (uses begin/end)
    for (int x : v) std::cout << x << ' ';
    std::cout << "\n";

    // manual iteration
    for (auto it = v.begin(); it != v.end(); ++it) {
        *it *= 10;            // dereference works as lvalue
    }
    for (auto cit = v.cbegin(); cit != v.cend(); cit++) {
        std::cout << *cit << ' ';
    }
    std::cout << "\n";
}
