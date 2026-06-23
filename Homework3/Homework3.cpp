111
#include <iostream>

using namespace std;

// Передаємо cols за посиланням, щоб оновити розмір у main
void addColumn(int**& matrix, int rows, int& cols, int index, int newValue) {
    if (index < 0 || index > cols) {
        cout << "Некоректний iндекс для вставки стовпчика!\n";
        return;
    }

    for (int i = 0; i < rows; i++) {
        int* newRow = new int[cols + 1];

        // Копіюємо елементи до індексу вставки
        for (int j = 0; j < index; j++) {
            newRow[j] = matrix[i][j];
        }

        newRow[index] = newValue; // Вставляємо нове значення

        // Копіюємо елементи після індексу вставки
        for (int j = index; j < cols; j++) {
            newRow[j + 1] = matrix[i][j];
        }

        delete[] matrix[i]; // Видаляємо старий рядок
        matrix[i] = newRow;  // Перенаправляємо покажчик
    }
    cols++; // Збільшуємо загальну кількість стовпців
}

int main() {
    int rows = 3, cols = 3;
    int** matrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols] {1, 2, 3}; // Для тесту всі рядки однакові
    }

    cout << "Початкова матриця:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    // Вставимо стовпчик із числом 99 на позицію 1 (другий стовпчик)
    addColumn(matrix, rows, cols, 1, 99);

    cout << "\nМатриця пiсля додавання стовпчика:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    for (int i = 0; i < rows; i++) delete[] matrix[i];
    delete[] matrix;
    return 0;
}
2222
#include <iostream>

using namespace std;

void removeColumn(int**& matrix, int rows, int& cols, int index) {
    if (index < 0 || index >= cols) {
        cout << "Некоректний iндекс для видалення стовпчика!\n";
        return;
    }

    for (int i = 0; i < rows; i++) {
        if (cols == 1) {
            delete[] matrix[i];
            matrix[i] = nullptr;
            continue;
        }

        int* newRow = new int[cols - 1];
        int newJ = 0;
        for (int j = 0; j < cols; j++) {
            if (j == index) continue; // Пропускаємо стовпчик, який видаляємо
            newRow[newJ++] = matrix[i][j];
        }
        delete[] matrix[i];
        matrix[i] = newRow;
    }
    cols--;
}

int main() {
    int rows = 3, cols = 4;
    int** matrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols] {10, 20, 30, 40};
    }

    cout << "Початкова матриця:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    // Видалимо третій стовпчик (індекс 2, тобто число 30)
    removeColumn(matrix, rows, cols, 2);

    cout << "\nПiсля видалення стовпчика iз iндексом 2:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    for (int i = 0; i < rows; i++) if (matrix[i]) delete[] matrix[i];
    delete[] matrix;
    return 0;
}
3333
#include <iostream>

using namespace std;

// Допоміжні функції для зсуву на 1 позицію
void shiftRowsUp(int** matrix, int rows, int cols) {
    int* temp = matrix[0];
    for (int i = 0; i < rows - 1; i++) matrix[i] = matrix[i + 1];
    matrix[rows - 1] = temp;
}

void shiftRowsDown(int** matrix, int rows, int cols) {
    int* temp = matrix[rows - 1];
    for (int i = rows - 1; i > 0; i--) matrix[i] = matrix[i - 1];
    matrix[0] = temp;
}

void shiftColsLeft(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        int temp = matrix[i][0];
        for (int j = 0; j < cols - 1; j++) matrix[i][j] = matrix[i][j + 1];
        matrix[i][cols - 1] = temp;
    }
}

void shiftColsRight(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        int temp = matrix[i][cols - 1];
        for (int j = cols - 1; j > 0; j--) matrix[i][j] = matrix[i][j - 1];
        matrix[i][0] = temp;
    }
}

void cyclicShift(int** matrix, int rows, int cols, int type, int dir, int count) {
    // Оптимізуємо кількість зсувів (зсув на розмір масиву повертає його до початкового стану)
    if (type == 1) count %= rows;
    else count %= cols;

    for (int c = 0; c < count; c++) {
        if (type == 1) { // Рядки
            if (dir == 1) shiftRowsUp(matrix, rows, cols);
            else shiftRowsDown(matrix, rows, cols);
        }
        else { // Стовпчики
            if (dir == 1) shiftColsLeft(matrix, rows, cols);
            else shiftColsRight(matrix, rows, cols);
        }
    }
}

