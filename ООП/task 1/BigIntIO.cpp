/*
Вывод числа. Превращает BigInt в std::string и 
позволяет писать std::cout << число
*/

#include "BigInt.h"

#include <ostream>

BigInt::operator std::string() const {
    if (size_ == 0) {
        return "0";
    }

    std::string result;
    std::size_t signLength = 0;
    if (negative_) {
        signLength = 1;
    }
    result.reserve(size_ + signLength);

    if (negative_) {
        result += '-';
    }

    // В строке цифры идут в обратном порядке относительно массива.
    for (std::size_t position = size_; position > 0; --position) {
        result += static_cast<char>('0' + digits_[position - 1]);
    }
    return result;
}

std::ostream& operator<<(std::ostream& out, const BigInt& value) {
    return out << static_cast<std::string>(value);
}
