#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cstring>
#include <cmath>


using namespace std;

enum Specialty {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

union ThirdMark {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    char surname[50];
    int course;
    int specialty;
    int physics;
    int math;
    ThirdMark third;
};

int inputIntInRange(const char* prompt, int minValue, int maxValue) {
    int value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введіть ціле число.\n";
            continue;
        }

        if (value < minValue || value > maxValue) {
            cout << "Помилка: число повинно бути в межах [" << minValue << "; " << maxValue << "].\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

double inputDoubleValue(const char* prompt) {
    double value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введіть число.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

void inputSurname(char surname[], int size) {
    while (true) {
        cout << "Прізвище: ";
        cin.getline(surname, size);

        if (strlen(surname) == 0) {
            cout << "Помилка: прізвище не може бути порожнім.\n";
            continue;
        }

        return;
    }
}

const char* specialityName(int s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Комп. науки";
    case INFORMATICS: return "Інформ.";
    case MATH_ECONOMICS: return "Мат. і екон.";
    case PHYSICS_INFORMATICS: return "Фіз. та інф.";
    case LABOR_TRAINING: return "Труд. навч.";
    default: return "Невідомо";
    }
}

double avg(const Student& s) {
    switch (s.specialty) {
    case COMPUTER_SCIENCE:
        return (s.physics + s.math + s.third.programming) / 3.0;
    case INFORMATICS:
        return (s.physics + s.math + s.third.numericalMethods) / 3.0;
    default:
        return (s.physics + s.math + s.third.pedagogy) / 3.0;
    }
}

void inputStudent(Student& s) {
    inputSurname(s.surname, 50);
    s.course = inputIntInRange("Курс (1-4): ", 1, 4);
    s.specialty = inputIntInRange("Спеціальність (0-КН,1-Інф,2-МЕ,3-ФІ,4-ТН): ", 0, 4);
    s.physics = inputIntInRange("Фізика (0-5): ", 0, 5);
    s.math = inputIntInRange("Математика (0-5): ", 0, 5);

    switch (s.specialty) {
    case COMPUTER_SCIENCE:
        s.third.programming = inputIntInRange("Програмування (0-5): ", 0, 5);
        break;
    case INFORMATICS:
        s.third.numericalMethods = inputIntInRange("Чисельні методи (0-5): ", 0, 5);
        break;
    default:
        s.third.pedagogy = inputIntInRange("Педагогіка (0-5): ", 0, 5);
        break;
    }
}

void writeStudentToBinaryFile(ofstream& fout, const Student& s) {
    fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
}

bool readStudentFromBinaryFile(ifstream& fin, Student& s) {
    return static_cast<bool>(fin.read(reinterpret_cast<char*>(&s), sizeof(Student)));
}

void createBinaryFile(const char* filename, int n) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Не вдалося відкрити файл для запису.\n";
        return;
    }

    Student s;
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент #" << i + 1 << '\n';
        inputStudent(s);
        writeStudentToBinaryFile(fout, s);
    }

    fout.close();
    cout << "Файл сформовано.\n";
}

void printTableHeader() {
    cout << fixed << setprecision(2);
    cout << left;

    cout << "\n============================================================================================================\n";
    cout << "| № | Прізвище        | Курс  | Спец                   | Фіз   | Мат   | Прогр.| Числ. | Пед.  | Сер.бал |\n";
    cout << "============================================================================================================\n";
}

void printStudentRow(const Student& s, int number) {
    cout << "| " << setw(2) << number
        << "| " << setw(16) << s.surname
        << "| " << setw(6) << s.course
        << "| " << setw(23) << specialityName(s.specialty)
        << "| " << setw(6) << s.physics
        << "| " << setw(6) << s.math;

    switch (s.specialty) {
    case COMPUTER_SCIENCE:
        cout << "| " << setw(6) << s.third.programming
            << "| " << setw(6) << "-"
            << "| " << setw(6) << "-";
        break;
    case INFORMATICS:
        cout << "| " << setw(6) << "-"
            << "| " << setw(6) << s.third.numericalMethods
            << "| " << setw(6) << "-";
        break;
    default:
        cout << "| " << setw(6) << "-"
            << "| " << setw(6) << "-"
            << "| " << setw(6) << s.third.pedagogy;
        break;
    }

    cout << "| " << setw(8) << avg(s) << "|\n";
}

void printBinaryFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Не вдалося відкрити файл для читання.\n";
        return;
    }

    Student s;
    int number = 1;

    printTableHeader();

    while (readStudentFromBinaryFile(fin, s)) {
        printStudentRow(s, number);
        number++;
    }

    cout << "============================================================================================================\n";

    if (number == 1) {
        cout << "Файл порожній.\n";
    }

    fin.close();
}

bool compareStudents(const Student& a, const Student& b) {
    if (a.course != b.course)
        return a.course < b.course;

    if (fabs(avg(a) - avg(b)) > 0.001)
        return avg(a) < avg(b);

    return strcmp(a.surname, b.surname) > 0;
}

int getRecordCountInBinaryFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        return -1;
    }

    fin.seekg(0, ios::end);
    int count = static_cast<int>(fin.tellg() / sizeof(Student));
    fin.close();

    return count;
}

