#include "ScholarTrack.h"
#include<iostream>
using namespace std;
#include<fstream>
#include<sstream>
//GLOBAL VARIABLE DECLARATION
string studentId[MAXS], // it stores the id of the students
instructorId[MAXI]; // stores the id of the instructors
// stores how many credit hours completed before joining academic record
// total student and total instructor initially are zero
int prevCredit[MAXS], totalStudents =0, totalinstructors = 0;
float prevCGPA[MAXS]; //stores student previous CGPA

//Course Information
string courseCode[MAXC],courseName[MAXC],courseTeacher[MAXC];
int courseCredit[MAXC];
int lectureHeld[MAXC];
int totalCourses =0;
//Student Course Matrices
//stors whether a student is enrolled in a particular course
//stores marks for student in the course
//stores how mant lecture a studnet attended 
//stores student letter garde in that course

int enrolled[MAXS][MAXC], marks[MAXS][MAXC], attended[MAXS][MAXC];
char grade[MAXS][MAXC];

// all four location represent the same student taking the sam ecourse but stores different informatiom
//below details are not entered by the admin or saved in data.txt
int attendanceMin=80;// minimum required attendance
char gradeLetter[5]={'A','B','C','D','F'}; //Stores available letter grades
float gradePoints[5]={4.0,3.0,2.0,1.0,0.0};// stores the grade point value corresponding tp gradeLetters
float cutoffs[4]={1.5,0.5,-0.5,-1.5};// fixed grading boundries used by grading logic
//GLOBAl DATA COMPLETE

//function 1
// function doesnt return a value, it writes information into the file, ofstream tells program to write into file
// ram to file
void saveUsers(ofstream &file,string id[],int count){
    file<<count<<"/n";
    for(int i=0; i<count; i++){
        file<<id[i]<<"/n";
    }
}
// function 2
// retreives the information from file and puts it back into the program array
// file to ram
void loadUsers(ifstream &file, string id[],int &count, int limit ){
    if(!(file>>count)){ count =0; return;}
    if(count>limit) count=limit;
    for(int i =0; i<count; i++)file>>id[i];
}


