// Reads lines "a b" (decimal integers) from stdin and prints, per line:
//   a+b a-b a*b a//b a%b a<b a==b same_hash
// where // and % print "-" when b is zero, and same_hash checks that (a - b) + b, which is
// computed through different digits than a, still hashes like a.
#include <pycpp.h>

#include <iostream>
#include <string>

using pycpp::Int;

int main() {
    std::string a_text;
    std::string b_text;
    while (std::cin >> a_text >> b_text) {
        const Int a(a_text);
        const Int b(b_text);
        std::cout << (a + b).to_string() << ' ' << (a - b).to_string() << ' ' << (a * b).to_string() << ' ';
        if (b.is_zero()) {
            std::cout << "- -";
        } else {
            std::cout << (a / b).to_string() << ' ' << (a % b).to_string();
        }
        const Int roundtrip = (a - b) + b;
        std::cout << ' ' << (a < b) << ' ' << (a == b) << ' ' << (roundtrip == a && roundtrip.hash() == a.hash()) << '\n';
    }
    return 0;
}
