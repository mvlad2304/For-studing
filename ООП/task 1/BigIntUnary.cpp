/*
Операции над одним числом. Реализует унарные + и -, 
а также обе формы ++ и --.
*/

#include "BigInt.h"

BigInt BigInt::operator+() const {
    return *this;
}

BigInt BigInt::operator-() const {
    BigInt result(*this);
    if (result.size_ != 0) {
        result.negative_ = !result.negative_;
    }
    return result;
}

BigInt& BigInt::operator++() {
    return *this += 1;
}

BigInt& BigInt::operator--() {
    return *this -= 1;
}

BigInt BigInt::operator++(int) {
    // Постфиксная форма возвращает значение до изменения.
    BigInt previous(*this);
    ++*this;
    return previous;
}

BigInt BigInt::operator--(int) {
    BigInt previous(*this);
    --*this;
    return previous;
}
