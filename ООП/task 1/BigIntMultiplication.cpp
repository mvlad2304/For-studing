#include "BigInt.h"

BigInt operator*(const BigInt& lhs, const BigInt& rhs) {
    if (!lhs || !rhs) {
        return BigInt();
    }

    BigInt result(lhs.size_ + rhs.size_, BigInt::Allocate::Zeroed);

    // Умножаем в столбик, сразу учитывая перенос после каждой пары цифр.
    for (std::size_t leftIndex = 0; leftIndex < lhs.size_; ++leftIndex) {
        int carry = 0;

        for (std::size_t rightIndex = 0; rightIndex < rhs.size_; ++rightIndex) {
            const std::size_t resultIndex = leftIndex + rightIndex;
            const int digitProduct = lhs.digits_[leftIndex] * rhs.digits_[rightIndex];
            const int sum = result.digits_[resultIndex] + digitProduct + carry;

            result.digits_[resultIndex] = static_cast<char>(sum % 10);
            carry = sum / 10;
        }

        result.digits_[leftIndex + rhs.size_] = static_cast<char>(carry);
    }

    result.negative_ = lhs.negative_ != rhs.negative_;
    result.normalize();
    return result;
}

BigInt& BigInt::operator*=(const BigInt& rhs) {
    BigInt result = *this * rhs;
    swap(result);
    return *this;
}
