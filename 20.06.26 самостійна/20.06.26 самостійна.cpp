1111
#include <iostream>

using namespace std;

// Структура для комплексного числа
struct Complex {
    double re; // Дійсна частина
    double im; // Уявна частина
};

// Функція для друку комплексного числа
void printComplex(const Complex& c) {
    if (c.im >= 0)
        cout << c.re << " + " << c.im << "i" << endl;
    else
        cout << c.re << " - " << -c.im << "i" << endl;
}

// Додавання
Complex add(const Complex& c1, const Complex& c2) {
    return Complex{ c1.re + c2.re, c1.im + c2.im };
}

// Віднімання
Complex sub(const Complex& c1, const Complex& c2) {
    return Complex{ c1.re - c2.re, c1.im - c2.im };
}

// Множення: (a + bi)*(c + di) = (ac - bd) + (bc + ad)i
Complex mul(const Complex& c1, const Complex& c2) {
    return Complex{
        c1.re * c2.re - c1.im * c2.im,
        c1.im * c2.re + c1.re * c2.im
    };
}

// Ділення
Complex dvd(const Complex& c1, const Complex& c2) {
    double denominator = c2.re * c2.re + c2.im * c2.im;
    if (denominator == 0) {
        cout << "Помилка: Дiлення на нуль! Повернено 0.\n";
        return Complex{ 0, 0 };
    }
    return Complex{
        (c1.re * c2.re + c1.im * c2.im) / denominator,
        (c1.im * c2.re - c1.re * c2.im) / denominator
    };
}

int main() {
    Complex num1{ 3.0, 4.0 };  // 3 + 4i
    Complex num2{ 1.0, -2.0 }; // 1 - 2i

    cout << "Число 1: "; printComplex(num1);
    cout << "Число 2: "; printComplex(num2);

    cout << "\nСума: "; printComplex(add(num1, num2));
    cout << "Рiзниця: "; printComplex(sub(num1, num2));
    cout << "Множення: "; printComplex(mul(num1, num2));
    cout << "Дiлення: "; printComplex(dvd(num1, num2));

    return 0;
}
22222
#include <iostream>

using namespace std;

struct Car {
    double length;
    double clearance;
    double engineVolume;
    int horsepower;
    int wheelDiameter;
    char color[30];
    char transmissionType[20]; // Автомат / Механіка
};

// Функція для задавання значень автомобіля
void setCarValues(Car& c, double len, double clear, double vol, int hp, int wheel, const char* col, const char* trans) {
    c.length = len;
    c.clearance = clear;
    c.engineVolume = vol;
    c.horsepower = hp;
    c.wheelDiameter = wheel;

    // Ручне копіювання C-рядків
    int i = 0;
    while (col[i] != '\0' && i < 29) { c.color[i] = col[i]; i++; }
    c.color[i] = '\0';

    i = 0;
    while (trans[i] != '\0' && i < 19) { c.transmissionType[i] = trans[i]; i++; }
    c.transmissionType[i] = '\0';
}

// Функція відображення значень
void printCar(const Car& c) {
    cout << "Довжина: " << c.length << " м | Клiренс: " << c.clearance << " мм | Двигун: " << c.engineVolume
        << " л | Потужнiсть: " << c.horsepower << " к.с. | Колеса: R" << c.wheelDiameter
        << " | Колiр: " << c.color << " | Коробка: " << c.transmissionType << endl;
}

// Функція пошуку за об'ємом двигуна (повертає індекс або -1)
int findCarByEngine(const Car arr[], int size, double targetVolume) {
    for (int i = 0; i < size; i++) {
        if (arr[i].engineVolume == targetVolume) {
            return i;
        }
    }
    return -1;
}

int main() {
    const int SIZE = 2;
    Car showroom[SIZE];

    setCarValues(showroom[0], 4.5, 150, 2.0, 150, 17, "Чорний", "Автомат");
    setCarValues(showroom[1], 4.2, 180, 1.6, 110, 16, "Бiлий", "Механiка");

    cout << "=== Список автомобiлiв ===\n";
    for (int i = 0; i < SIZE; i++) printCar(showroom[i]);

    double searchVol = 1.6;
    int foundIdx = findCarByEngine(showroom, SIZE, searchVol);

    if (foundIdx != -1) {
        cout << "\nЗнайдено авто з двигуном " << searchVol << " л:\n";
        printCar(showroom[foundIdx]);
    }
    else {
        cout << "\nАвтомобiль з двигуном " << searchVol << " л не знайдено.\n";
    }

    return 0;
}
3333
#include <iostream>

using namespace std;

struct Book {
    char title[50];
    char author[50];
    char publisher[50];
    char genre[30];
};

// --- Допоміжні функції роботи з текстом ---
bool strEquals(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}

bool strGreater(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] > s2[i]) return true;
        if (s1[i] < s2[i]) return false;
        i++;
    }
    return s1[i] != '\0';
}

void strCpy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

// --- Функції Бібліотеки ---

void printAllBooks(const Book library[], int size) {
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". \"" << library[i].title << "\" — " << library[i].author
            << " [Видавництво: " << library[i].publisher << ", Жанр: " << library[i].genre << "]\n";
    }
}

void editBook(Book& b) {
    cout << "Введiть нову назву: "; cin.getline(b.title, 50);
    cout << "Введiть нового автора: "; cin.getline(b.author, 50);
    cout << "Введiть нове видавництво: "; cin.getline(b.publisher, 50);
    cout << "Введiть новий жанр: "; cin.getline(b.genre, 30);
}

