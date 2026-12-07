// ScholarTrack - Smart Academic Performance Planner & Attendance System
// Users: Admin, Instructor, Student
// Type IDs, course names and course codes as ONE word (use _ instead of a space).
// Login: everyone (Admin, Instructors, Students) uses the same password: 1234
// Admin ID = admin. Instructor and Student IDs are the ones the Admin adds.

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

const int MAXS = 50;   // maximum students
const int MAXI = 10;   // maximum instructors
const int MAXC = 8;    // maximum courses
const string PASSWORD = "1234";   // the same password for everyone

// ---------- DATA (global, so Admin, Instructor and Student all use the same data) ----------
string studentId[MAXS];
int totalStudents = 0;
string instructorId[MAXI];
int totalInstructors = 0;
string courseCode[MAXC], courseName[MAXC], courseTeacher[MAXC];   // courseTeacher = instructor ID
int courseCredit[MAXC], lecturesHeld[MAXC];
int totalCourses = 0;

// 2D arrays: row = student number, column = course number
int enrolled[MAXS][MAXC];     // 1 = enrolled, 0 = not enrolled
int marks[MAXS][MAXC];        // marks out of 100
int attended[MAXS][MAXC];     // lectures attended
char grade[MAXS][MAXC];       // A B C D F, or '-' if not graded yet

int attendanceMin = 80;                              // minimum attendance percent
char gradeLetters[5] = {'A', 'B', 'C', 'D', 'F'};
float gradePoints[5] = {4, 3, 2, 1, 0};
float cutoffs[4] = {1.5, 0.5, -0.5, -1.5};           // A if marks >= mean + 1.5 x SD, B if >= mean + 0.5 x SD ... (put the real GIKI values)

// ---------- INPUT AND SEARCH ----------

// Reads a whole number from low to high. Asks again if the input is wrong.
int getNumber(int low, int high) {
    int x;
    cin >> x;
    while (cin.fail() || x < low || x > high) {
        cin.clear();               // fix cin after a wrong input
        cin.ignore(1000, '\n');    // remove the wrong input
        cout << "Wrong input. Enter " << low << " to " << high << ": "; cin >> x;
    }
    cin.ignore(1000, '\n');        // remove the Enter key
    return x;
}

// RECURSION: looks for key in list[] starting at position i. Gives the position, or -1 if not found.
int findIndex(string list[], int count, string key, int i) {
    if (i >= count) return -1;
    if (list[i] == key) return i;
    return findIndex(list, count, key, i + 1);    // calls itself for the next position
}

// ---------- CALCULATIONS ----------

float pointsOf(char letter) {                     // grade point of a letter (passed by value)
    for (int i = 0; i < 5; i++)
        if (gradeLetters[i] == letter) return gradePoints[i];
    return 0;
}

// FUNCTION WITH ARRAY + REFERENCE: list[] holds the marks, mean and sd (with &) carry the answers back
void getStats(int list[], int n, float &mean, float &sd) {
    float sum = 0, total = 0;
    for (int i = 0; i < n; i++) sum = sum + list[i];
    mean = sum / n;
    for (int i = 0; i < n; i++) total = total + (list[i] - mean) * (list[i] - mean);
    sd = sqrt(total / n);
}

char getGrade(int mark, float mean, float sd) {   // relative grading: compare the mark with the class mean
    for (int i = 0; i < 4; i++)
        if (mark >= mean + cutoffs[i] * sd) return gradeLetters[i];
    return 'F';
}

int attendancePercent(int s, int c) {
    if (lecturesHeld[c] == 0) return 100;
    return attended[s][c] * 100 / lecturesHeld[c];
}

// FUNCTION WITH POINTERS: a and h hold the addresses of the caller's variables
void getAttendance(int s, int c, int *a, int *h) {
    *a = attended[s][c];
    *h = lecturesHeld[c];
}

// total grade points and total credits of the courses that are already graded
void getCGPAData(int s, float &points, float &credits) {
    points = 0;
    credits = 0;
    for (int c = 0; c < totalCourses; c++)
        if (enrolled[s][c] == 1 && grade[s][c] != '-') {
            points = points + pointsOf(grade[s][c]) * courseCredit[c];
            credits = credits + courseCredit[c];
        }
}

