// Hassan.cpp - UI Formatting, Student Planners, Recursion & Portfolio
#include "ScholarTrack.h"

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

/*
This function helps students calculate and plan their attendance.
It displays all enrolled courses with their current attendance and
allows the student to select a course. It takes the current attendance
and target percentage, then calculates how many classes the student
can miss or how many consecutive classes they need to attend to reach
the target. It also allows the student to enter total semester lectures
to calculate the maximum number of additional classes they can miss.
*/
void attendanceCalculator(int me) {
    cout << "\nYour courses:\n";
    int enrolledCount = 0;
    for (int c = 0; c < totalCourses; c++) {
        if (enrolled[me][c] == 1) {
            cout << "  " << courseCode[c] << " (" << courseName[c] << ") - "
                 << attended[me][c] << "/" << lecturesHeld[c] << " (" << attendancePercent(me, c) << "%)\n";
            enrolledCount++;
        }
    }
    if (enrolledCount == 0) { cout << "Not enrolled in any courses.\n"; return; }

    cout << "Enter course code: ";
    int c = findIndex(courseCode, totalCourses, getWord(), 0);
    if (c == -1 || enrolled[me][c] == 0) { cout << "Not enrolled in this course.\n"; return; }

    int a, h;
    getAttendance(me, c, &a, &h); // pointers fill a and h
    cout << "Target % (0 for default " << attendanceMin << "%, or 50-99): ";
    int target = getNumber(0, 99);
    if (target == 0) target = attendanceMin;
    else if (target < 50) target = 50;

    line('-');
    cout << "ATTENDANCE PLANNER (" << courseCode[c] << ")\nAttended: " << a << "/" << h
         << " (" << attendancePercent(me, c) << "%) | Target: " << target << "%\n";
    if (h == 0) { cout << "No lectures held yet.\n"; return; }

    if (a * 100 >= target * h) {
        int canMiss = 0;
        while (a * 100 >= target * (h + canMiss + 1)) canMiss++;
        if (canMiss > 0)
            cout << "SAFE! You can miss the next " << canMiss
                 << " class(es) in a row (stays at " << (a * 100 / (h + canMiss)) << "%).\n";
        else cout << "ON THE BORDER! You cannot miss the next class.\n";
    } else {
        int need = 0;
        while ((a + need) * 100 < target * (h + need)) need++;
        cout << "BELOW TARGET! Attend the next " << need << " class(es) in a row to reach " << target << "%.\n";
    }

    cout << "Total semester lectures (or 0 to skip): ";
    int totalSem = getNumber(0, 200);
    if (totalSem > 0) {
        if (totalSem < h) { cout << "Cannot be less than held lectures (" << h << ").\n"; return; }
        int minNeed = (target * totalSem + 99) / 100, maxAttend = a + (totalSem - h);
        if (maxAttend < minNeed) cout << "Cannot reach " << target << "% in " << totalSem << " lectures.\n";
        else cout << "You can miss at most " << (maxAttend - minNeed)
                  << " more class(es) out of " << (totalSem - h) << " remaining.\n";
    }
    line('-');
}



// Allows students to add projects, certificates, or skills to their personal portfolio.
void addPortfolio(int me) {
    cout << "Write a project / certificate / skill: ";
    string text;
    getline(cin, text);

    // Checks if the student entered an empty entry.
    if (text == "") { cout << "Nothing entered.\n"; return; }

    // Opens the student's portfolio file in append mode.
    ofstream file("portfolio_" + studentId[me] + ".txt", ios::app);

    // Saves the new entry without removing previous entries.
    file << "- " << text << "\n";

    cout << "Added to portfolio.\n";
}


// Displays the student's portfolio along with their academic performance and courses.
void showPortfolio(int me) {
    cout << "\nPORTFOLIO (" << studentId[me] << ")\n";

    // Displays the student's CGPA and enrolled courses.
    showCGPA(me); showMyCourses(me);

    cout << "Projects / Certificates / Skills:\n";

    // Opens the student's personal portfolio file for reading.
    ifstream file("portfolio_" + studentId[me] + ".txt");

    string text; int count = 0;

    // Reads and displays all saved portfolio entries.
    while (getline(file, text)) { cout << text << "\n"; count++; }

    // Displays a message if the portfolio is empty.
    if (count == 0) cout << "  (none added yet)\n";
}



// Displays the student menu and handles all student portal operations.
void studentMenu(int me) {
    int choice;
    do {
        // Clears the screen and displays the student menu.
        clearScreen(); line('='); cout << "  STUDENT MENU (" << studentId[me] << ")\n"; line('=');
        cout << " 1. My courses & attendance\n 2. My CGPA & risk status\n"
             << " 3. Target CGPA planner\n 4. Attendance calculator (miss/need)\n"
             << " 5. Add to portfolio\n 6. Show portfolio\n 0. Logout\nChoice: ";

        // Takes the student's menu choice.
        choice = getNumber(0, 6);

        // Calls the selected student portal function.
        switch (choice) {
        case 1: showMyCourses(me); break;
        case 2: showCGPA(me); break;
        case 3: targetPlanner(me); break;
        case 4: attendanceCalculator(me); break;
        case 5: addPortfolio(me); break;
        case 6: showPortfolio(me); break;
        }

        // Pauses the screen after each operation unless the student logs out.
        if (choice != 0) pauseScreen();

    } while (choice != 0); // Repeats the menu until the student chooses logout.
}

//END OF HASSAN'S CPP file :)