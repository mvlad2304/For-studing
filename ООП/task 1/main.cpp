#include "BigInt.h"

#include <iostream>

int main() {
    const BigInt a("598659876565834754735644566857260856854027609587675604586540811117645534654895639");
    const BigInt b("-999999999999999999999999999999999999999999999999999999999999999999999999999999999");

    std::cout << "a = " << a << '\n'
              << "b = " << b << '\n'
              << "a + b = " << a + b << '\n'
              << "a - b = " << a - b << '\n'
              << "a * b = " << a * b << '\n'
              << "b / a = " << b / a << '\n'
              << "b % a = " << b % a << '\n';

    BigInt value = -a;
    BigInt next = ++value;
    next += 125;
    next += 500 * value;
    next /= 2;
    std::cout << "Mixed operations: " << next << '\n';

    const BigInt zero;
    if (b < a && !zero && 8000 >= BigInt(42)) {
        std::cout << "Comparisons and logical negation work.\n";
    }
    const std::string text = static_cast<std::string>(a);
    std::cout << "As string: " << text << '\n';
}