int rankOf(int s, int c) {                        // rank = 1 + number of students with higher marks
    int rank = 1;
    for (int k = 0; k < totalStudents; k++)
        if (enrolled[k][c] == 1 && marks[k][c] > marks[s][c]) rank++;
    return rank;
}

string riskStatus(int s) {                        // low CGPA and low attendance together
    float points, credits;
    getCGPAData(s, points, credits);
    int problems = 0;
    if (credits > 0 && points / credits < 2.0) problems++;
    for (int c = 0; c < totalCourses; c++)
        if (enrolled[s][c] == 1 && attendancePercent(s, c) < attendanceMin) {
            problems++;
            break;
        }
    if (problems == 0) return "SAFE";
    if (problems == 1) return "WARNING";
    return "HIGH RISK";
}

// RECURSION (backtracking): gives a grade to course number i, then calls itself for course i+1.
// plan[] keeps the chosen grade of each course (0 = A ... 4 = F).
// Returns true if this combination of grades reaches the target CGPA.
bool findPlan(int i, int n, int credits[], int plan[], float points, float totalCredits, float target) {
    if (i == n)                                   // all courses have a grade: check the target
        return points >= target * totalCredits - 0.001;
    for (int g = 4; g >= 0; g--) {                // try F first, then D, C, B, A
        plan[i] = g;
        if (findPlan(i + 1, n, credits, plan, points + gradePoints[g] * credits[i], totalCredits, target))
            return true;
    }
    return false;                                 // nothing worked: go back and change the previous course
}

// ---------- FILES (everything is saved in data.txt after every action and loaded at the start) ----------
// the file is passed BY REFERENCE (&), so the function writes into the same open file
void saveUsers(ofstream &file, string id[], int count) {
    file << count << "\n";
    for (int i = 0; i < count; i++) file << id[i] << "\n";
}

void loadUsers(ifstream &file, string id[], int &count) {
    file >> count;
    for (int i = 0; i < count; i++) file >> id[i];
}

void saveAll() {
    ofstream file("data.txt");                    // ofstream = file for writing
    saveUsers(file, studentId, totalStudents);
    saveUsers(file, instructorId, totalInstructors);
    file << totalCourses << "\n";
    for (int c = 0; c < totalCourses; c++)
        file << courseCode[c] << " " << courseName[c] << " " << courseCredit[c] << " "
             << courseTeacher[c] << " " << lecturesHeld[c] << "\n";
    for (int s = 0; s < totalStudents; s++)
        for (int c = 0; c < totalCourses; c++)
            file << enrolled[s][c] << " " << marks[s][c] << " " << attended[s][c] << " " << grade[s][c] << "\n";
    file << attendanceMin << "\n";
}

void loadAll() {
    ifstream file("data.txt");                    // ifstream = file for reading (if it is missing, nothing is loaded)
    loadUsers(file, studentId, totalStudents);
    loadUsers(file, instructorId, totalInstructors);
    file >> totalCourses;
    for (int c = 0; c < totalCourses; c++)
        file >> courseCode[c] >> courseName[c] >> courseCredit[c] >> courseTeacher[c] >> lecturesHeld[c];
    for (int s = 0; s < totalStudents; s++)
        for (int c = 0; c < totalCourses; c++)
            file >> enrolled[s][c] >> marks[s][c] >> attended[s][c] >> grade[s][c];
    file >> attendanceMin;
}

// ---------- ADMIN ----------

// adds a student OR an instructor (count has &, so the real counter goes up)
void addUser(string id[], int &count, int limit) {
    if (count >= limit) { cout << "List is full.\n"; return; }
    string newId;
    cout << "Registration number (ID): "; cin >> newId;
    if (findIndex(id, count, newId, 0) != -1) { cout << "This ID already exists.\n"; return; }
    id[count] = newId;
    count++;
    cout << "Added.\n";
}

void viewUsers(string id[], int count) {
    for (int i = 0; i < count; i++) cout << "  " << id[i] << "\n";
}

