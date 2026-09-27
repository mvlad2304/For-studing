#include "BigInt.h"

BigInt::operator bool() const noexcept {
    return size_ != 0;
}

bool BigInt::operator!() const noexcept {
    return size_ == 0;
}

int BigInt::compareAbsolute(const BigInt& lhs, const BigInt& rhs) noexcept {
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

bool operator==(const BigInt& lhs, const BigInt& rhs) noexcept {
    const bool sameSign = lhs.negative_ == rhs.negative_;
    return sameSign && BigInt::compareAbsolute(lhs, rhs) == 0;
}

bool operator!=(const BigInt& lhs, const BigInt& rhs) noexcept {
    return !(lhs == rhs);
}

bool operator<(const BigInt& lhs, const BigInt& rhs) noexcept {
    if (lhs.negative_ != rhs.negative_) {
        return lhs.negative_;
    }

    const int absoluteOrder = BigInt::compareAbsolute(lhs, rhs);
    return lhs.negative_ ? absoluteOrder > 0 : absoluteOrder < 0;
}

bool operator<=(const BigInt& lhs, const BigInt& rhs) noexcept {
    return !(rhs < lhs);
}

bool operator>(const BigInt& lhs, const BigInt& rhs) noexcept {
    return rhs < lhs;
}

bool operator>=(const BigInt& lhs, const BigInt& rhs) noexcept {
    return !(lhs < rhs);
}
