111
#include <iostream>
#include <cmath> // Бібліотека для функцій sqrt та pow

using namespace std;

// Структура, що описує точку на площині
struct Point {
    double x;
    double y;
};

// Функція обчислення відстані між двома точками
double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

int main() {
    Point a, b;

    cout << "Введiть координати першої точки (x y): ";
    cin >> a.x >> a.y;

    cout << "Введiть координати другої точки (x y): ";
    cin >> b.x >> b.y;

    double distance = calculateDistance(a, b);

    cout << "\nВiдстань мiж точками: " << distance << endl;

    return 0;
}
2222
#include <iostream>
#include <cmath>

using namespace std;

struct Fraction {
    int numerator;   // Чисельник
    int denominator; // Знаменник
};

// Функція для знаходження Найбільшого Спільного Дільника (алгоритм Евкліда)
int findGCD(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Скорочення дробу
void reduceFraction(Fraction& f) {
    int gcd = findGCD(f.numerator, f.denominator);
    f.numerator /= gcd;
    f.denominator /= gcd;

    // Якщо знаменник від'ємний, переносимо мінус в чисельник
    if (f.denominator < 0) {
        f.numerator = -f.numerator;
        f.denominator = -f.denominator;
    }
}

// Друк дробу з виділенням цілої частини
void printFraction(Fraction f) {
    reduceFraction(f); // Спочатку скорочуємо

    if (f.numerator == 0) {
        cout << 0 << endl;
        return;
    }

    // Виділення цілої частини
    int wholePart = f.numerator / f.denominator;
    int remNumerator = abs(f.numerator % f.denominator);

    if (wholePart != 0) {
        cout << wholePart;
        if (remNumerator != 0) {
            cout << " i (" << remNumerator << "/" << f.denominator << ")";
        }
        cout << endl;
    }
    else {
        cout << f.numerator << "/" << f.denominator << endl;
    }
}

// Арифметичні операції
Fraction add(Fraction f1, Fraction f2) {
    Fraction res;
    res.numerator = f1.numerator * f2.denominator + f2.numerator * f1.denominator;
    res.denominator = f1.denominator * f2.denominator;
    return res;
}

Fraction sub(Fraction f1, Fraction f2) {
    Fraction res;
    res.numerator = f1.numerator * f2.denominator - f2.numerator * f1.denominator;
    res.denominator = f1.denominator * f2.denominator;
    return res;
}

Fraction mul(Fraction f1, Fraction f2) {
    return Fraction{ f1.numerator * f2.numerator, f1.denominator * f2.denominator };
}

Fraction dvd(Fraction f1, Fraction f2) {
    if (f2.numerator == 0) {
        cout << "[Помилка: Дiлення на нуль!] ";
        return Fraction{ 0, 1 };
    }
    return Fraction{ f1.numerator * f2.denominator, f1.denominator * f2.numerator };
}

int main() {
    Fraction f1{ 7, 3 };  // 7/3 (або 2 i 1/3)
    Fraction f2{ 5, 6 };  // 5/6

    cout << "Дрiб 1: "; printFraction(f1);
    cout << "Дрiб 2: "; printFraction(f2);

    cout << "\nСума: "; printFraction(add(f1, f2));
    cout << "Рiзниця: "; printFraction(sub(f1, f2));
    cout << "Множення: "; printFraction(mul(f1, f2));
    cout << "Дiлення: "; printFraction(dvd(f1, f2));

    return 0;
}
3333
#include <iostream>

using namespace std;

struct WashingMachine {
    char brand[30];
    char color[20];
    double width;
    double length;
    double height;
    int power;
    int spinSpeed;
    int maxTemperature;
};

int main() {
    WashingMachine wm;

    // Заповнюємо текстові поля вручну (імітація strcpy)
    int i = 0;
    const char* tempBrand = "LG Smart";
    while (tempBrand[i] != '\0') { wm.brand[i] = tempBrand[i]; i++; }
    wm.brand[i] = '\0';

    i = 0;
    const char* tempColor = "Сiрий";
    while (tempColor[i] != '\0') { wm.color[i] = tempColor[i]; i++; }
    wm.color[i] = '\0';

    // Заповнюємо числові поля
    wm.width = 60.0;
    wm.length = 45.0;
    wm.height = 85.0;
    wm.power = 2200;
    wm.spinSpeed = 1200;
    wm.maxTemperature = 95;

    // Ілюстрація роботи (виведення на екран)
    cout << "=== Характеристики пральної машини ===\n";
    cout << "Фiрма: " << wm.brand << "\nКолiр: " << wm.color << endl;
    cout << "Габарити (ШхДхВ): " << wm.width << "x" << wm.length << "x" << wm.height << " см\n";
    cout << "Потужнiсть: " << wm.power << " Вт\n";
    cout << "Швидкiсть вiджимання: " << wm.spinSpeed << " об/хв\n";
    cout << "Макс. температура нагрiвання: " << wm.maxTemperature << " °C" << endl;

    return 0;
}