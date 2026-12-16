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


//login and app loop
void login(int role){

cout<<" ID : ";
string id ;
cout<<" Password : ";
string pass;
int i =-1;
if (role ==2) i =  findIndex(instructorId, totalInstructors, id, 0);
if (role ==3) i =  findIndex(studentId, totalStudents, id, 0);

if(pass != PASSWORD) cout<<"Wrong ID or password.\n";
else if (role == 1 && id == "admin") adminMenu(); // admin menu to be defined by hashmani
else if (role == 2 && i !=-1) instructorMenu(i);
else if (role == 3 && i !=-1) instructorMenu(i);
else cout<<"Wrong ID or password.\n";

if (pass != PASSWORD || (role == 1 && id != "admin") || (role > 1 && i == -1)) pauseScreen(); // pauseScreen to be defined later

}
