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
