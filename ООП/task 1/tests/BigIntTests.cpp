#include "BigInt.h"

#include <gtest/gtest.h>

#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
std::string text(const BigInt& value) { return static_cast<std::string>(value); }
BigInt absolute(const BigInt& value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

BigInt makeNumber(std::mt19937& generator, std::size_t length) {
    std::string digits(length, '0');
    for (char& digit : digits) {
        digit = static_cast<char>('0' + generator() % 10);
    }
    digits[0] = static_cast<char>('1' + generator() % 9);
    return BigInt(digits);
}
}

TEST(Construction, DefaultAndIntegerZero) {
    EXPECT_EQ(text(BigInt()), "0");
    EXPECT_EQ(text(BigInt(0)), "0");
    EXPECT_EQ(text(BigInt(123456789)), "123456789");
    EXPECT_EQ(text(BigInt(-123456789)), "-123456789");
}

TEST(Construction, SignedIntegerLimits) {
    EXPECT_EQ(text(BigInt(std::numeric_limits<int>::min())), std::to_string(std::numeric_limits<int>::min()));
    EXPECT_EQ(text(BigInt(std::numeric_limits<int>::max())), std::to_string(std::numeric_limits<int>::max()));
    EXPECT_EQ(text(BigInt(std::numeric_limits<long>::min())), std::to_string(std::numeric_limits<long>::min()));
    EXPECT_EQ(text(BigInt(std::numeric_limits<long>::max())), std::to_string(std::numeric_limits<long>::max()));
    EXPECT_EQ(text(BigInt(std::numeric_limits<long long>::min())), "-9223372036854775808");
    EXPECT_EQ(text(BigInt(std::numeric_limits<long long>::max())), "9223372036854775807");
}

TEST(Construction, DecimalStringsAndLeadingZeros) {
    EXPECT_EQ(text(BigInt("0000123")), "123");
    EXPECT_EQ(text(BigInt("-0000123")), "-123");
    EXPECT_EQ(text(BigInt("+0000123")), "123");
    for (const char* input : {"0", "0000", "-0", "-000", "+000"}) {
        EXPECT_EQ(text(BigInt(input)), "0");
        EXPECT_EQ(BigInt(input), 0);
    }
    const std::string digits(2000, '9');
    EXPECT_EQ(text(BigInt(digits)), digits);
    EXPECT_EQ(text(BigInt("-" + digits)), "-" + digits);
}

TEST(Construction, RejectsInvalidStrings) {
    for (const char* input : {"", "+", "-", " 1", "1 ", "1\n", "1.0", "1e3", "--1", "+-1", "12a", "0x10"}) {
        EXPECT_THROW((void)BigInt(input), std::invalid_argument) << input;
    }
    const std::string embeddedNull("12\0" "34", 5);
    EXPECT_THROW((void)BigInt(embeddedNull), std::invalid_argument);
}

TEST(Ownership, CopyConstructionIsIndependent) {
    BigInt original("-123456789012345678901234567890");
    BigInt copy(original);
    original += 1;
    EXPECT_EQ(text(copy), "-123456789012345678901234567890");
    EXPECT_EQ(text(original), "-123456789012345678901234567889");
}

TEST(Ownership, CopyAssignmentAndSelfAssignment) {
    BigInt a("9999999999999999999999");
    BigInt b(-123);
    EXPECT_EQ(&(b = a), &b);
    a = 0;
    EXPECT_EQ(text(b), "9999999999999999999999");
    const BigInt& alias = b;
    b = alias;
    EXPECT_EQ(text(b), "9999999999999999999999");
    b = BigInt();
    EXPECT_EQ(b, 0);
}

TEST(Ownership, MoveConstructionLeavesReusableZero) {
    BigInt source("-123456789012345678901234567890");
    BigInt moved(std::move(source));
    EXPECT_EQ(text(moved), "-123456789012345678901234567890");
    EXPECT_EQ(text(source), "0");
    EXPECT_EQ(source * moved, 0);
    source += 7;
    EXPECT_EQ(source, 7);
}

