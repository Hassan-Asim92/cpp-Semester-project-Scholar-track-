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
    getline(cin,dummy);
}

