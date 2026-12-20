
// Ahmed.cpp - Input/Search Helpers, Grading Engine, Instructor Portal & Login

#include "ScholarTrack.h"

// input and recursive search 
int getNumber(int low , int high){
int x;
cin>>x;
while(cin.fail() || x < low || x > high ){
cin.clear();
cin.ignore(1000, '\n');
cout<<"Wrong input. Enter "<< low << " to "<< high << ": ";
cin >> x;
}
cin.ignore(1000 , '\n');
return x;
}



float getFloat(float low , float high){
float x;
cin>>x;
while(cin.fail() || x < low || x > high){
cin.clear();
cin.ignore(1000 , '\n');
cout<<"Wrong input. Enter "<< low <<" to "<< high <<": ";
cin>>x;
    }
cin.ignore(1000 , '\n');
return x;
}



string getWord(){
string s;
cin>>s;
cin.ignore(1000, '\n');
return s;
}



// recursion: search list[] starting at index i
int findIndex(string list[] , int count , string key , int i){
if(i >= count)
return -1;
if(list[i] == key)
return i;
return findIndex(list , count , key , i+1);
}



// grading and analytics engine
float pointsOf(char letter){
// pass by value 
for(int i=0; i<5;i++)
if(gradeLetters[i] == letter)
return gradePoints[i];
return 0.0;
}



void getStats(int list[] , int n , float &mean , float &sd){
    // array + reference
if(n<=0){
    mean = 0;
    sd=0;
    return ;}
float sum = 0 , sq =0;
for(int i = 0; i <n ; i++)
    {sum += list[i];}
mean = sum / n;
for(int i = 0; i<n;i++)
    {sq += (list[i] - mean) * (list[i] - mean);}
sd = sqrt(sq / n);
}



void getMinMax(int list[] , int n , int *minVal , int *maxVal){
// array + pointers
if(n<=0){
    *minVal =0 ;
    *maxVal =0 ;
    return ;}
*minVal =list[0];
*maxVal =list[0];
for(int i =1; i<n;i++){
    if(list[i] < *minVal) *minVal = list[i];
    if(list[i] > *maxVal) *maxVal = list[i];
  }
}



char getGrade(int mark, float mean, float sd){
    if (sd < 0.001) {
        if (mark >= 85) return 'A';
        else if (mark >= 70) return 'B';
        else if (mark >= 55) return 'C';
        else if (mark >= 40) return 'D';
        else return 'F';
    }
for (int i = 0; i < 4; i++)
    {if (mark >= mean + cutoffs[i] * sd)
        return gradeLetters[i];}
return 'F';
}



int rankOf(int s , int c){
int rank =1;
for(int k=0 ; k < totalStudents ; k++){
    if (enrolled[k][c] == 1 && marks[k][c] > marks[s][c])
    rank++;}
return rank;   
}


void getCGPAData(int s , float &points , float &credits){
// pass by reference
points = prevCGPA[s] * prevCredits[s];
credits = prevCredits[s];
    for(int c=0; c < totalCourses ; c++){
            if(enrolled[s][c] == 1 && grade[s][c] != '-'){
                points += pointsOf(grade[s][c]) * courseCredit[c];
                credits += courseCredit[c];
        }
    }
}



string riskStatus(int s) {
float points, credits;
getCGPAData(s, points, credits);
int problems = 0;
    if (credits > 0 && (points / credits) < 2.0)
    problems++;
        for (int c = 0; c < totalCourses; c++)
            if (enrolled[s][c] == 1 && attendancePercent(s, c) < attendanceMin)
            {problems++; break;}
    if(problems == 0) 
    {return "SAFE";}
    return problems == 1 ? "WARNING" : "HIGH RISK";
}



// instructor portal
void enterMarks(int c){
int count =0;
    for(int s =0; s < totalStudents; s++){
        if(enrolled[s][c] == 1){
            cout<<studentId[s]<<" - marks (0-100): ";
            marks[s][c] = getNumber(0, 100);
            count++;
        }
    }
cout<<(count == 0 ? "No students enrolled in this course.\n" : "Marks saved.\n");
}



