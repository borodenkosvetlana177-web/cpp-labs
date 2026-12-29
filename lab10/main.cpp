#include <iostream>
#include "Fraction.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    // 1. Проверка конструкторов, приведения к канонической форме и вывода
    Fraction f1(4, -8);
    Fraction f2(3, 4);
    Fraction f3(5);
    Fraction f4;
    cout << "f1 (из 4/-8): " << f1 << endl;
    cout << "f2: " << f2 << endl;
    cout << "f3 (целое 5): " << f3 << endl;
    cout << "f4 (по умолчанию): " << f4 << endl << endl;

    // 2. Проверка бинарных арифметических операторов (+, -, *, /)
    cout << "f1 + f2 = " << (f1 + f2) << endl;
    cout << "f1 - f2 = " << (f1 - f2) << endl;
    cout << "f1 * f2 = " << (f1 * f2) << endl;
    cout << "f1 / f2 = " << (f1 / f2) << endl << endl;

    // 3. Проверка унарного минуса и оператора ! (обратная дробь)
    cout << "-f1 = " << (-f1) << endl;
    cout << "!f1 (обратная) = " << (!f1) << endl << endl;

    // 4. Проверка инкремента и декремента (префиксного и постфиксного)
    Fraction a(1, 2);
    cout << "Исходная a = " << a << endl;
    cout << "++a = " << (++a) << endl;
    cout << "a++ = " << (a++) << " (после: " << a << ")" << endl;
    cout << "--a = " << (--a) << endl;
    cout << "a-- = " << (a--) << " (после: " << a << ")" << endl << endl;

    // 5. Проверка присваивания и составных операторов (+=, -=, *=, /=)
    Fraction b = f2;
    b += Fraction(1, 4);
    cout << "b после += 1/4: " << b << endl;
    b -= Fraction(1, 2);
    cout << "b после -= 1/2: " << b << endl;
    b *= Fraction(2, 3);
    cout << "b после *= 2/3: " << b << endl;
    b /= Fraction(1, 6);
    cout << "b после /= 1/6: " << b << endl << endl;

    // 6. Проверка операторов сравнения
    Fraction c1(2, 4);
    Fraction c2(1, 2);
    cout << "2/4 == 1/2: " << (c1 == c2) << endl;
    cout << "1/2 != 3/4: " << (c2 != f2) << endl;
    cout << "-1/2 < 3/4: " << (f1 < f2) << endl;
    cout << "3/4 > 1/2: " << (f2 > c2) << endl;
    cout << "1/2 <= 2/4: " << (c2 <= c1) << endl;
    cout << "3/4 >= 3/4: " << (f2 >= f2) << endl << endl;

    // 7. Проверка приведения к вещественному типу double
    double val = static_cast<double>(f2);
    cout << "f2 в виде double: " << val << endl << endl;

    // 8. Проверка ввода с потока (можно ввести, например, 6/9 или просто 7)
    try {
        Fraction userF;
        cout << "Введите дробь в формате a/b или целое число: ";
        cin >> userF;
        cout << "Введенная дробь в канонической форме: " << userF << endl << endl;
    }
    catch (const DrobExc& e) {
        cout << "Поймано исключение при вводе: " << e.what() << endl << endl;
    }

    // 9. Проверка обработки исключительных ситуаций (знаменатель 0, деление на 0, !0)
    try {
        cout << "Пробуем создать дробь 5/0..." << endl;
        Fraction bad(5, 0);
    }
    catch (const DrobExc& e) {
        cout << "Исключение: " << e.what() << endl;
    }

    try {
        cout << "Пробуем поделить 3/4 на 0..." << endl;
        Fraction zero(0, 1);
        Fraction res = f2 / zero;
    }
    catch (const DrobExc& e) {
        cout << "Исключение: " << e.what() << endl;
    }

    try {
        cout << "Пробуем взять обратную дробь !0..." << endl;
        Fraction zero(0, 1);
        Fraction inv = !zero;
    }
    catch (const DrobExc& e) {
        cout << "Исключение: " << e.what() << endl;
    }

    return 0;
}
