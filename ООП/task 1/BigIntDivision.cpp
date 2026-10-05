/*
Деление и остаток. Вычисляет частное и остаток «в столбик», 
реализует /=, %=, / и %. Здесь же проверяется деление на ноль.
*/

#include "BigInt.h"

#include <stdexcept>
#include <utility>

void BigInt::appendDecimalDigit(char digit) {
    // Для неотрицательного остатка выполняем remainder * 10 + digit.
    BigInt shifted(size_ + 1, Allocate::Zeroed);
    shifted.digits_[0] = digit;

    for (std::size_t index = 0; index < size_; ++index) {
        shifted.digits_[index + 1] = digits_[index];
    }

    shifted.normalize();
    swap(shifted);
}

std::pair<BigInt, BigInt> BigInt::divide(const BigInt& lhs, const BigInt& rhs) {
    if (!rhs) {
        throw std::domain_error("BigInt: division by zero");
    }

    BigInt quotient(lhs.size_, Allocate::Zeroed);
    BigInt remainder;

    // Делим модули в столбик, начиная со старшей цифры делимого.
    for (std::size_t position = lhs.size_; position > 0; --position) {
        const std::size_t digitIndex = position - 1;
        remainder.appendDecimalDigit(lhs.digits_[digitIndex]);

        // На один разряд частного приходится не более девяти вычитаний.
        while (compareAbsolute(remainder, rhs) >= 0) {
            remainder = subtractAbsolute(remainder, rhs);
            ++quotient.digits_[digitIndex];
        }
    }

    // Как у целых C++: частное округляется к нулю, остаток имеет знак делимого.
    quotient.negative_ = lhs.negative_ != rhs.negative_;
    remainder.negative_ = lhs.negative_;
    quotient.normalize();
    remainder.normalize();

    return {std::move(quotient), std::move(remainder)};
}

BigInt& BigInt::operator/=(const BigInt& rhs) {
    BigInt result = divide(*this, rhs).first;
    swap(result);
    return *this;
}

BigInt& BigInt::operator%=(const BigInt& rhs) {
    BigInt result = divide(*this, rhs).second;
    swap(result);
    return *this;
}

BigInt operator/(const BigInt& lhs, const BigInt& rhs) {
    BigInt result(lhs);
    result /= rhs;
    return result;
}

BigInt operator%(const BigInt& lhs, const BigInt& rhs) {
    BigInt result(lhs);
    result %= rhs;
    return result;
}