// Delete = copy the LAST student into this place, then make the list one shorter
void deleteStudent() {
    string id;
    cout << "Student ID to delete: "; cin >> id;
    int i = findIndex(studentId, totalStudents, id, 0);
    if (i == -1) { cout << "Not found.\n"; return; }
    int last = totalStudents - 1;
    studentId[i] = studentId[last];
    for (int c = 0; c < MAXC; c++) {
        enrolled[i][c] = enrolled[last][c];  enrolled[last][c] = 0;
        marks[i][c] = marks[last][c];        marks[last][c] = 0;
        attended[i][c] = attended[last][c];  attended[last][c] = 0;
        grade[i][c] = grade[last][c];        grade[last][c] = '-';
    }
    totalStudents--;
    cout << "Student deleted.\n";
}

void deleteInstructor() {
    string id;
    cout << "Instructor ID to delete: "; cin >> id;
    int i = findIndex(instructorId, totalInstructors, id, 0);
    if (i == -1) { cout << "Not found.\n"; return; }
    for (int c = 0; c < totalCourses; c++)        // his courses become "none"
        if (courseTeacher[c] == id) courseTeacher[c] = "none";
    int last = totalInstructors - 1;
    instructorId[i] = instructorId[last];
    totalInstructors--;
    cout << "Instructor deleted.\n";
}

void addCourse() {
    if (totalCourses >= MAXC) { cout << "List is full.\n"; return; }
    string code;
    cout << "Course code: "; cin >> code;
    if (findIndex(courseCode, totalCourses, code, 0) != -1) { cout << "This course already exists.\n"; return; }
    courseCode[totalCourses] = code;
    cout << "Course name: "; cin >> courseName[totalCourses];
    cout << "Credit hours (1 to 4): "; courseCredit[totalCourses] = getNumber(1, 4);
    courseTeacher[totalCourses] = "none";
    lecturesHeld[totalCourses] = 0;
    totalCourses++;
    cout << "Course added.\n";
}

void assignInstructor() {                         // this links the Instructor to a course
    string code, id;
    cout << "Course code: "; cin >> code;
    cout << "Instructor ID: "; cin >> id;
    int c = findIndex(courseCode, totalCourses, code, 0);
    int i = findIndex(instructorId, totalInstructors, id, 0);
    if (c == -1 || i == -1) { cout << "Course or instructor not found.\n"; return; }
    courseTeacher[c] = id;
    cout << "Done.\n";
}

// value is passed BY VALUE: 1 = enroll, 0 = drop
void changeEnroll(int value) {
    string id, code;
    cout << "Student ID: "; cin >> id;
    cout << "Course code: "; cin >> code;
    int s = findIndex(studentId, totalStudents, id, 0);
    int c = findIndex(courseCode, totalCourses, code, 0);
    if (s == -1 || c == -1) { cout << "Student or course not found.\n"; return; }
    enrolled[s][c] = value;
    marks[s][c] = 0;  attended[s][c] = 0;  grade[s][c] = '-';
    cout << "Done.\n";
}

// POINTER: p holds the address of attendanceMin, *p is the value stored there
void setAttendance(int *p) {
    cout << "New minimum attendance percent (50 to 99): "; *p = getNumber(50, 99);
}

void viewAll() {
    cout << "\nSTUDENTS:\n";
    viewUsers(studentId, totalStudents);
    cout << "INSTRUCTORS:\n";
    viewUsers(instructorId, totalInstructors);
    cout << "COURSES:\n";
    for (int c = 0; c < totalCourses; c++)
        cout << "  " << courseCode[c] << "  " << courseName[c] << "  " << courseCredit[c]
             << " credits  instructor: " << courseTeacher[c] << "\n";
    cout << "Minimum attendance: " << attendanceMin << "%\n";
}

void adminMenu() {
    int choice;
    do {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Add student         2. Add instructor\n";
        cout << "3. Delete student      4. Delete instructor\n";
        cout << "5. Add course          6. Assign instructor to course\n";
        cout << "7. Enroll student      8. Drop student from course\n";
        cout << "9. Set minimum attendance\n";
        cout << "10. View all data      0. Logout\nChoice: ";
        choice = getNumber(0, 10);
        switch (choice) {
        case 1:  addUser(studentId, totalStudents, MAXS); break;
        case 2:  addUser(instructorId, totalInstructors, MAXI); break;
        case 3:  deleteStudent(); break;
        case 4:  deleteInstructor(); break;
        case 5:  addCourse(); break;
        case 6:  assignInstructor(); break;
        case 7:  changeEnroll(1); break;
        case 8:  changeEnroll(0); break;
        case 9:  setAttendance(&attendanceMin); break;     // & gives the address
        case 10: viewAll(); break;
        }
        saveAll();
    } while (choice != 0);
}

