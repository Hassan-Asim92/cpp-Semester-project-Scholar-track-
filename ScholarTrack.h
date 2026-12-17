#ifndef SCHOLARTRACK_H
#define SCHOLARTRACK_H

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

using  namespace std;

const int MAXS = 50 , MAXI =10 , MAXC = 8;
const string PASSWORD = "1234";

// Shared global data

extern string studentId[MAXS] , instructorId[MAXI];
extern int prevCredits[MAXS] , totalStudents , totalInstructors;
extern float prevCGPA[MAXS];


extern string courseCode[MAXC] , courseName[MAXC] , corseTeacher[MAXC];
extern int courseCredit[MAXC] , lecturesHeld[MAXC] , totalCourses;


extern int enrolled[MAXS][MAXC] , marks[MAXS][MAXC] , attended[MAXS][MAXC];
extern char grade [MAXS][MAXC];


extern int attendanceMin;
extern char gradeLetters[5];
extern float gradePoints[5];
extern float cutoffs[4];


// Ahmed-Tufail.cpp (input/search ,analytics engine , instructor and login)

int getNumber(int low , int high);
float getFloat(float low , float high);
string getWord();
int findIndex(string list[] , int count , string key , int i);


float pointsOf(char letter);
void getStats(int list[] , int n , float &mean , float &sd);
void getMinMax(int list[] , int n , int *minVal , int *maxVal);
char getGrade(int mark , float mean , float sd);
int rankOf(int s , int c);
void getCGPAData(int s , float &point , float &credits);
string riskStatus(int s);


void enterMarks(int c);
void markAttendance(int c);
void gradeClass(int c);
void instructorMenu(int c);
void login(int c);
void runApp(int c);

//end of Ahmed-Tufail.cpp headerfile


//START OF HASHMANI.CPP
void saveUsers(ofstream &file,string id[],int count);
void loadUsers(ifstream &file, string id[],int &count, int limit);
void saveAll();
void loadAll();
void clearCell(int s, int c);
void addStudent();
void addInstructor(string id[],int &count,int limit);
void deleteStudent();
void deleteInstructor(string id[],int &count, int limit);
void deleteStudent();
void deleteInstructor();
void addCourse();
void assignInstructor();
void changeEnroll(int value);
void setAttendance(int *p);
void viewAll();
void adminMenu();
// end of hashmani.cpp



// ---------- HASSAN.CPP (UI Helpers, Student Planners, Recursion & Portfolio) ----------

void clearScreen();
void pauseScreen();
void line(char ch);
void printCol(string text, int width);
void print2(float val);

int attendancePercent(int s, int c);
void getAttendance(int s, int c, int *a, int *h);
bool findPlan(int i, int n, int credits[], int plan[], float points, float totalCredits, float target);


void showMyCourses(int me);
void showCGPA(int me);
void targetPlanner(int me);
void attendanceCalculator(int me);

void addPortfolio(int me);
void showPortfolio(int me);
void studentMenu(int me);

#endif

//end of hassan.cpp function prototypes.

//"The computer was born to solve problems that did not exist before." — Bill Gates