TEST(Ownership, MoveAssignmentAndSelfMove) {
    BigInt source("12345678901234567890");
    BigInt destination(-5);
    EXPECT_EQ(&(destination = std::move(source)), &destination);
    EXPECT_EQ(text(destination), "12345678901234567890");
    EXPECT_EQ(source, 0);
    BigInt& alias = destination;
    destination = std::move(alias);
    EXPECT_EQ(text(destination), "12345678901234567890");
    source = -20;
    EXPECT_EQ(source, -20);
}

TEST(Ownership, SwapAndZeroCopies) {
    BigInt a(-7);
    BigInt b;
    a.swap(b);
    EXPECT_EQ(a, 0);
    EXPECT_EQ(b, -7);
    BigInt c(a);
    EXPECT_EQ(text(c), "0");
    a.swap(a);
    EXPECT_EQ(a, 0);
}

TEST(Unary, SignsAndBooleanConversion) {
    const BigInt value("12345678901234567890");
    EXPECT_EQ(text(-value), "-12345678901234567890");
    EXPECT_EQ(-(-value), value);
    EXPECT_EQ(+value, value);
    EXPECT_EQ(text(-BigInt()), "0");
    EXPECT_TRUE(!BigInt());
    EXPECT_FALSE(!value);
    EXPECT_TRUE(static_cast<bool>(BigInt(-1)));
    EXPECT_FALSE(static_cast<bool>(BigInt("-000")));
    EXPECT_TRUE(value && BigInt(-1));
}

TEST(Unary, PrefixAndPostfixAcrossZero) {
    BigInt value(-1);
    EXPECT_EQ(&(++value), &value);
    EXPECT_EQ(value, 0);
    EXPECT_EQ(value++, 0);
    EXPECT_EQ(value, 1);
    EXPECT_EQ(&(--value), &value);
    EXPECT_EQ(value, 0);
    EXPECT_EQ(value--, 0);
    EXPECT_EQ(value, -1);
}

TEST(Unary, IncrementAndDecrementLongCarry) {
    BigInt value(std::string(1000, '9'));
    ++value;
    EXPECT_EQ(text(value), "1" + std::string(1000, '0'));
    --value;
    EXPECT_EQ(text(value), std::string(1000, '9'));
}

TEST(Addition, CarriesAndSigns) {
    EXPECT_EQ(text(BigInt("99999999999999999999") + 1), "100000000000000000000");
    EXPECT_EQ(BigInt(-123) + -456, -579);
    EXPECT_EQ(BigInt(-123) + 456, 333);
    EXPECT_EQ(BigInt(123) + -456, -333);
    EXPECT_EQ(BigInt(-456) + 123, -333);
    EXPECT_EQ(BigInt(456) + -123, 333);
    EXPECT_EQ(text(BigInt(-123) + 123), "0");
    EXPECT_EQ(BigInt(0) + 0, 0);
}

TEST(Subtraction, BorrowsAndSigns) {
    EXPECT_EQ(text(BigInt("100000000000000000000") - 1), "99999999999999999999");
    EXPECT_EQ(BigInt(123) - 456, -333);
    EXPECT_EQ(BigInt(-123) - 456, -579);
    EXPECT_EQ(BigInt(-123) - -456, 333);
    EXPECT_EQ(BigInt(123) - -456, 579);
    EXPECT_EQ(text(BigInt(-123) - -123), "0");
    EXPECT_EQ(BigInt(0) - 123, -123);
}

TEST(Multiplication, KnownLargeProduct) {
    const BigInt a("12345678901234567890");
    const BigInt b("98765432109876543210");
    const BigInt expected("1219326311370217952237463801111263526900");
    EXPECT_EQ(a * b, expected);
    EXPECT_EQ((-a) * b, -expected);
    EXPECT_EQ(a * (-b), -expected);
    EXPECT_EQ((-a) * (-b), expected);
}

