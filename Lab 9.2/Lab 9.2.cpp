#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <fcntl.h> 
#include <io.h>    

using namespace std;

// Specializations
enum Specialization { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INF, LABOR_TRAINING };
static wstring specStrings[] = { L"Comp. Science", L"Informatics", L"Math & Econ", L"Phys & Inf", L"Vocational" };

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    wstring lastName = L"";
    int course = 0;
    Specialization spec = COMPUTER_SCIENCE;
    int physicsGrade = 0;
    int mathGrade = 0;
    ThirdGrade thirdGrade = { 0 };

    Student() noexcept = default;
};

// Function to get the value of the specialized grade (Option 7)
static int getThirdGradeValue(const Student& s) {
    if (s.spec == COMPUTER_SCIENCE) return s.thirdGrade.programming;
    if (s.spec == INFORMATICS) return s.thirdGrade.numericalMethods;
    return s.thirdGrade.pedagogy;
}

// 1. Data input
static void create(Student* p, const int n) {
    for (int i = 0; i < n; i++) {
        wcout << L"\nStudent #" << i + 1 << L":" << endl;
        wcout << L" Last Name: "; wcin >> p[i].lastName;
        wcout << L" Course: "; wcin >> p[i].course;
        int s = 0;
        wcout << L" Specialization (0-CS, 1-INF, 2-ME, 3-PI, 4-VT): "; wcin >> s;
        p[i].spec = (Specialization)s;
        wcout << L" Physics grade: "; wcin >> p[i].physicsGrade;
        wcout << L" Math grade: "; wcin >> p[i].mathGrade;

        if (p[i].spec == COMPUTER_SCIENCE) {
            wcout << L" Programming grade: "; wcin >> p[i].thirdGrade.programming;
        }
        else if (p[i].spec == INFORMATICS) {
            wcout << L" Numerical Methods grade: "; wcin >> p[i].thirdGrade.numericalMethods;
        }
        else {
            wcout << L" Pedagogy grade: "; wcin >> p[i].thirdGrade.pedagogy;
        }
    }
}

// 2. Table output (Perfectly aligned)
static void print(Student* p, const int n, int* I = nullptr) {
    // Top border
    wcout << L"\n+---+-------------+-----+--------------------+-----+-----+-----+-----+-----+" << endl;
    // Header
    wcout << L"| # | Last Name   | Crs | Specialization     | Phs | Mat | Prg | Num | Ped |" << endl;
    // Divider
    wcout << L"+---+-------------+-----+--------------------+-----+-----+-----+-----+-----+" << endl;

    for (int i = 0; i < n; i++) {
        int idx = 0;
        if (I == nullptr) idx = i;
        else idx = I[i];

        // Rows
        wcout << L"| " << setw(1) << right << i + 1 << L" | "
            << setw(11) << left << p[idx].lastName << L" | "
            << setw(3) << right << p[idx].course << L" | "
            << setw(18) << left << specStrings[p[idx].spec] << L" | "
            << setw(3) << right << p[idx].physicsGrade << L" | "
            << setw(3) << right << p[idx].mathGrade << L" | ";

        if (p[idx].spec == COMPUTER_SCIENCE)
            wcout << setw(3) << right << p[idx].thirdGrade.programming << L" |     |     |" << endl;
        else if (p[idx].spec == INFORMATICS)
            wcout << L"    | " << setw(3) << right << p[idx].thirdGrade.numericalMethods << L" |     |" << endl;
        else
            wcout << L"    |     | " << setw(3) << right << p[idx].thirdGrade.pedagogy << L" |" << endl;
    }
    // Bottom border
    wcout << L"+---+-------------+-----+--------------------+-----+-----+-----+-----+-----+" << endl;
}

// 3. Physical sorting
static void sortByRules(Student* p, const int n) {
    sort(p, p + n, [](const Student& a, const Student& b) {
        if (a.spec != b.spec) return a.spec < b.spec;
        int gA = getThirdGradeValue(a), gB = getThirdGradeValue(b);
        if (gA != gB) return gA < gB;
        return a.lastName < b.lastName;
        });
}

// 4. Index sorting
static int* buildIndex(Student* p, const int n) {
    int* I = new int[n];
    for (int i = 0; i < n; i++) I[i] = i;
    sort(I, I + n, [&](int i, int j) {
        if (p[i].spec != p[j].spec) return p[i].spec < p[j].spec;
        int gI = getThirdGradeValue(p[i]), gJ = getThirdGradeValue(p[j]);
        if (gI != gJ) return gI < gJ;
        return p[i].lastName < p[j].lastName;
        });
    return I;
}

// 5. Binary Search
static int binarySearch(Student* p, const int n, wstring name, int spec, int grade) {
    int L = 0, R = n - 1;
    while (L <= R) {
        int m = (L + R) / 2;
        int currentGrade = getThirdGradeValue(p[m]);

        if (p[m].lastName == name && p[m].spec == spec && currentGrade == grade) return m;

        if (p[m].spec < spec ||
            (p[m].spec == spec && currentGrade < grade) ||
            (p[m].spec == spec && currentGrade == grade && p[m].lastName < name))
            L = m + 1;
        else
            R = m - 1;
    }
    return -1;
}

int main() {
    (void)_setmode(_fileno(stdout), _O_U16TEXT);
    (void)_setmode(_fileno(stdin), _O_U16TEXT);

    int n;
    wcout << L"Enter number of students: ";
    wcin >> n;

    Student* p = new Student[n];
    int* I = nullptr;
    int choice = -1;

    do {
        wcout << L"\n--- MENU ---\n";
        wcout << L"1. Input data\n2. Display table\n3. Sort (physically)\n4. Sort (indexed)\n5. Binary search\n0. Exit\nSelection: ";
        wcin >> choice;

        switch (choice) {
        case 1: create(p, n); break;
        case 2: print(p, n); break;
        case 3: sortByRules(p, n); print(p, n); break;
        case 4:
            if (I) delete[] I;
            I = buildIndex(p, n);
            print(p, n, I);
            break;
        case 5: {
            wstring sname; int s_spec, s_grade;
            wcout << L"Last name to find: "; wcin >> sname;
            wcout << L"Specialization (0-4): "; wcin >> s_spec;
            wcout << L"Major subject grade: "; wcin >> s_grade;

            sortByRules(p, n);
            int res = binarySearch(p, n, sname, s_spec, s_grade);

            if (res != -1) wcout << L"Found! Position in list: " << res + 1 << endl;
            else wcout << L"Student not found." << endl;
            break;
        }
        }
    } while (choice != 0);

    delete[] p;
    if (I) delete[] I;

    return 0;
}