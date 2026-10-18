/*
Создание и хранение числа. Реализует конструкторы, деструктор, 
копирование, перемещение, присваивание, swap и normalize.
*/


#include "BigInt.h"

#include <stdexcept>
#include <utility>

BigInt::BigInt(std::size_t size, Allocate)
    : size_(size) {
    if (size != 0) {
        digits_ = new char[size]{};
    }
}

BigInt::BigInt(long long value) {
    // LLONG_MIN нельзя отрицать в знаковом типе: вычисляем модуль без знака.
    auto magnitude = static_cast<unsigned long long>(value);
    negative_ = value < 0;
    if (negative_) {
        magnitude = 0ULL - magnitude;
    }

    for (auto remaining = magnitude; remaining != 0; remaining /= 10) {
        ++size_;
    }

    if (size_ != 0) {
        digits_ = new char[size_];
    }
    for (std::size_t index = 0; index < size_; ++index) {
        digits_[index] = static_cast<char>(magnitude % 10);
        magnitude /= 10;
    }
}

BigInt::BigInt(std::string_view value) {
    if (value.empty()) {
        throw std::invalid_argument("BigInt: empty string");
    }

    std::size_t firstDigit = 0;
    if (value.front() == '-' || value.front() == '+') {
        negative_ = value.front() == '-';
        firstDigit = 1;
    }
    if (firstDigit == value.size()) {
        throw std::invalid_argument("BigInt: sign without digits");
    }

    // Проверяем всю строку до выделения памяти, чтобы исключение не вызвало утечку.
    for (std::size_t index = firstDigit; index < value.size(); ++index) {
        if (value[index] < '0' || value[index] > '9') {
            throw std::invalid_argument("BigInt: invalid decimal digit");
        }
    }

    while (firstDigit < value.size() && value[firstDigit] == '0') {
        ++firstDigit;
    }

    size_ = value.size() - firstDigit;
    if (size_ != 0) {
        digits_ = new char[size_];
    }
    for (std::size_t index = 0; index < size_; ++index) {
        const std::size_t sourceIndex = value.size() - 1 - index;
        digits_[index] = static_cast<char>(value[sourceIndex] - '0');
    }
    normalize();
}

BigInt::BigInt(const BigInt& other)
    : BigInt(other.size_, Allocate::Zeroed) {
    for (std::size_t index = 0; index < size_; ++index) {
        digits_[index] = other.digits_[index];
    }
    negative_ = other.negative_;
}

BigInt::BigInt(BigInt&& other) {
    // Поля нового объекта изначально задают ноль; после обмена он остаётся в other.
    swap(other);
}

BigInt::~BigInt() {
    delete[] digits_;
}

BigInt& BigInt::operator=(const BigInt& other) {
    if (this != &other) {
        BigInt copy(other);
        swap(copy);
    }
    return *this;
}

BigInt& BigInt::operator=(BigInt&& other) {
    if (this != &other) {
        BigInt moved(std::move(other));
        swap(moved);
    }
    return *this;
}

void BigInt::swap(BigInt& other) {
    std::swap(digits_, other.digits_);
    std::swap(size_, other.size_);
    std::swap(negative_, other.negative_);
}

void BigInt::normalize() {
    // Старшие нули не участвуют в числе, а у нуля не должно быть минуса.
    while (size_ != 0 && digits_[size_ - 1] == 0) {
        --size_;
    }
    if (size_ == 0) {
        negative_ = false;
    }
}