TEST(Multiplication, ZeroOneAndCarry) {
    const BigInt value(std::string(200, '9'));
    EXPECT_EQ(text(value * 0), "0");
    EXPECT_EQ(text((-value) * 0), "0");
    EXPECT_EQ(value * 1, value);
    EXPECT_EQ(value * -1, -value);
    EXPECT_EQ(BigInt(999) * 999, 998001);
    EXPECT_EQ(text(BigInt("100000000000000000000") * BigInt("100000000000000000000")),
              "1" + std::string(40, '0'));
}

TEST(Division, KnownLargeQuotientAndRemainder) {
    const BigInt product("1219326311370217952237463801111263526900");
    const BigInt divisor("12345678901234567890");
    EXPECT_EQ(text(product / divisor), "98765432109876543210");
    EXPECT_EQ(product % divisor, 0);
    EXPECT_EQ(text((product + 12345) / divisor), "98765432109876543210");
    EXPECT_EQ((product + 12345) % divisor, 12345);
    const BigInt power("1" + std::string(100, '0'));
    EXPECT_EQ(text(power / 9), std::string(100, '1'));
    EXPECT_EQ(power % 9, 1);
}

TEST(Division, TruncatesTowardZeroWithSignedRemainder) {
    EXPECT_EQ(BigInt(17) / 5, 3);
    EXPECT_EQ(BigInt(-17) / 5, -3);
    EXPECT_EQ(BigInt(17) / -5, -3);
    EXPECT_EQ(BigInt(-17) / -5, 3);
    EXPECT_EQ(BigInt(17) % 5, 2);
    EXPECT_EQ(BigInt(-17) % 5, -2);
    EXPECT_EQ(BigInt(17) % -5, 2);
    EXPECT_EQ(BigInt(-17) % -5, -2);
    EXPECT_EQ(text(BigInt(-3) / 5), "0");
    EXPECT_EQ(text(BigInt(-15) % 5), "0");
}

TEST(Division, ZeroSmallerEqualAndUnitOperands) {
    const BigInt value("987654321098765432109876543210");
    EXPECT_EQ(BigInt() / value, 0);
    EXPECT_EQ(BigInt() % value, 0);
    EXPECT_EQ(BigInt(7) / value, 0);
    EXPECT_EQ(BigInt(7) % value, 7);
    EXPECT_EQ(value / value, 1);
    EXPECT_EQ(value % value, 0);
    EXPECT_EQ(value / 1, value);
    EXPECT_EQ(value / -1, -value);
    EXPECT_EQ(value % -1, 0);
    EXPECT_EQ(BigInt(100010001) / 100, 1000100);
    EXPECT_EQ(BigInt(100010001) % 100, 1);
}

TEST(Division, ZeroDivisorThrowsAndPreservesLeftOperand) {
    BigInt value("-12345678901234567890");
    const BigInt original(value);
    EXPECT_THROW((void)(value / 0), std::domain_error);
    EXPECT_THROW((void)(value % BigInt("-000")), std::domain_error);
    EXPECT_THROW(value /= 0, std::domain_error);
    EXPECT_EQ(value, original);
    EXPECT_THROW(value %= 0, std::domain_error);
    EXPECT_EQ(value, original);
    EXPECT_THROW((void)(BigInt() / 0), std::domain_error);
}

TEST(Arithmetic, CompoundAssignmentsReturnReference) {
    BigInt value(10);
    EXPECT_EQ(&(value += 5), &value);
    EXPECT_EQ(value, 15);
    EXPECT_EQ(&(value -= 20), &value);
    EXPECT_EQ(value, -5);
    EXPECT_EQ(&(value *= -9), &value);
    EXPECT_EQ(value, 45);
    EXPECT_EQ(&(value /= 4), &value);
    EXPECT_EQ(value, 11);
    EXPECT_EQ(&(value %= 3), &value);
    EXPECT_EQ(value, 2);
}

TEST(Arithmetic, SelfAliasingCompoundAssignments) {
    BigInt value(123);
    value += value;
    EXPECT_EQ(value, 246);
    value *= value;
    EXPECT_EQ(value, 60516);
    value /= value;
    EXPECT_EQ(value, 1);
    value -= value;
    EXPECT_EQ(text(value), "0");
    value = -123;
    value %= value;
    EXPECT_EQ(text(value), "0");
    EXPECT_THROW(value /= value, std::domain_error);
    EXPECT_EQ(value, 0);
}

