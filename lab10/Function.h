#pragma once
#include <iostream>
#include <string>

class DrobExc {
private:
    std::string msg;
public:
    DrobExc(const std::string& m) : msg(m) {}
    std::string what() const { return msg; }
};

class Fraction {
private:
    int num;
    int den;

    int calcNod(int a, int b) const;
    void norm();

public:
    Fraction(int n = 0, int d = 1);
    Fraction(const Fraction& other);

    int getNum() const { return num; }
    int getDen() const { return den; }

    Fraction& operator=(const Fraction& other);

    Fraction& operator+=(const Fraction& other);
    Fraction& operator-=(const Fraction& other);
    Fraction& operator*=(const Fraction& other);
    Fraction& operator/=(const Fraction& other);

    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    Fraction operator-() const;
    Fraction operator!() const;

    Fraction& operator++();
    Fraction operator++(int);
    Fraction& operator--();
    Fraction operator--(int);

    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;
    bool operator<(const Fraction& other) const;
    bool operator>(const Fraction& other) const;
    bool operator<=(const Fraction& other) const;
    bool operator>=(const Fraction& other) const;

    explicit operator double() const;

    friend std::ostream& operator<<(std::ostream& out, const Fraction& f);
    friend std::istream& operator>>(std::istream& in, Fraction& f);
};

