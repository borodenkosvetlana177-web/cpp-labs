#include "Fraction.h"

int Fraction::calcNod(int a, int b) const {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

void Fraction::norm() {
    if (den == 0) {
        throw DrobExc("Знаменатель не может быть равен нулю!");
    }
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        den = 1;
        return;
    }
    int g = calcNod(num, den);
    num /= g;
    den /= g;
}

Fraction::Fraction(int n, int d) : num(n), den(d) {
    norm();
}

Fraction::Fraction(const Fraction& other) : num(other.num), den(other.den) {}

Fraction& Fraction::operator=(const Fraction& other) {
    if (this != &other) {
        num = other.num;
        den = other.den;
    }
    return *this;
}

Fraction& Fraction::operator+=(const Fraction& other) {
    num = num * other.den + other.num * den;
    den = den * other.den;
    norm();
    return *this;
}

Fraction& Fraction::operator-=(const Fraction& other) {
    num = num * other.den - other.num * den;
    den = den * other.den;
    norm();
    return *this;
}

Fraction& Fraction::operator*=(const Fraction& other) {
    num *= other.num;
    den *= other.den;
    norm();
    return *this;
}

Fraction& Fraction::operator/=(const Fraction& other) {
    if (other.num == 0) {
        throw DrobExc("Деление на нулевую дробь!");
    }
    num *= other.den;
    den *= other.num;
    norm();
    return *this;
}

Fraction Fraction::operator+(const Fraction& other) const {
    Fraction tmp(*this);
    tmp += other;
    return tmp;
}

Fraction Fraction::operator-(const Fraction& other) const {
    Fraction tmp(*this);
    tmp -= other;
    return tmp;
}

Fraction Fraction::operator*(const Fraction& other) const {
    Fraction tmp(*this);
    tmp *= other;
    return tmp;
}

Fraction Fraction::operator/(const Fraction& other) const {
    Fraction tmp(*this);
    tmp /= other;
    return tmp;
}

Fraction Fraction::operator-() const {
    return Fraction(-num, den);
}

Fraction Fraction::operator!() const {
    if (num == 0) {
        throw DrobExc("Невозможно получить обратную дробь для нуля!");
    }
    return Fraction(den, num);
}

Fraction& Fraction::operator++() {
    num += den;
    norm();
    return *this;
}

Fraction Fraction::operator++(int) {
    Fraction old(*this);
    ++(*this);
    return old;
}

Fraction& Fraction::operator--() {
    num -= den;
    norm();
    return *this;
}

Fraction Fraction::operator--(int) {
    Fraction old(*this);
    --(*this);
    return old;
}

bool Fraction::operator==(const Fraction& other) const {
    return num == other.num && den == other.den;
}

bool Fraction::operator!=(const Fraction& other) const {
    return !(*this == other);
}

bool Fraction::operator<(const Fraction& other) const {
    return num * other.den < other.num * den;
}

bool Fraction::operator>(const Fraction& other) const {
    return other < *this;
}

bool Fraction::operator<=(const Fraction& other) const {
    return !(*this > other);
}

bool Fraction::operator>=(const Fraction& other) const {
    return !(*this < other);
}

Fraction::operator double() const {
    return static_cast<double>(num) / den;
}

std::ostream& operator<<(std::ostream& out, const Fraction& f) {
    if (f.den == 1) {
        out << f.num;
    }
    else {
        out << f.num << "/" << f.den;
    }
    return out;
}

std::istream& operator>>(std::istream& in, Fraction& f) {
    int n = 0, d = 1;
    char slash;
    in >> n;
    if (in.peek() == '/') {
        in >> slash >> d;
    }
    if (in.fail()) {
        throw DrobExc("Ошибка формата ввода дроби!");
    }
    f = Fraction(n, d);
    return in;
}
