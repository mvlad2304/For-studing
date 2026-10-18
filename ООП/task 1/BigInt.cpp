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
    /* Сохраняем знак и получаем модуль числа в беззнаковом типе.
    Считаем количество цифр и выделяем под них массив.
    Через % 10 извлекаем последнюю цифру, а через / 10 убираем её.
    Цифры записываются от младшей к старшей: 527 → [7, 2, 5].
    Для нуля размер остаётся равным 0, память не выделяется. */
    unsigned long long magnitude = static_cast<unsigned long long>(value);
    negative_ = value < 0;
    if (negative_) {
        magnitude = 0ULL - magnitude;
    }

    for (unsigned long long remaining = magnitude; remaining != 0; remaining /= 10) {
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
    /*
Преобразование строки в BigInt:
1. Проверяем, что строка не пустая.
2. Читаем необязательный знак '+' или '-'.
3. Проверяем, что после знака есть цифры и нет посторонних символов.
4. Пропускаем ведущие нули и выделяем массив под оставшиеся цифры.
5. Записываем цифры с конца строки в начало массива:
   символ превращаем в число через вычитание '0'.
6. Вызываем normalize(), чтобы у нуля не осталось минуса.

При неправильной строке выбрасываем std::invalid_argument.
*/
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
/*
Конструктор копирования:
1. Выделяем собственный массив размером other.size_.
2. Копируем в него все цифры исходного числа.
3. Копируем знак.

*/
    : BigInt(other.size_, Allocate::Zeroed) {
    for (std::size_t index = 0; index < size_; ++index) {
        digits_[index] = other.digits_[index];
    }
    negative_ = other.negative_;
}

BigInt::BigInt(BigInt&& other) {
    /*
    Конструктор перемещения:
    1. Новый объект изначально содержит ноль.
    2. Через swap(other) обмениваем указатель, размер и знак.
    3. Новый объект получает массив исходного числа,
       а исходный объект становится нулём.

    Цифры не копируются, передаётся владение массивом.
    */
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
    /*
    normalize — приведение числа к обычному виду:
    1. Пока старшая цифра равна нулю, уменьшаем size_
    2. Если size_ стал равен нулю, убираем отрицательный знак
    */
    while (size_ != 0 && digits_[size_ - 1] == 0) {
        --size_;
    }
    if (size_ == 0) {
        negative_ = false;
    }
}