void markAttendance(int c) {
int count = 0;
    for(int s = 0; s < totalStudents; s++){
    if(enrolled[s][c] == 1) 
    count++;}
        if(count == 0)
        {cout<< "No students enrolled in this course.\n"; 
        return;}
lecturesHeld[c]++;
cout << "Lecture #" << lecturesHeld[c] << ":\n";
    for(int s = 0; s < totalStudents; s++){
        if(enrolled[s][c] == 1){
            cout<<studentId[s]<<" - present? (1=yes, 0=no): ";
            attended[s][c] += getNumber(0, 1);
        }
    }
    cout << "Attendance updated.\n";
}



void gradeClass(int c) {
int list[MAXS], n = 0;
    for(int s = 0; s < totalStudents; s++){
        if (enrolled[s][c] == 1)
        {list[n++] = marks[s][c];}
    }
    if(n == 0)
    {cout<<"No students in this course.\n"; 
    return;}

float mean, sd; 
int lowMark, highMark;
getStats(list, n, mean, sd);
getMinMax(list, n, &lowMark, &highMark);

line('-');
cout<<"Mean: "; 
print2(mean);
cout<<" | SD: ";
print2(sd);
cout<<" | Low: "<<lowMark<<" | High: "<<highMark<<"\n";
printCol("ID", 9);
printCol("Marks", 7);
printCol("Grade", 7);
printCol("Rank", 6);
printCol("Attend", 9);
cout<<"Status\n";
    for(int s = 0; s < totalStudents; s++){
        if(enrolled[s][c] == 1){
            grade[s][c] = getGrade(marks[s][c], mean, sd);
            printCol(studentId[s], 9);
            printCol(to_string(marks[s][c]), 7);
            printCol(string(1, grade[s][c]), 7);
            printCol(to_string(rankOf(s, c)), 6);
            printCol(to_string(attendancePercent(s, c)) + "%", 9);
            cout<<riskStatus(s)<<"\n";
        }
    }
    line('-');
}



void instructorMenu(int me) {
int choice;
    do {
        clearScreen();
        line('=');
        cout<<"  INSTRUCTOR MENU (" << instructorId[me] << ")\n";
        line('=');
        cout<<" 1. My courses\n 2. Enter marks\n 3. Mark attendance\n 4. Grade class & report\n 0. Logout\nChoice: ";
        choice = getNumber(0, 4);
        if(choice == 1){
            int found = 0;
            for(int c = 0; c < totalCourses; c++)
                if(courseTeacher[c] == instructorId[me]){
                    cout<<"  "<<courseCode[c]<<" - "<<courseName[c]<<" ("<<lecturesHeld[c]<<" lectures)\n";
                    found++;
                }
            if(found == 0){
            cout<<"  No courses assigned.\n";}
        } else if(choice != 0){
            cout<<"Course code: ";
            int c = findIndex(courseCode, totalCourses, getWord(), 0);
            if(c == -1 || courseTeacher[c] != instructorId[me]){
                cout << "This is not your course.\n";}
            else if(choice == 2) enterMarks(c);
            else if(choice == 3) markAttendance(c);
            else gradeClass(c);
        }
saveAll();
        if(choice != 0){
        pauseScreen();}
    }while(choice != 0);
}







//login and app loop
void login(int role){

cout<<" ID : ";
string id = getWord();
cout<<" Password : ";
string pass = getWord();
int i =-1;
    if(role ==2){
        i =  findIndex(instructorId, totalInstructors, id, 0);}
    if(role ==3){
        i =  findIndex(studentId, totalStudents, id, 0);}

        if(pass != PASSWORD) cout<<"Wrong ID or password.\n";
        else if (role == 1 && id == "admin") adminMenu();
        else if (role == 2 && i !=-1) instructorMenu(i);
        else if (role == 3 && i !=-1) studentMenu(i);
        else cout<<"Wrong ID or password.\n";

    if (pass != PASSWORD || (role == 1 && id != "admin") || (role > 1 && i == -1)) 
    {pauseScreen();}
}



void runApp(){
    for(int s = 0; s < MAXS; s++){
        for(int c = 0; c < MAXC; c++){
        grade[s][c] = '-';}
        }
loadAll();
int role;
    do{
        clearScreen(); 
        line('='); 
        cout << "  SCHOLARTRACK - ACADEMIC & ATTENDANCE PLANNER\n"; 
        line('=');
        cout << " 1. Admin\n 2. Instructor\n 3. Student\n 0. Exit\nChoice: ";
        role = getNumber(0, 3);
            if(role != 0){
            login(role);}
    }while(role != 0);
saveAll();
}
