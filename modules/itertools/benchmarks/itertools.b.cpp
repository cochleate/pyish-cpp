#include <iostream>

#include "pycpp.h"
#include "itertools.h"

int main() {
    auto it = pycpp::itertools::count(1, 1);
    std::cout << pycpp::next(it).as<pycpp::Int>().to_string() << '\n';
    return 0;
}