// ---------- INSTRUCTOR (c = course number, me = instructor number) ----------
void enterMarks(int c) {
    for (int s = 0; s < totalStudents; s++)
        if (enrolled[s][c] == 1) {
            cout << studentId[s] << " - marks out of 100: ";
            marks[s][c] = getNumber(0, 100);
        }
}

void markAttendance(int c) {                      // one lecture: 1 = present, 0 = absent
    lecturesHeld[c]++;
    for (int s = 0; s < totalStudents; s++)
        if (enrolled[s][c] == 1) {
            cout << studentId[s] << " - present? (1 = yes, 0 = no): ";
            attended[s][c] = attended[s][c] + getNumber(0, 1);
        }
}

void gradeClass(int c) {                          // relative grading + class report
    int list[MAXS];                               // the marks of the class
    int n = 0;
    for (int s = 0; s < totalStudents; s++)
        if (enrolled[s][c] == 1) { list[n] = marks[s][c]; n++; }
    if (n == 0) { cout << "No students in this course.\n"; return; }
    float mean, sd;
    getStats(list, n, mean, sd);
    cout << "Class mean = " << mean << "   Standard deviation = " << sd << "\n";
    cout << "ID  Marks  Grade  Rank  Attendance  Status\n";
    for (int s = 0; s < totalStudents; s++)
        if (enrolled[s][c] == 1) {
            grade[s][c] = getGrade(marks[s][c], mean, sd);
            cout << studentId[s] << "  " << marks[s][c] << "  " << grade[s][c]
                 << "  " << rankOf(s, c) << "  " << attendancePercent(s, c) << "%  " << riskStatus(s) << "\n";
        }
}

void instructorMenu(int me) {
    int choice;
    do {
        cout << "\n--- INSTRUCTOR MENU (" << instructorId[me] << ") ---\n";
        cout << "1. My courses\n2. Enter marks\n3. Mark attendance (one lecture)\n";
        cout << "4. Grade the class and show report\n0. Logout\nChoice: ";
        choice = getNumber(0, 4);
        if (choice == 1) {
            for (int c = 0; c < totalCourses; c++)
                if (courseTeacher[c] == instructorId[me]) cout << "  " << courseCode[c] << "  " << courseName[c] << "\n";
        } else if (choice != 0) {
            string code;
            cout << "Course code: "; cin >> code;
            int c = findIndex(courseCode, totalCourses, code, 0);
            if (c == -1 || courseTeacher[c] != instructorId[me]) cout << "This is not your course.\n";
            else if (choice == 2) enterMarks(c);
            else if (choice == 3) markAttendance(c);
            else gradeClass(c);
        }
        saveAll();
    } while (choice != 0);
}

// ---------- STUDENT (me = student number) ----------
void showMyCourses(int me) {
    for (int c = 0; c < totalCourses; c++)
        if (enrolled[me][c] == 1) {
            cout << "  " << courseCode[c] << "  " << courseName[c] << "  ";
            if (grade[me][c] == '-') cout << "not graded yet";
            else cout << "marks " << marks[me][c] << "  grade " << grade[me][c] << "  rank " << rankOf(me, c);
            cout << "  attendance " << attendancePercent(me, c) << "%\n";
        }
}

void showCGPA(int me) {
    float points, credits;
    getCGPAData(me, points, credits);
    if (credits == 0) cout << "No graded courses yet.\n";
    else cout << "CGPA = " << points / credits << "\n";
    cout << "Risk status: " << riskStatus(me) << "\n";
}

