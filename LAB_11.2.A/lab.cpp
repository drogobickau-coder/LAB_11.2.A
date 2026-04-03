#include <iostream>
#include <fstream>
#include <iomanip>
#include <Windows.h>
#pragma execution_character_set("utf-8")


using namespace std;

enum Speciality { CS, ME, DT, PI, IT };
string specialityNames[] = { "CS", "ME", "DT", "PI", "IT" };

struct Student {
    char surname[50];
    int course;
    Speciality speciality;
    int fizyka;
    int matematyka;
    int informatyka;
};

void Create(const char* filename, const int N) {
    ofstream fout(filename, ios::binary);
    if (!fout) return;

    Student st;
    for (int i = 0; i < N; i++) {
        cout << endl << "Студент № " << i + 1 << ":" << endl;
        cout << "  Прізвище: ";
        cin >> ws;
        cin.getline(st.surname, 50);
        cout << "  Курс (1-4): ";
        cin >> st.course;
        cout << "  Спеціальність (0 - CS, 1 - ME, 2 - DT, 3 - PI, 4 - IT): ";
        int spec;
        cin >> spec;
        st.speciality = (Speciality)spec;
        cout << "  Оцінка з фізики (1-5): ";
        cin >> st.fizyka;
        cout << "  Оцінка з математики (1-5): ";
        cin >> st.matematyka;
        cout << "  Оцінка з інформатики (1-5): ";
        cin >> st.informatyka;
        fout.write((char*)&st, sizeof(Student));
    }
    fout.close();
}

void Print(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return;

    cout << endl << "==========================================================================================" << endl;
    cout << "| " << setw(3) << "№" << " | "
        << setw(15) << left << "Прізвище" << " | "
        << setw(4) << "Курс" << " | "
        << setw(13) << left << "Спеціальність" << " | "
        << setw(6) << "Фізика" << " | "
        << setw(10) << "Математика" << " | "
        << setw(11) << "Інформатика" << " |" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;

    Student st;
    int i = 0;
    while (fin.read((char*)&st, sizeof(Student))) {
        cout << "| " << setw(3) << right << i + 1 << " | "
            << setw(15) << left << st.surname << " | "
            << setw(4) << right << st.course << " | "
            << setw(13) << left << specialityNames[(int)st.speciality] << " | "
            << setw(6) << right << st.fizyka << " | "
            << setw(10) << right << st.matematyka << " | "
            << setw(11) << right << st.informatyka << " |" << endl;
        i++;
    }
    cout << "==========================================================================================" << endl << endl;
    fin.close();
}

int Count(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;

    Student st;
    int count = 0;
    while (fin.read((char*)&st, sizeof(Student))) {
        double avg = (st.fizyka + st.matematyka + st.informatyka) / 3.0;
        if (avg < 4.0) count++;
    }
    fin.close();
    return count;
}

string Find(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return "";

    Student st;
    double sumFiz = 0, sumMat = 0, sumInf = 0;
    int count = 0;

    while (fin.read((char*)&st, sizeof(Student))) {
        sumFiz += st.fizyka;
        sumMat += st.matematyka;
        sumInf += st.informatyka;
        count++;
    }
    fin.close();

    if (count == 0) return "Файл порожній";

    double avgFiz = sumFiz / count;
    double avgMat = sumMat / count;
    double avgInf = sumInf / count;

    if (avgFiz <= avgMat && avgFiz <= avgInf) return "Фізика";
    if (avgMat <= avgFiz && avgMat <= avgInf) return "Математика";
    return "Інформатика";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    {
        setlocale(LC_ALL, "uk_UA.UTF-8");
    }

    char filename[100];
    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    int N;
    cout << "Введіть кількість студентів: ";
    cin >> N;

    if (N > 0) Create(filename, N);
    Print(filename);

    cout << "Кількість студентів із середнім балом < 4: " << Count(filename) << endl;
    cout << "Предмет із найменшим середнім балом: " << Find(filename) << endl;

    return 0;
}