bool readStudentByIndex(const char* filename, int index, Student& s) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        return false;
    }

    fin.seekg(index * sizeof(Student), ios::beg);
    bool ok = static_cast<bool>(fin.read(reinterpret_cast<char*>(&s), sizeof(Student)));
    fin.close();

    return ok;
}

bool writeStudentByIndex(const char* filename, int index, const Student& s) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    if (!file) {
        return false;
    }

    file.seekp(index * sizeof(Student), ios::beg);
    file.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    bool ok = static_cast<bool>(file);
    file.close();

    return ok;
}

void physicalSortBinaryFile(const char* filename) {
    int recordCount = getRecordCountInBinaryFile(filename);
    if (recordCount == -1) {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    if (recordCount == 0) {
        cout << "Файл порожній.\n";
        return;
    }

    Student a, b;

    for (int i = 0; i < recordCount - 1; i++) {
        for (int j = 0; j < recordCount - i - 1; j++) {
            if (!readStudentByIndex(filename, j, a) || !readStudentByIndex(filename, j + 1, b)) {
                cout << "Помилка читання файлу.\n";
                return;
            }

            if (!compareStudents(a, b)) {
                if (!writeStudentByIndex(filename, j, b) || !writeStudentByIndex(filename, j + 1, a)) {
                    cout << "Помилка запису у файл.\n";
                    return;
                }
            }
        }
    }

    cout << "Файл фізично відсортовано.\n";
}

int buildIndexArray(const char* filename, int idx[], int maxSize) {
    int count = getRecordCountInBinaryFile(filename);
    if (count == -1) {
        return -1;
    }

    if (count > maxSize) {
        return -2;
    }

    for (int i = 0; i < count; i++) {
        idx[i] = i;
    }

    Student a, b;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (!readStudentByIndex(filename, idx[j], a) || !readStudentByIndex(filename, idx[j + 1], b)) {
                return -1;
            }

            if (!compareStudents(a, b)) {
                int temp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = temp;
            }
        }
    }

    return count;
}

void printIndexArray(const int idx[], int count, const char* filename) {
    if (count <= 0) {
        cout << "Індексний масив порожній.\n";
        return;
    }

    cout << "\nІндексний масив:\n";
    for (int i = 0; i < count; i++) {
        cout << idx[i] << ' ';
    }
    cout << "\n";

    cout << "\nПорядок студентів за індексами:\n";
    Student s;
    for (int i = 0; i < count; i++) {
        if (readStudentByIndex(filename, idx[i], s)) {
            cout << idx[i] << " -> " << s.surname << '\n';
        }
    }
}

int compareKeyWithStudent(const Student& s, const char surname[], int course, double avValue) {
    if (s.course < course) return -1;
    if (s.course > course) return 1;

    if (avg(s) < avValue - 0.01) return -1;
    if (avg(s) > avValue + 0.01) return 1;

    int cmp = strcmp(s.surname, surname);
    if (cmp > 0) return -1;
    if (cmp < 0) return 1;

    return 0;
}

int binarySearchInSortedBinaryFile(const char* filename, const char surname[], int course, double avValue) {
    int count = getRecordCountInBinaryFile(filename);
    if (count == -1) {
        return -2;
    }

    int left = 0;
    int right = count - 1;
    Student s;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (!readStudentByIndex(filename, mid, s)) {
            return -2;
        }

        int cmp = compareKeyWithStudent(s, surname, course, avValue);

        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

void menu() {
    cout << "\n1. Ввід у бінарний файл\n";
    cout << "2. Вивід з бінарного файлу\n";
    cout << "3. Фізичне сортування файлу\n";
    cout << "4. Індексне сортування\n";
    cout << "5. Бінарний пошук\n";
    cout << "0. Вихід\n";
}

int main() {
    setlocale(LC_ALL, "ukr");

    char filename[100];
    const int MAX_RECORDS = 1000;
    int idx[MAX_RECORDS];
    int choice;

    cout << "Введіть ім'я бінарного файлу: ";
    cin.getline(filename, 100);

    do {
        menu();
        choice = inputIntInRange("Ваш вибір: ", 0, 5);

        switch (choice) {
        case 1: {
            int n = inputIntInRange("Кількість студентів: ", 1, 1000);
            createBinaryFile(filename, n);
            break;
        }

        case 2:
            printBinaryFile(filename);
            break;

        case 3:
            physicalSortBinaryFile(filename);
            break;

        case 4: {
            int count = buildIndexArray(filename, idx, MAX_RECORDS);

            if (count == -1)
                cout << "Не вдалося відкрити або прочитати файл.\n";
            else if (count == -2)
                cout << "Забагато записів для індексного масиву.\n";
            else
                printIndexArray(idx, count, filename);
            break;
        }

        case 5: {
            char surname[50];
            int course;
            double avValue;

            inputSurname(surname, 50);
            course = inputIntInRange("Курс: ", 1, 4);
            avValue = inputDoubleValue("Середній бал: ");

            int result = binarySearchInSortedBinaryFile(filename, surname, course, avValue);

            if (result == -2)
                cout << "Не вдалося відкрити або прочитати файл.\n";
            else if (result == -1)
                cout << "Не знайдено.\n";
            else
                cout << "Знайдено: позиція " << result + 1 << '\n';

            break;
        }

        case 0:
            cout << "Завершення програми.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}