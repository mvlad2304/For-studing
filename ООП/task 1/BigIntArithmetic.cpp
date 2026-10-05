/*
Сложение и вычитание. 
Содержит +=, -=, обычные + и -.
*/

#include "BigInt.h"

#include <algorithm>

BigInt BigInt::addAbsolute(const BigInt& lhs, const BigInt& rhs) {
    const std::size_t digitCount = std::max(lhs.size_, rhs.size_);
    BigInt result(digitCount + 1, Allocate::Zeroed);
    int carry = 0;

    // Складываем от младших разрядов к старшим, перенося десяток дальше.
    for (std::size_t index = 0; index < digitCount; ++index) {
        const int leftDigit = index < lhs.size_ ? lhs.digits_[index] : 0;
        const int rightDigit = index < rhs.size_ ? rhs.digits_[index] : 0;
        const int sum = leftDigit + rightDigit + carry;

        result.digits_[index] = static_cast<char>(sum % 10);
        carry = sum / 10;
    }

    result.digits_[digitCount] = static_cast<char>(carry);
    result.normalize();
    return result;
}

BigInt BigInt::subtractAbsolute(const BigInt& lhs, const BigInt& rhs) {
    // Вызывающий код гарантирует |lhs| >= |rhs|, поэтому результат неотрицателен.
    BigInt result(lhs.size_, Allocate::Zeroed);
    int borrow = 0;

    for (std::size_t index = 0; index < lhs.size_; ++index) {
        const int rightDigit = index < rhs.size_ ? rhs.digits_[index] : 0;
        int difference = lhs.digits_[index] - rightDigit - borrow;

        borrow = difference < 0 ? 1 : 0;
        if (borrow != 0) {
            difference += 10;
        }
        result.digits_[index] = static_cast<char>(difference);
    }

    result.normalize();
    return result;
}

BigInt& BigInt::operator+=(const BigInt& rhs) {
    BigInt result;

    if (negative_ == rhs.negative_) {
        result = addAbsolute(*this, rhs);
        result.negative_ = negative_;
    } else if (compareAbsolute(*this, rhs) >= 0) {
        // При разных знаках вычитаем меньший модуль из большего.
        result = subtractAbsolute(*this, rhs);
        result.negative_ = negative_;
    } else {
        result = subtractAbsolute(rhs, *this);
        result.negative_ = rhs.negative_;
    }

    result.normalize();
    // Временный результат сохраняет исходное число при ошибке и допускает x += x.
    swap(result);
    return *this;
}

BigInt& BigInt::operator-=(const BigInt& rhs) {
    return *this += -rhs;
}

BigInt operator+(const BigInt& lhs, const BigInt& rhs) {
    BigInt result(lhs);
    result += rhs;
    return result;
}

BigInt operator-(const BigInt& lhs, const BigInt& rhs) {
    BigInt result(lhs);
    result -= rhs;
    return result;
}
