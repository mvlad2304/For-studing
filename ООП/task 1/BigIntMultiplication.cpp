/*
Умножение. Умножает цифры «в столбик» и реализует *= и *.
*/

#include "BigInt.h"

BigInt& BigInt::operator*=(const BigInt& rhs) {
    if (!*this || !rhs) {
        BigInt zero;
        swap(zero);
        return *this;
    }

    BigInt result(size_ + rhs.size_, Allocate::Zeroed);

    // Умножаем в столбик, сразу учитывая перенос после каждой пары цифр.
    for (std::size_t leftIndex = 0; leftIndex < size_; ++leftIndex) {
        int carry = 0;

        for (std::size_t rightIndex = 0; rightIndex < rhs.size_; ++rightIndex) {
            const std::size_t resultIndex = leftIndex + rightIndex;
            const int digitProduct = digits_[leftIndex] * rhs.digits_[rightIndex];
            const int sum = result.digits_[resultIndex] + digitProduct + carry;

            result.digits_[resultIndex] = static_cast<char>(sum % 10);
            carry = sum / 10;
        }

        result.digits_[leftIndex + rhs.size_] = static_cast<char>(carry);
    }

    result.negative_ = negative_ != rhs.negative_;
    result.normalize();
    // До обмена исходные цифры не меняются, поэтому x *= x тоже допустимо.
    swap(result);
    return *this;
}

BigInt operator*(const BigInt& lhs, const BigInt& rhs) {
    BigInt result(lhs);
    result *= rhs;
    return result;
}

BigInt operator^(const BigInt& a, int b) {
    BigInt result(a);
    BigInt orig(a);
    for (int i = 1; i < b; i++) {
        result *= orig;
    }
    return result;
}