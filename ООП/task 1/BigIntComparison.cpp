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
        if (lhs.size_ < rhs.size_) {
            return -1;
        }
        return 1;
    }

    // При одинаковой длине первую разницу ищем со стороны старших разрядов.
    for (std::size_t position = lhs.size_; position > 0; --position) {
        const char leftDigit = lhs.digits_[position - 1];
        const char rightDigit = rhs.digits_[position - 1];
        if (leftDigit != rightDigit) {
            if (leftDigit < rightDigit) {
                return -1;
            }
            return 1;
        }
    }
    return 0;
}

int BigInt::compare(const BigInt& other) const {
    if (negative_ != other.negative_) {
        if (negative_) {
            return -1;
        }
        return 1;
    }

    const int absoluteOrder = compareAbsolute(*this, other);
    // У отрицательных чисел большему модулю соответствует меньшее значение.
    if (negative_) {
        return -absoluteOrder;
    }
    return absoluteOrder;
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