TEST(Arithmetic, IntAndLongOnBothSides) {
    const BigInt value(7);
    const long small = 25L;
    EXPECT_EQ(value + small, 32);
    EXPECT_EQ(small + value, 32);
    EXPECT_EQ(value - small, -18);
    EXPECT_EQ(small - value, 18);
    EXPECT_EQ(value * small, 175);
    EXPECT_EQ(small * value, 175);
    EXPECT_EQ(value / small, 0);
    EXPECT_EQ(small / value, 3);
    EXPECT_EQ(value % small, 7);
    EXPECT_EQ(small % value, 4);
    EXPECT_EQ(500 * value, 3500);
    BigInt result;
    result += 125;
    result += 500 * value;
    result /= 2;
    EXPECT_EQ(result, 1812);
    result = small;
    EXPECT_EQ(result, 25);
}

TEST(Comparison, AllRelationsAndSigns) {
    const BigInt ordered[] = {
        BigInt("-100000000000000000000"), BigInt(-100), BigInt(-2),
        BigInt(), BigInt(2), BigInt(100), BigInt("100000000000000000000")
    };
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            EXPECT_EQ(ordered[i] == ordered[j], i == j);
            EXPECT_EQ(ordered[i] != ordered[j], i != j);
            EXPECT_EQ(ordered[i] < ordered[j], i < j);
            EXPECT_EQ(ordered[i] <= ordered[j], i <= j);
            EXPECT_EQ(ordered[i] > ordered[j], i > j);
            EXPECT_EQ(ordered[i] >= ordered[j], i >= j);
        }
    }
    EXPECT_LT(BigInt("12345678901234567890"), BigInt("12345678901234567891"));
}

TEST(Comparison, MixedOperandsOnBothSides) {
    EXPECT_TRUE(BigInt(7) == 7L);
    EXPECT_TRUE(7L == BigInt(7));
    EXPECT_TRUE(BigInt(7) != 8);
    EXPECT_TRUE(8 != BigInt(7));
    EXPECT_TRUE(BigInt(7) < 8L);
    EXPECT_TRUE(6L < BigInt(7));
    EXPECT_TRUE(BigInt(7) <= 7);
    EXPECT_TRUE(7 <= BigInt(7));
    EXPECT_TRUE(BigInt(7) > 6);
    EXPECT_TRUE(8 > BigInt(7));
    EXPECT_TRUE(BigInt(7) >= 7L);
    EXPECT_TRUE(8000 >= BigInt(7));
}

TEST(Comparison, CompareReturnsExactSignedOrder) {
    struct ComparisonCase {
        const char* left;
        const char* right;
        int expected;
    };

    const ComparisonCase cases[] = {
        {"-100", "2", -1},
        {"2", "-100", 1},
        {"-1", "0", -1},
        {"0", "-1", 1},
        {"0", "1", -1},
        {"1", "0", 1},
        {"99", "100", -1},
        {"-99", "-100", 1},
        {"-000", "+000", 0},
        {"+00042", "42", 0},
        {"-00042", "-42", 0}
    };

    for (const ComparisonCase& testCase : cases) {
        SCOPED_TRACE(std::string(testCase.left) + " compare " + testCase.right);
        const BigInt left(testCase.left);
        const BigInt right(testCase.right);
        EXPECT_EQ(left.compare(right), testCase.expected);
    }
}

