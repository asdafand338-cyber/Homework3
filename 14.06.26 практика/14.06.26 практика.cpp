1111
#include <iostream>

using namespace std;

// Оголошуємо тип покажчика на функцію, яка приймає два double і повертає double
typedef double (*CalcFunc)(double, double);

// --- Набір функцій-операцій ---

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double dvd(double a, double b) {
    if (b == 0) {
        cout << "[Помилка: Дiлення на нуль!] ";
        return 0;
    }
    return a / b;
}

int main() {
    // Створюємо масив покажчиків на функції, розміщуючи їх у порядку меню
    CalcFunc operations[4] = { add, sub, mul, dvd };

    double num1, num2;
    int choice;

    cout << "=== КАЛЬКУЛЯТОР (Без if/switch) ===\n";
    cout << "1. Додавання (+)\n";
    cout << "2. Вiднiмання (-)\n";
    cout << "3. Множення (*)\n";
    cout << "4. Дiлення (/)\n";
    cout << "Ваш вибiр (1-4): ";
    cin >> choice;

    // Валідація без if/switch: вихід за межі діапазону зациклить або зламає логіку,
    // але для демонстрації чистого переходу за індексом ми просто беремо choice - 1.
    int index = choice - 1;

    cout << "Введiть два числа: ";
    cin >> num1 >> num2;

    // Викликаємо функцію прямо з масиву за отриманим індексом
    double result = operations[index](num1, num2);

    cout << "Результат: " << result << endl;

    return 0;
}
22222
#include <iostream>

using namespace std;

// Функція приймає покажчики на три масиви та їхній спільний розмір
void sumArrays(const int* arrA, const int* arrB, int* arrC, int size) {
    for (int i = 0; i < size; i++) {
        // Додаємо елементи A і B, записуємо в C
        arrC[i] = arrA[i] + arrB[i];
    }
}

int main() {
    const int SIZE = 5;

    int A[SIZE] = { 5, 10, 15, 20, 25 };
    int B[SIZE] = { 1,  2,  3,  4,  5 };
    int C[SIZE] = { 0 }; // Масив для результату, спочатку заповнений нулями

    cout << "Масив A: ";
    for (int i = 0; i < SIZE; i++) cout << A[i] << " ";
    cout << "\nМасив B: ";
    for (int i = 0; i < SIZE; i++) cout << B[i] << " ";
    cout << "\n\n";

    // Викликаємо функцію, передаючи назви масивів (вони автоматично є покажчиками на перший елемент)
    sumArrays(A, B, C, SIZE);

    cout << "Масив C (Результат суми A + B): ";
    for (int i = 0; i < SIZE; i++) {
        cout << C[i] << " ";
    }
    cout << endl;

    return 0;
}