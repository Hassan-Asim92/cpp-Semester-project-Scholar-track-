// Ahmed.cpp - Input/Search Helpers, Grading Engine, Instructor Portal & Login

#include "ScholarTrack.h"


//login and app loop
void login(int role){

cout<<" ID : ";
string id ;
cout<<" Password : ";
string pass;
int i =-1;
if (role ==2) i =  findIndex(instructorId, totalInstructors, id, 0);
if (role ==3) i =  findIndex(studentId, totalStudents, id, 0);


}

// just a experiment 
// after recovery of commit