TEST(Comparison, CompareLargeConstOperandsPreservesTheirValues) {
    // Одинаковая длина; различия есть как в старших, так и в младших разрядах.
    const char* ordered[] = {
        "-223456789012345678901234567889",
        "-123456789012345678901234567891",
        "-123456789012345678901234567890",
        "123456789012345678901234567890",
        "123456789012345678901234567891",
        "223456789012345678901234567889"
    };

    for (int leftIndex = 0; leftIndex < 6; ++leftIndex) {
        for (int rightIndex = 0; rightIndex < 6; ++rightIndex) {
            const BigInt left(ordered[leftIndex]);
            const BigInt right(ordered[rightIndex]);
            const int expected = (leftIndex > rightIndex) - (leftIndex < rightIndex);
            SCOPED_TRACE(std::string(ordered[leftIndex]) + " compare " + ordered[rightIndex]);

            EXPECT_EQ(left.compare(right), expected);
            EXPECT_EQ(left.compare(left), 0);
            EXPECT_EQ(text(left), ordered[leftIndex]);
            EXPECT_EQ(text(right), ordered[rightIndex]);
        }
    }
}

TEST(Comparison, CompareAcceptsIntAndLongArguments) {
    const BigInt value(42);
    const int smallerInt = 41;
    const int equalInt = 42;
    const int largerInt = 43;
    const long smallerLong = 41L;
    const long equalLong = 42L;
    const long largerLong = 43L;

    EXPECT_EQ(value.compare(smallerInt), 1);
    EXPECT_EQ(value.compare(equalInt), 0);
    EXPECT_EQ(value.compare(largerInt), -1);
    EXPECT_EQ(value.compare(smallerLong), 1);
    EXPECT_EQ(value.compare(equalLong), 0);
    EXPECT_EQ(value.compare(largerLong), -1);
    EXPECT_EQ(text(value), "42");
}

TEST(Output, StreamAndStringConversion) {
    std::ostringstream stream;
    stream << BigInt("-123456789012345678901234567890") << ' ' << BigInt("-0");
    EXPECT_EQ(stream.str(), "-123456789012345678901234567890 0");
    EXPECT_EQ(text(BigInt("+00042")), "42");
}

TEST(Arithmetic, BeyondMachineIntegerLimits) {
    const BigInt minimum(std::numeric_limits<long long>::min());
    EXPECT_EQ(text(-minimum), "9223372036854775808");
    EXPECT_EQ(text(minimum / -1), "9223372036854775808");
    EXPECT_EQ(text(minimum - 1), "-9223372036854775809");
    const BigInt maximum(std::numeric_limits<long long>::max());
    EXPECT_EQ(text(maximum + 1), "9223372036854775808");
}

TEST(Arithmetic, MatchesNativeIntegersOnDeterministicRandomInputs) {
    std::mt19937 generator(20260927);
    std::uniform_int_distribution<long long> distribution(-1000000000LL, 1000000000LL);
    for (int trial = 0; trial < 2000; ++trial) {
        const long long a = distribution(generator);
        const long long b = distribution(generator);
        const BigInt x(a), y(b);
        SCOPED_TRACE("a=" + std::to_string(a) + ", b=" + std::to_string(b));
        EXPECT_EQ(text(x + y), std::to_string(a + b));
        EXPECT_EQ(text(x - y), std::to_string(a - b));
        EXPECT_EQ(text(x * y), std::to_string(a * b));
        if (b != 0) {
            EXPECT_EQ(text(x / y), std::to_string(a / b));
            EXPECT_EQ(text(x % y), std::to_string(a % b));
        }
        EXPECT_EQ(x < y, a < b);
        EXPECT_EQ(x == y, a == b);
    }
}

TEST(Arithmetic, ExhaustiveSmallSignedDivision) {
    for (int a = -50; a <= 50; ++a) {
        for (int b = -20; b <= 20; ++b) {
            if (b != 0) {
                EXPECT_EQ(BigInt(a) / b, a / b) << a << '/' << b;
                EXPECT_EQ(BigInt(a) % b, a % b) << a << '%' << b;
            }
        }
    }
}

