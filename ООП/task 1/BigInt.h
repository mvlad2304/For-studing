#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <string_view>
#include <utility>

// Целое число произвольной длины. Цифры хранятся от младшей к старшей.
class BigInt {
public:
    // Создание, копирование и перемещение; конструктор по умолчанию создаёт ноль.
    BigInt() = default;
    BigInt(long long value);
    explicit BigInt(std::string_view value); // Создание из строки
    BigInt(const BigInt& other); // Копирование
    BigInt(BigInt&& other); // Перемещение
    ~BigInt();

    BigInt& operator=(const BigInt& other); // Копирующее присваивание
    BigInt& operator=(BigInt&& other); // Перемещающее присваивание
    void swap(BigInt& other);

    // Преобразования и проверка на ноль.
    explicit operator std::string() const; // Число в строку
    explicit operator bool() const; // число в лог. значение
    bool operator!() const; // Определяет логическое отрицание !а (0 = false)

    // Изменение знака и увеличение/уменьшение на единицу.
    BigInt operator+() const; 
    BigInt operator-() const;
    BigInt& operator++(); // Префиксный
    BigInt operator++(int); // Постфиксный
    BigInt& operator--();
    BigInt operator--(int);

    // Арифметика с присваиванием.
    BigInt& operator+=(const BigInt& rhs);
    BigInt& operator-=(const BigInt& rhs);
    BigInt& operator*=(const BigInt& rhs);
    BigInt& operator/=(const BigInt& rhs);
    BigInt& operator%=(const BigInt& rhs);

    // Сравнение со знаком: -1, если *this < other; 0 при равенстве; иначе 1.
    int compare(const BigInt& other) const;

private:
    // Ноль: size_ == 0, negative_ == false. Массив принадлежит самому объекту.
    char* digits_ = nullptr; // Указатель массива цифр
    std::size_t size_ = 0; // Размер
    bool negative_ = false; // Знак

    enum class Allocate { Zeroed }; // Подготавливает пустой массив
    BigInt(std::size_t size, Allocate); // Создаёт пустой массив длинны size
    void normalize(); // Убирает лишние нули

    // Операции с модулями; знак операндов здесь не учитывается.
    static int compareAbsolute(const BigInt& lhs, const BigInt& rhs);
    /* -1 — левый модуль меньше.
        0 — модули равны.
        1 — левый модуль больше. */

    static BigInt addAbsolute(const BigInt& lhs, const BigInt& rhs);
    // Складывает модули

    static BigInt subtractAbsolute(const BigInt& lhs, const BigInt& rhs);
    /*  Вычитает правый модуль из левого
        Предусловие: | lhs| >= |rhs | */

    // Добавление младшей цифры к неотрицательному остатку и деление с остатком.
    void appendDecimalDigit(char digit);
    static std::pair<BigInt, BigInt> divide(const BigInt& lhs, const BigInt& rhs);
};

// Свободные операторы используют только публичные методы класса.
// Неявный конструктор допускает int/long с обеих сторон.
BigInt operator+(const BigInt& lhs, const BigInt& rhs);
BigInt operator-(const BigInt& lhs, const BigInt& rhs);
BigInt operator*(const BigInt& lhs, const BigInt& rhs);
BigInt operator/(const BigInt& lhs, const BigInt& rhs);
BigInt operator%(const BigInt& lhs, const BigInt& rhs);
BigInt operator^(const BigInt&, int);

bool operator==(const BigInt& lhs, const BigInt& rhs);
bool operator!=(const BigInt& lhs, const BigInt& rhs);
bool operator<(const BigInt& lhs, const BigInt& rhs);
bool operator<=(const BigInt& lhs, const BigInt& rhs);
bool operator>(const BigInt& lhs, const BigInt& rhs);
bool operator>=(const BigInt& lhs, const BigInt& rhs);

std::ostream& operator<<(std::ostream& out, const BigInt& value);
