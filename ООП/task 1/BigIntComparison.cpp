/*
Сравнение и проверка на ноль. Реализует compare, ==, 
!=, <, <=, >, >=, преобразование в bool и оператор !.
*/

#include "BigInt.h"

BigInt::operator bool() const {
    return size_ != 0;
}

bool BigInt::operator!() const {
    return size_ == 0;
}

int BigInt::compareAbsolute(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.size_ != rhs.size_) {
        return lhs.size_ < rhs.size_ ? -1 : 1;
    }

    // При одинаковой длине первую разницу ищем со стороны старших разрядов.
    for (std::size_t position = lhs.size_; position > 0; --position) {
        const char leftDigit = lhs.digits_[position - 1];
        const char rightDigit = rhs.digits_[position - 1];
        if (leftDigit != rightDigit) {
            return leftDigit < rightDigit ? -1 : 1;
        }
    }
    return 0;
}

int BigInt::compare(const BigInt& other) const {
    if (negative_ != other.negative_) {
        return negative_ ? -1 : 1;
    }

    const int absoluteOrder = compareAbsolute(*this, other);
    // У отрицательных чисел большему модулю соответствует меньшее значение.
    return negative_ ? -absoluteOrder : absoluteOrder;
}

bool operator==(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) == 0;
}

bool operator!=(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) != 0;
}

bool operator<(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) < 0;
}

bool operator<=(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) <= 0;
}

bool operator>(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) > 0;
}

bool operator>=(const BigInt& lhs, const BigInt& rhs) {
    return lhs.compare(rhs) >= 0;
}