void targetPlanner(int me) {                      // uses the recursive function findPlan()
    float points, credits;
    getCGPAData(me, points, credits);
    int leftCredit[MAXC], leftCourse[MAXC], n = 0;   // the courses that are not graded yet
    float totalCredits = credits;
    for (int c = 0; c < totalCourses; c++)
        if (enrolled[me][c] == 1 && grade[me][c] == '-') {
            leftCredit[n] = courseCredit[c];
            leftCourse[n] = c;
            totalCredits = totalCredits + courseCredit[c];
            n++;
        }
    if (n == 0) { cout << "You have no ungraded courses.\n"; return; }
    float targets[5] = {2.0, 2.5, 3.0, 3.5, 4.0};
    cout << "Target CGPA:  1) 2.0   2) 2.5   3) 3.0   4) 3.5   5) 4.0 : ";
    float target = targets[getNumber(1, 5) - 1];
    int plan[MAXC];
    if (findPlan(0, n, leftCredit, plan, points, totalCredits, target)) {
        cout << "One way to reach " << target << ":\n";
        for (int i = 0; i < n; i++) cout << "  " << courseCode[leftCourse[i]] << " -> " << gradeLetters[plan[i]] << "\n";
    } else
        cout << "Not possible, even with an A in every course.\n";
}

void attendanceCalculator(int me) {
    string code;
    cout << "Course code: "; cin >> code;
    int c = findIndex(courseCode, totalCourses, code, 0);
    if (c == -1 || enrolled[me][c] == 0) { cout << "You are not enrolled in this course.\n"; return; }
    int a, h;
    getAttendance(me, c, &a, &h);                 // the function fills a and h
    cout << "You attended " << a << " of " << h << " lectures.\n";
    if (h == 0) return;
    int need = 0;                                 // lectures to attend in a row to reach the minimum
    while ((a + need) * 100 < attendanceMin * (h + need)) need++;
    if (need > 0) cout << "Attend the next " << need << " lectures in a row to reach " << attendanceMin << "%.\n";
    else cout << "You are safe. Your attendance is " << attendancePercent(me, c) << "%.\n";
}

void addPortfolio(int me) {
    string text;
    cout << "Write a project / certificate / skill: ";
    getline(cin, text);                           // getline reads the whole line with spaces
    ofstream file("portfolio_" + studentId[me] + ".txt", ios::app);   // ios::app = add at the end of the file
    file << "- " << text << "\n";
    cout << "Added.\n";
}

void showPortfolio(int me) {
    cout << "\nPORTFOLIO\nID: " << studentId[me] << "\n";
    showMyCourses(me);
    ifstream file("portfolio_" + studentId[me] + ".txt");
    string line;
    while (getline(file, line)) cout << line << "\n";    // read the file line by line
}

void studentMenu(int me) {
    int choice;
    do {
        cout << "\n--- STUDENT MENU (" << studentId[me] << ") ---\n";
        cout << "1. My courses, grades and attendance\n2. My CGPA and risk status\n";
        cout << "3. Target planner\n4. Attendance calculator\n";
        cout << "5. Add to my portfolio\n6. Show my portfolio\n0. Logout\nChoice: ";
        choice = getNumber(0, 6);
        switch (choice) {
        case 1: showMyCourses(me); break;
        case 2: showCGPA(me); break;
        case 3: targetPlanner(me); break;
        case 4: attendanceCalculator(me); break;
        case 5: addPortfolio(me); break;
        case 6: showPortfolio(me); break;
        }
    } while (choice != 0);
}

// ---------- LOGIN AND MAIN ----------
void login(int role) {
    string id, pass;
    cout << "ID: "; cin >> id;
    cout << "Password: "; cin >> pass;
    int i = -1;
    if (role == 2) i = findIndex(instructorId, totalInstructors, id, 0);
    if (role == 3) i = findIndex(studentId, totalStudents, id, 0);

    if (pass != PASSWORD) cout << "Wrong ID or password.\n";
    else if (role == 1 && id == "admin") adminMenu();
    else if (role == 2 && i != -1) instructorMenu(i);
    else if (role == 3 && i != -1) studentMenu(i);
    else cout << "Wrong ID or password.\n";
}

int main() {
    for (int s = 0; s < MAXS; s++)                // at the start nothing is graded
        for (int c = 0; c < MAXC; c++) grade[s][c] = '-';
    loadAll();
    int role;
    do {
        cout << "\n=== SCHOLARTRACK ===\n1. Admin\n2. Instructor\n3. Student\n0. Exit\nChoice: ";
        role = getNumber(0, 3);
        if (role != 0) login(role);
    } while (role != 0);
    return 0;
}