TEST(Arithmetic, RandomLargeNumberIdentities) {
    std::mt19937 generator(42);
    for (int trial = 0; trial < 60; ++trial) {
        BigInt a = makeNumber(generator, 80 + generator() % 80);
        BigInt b = makeNumber(generator, 20 + generator() % 40);
        if (trial % 2) { a = -a; }
        if (trial % 3) { b = -b; }
        SCOPED_TRACE("trial=" + std::to_string(trial));
        EXPECT_EQ((a + b) - b, a);
        EXPECT_EQ((a - b) + b, a);
        EXPECT_EQ((a * b) / b, a);
        EXPECT_EQ((a * b) % b, 0);
        const BigInt quotient = a / b;
        const BigInt remainder = a % b;
        EXPECT_EQ(quotient * b + remainder, a);
        EXPECT_LT(absolute(remainder), absolute(b));
        EXPECT_TRUE(!remainder || (remainder < 0) == (a < 0));
    }
}

TEST(Arithmetic, ThousandDigitOperands) {
    const BigInt nines(std::string(1000, '9'));
    const BigInt power("1" + std::string(1000, '0'));
    EXPECT_EQ(nines + 1, power);
    EXPECT_EQ(power - 1, nines);
    EXPECT_EQ(text(nines * 9), "8" + std::string(999, '9') + "1");
    EXPECT_EQ(text(nines / 9), std::string(1000, '1'));
    EXPECT_EQ(nines % 9, 0);
}

TEST(Example, Moved) {
    BigInt a("999");
    BigInt b(std::move(a));

    EXPECT_EQ(a, BigInt(0));
    EXPECT_EQ(b, BigInt("999"));

    a = BigInt ("25");
    EXPECT_EQ(a, BigInt(25));
}

TEST(Example, Copy) {
    BigInt a("1000");
    BigInt b(a);

    a = a - 1;

    EXPECT_EQ(a, BigInt("999"));
    EXPECT_EQ(b, BigInt("1000"));
}

TEST(Example, Bruh) {
    BigInt a(-17);
    BigInt b(5);
    BigInt result(a / b);
    BigInt remnant(a % b);

    EXPECT_EQ(result, BigInt(-3));
    EXPECT_EQ(remnant, BigInt(-2));
    EXPECT_EQ(result * b + remnant, a);
    EXPECT_EQ(a, BigInt(-17));
    EXPECT_EQ(std::string(b), "5");
}

TEST(Example, DivisionErrorPreservesNumber) {
    BigInt a(-1002);
    EXPECT_THROW(a /= 0, std::domain_error);
    EXPECT_EQ(a, BigInt(-1002));
    EXPECT_EQ(a /= -3, BigInt(334));
}

TEST(Example, MultiplyByItself) {
    BigInt a(-123456789);
    a *= a;

    EXPECT_EQ(a, BigInt(15241578750190521));
    EXPECT_TRUE(a > 0);
}

#include<type_traits>
TEST(Example, ExplicitConversions) {
    static_assert(!std::is_convertible_v<std::string_view, BigInt>);
    static_assert(!std::is_convertible_v<BigInt, std::string>);
    static_assert(!std::is_convertible_v<BigInt, bool>);

    std::string_view input = "42";
    BigInt a(input);

    EXPECT_EQ(a, BigInt(42));
    EXPECT_EQ(static_cast<std::string>(a), "42");
    EXPECT_TRUE(static_cast<bool>(a));

}

TEST(Example, StreamOutput) {
    BigInt a("-00042");
    BigInt b("-0");

    std::ostringstream out;
    out << a << " " << b;
    EXPECT_EQ(out.str(), "-42 0");
}

TEST(Example, PostfixDecrement) {
    BigInt a(0);
    BigInt b(a--);

    EXPECT_EQ(b, BigInt(0));
    EXPECT_EQ(a, BigInt(-1));
}

TEST(Example, InvalidDecimalString) {
    BigInt b("+00042");

    EXPECT_THROW(BigInt("12a3"), std::invalid_argument);
    EXPECT_EQ(b, BigInt(42));
}

TEST(Example, SwapWithZero) {
    BigInt a(-123);
    BigInt b(0);

    a.swap(b);
    
    EXPECT_EQ(a, BigInt(0));
    EXPECT_EQ(b, BigInt(-123));

    b.swap(b);

    EXPECT_EQ(b, BigInt(-123));
}

TEST(Example, power) {
    BigInt a(2);
    EXPECT_EQ(a ^ 4, BigInt(16));
}