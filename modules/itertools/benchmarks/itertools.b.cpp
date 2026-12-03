#include <iostream>

#include "pyish.h"
#include "itertools.h"

int main() {
    auto it = pyish::itertools::count(1, 1);
    std::cout << pyish::next(it).as<pyish::Int>().to_string() << '\n';
    return 0;
}
