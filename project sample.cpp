#include <iostream>
#include <fstream>
using namespace std;

char sid[100][20], sname[100][50], program[100][40];
char cid[30][20], cname[30][50];
int sem[100], credit[30];
char a_sid[1000][20], a_cid[1000][20];
int present[1000], ns = 0, nc = 0, total = 0;

bool same(char a[], char b[]) {
    int i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int studentIndex(char id[]) {
    for (int i = 0; i < ns; i++) if (same(sid[i], id)) return i;
    return -1;
}

int courseIndex(char id[]) {
    for (int i = 0; i < nc; i++) if (same(cid[i], id)) return i;
    return -1;
}

int readNumber(const char message[]) {
    int n;
    while (true) {
        cout << message;
        if (cin >> n) { cin.ignore(1000, '\n'); return n; }
        cout << "Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void copyText(char to[], char from[], int size) {
    int i = 0;
    while (from[i] && i < size - 1) { to[i] = from[i]; i++; }
    to[i] = '\0';
}

void writeField(ofstream &file, char value[]) {
    file << '"';
    for (int i = 0; value[i]; i++) {
        if (value[i] == '"') file << '"';
        file << value[i];
    }
    file << '"';
}

int splitCSV(char line[], char fields[][100], int maxFields) {
    int field = 0, pos = 0;
    bool quoted = false;
    for (int i = 0; line[i] && field < maxFields; i++) {
        char ch = line[i];
        if (ch == '"') {
            if (quoted && line[i + 1] == '"') { fields[field][pos++] = '"'; i++; }
            else quoted = !quoted;
        } else if (ch == ',' && !quoted) {
            fields[field][pos] = '\0'; field++; pos = 0;
        } else if (pos < 98) fields[field][pos++] = ch;
    }
    fields[field][pos] = '\0';
    return field + 1;
}

void saveStudents() {
    ofstream file("students.csv");
    file << "Registration,Name,Program,Semester\n";
    for (int i = 0; i < ns; i++) {
        writeField(file, sid[i]); file << ',';
        writeField(file, sname[i]); file << ',';
        writeField(file, program[i]); file << ',' << sem[i] << '\n';
    }
}

void saveCourses() {
    ofstream file("courses.csv");
    file << "Code,Course,CreditHours\n";
    for (int i = 0; i < nc; i++) {
        writeField(file, cid[i]); file << ',';
        writeField(file, cname[i]); file << ',' << credit[i] << '\n';
    }
}

void saveAttendance() {
    ofstream file("attendance.csv");
    file << "Registration,CourseCode,Present\n";
    for (int i = 0; i < total; i++) {
        writeField(file, a_sid[i]); file << ',';
        writeField(file, a_cid[i]); file << ',' << present[i] << '\n';
    }
}

void loadData() {
    char line[300], fields[4][100];
    ifstream students("students.csv");
    if (students) {
        students.getline(line, 300);
        while (students.getline(line, 300) && ns < 100) {
            if (splitCSV(line, fields, 4) == 4) {
                copyText(sid[ns], fields[0], 20);
                copyText(sname[ns], fields[1], 50);
                copyText(program[ns], fields[2], 40);
                sem[ns] = 0;
                for (int j = 0; fields[3][j]; j++) sem[ns] = sem[ns] * 10 + fields[3][j] - '0';
                ns++;
            }
        }
    }

    ifstream courses("courses.csv");
    if (courses) {
        courses.getline(line, 300);
        while (courses.getline(line, 300) && nc < 30) {
            if (splitCSV(line, fields, 3) == 3) {
                copyText(cid[nc], fields[0], 20);
                copyText(cname[nc], fields[1], 50);
                credit[nc] = 0;
                for (int j = 0; fields[2][j]; j++) credit[nc] = credit[nc] * 10 + fields[2][j] - '0';
                nc++;
            }
        }
    }

    ifstream attendance("attendance.csv");
    if (attendance) {
        attendance.getline(line, 300);
        while (attendance.getline(line, 300) && total < 1000) {
            if (splitCSV(line, fields, 3) == 3) {
                copyText(a_sid[total], fields[0], 20);
                copyText(a_cid[total], fields[1], 20);
                present[total] = fields[2][0] - '0';
                total++;
            }
        }
    }
}

void addStudent() {
    if (ns == 100) { cout << "Student limit reached.\n"; return; }
    char id[20];
    cout << "Registration number: "; cin.getline(id, 20);
    if (!id[0]) { cout << "Registration number cannot be empty.\n"; return; }
    if (studentIndex(id) != -1) { cout << "Student already exists.\n"; return; }
    cout << "Full name: "; cin.getline(sname[ns], 50);
    cout << "Program/Department: "; cin.getline(program[ns], 40);
    if (!sname[ns][0] || !program[ns][0]) { cout << "Name and program cannot be empty.\n"; return; }
    sem[ns] = readNumber("Semester: ");
    if (sem[ns] < 1 || sem[ns] > 12) { cout << "Invalid semester. Student not added.\n"; return; }
    copyText(sid[ns], id, 20);
    ns++;
    saveStudents();
    cout << "Student added and saved.\n";
}

void viewStudents() {
    if (!ns) { cout << "No students found.\n"; return; }
    for (int i = 0; i < ns; i++)
        cout << sid[i] << " | " << sname[i] << " | " << program[i] << " | Semester " << sem[i] << '\n';
}

void addCourse() {
    if (nc == 30) { cout << "Course limit reached.\n"; return; }
    char id[20];
    cout << "Course code: "; cin.getline(id, 20);
    if (!id[0]) { cout << "Course code cannot be empty.\n"; return; }
    if (courseIndex(id) != -1) { cout << "Course already exists.\n"; return; }
    cout << "Course name: "; cin.getline(cname[nc], 50);
    credit[nc] = readNumber("Credit hours: ");
    if (!cname[nc][0] || credit[nc] < 1 || credit[nc] > 6) { cout << "Invalid course details.\n"; return; }
    copyText(cid[nc], id, 20);
    nc++;
    saveCourses();
    cout << "Course added and saved.\n";
}

void viewCourses() {
    if (!nc) { cout << "No courses found.\n"; return; }
    for (int i = 0; i < nc; i++)
        cout << cid[i] << " | " << cname[i] << " | " << credit[i] << " credit hours\n";
}

void markAttendance() {
    if (!ns || !nc) { cout << "Add students and courses first.\n"; return; }
    if (total == 1000) { cout << "Attendance limit reached.\n"; return; }
    char s[20], c[20];
    cout << "Student registration number: "; cin.getline(s, 20);
    cout << "Course code: "; cin.getline(c, 20);
    if (studentIndex(s) == -1 || courseIndex(c) == -1) { cout << "Student or course not found.\n"; return; }
    int status = readNumber("1. Present  2. Absent: ");
    if (status != 1 && status != 2) { cout << "Invalid choice.\n"; return; }
    copyText(a_sid[total], s, 20);
    copyText(a_cid[total], c, 20);
    present[total] = (status == 1);
    total++;
    saveAttendance();
    cout << "Attendance recorded and saved.\n";
}

void viewAttendance() {
    if (!total) { cout << "No attendance records.\n"; return; }
    for (int i = 0; i < total; i++) {
        int s = studentIndex(a_sid[i]), c = courseIndex(a_cid[i]);
        if (s != -1 && c != -1)
            cout << sname[s] << " - " << cname[c] << " - " << (present[i] ? "Present" : "Absent") << '\n';
    }
}

void showPercentage() {
    char s[20], c[20];
    cout << "Student registration number: "; cin.getline(s, 20);
    cout << "Course code: "; cin.getline(c, 20);
    if (studentIndex(s) == -1 || courseIndex(c) == -1) { cout << "Student or course not found.\n"; return; }
    int held = 0, attended = 0;
    for (int i = 0; i < total; i++)
        if (same(a_sid[i], s) && same(a_cid[i], c)) { held++; if (present[i]) attended++; }
    if (!held) { cout << "No attendance recorded.\n"; return; }
    double percent = attended * 100.0 / held;
    cout << "Attendance: " << percent << "%\n";
    if (percent < 75) cout << "Warning: Attendance is below 75%.\n";
}

void showLowAttendance() {
    bool found = false;
    cout << "\n--- STUDENTS BELOW 75% ATTENDANCE ---\n";
    for (int s = 0; s < ns; s++) {
        int held = 0, attended = 0;
        for (int i = 0; i < total; i++)
            if (same(sid[s], a_sid[i])) { held++; if (present[i]) attended++; }
        if (held > 0) {
            double percent = attended * 100.0 / held;
            if (percent < 75) {
                cout << sid[s] << " | " << sname[s] << " | " << percent << "%\n";
                found = true;
            }
        }
    }
    if (!found) cout << "No students below 75% (or no attendance records).\n";
}

int main() {
    loadData();
    cout << "CampusMate records loaded from CSV files.\n";
    int choice;
    do {
        cout << "\n--- CAMPUSMATE ---\n"
             << "1. Add student\n2. View students\n"
             << "3. Add course\n4. View courses\n"
             << "5. Mark attendance\n6. View attendance\n"
             << "7. Attendance percentage\n8. Show students below 75%\n0. Exit\n";
        choice = readNumber("Enter choice: ");
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: addCourse(); break;
            case 4: viewCourses(); break;
            case 5: markAttendance(); break;
            case 6: viewAttendance(); break;
            case 7: showPercentage(); break;
            case 8: showLowAttendance(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}

