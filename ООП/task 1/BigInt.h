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
    BigInt() noexcept = default;
    BigInt(long long value); // Не explicit: поддерживает смешанные операции с int/long.
    explicit BigInt(std::string_view value);
    BigInt(const BigInt& other);
    BigInt(BigInt&& other) noexcept;
    ~BigInt();

    BigInt& operator=(const BigInt& other);
    BigInt& operator=(BigInt&& other) noexcept;
    void swap(BigInt& other) noexcept;

    // Преобразования и проверка на ноль.
    explicit operator std::string() const;
    explicit operator bool() const noexcept;
    bool operator!() const noexcept;

    // Изменение знака и увеличение/уменьшение на единицу.
    BigInt operator+() const;
    BigInt operator-() const;
    BigInt& operator++();
    BigInt operator++(int);
    BigInt& operator--();
    BigInt operator--(int);

    // Арифметика с присваиванием.
    BigInt& operator+=(const BigInt& rhs);
    BigInt& operator-=(const BigInt& rhs);
    BigInt& operator*=(const BigInt& rhs);
    BigInt& operator/=(const BigInt& rhs);
    BigInt& operator%=(const BigInt& rhs);

    // Бинарная арифметика; неявный конструктор допускает int/long с обеих сторон.
    friend BigInt operator+(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator-(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator*(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator/(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator%(const BigInt& lhs, const BigInt& rhs);

    // Сравнения.
    friend bool operator==(const BigInt& lhs, const BigInt& rhs) noexcept;
    friend bool operator!=(const BigInt& lhs, const BigInt& rhs) noexcept;
    friend bool operator<(const BigInt& lhs, const BigInt& rhs) noexcept;
    friend bool operator<=(const BigInt& lhs, const BigInt& rhs) noexcept;
    friend bool operator>(const BigInt& lhs, const BigInt& rhs) noexcept;
    friend bool operator>=(const BigInt& lhs, const BigInt& rhs) noexcept;

    friend std::ostream& operator<<(std::ostream& out, const BigInt& value);

private:
    // Ноль: size_ == 0, negative_ == false. Массив принадлежит самому объекту.
    char* digits_ = nullptr; // Числовые значения 0..9, не символы '0'..'9'.
    std::size_t size_ = 0;
    bool negative_ = false;

    enum class Allocate { Zeroed };
    BigInt(std::size_t size, Allocate);
    void normalize() noexcept;

    // Операции с модулями; знак операндов здесь не учитывается.
    static int compareAbsolute(const BigInt& lhs, const BigInt& rhs) noexcept;
    static BigInt addAbsolute(const BigInt& lhs, const BigInt& rhs);
    // Предусловие: |lhs| >= |rhs|.
    static BigInt subtractAbsolute(const BigInt& lhs, const BigInt& rhs);

    // Добавление младшей цифры к неотрицательному остатку и деление с остатком.
    void appendDecimalDigit(char digit);
    static std::pair<BigInt, BigInt> divide(const BigInt& lhs, const BigInt& rhs);
};
