#include "ScholarTrack.h"
#include <iostream>

using namespace std;

//-----------screen and formatting helpers-------

void clearScreen()
{
    cout<<"\033[2J\033[H";      //it clears the screen.
}

void pauseScreen()
{
    cout<<"\nPress Enter to continue...";  
    string dummy;
    getline(cin,dummy);     //this function prints 'Press Enter to continue' and waits for the user to press enter using getline().
}

void line(char ch)
{
    for(int i=0 ; i<56 ; i++)
    {
        cout<<ch;
    }
    cout<<"\n";  //prints a horizontal line of 56 copies of the given character, than a newline.
}

void printCol(string text , int width)
{
    cout<<text;
    for(int i = text.length() ; i < width ; i++)
    {
        cout<<" ";
    }  //prints text then pads it with spaces up to width,so table columns line up.
}

void print2(float val)
{
    int v = (int)(val * 100 + 0.5);
    cout<<v/100<<"."<<(v % 100 < 10 ? "0" : "")<<v % 100;
}

//-------STUDENT CALCULATIONS, POINTERS & RECURSION--------

int attendancePercent(int s,int c)
{
    return lecturesHeld[c] == 0 ? 100 : attended[s][c]*100/lecturesHeld[c];
}  // Calculates a student's attendance percentage in a course, returning 100 if no lectures have been held.


void getAttendance (int s,int c, int *a , int *h)  //pointers 
{
    *a = attended[s][c];
    *h = lecturesHeld[c];      //Gets attendance data using pointers.
}

// RECURSION (backtracking): finds minimum grades to reach target CGPA



// Finds a combination of grades that achieves the target CGPA using recursion.
bool findPlan(int i, int n, int credits[], int plan[], float points, float totalCredits, float target) {
    
    
    // If all courses have grades, check whether the target CGPA is achieved.
    if (i == n) return points >= target * totalCredits - 0.001;

     // Calculate the maximum points possible from the remaining courses.
    float maxExtra = 0;
    for (int k = i; k < n; k++) maxExtra += 4.0 * credits[k];

        // Stop if even getting A grades cannot achieve the target.
    if (points + maxExtra < target * totalCredits - 0.001) return false;


    // Try grades from highest (4) to lowest (0).
    for (int g = 4; g >= 0; g--) {

           // Store the selected grade for the current course.
        plan[i] = g;

                // Move to the next course and add the current course's points.
        if (findPlan(i + 1, n, credits, plan, points + gradePoints[g] * credits[i], totalCredits, target))
            return true;  // Stop if a suitable plan is found.
    }

       // Return false if no grade combination achieves the target.
    return false;
}

    // ---------- STUDENT PORTAL ----------
void showMyCourses(int me) {
    int count = 0;
    line('-');
    printCol("Code", 8); printCol("Name", 19); printCol("Cr", 4);
    printCol("Marks", 7); printCol("Grade", 7); printCol("Rank", 6); cout << "Attendance\n";
    for (int c = 0; c < totalCourses; c++) {
        if (enrolled[me][c] == 1) {
            count++;
            int pct = attendancePercent(me, c);
            printCol(courseCode[c], 8); printCol(courseName[c], 19); printCol(to_string(courseCredit[c]), 4);
            if (grade[me][c] == '-') { printCol("-", 7); printCol("-", 7); printCol("-", 6); }
            else { printCol(to_string(marks[me][c]), 7); printCol(string(1, grade[me][c]), 7); printCol(to_string(rankOf(me, c)), 6); }
            cout << attended[me][c] << "/" << lecturesHeld[c] << " (" << pct << "%)";
            if (pct < attendanceMin) cout << " [LOW]";
            cout << "\n";
        }
    }
    if (count == 0) cout << "Not enrolled in any courses.\n";
    line('-');
}             // Displays the student's enrolled courses with credits, marks, grades, rank, attendance percentage, and low attendance warnings.



// Displays the student's previous credits, CGPA, total graded credits, and academic risk status.
void showCGPA(int me) {
    float pts, cr;
    getCGPAData(me, pts, cr);
    line('-');
    cout << "Previous credits : " << prevCredits[me] << " (Prev CGPA: "; print2(prevCGPA[me]); cout << ")\n";
    if (cr == 0) cout << "Overall CGPA     : No graded credits yet.\n";
    else { cout << "Total graded cr  : " << (int)cr << "\nOverall CGPA     : "; print2(pts / cr); cout << "\n"; }
    cout << "Risk status      : " << riskStatus(me) << "\n";
    line('-');
}


/*
This function helps students plan their target CGPA by calculating
their current academic performance and identifying ungraded courses.
It calculates the possible CGPA range, asks the student for a target,
and uses recursion and backtracking to find suitable grades for
remaining courses. Finally, it displays the suggested grades and
projected CGPA or informs the student if the target is impossible.
*/
void targetPlanner(int me) {
    float pts, cr;
    getCGPAData(me, pts, cr);
    int leftCredit[MAXC], leftCourse[MAXC], n = 0;
    float remCr = 0;
    for (int c = 0; c < totalCourses; c++) {
        if (enrolled[me][c] == 1 && grade[me][c] == '-') {
            leftCredit[n] = courseCredit[c]; leftCourse[n++] = c; remCr += courseCredit[c];
        }
    }
    if (n == 0) { cout << "No ungraded courses left to plan.\n"; return; }

    float totalCr = cr + remCr, maxCGPA = (pts + 4.0 * remCr) / totalCr, minCGPA = pts / totalCr;
    line('-');
    cout << "TARGET CGPA PLANNER\nCurrent CGPA     : ";
    if (cr > 0) { print2(pts / cr); cout << " (" << (int)cr << " cr)\n"; } else cout << "N/A (0 cr)\n";
    cout << "Ungraded courses : " << n << " (" << (int)remCr << " credits)\nPossible range   : ";
    print2(minCGPA); cout << " to "; print2(maxCGPA); cout << "\nTarget CGPA (0 to 4): ";
    float target = getFloat(0.0, 4.0);

    float neededGPA = (target * totalCr - pts) / remCr;
    if (neededGPA <= 0.0) { cout << "Already secured "; print2(target); cout << " CGPA!\n"; return; }
    cout << "Average GPA needed in remaining courses: "; print2(neededGPA); cout << "\n";

    int plan[MAXC];
    if (findPlan(0, n, leftCredit, plan, pts, totalCr, target)) {
        float projPts = pts;
        cout << "\nMinimum grades needed:\n";
        for (int i = 0; i < n; i++) {
            cout << "  "; printCol(courseCode[leftCourse[i]], 8); printCol(courseName[leftCourse[i]], 19);
            cout << " -> " << gradeLetters[plan[i]] << "\n";
            projPts += gradePoints[plan[i]] * leftCredit[i];
        }
        cout << "Projected CGPA: "; print2(projPts / totalCr); cout << "\n";
    } else {
        cout << "Not possible (max CGPA with all A's is "; print2(maxCGPA); cout << ").\n";
    }
    line('-');
}