int main() {
    int rows = 3, cols = 3;
    int** matrix = new int* [rows];
    int val = 1;
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) matrix[i][j] = val++;
    }

    cout << "Оригiнал:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << "\t";
        cout << "\n";
    }

    // Зсув стовпчиків (type=2) вправо (dir=2) на 1 раз (count=1)
    cyclicShift(matrix, rows, cols, 2, 2, 1);

    cout << "\nПiсля циклічного зсуву стовпчикiв вправо на 1:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << "\t";
        cout << "\n";
    }

    for (int i = 0; i < rows; i++) delete[] matrix[i];
    delete[] matrix;
    return 0;
}
44444
#include <iostream>

using namespace std;

// Повертає покажчик на нову транспоновану матрицю, змінюючи значення нових рядків та стовпців
int** transposeMatrix(int** matrix, int rows, int cols, int& newRows, int& newCols) {
    newRows = cols;
    newCols = rows;

    int** tMatrix = new int* [newRows];
    for (int i = 0; i < newRows; i++) {
        tMatrix[i] = new int[newCols];
        for (int j = 0; j < newCols; j++) {
            tMatrix[i][j] = matrix[j][i]; // Головне правило транспонування
        }
    }
    return tMatrix;
}

int main() {
    int rows = 2, cols = 3; // Матриця 2х3
    int** matrix = new int* [rows];
    matrix[0] = new int[cols] {1, 2, 3};
    matrix[1] = new int[cols] {4, 5, 6};

    cout << "Матриця 2х3:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    int nRows, nCols;
    int** transposed = transposeMatrix(matrix, rows, cols, nRows, nCols);

    cout << "\nТранспонована матриця 3х2:\n";
    for (int i = 0; i < nRows; i++) {
        for (int j = 0; j < nCols; j++) cout << transposed[i][j] << " ";
        cout << "\n";
    }

    for (int i = 0; i < rows; i++) delete[] matrix[i];
    delete[] matrix;
    for (int i = 0; i < nRows; i++) delete[] transposed[i];
    delete[] transposed;
    return 0;
}
55555
#include <iostream>

using namespace std;

// Функція для ручного порівняння C-рядків (повертає true, якщо однакові)
bool stringsEqual(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false;
        i++;
    }
    return (str1[i] == str2[i]);
}

// Функція ручного копіювання C-рядків
void stringCopy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int main() {
    int capacity = 10;
    int currentSize = 0;

    // Створюємо динамічний масив: 2 рядки. 
    // Рядок 0 — масив покажчиків на імена, Рядок 1 — масив покажчиків на телефони
    char*** db = new char** [2];
    db[0] = new char* [capacity]; // Імена
    db[1] = new char* [capacity]; // Телефони

    int choice;
    do {
        cout << "\n=== ДОВIДНИК ===\n1. Додати контакт\n2. Пошук за iм'ям\n3. Пошук за телефоном\n4. Змiнити контакт\n0. Вихiд\nВибiр: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            if (currentSize >= capacity) {
                cout << "Довiдник заповнений!\n";
                continue;
            }
            char tempName[50], tempPhone[50];
            cout << "Введiть iм'я: "; cin.getline(tempName, 50);
            cout << "Введiть телефон: "; cin.getline(tempPhone, 50);

            db[0][currentSize] = new char[50];
            db[1][currentSize] = new char[50];
            stringCopy(db[0][currentSize], tempName);
            stringCopy(db[1][currentSize], tempPhone);
            currentSize++;
            cout << "Контакт додано!\n";
        }
        else if (choice == 2 || choice == 3) {
            char query[50];
            cout << "Введiть рядок для пошуку: "; cin.getline(query, 50);
            bool found = false;
            for (int i = 0; i < currentSize; i++) {
                char* target = (choice == 2) ? db[0][i] : db[1][i];
                if (stringsEqual(target, query)) {
                    cout << "Знайдено: " << db[0][i] << " — " << db[1][i] << "\n";
                    found = true;
                }
            }
            if (!found) cout << "Нiчого не знайдено.\n";
        }
        else if (choice == 4) {
            char nameToChange[50];
            cout << "Введiть iм'я контакту для змiни: "; cin.getline(nameToChange, 50);
            bool found = false;
            for (int i = 0; i < currentSize; i++) {
                if (stringsEqual(db[0][i], nameToChange)) {
                    cout << "Нове iм'я: "; cin.getline(db[0][i], 50);
                    cout << "Новий телефон: "; cin.getline(db[1][i], 50);
                    cout << "Данi оновлено!\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Контакт не знайдено.\n";
        }
    } while (choice != 0);

    // Очищення пам'яті
    for (int i = 0; i < currentSize; i++) {
        delete[] db[0][i];
        delete[] db[1][i];
    }
    delete[] db[0];
    delete[] db[1];
    delete[] db;
    return 0;
}