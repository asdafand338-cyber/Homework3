1111
#include <iostream>

using namespace std;

// 1. Створюємо тип-синонім для покажчика на функцію за допомогою typedef.
// Наші функції пошуку прийматимуть два масиви та їхні розміри, а повертатимуть double.
typedef double (*OperationFunc)(const int*, int, const int*, int);

// --- Функції, які ми будемо передавати через покажчик ---

// Функція пошуку загального максимуму в обох масивах
double getMax(const int arrA[], int sizeA, const int arrB[], int sizeB) {
    int maxVal = arrA[0];
    for (int i = 0; i < sizeA; i++) {
        if (arrA[i] > maxVal) maxVal = arrA[i];
    }
    for (int i = 0; i < sizeB; i++) {
        if (arrB[i] > maxVal) maxVal = arrB[i];
    }
    return maxVal;
}

// Функція пошуку загального мінімуму в обох масивах
double getMin(const int arrA[], int sizeA, const int arrB[], int sizeB) {
    int minVal = arrA[0];
    for (int i = 0; i < sizeA; i++) {
        if (arrA[i] < minVal) minVal = arrA[i];
    }
    for (int i = 0; i < sizeB; i++) {
        if (arrB[i] < minVal) minVal = arrB[i];
    }
    return minVal;
}

// Функція пошуку спільного середнього арифметичного для всіх елементів
double getAvg(const int arrA[], int sizeA, const int arrB[], int sizeB) {
    double sum = 0;
    for (int i = 0; i < sizeA; i++) sum += arrA[i];
    for (int i = 0; i < sizeB; i++) sum += arrB[i];
    return sum / (sizeA + sizeB);
}

// --- Головна функція Action за умовою завдання ---

// Вона приймає масиви, їхні розміри та покажчик на обрану функцію
double Action(const int arrA[], int sizeA, const int arrB[], int sizeB, OperationFunc func) {
    // Викликаємо функцію, на яку вказує покажчик func, і повертаємо результат
    return func(arrA, sizeA, arrB, sizeB);
}

int main() {
    const int SIZE_A = 5;
    const int SIZE_B = 4;

    int A[SIZE_A] = { 12, 45, 7, 23, 19 };
    int B[SIZE_B] = { 14, 88, 3, 31 };

    // Виводимо масиви на екран для наочності
    cout << "Масив A: ";
    for (int i = 0; i < SIZE_A; i++) cout << A[i] << " ";
    cout << "\nМасив B: ";
    for (int i = 0; i < SIZE_B; i++) cout << B[i] << " ";
    cout << "\n\n";

    // Відображаємо меню користувачеві
    cout << "=== МЕНЮ ОБРОБКИ ===" << endl;
    cout << "1. Знайти максимум (max)" << endl;
    cout << "2. Знайти мiнiмум (min)" << endl;
    cout << "3. Знайти середнє (avg)" << endl;
    cout << "Ваш вибiр: ";
    int choice;
    cin >> choice;

    // Оголошуємо покажчик на функцію та ініціалізуємо його нульовим покажчиком
    OperationFunc selectedOperation = nullptr;

    // Залежно від вибору присвоюємо покажчику адресу відповідної функції
    switch (choice) {
    case 1:
        selectedOperation = getMax;
        break;
    case 2:
        selectedOperation = getMin;
        break;
    case 3:
        selectedOperation = getAvg;
        break;
    default:
        cout << "Некоректний вибiр операцiї!" << endl;
        return 1;
    }

    // Викликаємо функцію Action, передаючи туди масиви та покажчик на функцію
    double result = Action(A, SIZE_A, B, SIZE_B, selectedOperation);

    cout << "\nРезультат роботи функцiї Action: " << result << endl;

    return 0;
    