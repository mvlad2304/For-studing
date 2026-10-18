/*
Сложение и вычитание. 
Содержит +=, -=, обычные + и -.
*/

#include "BigInt.h"

#include <algorithm>

BigInt BigInt::addAbsolute(const BigInt& lhs, const BigInt& rhs) {
    /*
addAbsolute — сложение модулей двух чисел без учёта знаков:
1. Выделяем массив на одну цифру длиннее большего числа.
2. Идём от младших разрядов к старшим.
3. Складываем цифры и перенос carry.
   Если у числа нет текущего разряда, берём 0.
4. Записываем sum % 10 в результат, а sum / 10 — в carry.
5. После цикла записываем последний перенос.
6. Вызываем normalize() и возвращаем результат.
*/
    const std::size_t digitCount = std::max(lhs.size_, rhs.size_);
    BigInt result(digitCount + 1, Allocate::Zeroed);
    int carry = 0;

    // Складываем от младших разрядов к старшим, перенося десяток дальше.
    for (std::size_t index = 0; index < digitCount; ++index) {
        int leftDigit = 0;
        if (index < lhs.size_) {
            leftDigit = lhs.digits_[index];
        }
        int rightDigit = 0;
        if (index < rhs.size_) {
            rightDigit = rhs.digits_[index];
        }
        const int sum = leftDigit + rightDigit + carry;

        result.digits_[index] = static_cast<char>(sum % 10);
        carry = sum / 10;
    }

    result.digits_[digitCount] = static_cast<char>(carry);
    result.normalize();
    return result;
}

BigInt BigInt::subtractAbsolute(const BigInt& lhs, const BigInt& rhs) {
    /*
subtractAbsolute — вычитание модулей без учёта знаков.
Предусловие: |lhs| >= |rhs|.

1. Выделяем массив размером lhs.size_.
2. Идём от младших разрядов к старшим.
3. Вычитаем из цифры lhs цифру rhs и предыдущий заём borrow.
   Если у rhs нет текущего разряда, берём 0.
4. Если разность отрицательная, прибавляем 10 и ставим borrow = 1.
   Иначе ставим borrow = 0.
5. Записываем полученную цифру в результат.
6. Вызываем normalize() и возвращаем результат.
*/
    BigInt result(lhs.size_, Allocate::Zeroed);
    int borrow = 0;

    for (std::size_t index = 0; index < lhs.size_; ++index) {
        int rightDigit = 0;
        if (index < rhs.size_) {
            rightDigit = rhs.digits_[index];
        }
        int difference = lhs.digits_[index] - rightDigit - borrow;

        if (difference < 0) {
            borrow = 1;
            difference += 10;
        } else {
            borrow = 0;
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
