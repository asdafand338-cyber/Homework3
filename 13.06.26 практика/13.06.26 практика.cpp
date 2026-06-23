1111,2222,33333
#include <iostream>

using namespace std;

// Допоміжна функція для друку матриці
void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

// Завдання 3: Загальна функція додавання рядка в будь-яку позицію (index)
// Передаємо rows за посиланням (int&), щоб міняти розмір матриці в main
void insertRowAt(int**& matrix, int& rows, int cols, int index) {
    if (index < 0 || index > rows) {
        cout << "Некоректний індекс для вставки рядка!" << endl;
        return;
    }

    // 1. Створюємо новий масив покажчиків (на 1 рядок більше)
    int** newMatrix = new int* [rows + 1];

    // 2. Копіюємо покажчики ДО індексу вставки
    for (int i = 0; i < index; i++) {
        newMatrix[i] = matrix[i];
    }

    // 3. Виділяємо пам'ять під новий рядок і заповнюємо його (наприклад, числами 7)
    newMatrix[index] = new int[cols];
    for (int j = 0; j < cols; j++) {
        newMatrix[index][j] = 7; // Число для наочності вставки
    }

    // 4. Копіюємо покажчики ПІСЛЯ індексу вставки
    for (int i = index; i < rows; i++) {
        newMatrix[i + 1] = matrix[i];
    }

    // 5. Видаляємо старий масив покажчиків і перенаправляємо матрицю
    delete[] matrix;
    matrix = newMatrix;
    rows++; // Збільшуємо лічильник рядків
}

// Завдання 1: Додавання рядка в кінець
void pushBackRow(int**& matrix, int& rows, int cols) {
    insertRowAt(matrix, rows, cols, rows); // Позиція вставки — поточний кінець (індекс rows)
}

// Завдання 2: Додавання рядка на початок
void pushFrontRow(int**& matrix, int& rows, int cols) {
    insertRowAt(matrix, rows, cols, 0); // Позиція вставки — 0
}

int main() {
    int rows = 3, cols = 4;
    int** matrix = new int* [rows];

    // Заповнюємо початкову матрицю одиницями
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) matrix[i][j] = 1;
    }

    cout << "Початкова матриця 3х4:" << endl;
    printMatrix(matrix, rows, cols);

    // Тест Завдання 1: Додаємо в кінець
    pushBackRow(matrix, rows, cols);
    cout << "\nПісля додавання рядка в КІНЕЦЬ (рядків стало " << rows << "):" << endl;
    printMatrix(matrix, rows, cols);

    // Тест Завдання 2: Додаємо на початок
    pushFrontRow(matrix, rows, cols);
    cout << "\nПісля додавання рядка на ПОЧАТОК (рядків стало " << rows << "):" << endl;
    printMatrix(matrix, rows, cols);

    // Тест Завдання 3: Додаємо всередину (наприклад, за індексом 2)
    insertRowAt(matrix, rows, cols, 2);
    cout << "\nПісля вставки рядка за ІНДЕКСОМ 2 (рядків стало " << rows << "):" << endl;
    printMatrix(matrix, rows, cols);

    // Очищення пам'яті
    for (int i = 0; i < rows; i++) delete[] matrix[i];
    delete[] matrix;

    return 0;
}
4444
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));
    int rows = 5, cols = 4;

    int** matrix = new int* [rows];
    cout << "Оригінальна випадкова матриця (із нулями):" << endl;
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            // Генеруємо числа від 0 до 4, щоб гарантовано з'явилися нулі
            matrix[i][j] = rand() % 5;
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    // 1. Рахуємо, скільки рядків є «чистими» (без нулів)
    int goodRowsCount = 0;
    for (int i = 0; i < rows; i++) {
        bool hasZero = false;
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 0) {
                hasZero = true;
                break;
            }
        }
        if (!hasZero) {
            goodRowsCount++;
        }
    }

    // 2. Створюємо нову матрицю для відфільтрованих рядків
    if (goodRowsCount > 0) {
        int** newMatrix = new int* [goodRowsCount];
        int newRowIdx = 0;

        for (int i = 0; i < rows; i++) {
            bool hasZero = false;
            for (int j = 0; j < cols; j++) {
                if (matrix[i][j] == 0) {
                    hasZero = true;
                    break;
                }
            }

            if (!hasZero) {
                // Якщо рядок чистий — просто копіюємо його покажчик
                newMatrix[newRowIdx] = matrix[i];
                newRowIdx++;
            }
            else {
                // Якщо в рядку був нуль — повністю видаляємо цей рядок з пам'яті
                delete[] matrix[i];
            }
        }

        // Видаляємо старий каркас покажчиків і оновлюємо матрицю
        delete[] matrix;
        matrix = newMatrix;
        rows = goodRowsCount;

        cout << "\nМатриця після видалення рядків із нулями (залишилось рядків: " << rows << "):" << endl;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) cout << matrix[i][j] << "\t";
            cout << endl;
        }
    }
    else {
        // Очищення, якщо абсолютно всі рядки містили нулі
        for (int i = 0; i < rows; i++) delete[] matrix[i];
        delete[] matrix;
        matrix = nullptr;
        rows = 0;
        cout << "\nУсі рядки містили нулі й були видалені!" << endl;
    }

    // Фінальне очищення залишків пам'яті
    if (matrix != nullptr) {
        for (int i = 0; i < rows; i++) delete[] matrix[i];
        delete[] matrix;
    }

    return 0;
}
5555
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Допоміжна функція створення та заповнення матриці випадковими числами
int** createRandomMatrix(int r, int c) {
    int** mat = new int* [r];
    for (int i = 0; i < r; i++) {
        mat[i] = new int[c];
        for (int j = 0; j < c; j++) {
            mat[i][j] = rand() % 10 + 1; // Числа від 1 до 10
        }
    }
    return mat;
}

// Допоміжна функція виведення
void printCustomMatrix(int** mat, int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) cout << mat[i][j] << "\t";
        cout << endl;
    }
}

int main() {
    srand(time(0));
    int r, c;

    cout << "Введіть кількість рядків для матриць: ";
    cin >> r;
    cout << "Введіть кількість стовпців для матриць: ";
    cin >> c;

    // Створюємо дві випадкові матриці однакового розміру
    int** matrixA = createRandomMatrix(r, c);
    int** matrixB = createRandomMatrix(r, c);

    cout << "\nМатриця A:" << endl;
    printCustomMatrix(matrixA, r, c);

    cout << "\nМатриця B:" << endl;
    printCustomMatrix(matrixB, r, c);

    // Створюємо третю матрицю для результату
    int** matrixC = new int* [r];
    for (int i = 0; i < r; i++) {
        matrixC[i] = new int[c];
        for (int j = 0; j < c; j++) {
            // Поелементне додавання: сума відповідних клітинок A та B
            matrixC[i][j] = matrixA[i][j] + matrixB[i][j];
        }
    }

    cout << "\nРезультат підсумовування (Матриця C = A + B):" << endl;
    printCustomMatrix(matrixC, r, c);

    // Очищення пам'яті для всіх трьох матриць
    for (int i = 0; i < r; i++) {
        delete[] matrixA[i];
        delete[] matrixB[i];
        delete[] matrixC[i];
    }
    delete[] matrixA;
    delete[] matrixB;
    delete[] matrixC;

    return 0;
}