void searchByAuthor(const Book library[], int size, const char* author) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (strEquals(library[i].author, author)) {
            cout << "- \"" << library[i].title << "\"\n";
            found = true;
        }
    }
    if (!found) cout << "Книг цього автора не знайдено.\n";
}

void searchByTitle(const Book library[], int size, const char* title) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (strEquals(library[i].title, title)) {
            cout << "Знайдено: \"" << library[i].title << "\" автора " << library[i].author << "\n";
            found = true;
        }
    }
    if (!found) cout << "Книгу з такою назвою не знайдено.\n";
}

// Сортування (type: 1 - за назвою, 2 - за автором, 3 - за видавництвом)
void sortLibrary(Book library[], int size, int type) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            bool condition = false;
            if (type == 1) condition = strGreater(library[j].title, library[j + 1].title);
            else if (type == 2) condition = strGreater(library[j].author, library[j + 1].author);
            else if (type == 3) condition = strGreater(library[j].publisher, library[j + 1].publisher);

            if (condition) {
                swap(library[j], library[j + 1]);
            }
        }
    }
}

int main() {
    const int SIZE = 10;
    Book library[SIZE] = {
        {"Kobzar", "Shevchenko", "Dnipro", "Poetry"},
        {"Tyhrolovy", "Bahrianyi", "Smoloskyp", "Novel"},
        {"Zakhar Berkut", "Franko", "Veselka", "History"},
        {"Lisova Pisnia", "Ukrainka", "Dnipro", "Drama"},
        {"Kaidasheva Simia", "Nechui-Levytskyi", "Veselka", "Comedy"},
        {"Misto", "Pidmohylnyi", "Smoloskyp", "Modernism"},
        {"Chorna Rada", "Kulish", "A-ba-ba", "History"},
        {"Intermezzo", "Kotsiubynskyi", "Dnipro", "Novella"},
        {"Eneida", "Kotliarevskyi", "A-ba-ba", "Poem"},
        {"Kaminnyi Khrest", "Stefanyk", "Veselka", "Novella"}
    };

    cout << "=== УСI КНИГИ ===\n";
    printAllBooks(library, SIZE);

    cout << "\n--- Сортування за автором ---\n";
    sortLibrary(library, SIZE, 2);
    printAllBooks(library, SIZE);

    cout << "\n--- Пошук книг видавництва 'Dnipro' (через назву/автора) ---\n";
    searchByAuthor(library, SIZE, "Shevchenko");

    return 0;
}
4444
#include <iostream>

using namespace std;

// Організуємо об'єднання для номера машини
union LicensePlate {
    int numeric;       // П'ятизначний номер (наприклад, 77777)
    char text[9];      // Текстовий номер до 8 символів (+1 для '\0')
};

struct CarVehicle {
    char color[20];
    char model[30];
    LicensePlate plate;
    bool isNumericPlate; // Прапорець: true — число, false — текст
};

// Заповнення ОДНІЄЇ машини
void fillCar(CarVehicle& c) {
    cout << "Введiть колiр: "; cin.getline(c.color, 20);
    cout << "Введiть модель: "; cin.getline(c.model, 30);

    cout << "Який тип номера? (1 - Числовий, 2 - Текстовий): ";
    int type;
    cin >> type;
    cin.ignore();

    if (type == 1) {
        cout << "Введiть 5-значний номер: ";
        cin >> c.plate.numeric;
        cin.ignore();
        c.isNumericPlate = true;
    }
    else {
        cout << "Введiть текстовий номер (до 8 симв.): ";
        cin.getline(c.plate.text, 9);
        c.isNumericPlate = false;
    }
}

// Друк ОДНІЄЇ машини
void printCarVehicle(const CarVehicle& c) {
    cout << "Модель: " << c.model << " | Колiр: " << c.color << " | Номер: ";
    if (c.isNumericPlate) {
        cout << c.plate.numeric;
    }
    else {
        cout << c.plate.text;
    }
    cout << endl;
}

// Редагування машини в масиві за індексом
void editCarInArray(CarVehicle arr[], int size, int index) {
    if (index >= 0 && index < size) {
        cout << "\n--- Редагування машини за iндексом " << index << " ---\n";
        fillCar(arr[index]);
    }
    else {
        cout << "Некоректний iндекс для редагування!\n";
    }
}

int main() {
    // 1. Тест для одного екземпляра
    cout << "=== Заповнення одного екземпляра машини ===\n";
    CarVehicle singleCar;
    fillCar(singleCar);
    cout << "\nВаша машина:\n";
    printCarVehicle(singleCar);

    // 2. Створення масиву з 10 екземплярів
    const int ARR_SIZE = 10;
    CarVehicle fleet[ARR_SIZE];

    // Для швидкого тесту заповнимо базовими значеннями лише перші дві
    fleet[0] = CarVehicle{ "Червоний", "Mazda 6", {77777}, true };
    fleet[1] = CarVehicle{ "Сiрий", "BMW M5", {.text = "BOSS"}, false };

    cout << "\n=== Друк автопарку (першi два авто) ===\n";
    printCarVehicle(fleet[0]);
    printCarVehicle(fleet[1]);

    // Редагуємо першу машину в масиві
    editCarInArray(fleet, ARR_SIZE, 0);

    cout << "\n=== Пiсля редагування ===\n";
    printCarVehicle(fleet[0]);

    return 0;
}

