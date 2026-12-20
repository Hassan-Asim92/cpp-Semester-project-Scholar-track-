#include "ScholarTrack.h"
#include<iostream>
#include<fstream>
#include<string>

//GLOBAL VARIABLE DECLARATION
string studentId[MAXS], // it stores the id of the students
instructorId[MAXI]; // stores the id of the instructors
// stores how many credit hours completed before joining academic record
// total student and total instructor initially are zero
int prevCredits[MAXS], totalStudents =0, totalInstructors = 0;
float prevCGPA[MAXS]; //stores student previous CGPA

//Course Information
string courseCode[MAXC],courseName[MAXC],courseTeacher[MAXC];
int courseCredit[MAXC];
int lecturesHeld[MAXC];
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
char gradeLetters[5]={'A','B','C','D','F'}; //Stores available letter grades
float gradePoints[5]={4.0,3.0,2.0,1.0,0.0};// stores the grade point value corresponding tp gradeLetters
float cutoffs[4]={1.5,0.5,-0.5,-1.5};// fixed grading boundries used by grading logic
//GLOBAl DATA COMPLETE

//function 1
// function doesnt return a value, it writes information into the file, ofstream tells program to write into file
// ram to file
void saveUsers(ofstream &file,string id[],int count){
    file<<count<<"\n";
    for(int i=0; i<count; i++){
        file<<id[i]<<"\n";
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
//savesUser only saves instructors data
//saveALL saves ENTIRE system data
// It is an central saving manager

//RAM TO MEMORY
void saveAll(){
    ofstream file("data.txt");
    if(!file) return; // if opening fails stop teh function
    file<<totalStudents<<"\n"; // writes number of students
    for(int s=0;s<totalStudents;s++){
        file<<studentId[s]<<" "<< prevCredits[s]<<" "<<prevCGPA[s]<<"\n";
 }
    saveUsers(file,instructorId,totalInstructors); // it saves instructor count and IDs
    file<<totalCourses<<"\n"; // writes number of courses
    //This loops through every exisisting loop 
    for(int c=0;c<totalCourses;c++)
    file<<courseCode[c]<<" "<<courseName[c]<<" "<<courseCredit[c]<<" "
    <<courseTeacher[c]<<" "<<lecturesHeld[c]<<"\n";


    // outer loop selects a student 
    // inner loop visits every course for that student
    for (int s=0; s<totalStudents;s++){
        for(int c=0;c<totalCourses;c++){
         
        file<<enrolled[s][c]<<" "<<marks[s][c]<<" "<<attended[s][c]<<" "<<grade[s][c]<<"\n";

        
        }
   
    }
    file<<attendanceMin<<"\n";
}
// when you close the program the memory from the ram is gone
//LoadAll function brings all the data form memory into ram
void loadAll(){
    ifstream file("data.txt");
    //it checks if file exist and student count is readable from the file 
    if(!file||!(file>>totalStudents)){
        totalStudents=0;
        return;
    }

    //Damping the count to allowed capacity which is 50
    if(totalStudents>MAXS){
        totalStudents=MAXS;
    }

    // student array are restored
    for(int s=0; s<totalStudents; s++)
    file>>studentId[s]>>prevCredits[s]>>prevCGPA[s];
// calling the function
    loadUsers(file,instructorId,totalInstructors,MAXI);
// if count couldnt be read it resets it back to zero
    if(!(file>>totalCourses)){
        totalCourses=0;
    }

    // Same damping thing from above just with different variable
    if(totalCourses>MAXC){
        totalCourses=MAXC;
    }
// for each course it restores (code, name m credit, teacher an lectures)
    for(int c=0; c<totalCourses;c++)
    file>>courseCode[c]>>courseName[c]>>courseCredit[c]>>courseTeacher[c]
    >>lecturesHeld[c];
//These stores information for a particular student 
//outer loop selects the student
//inner loop selects courses belonging to each student
    for(int s=0; s<totalStudents; s++)
    for(int c=0;c<totalCourses;c++)
    file>>enrolled[s][c]>>marks[s][c]>>attended[s][c]>>grade[s][c];
// if the attendance value cant be read it falls back to 80
    if(!(file>>attendanceMin)){
        attendanceMin=80;
    }

}
//----ADMIN PORTAL------
 
void clearCell(int s, int c){
    // resest the dat at a specified matrix position
    //IT ONLY RESETS IT DOES NOT DELETE
    //
    enrolled[s][c] =0;
    marks[s][c] = 0;
    attended[s][c]= 0;
    grade[s][c]='-';

}
//When admin choses add function

void addStudent(){
    // checks if there is room for new addition
    if(totalStudents>=MAXS){
        cout<<"Student list is full.\n";
        return;
    }
    //Getting the student Id
    cout<<"Student Id: ";
    string newId = getWord();
//Checks for duplicate id
    if(findIndex(studentId,totalStudents,newId,0)!=-1){
        cout<<"This Id already exists.\n";
        return;
    }
    // Student Ids enters actuall array
    studentId[totalStudents]=newId;
    cout<<"Previous credit(0 if new): ";
    prevCredits[totalStudents]=getNumber(0,200);
// admin enters students previouslycompleted credits 
// it is set to zero if he is a new student
    prevCGPA[totalStudents]=0;
// if not than we ask for the prevous CHPA
    if(prevCredits[totalStudents]>0){
        cout<<"Previous CGPA (0 to 4): ";
        prevCGPA[totalStudents]=getFloat(0.0,4.0);

    }
// CLEARS THE OLD SLOT FOR THE NEWLY ADED STUDENT 
// IMAGINE WE DELETED A STUDENT HIS `DATA MAY STIL BE STORED SO WANT THAT TO RESET TO ZERO
// THATS WHY WE USE THIS FUNCTION

    for(int c=0;c<MAXC;c++)
    clearCell(totalStudents,c);
    totalStudents++;
    cout<<"Student added.\n";
}



// Function to add new instructor to Scholar Track
// Parameter string[id] is the array that stores the instructors Id
//Parameter count is the actual numbe rof instructors and reference allows updating it 
//Parameter limit is the maximum number of instructor allowed
void addInstructor (string id[], int &count, int limit){
//First condition checks the capacity 
    if(count>=limit){
        cout<<"Instructor list is full \n";
        return;
    }
// This part  get the instructor ID
    cout<<"Instructor ID: ";
    string newId = getWord();
    
//This part (findIndex) searches for the existing ID,
//It checks wether newID is already present
//!=-1 means the ID already exist
    if(findIndex(id,count,newId,0)!=-1){
        cout<<"This ID already exist.\n";
        return;
    }
//This part uses current value first and the increments 
    id[count++]=newId;
    cout<<"Instructor added.\n";
}


//This function deleted the student 
void deleteStudent(){
    cout<<"Student ID to delete; ";
    //This function gets the id entered by the user
    //student id is the array that is being searched
    //total student tell findindex how many ids to search
    //i stores the index where student was stores
    int i=findIndex(studentId,totalStudents,getWord(),0);
// If not found it exists without deleting anything
    if(i==-1){
        cout<<"Student not found.\n";
        return;
    }

    // we subtract by -1 becasue the array starts from 0 
    // so if there are 3 student the last studnet would at index 2
    int last = totalStudents -1;

    // last student takes sthe position 
    studentId[i]=studentId[last];
    prevCredits[i]=prevCredits[last];
    prevCGPA[i]=prevCGPA[last];
// last student record also takes position 

    for(int c=0; c<MAXC;c++){
        enrolled[i][c]=enrolled[last][c];
        marks[i][c]=marks[last][c];
        attended[i][c]=attended[last][c];
        grade[i][c]=grade[last][c];
 //finds the student , replace their position with last student s complete data, 
 //clears the row and decreas etotal student by 1

        clearCell(last,c);
    }
    totalStudents--;
    cout<<"Students deleted.\n";

}

void deleteInstructor(){
    // takes instructor id from teh admin
    cout<<"Instructor ID to deleted: ";
    string id= getWord();
    // find index searches for that ID
    int i=findIndex(instructorId,totalInstructors,id,0);
// if its not found it exist the code
    if(i==-1){
        cout<<"Instructor not found \n";
        return;
    }
// It check every course if deleted instructor teaches a course
    for(int c=0; c<totalCourses; c++){    
    // if it does it becomes none
        if(courseTeacher[c]==id){
    courseTeacher[c]="none";}
    }
// we dont need to instructor to copy position because it does not have any record 
// we first decrease the count becasue we dont want course to keep reffering to instructor who no longer exist
// for student we need to copy marks first so after copying we decrement 
// but both do same operation 
    instructorId[i]=instructorId[--totalInstructors];
    cout<<"Instructor deleted.\n";
}


// This function adds courses
void addCourse(){
// checks wether the course list is full
    if(totalCourses>=MAXC){
        cout<<"Course list is full \n ";
        return;
    }
    // gets the course code from the admin
    cout<<"Course code: ";
    string code = getWord();
    // checks for the duplicate
    if(findIndex(courseCode,totalCourses,code,0)!=-1){
        cout<<"This course already exist.\n";
        return;
    }

    // because the totalcourse also tells the index which is empty
    // because if studenst are 3 so teh index would be (0 1 2) and our data would got to index (3)
    // totalscourses also is 3 so they both same 
    courseCode[totalCourses]=code;
    cout << "Course name (use _ for spaces): ";
    courseName[totalCourses]=getWord();
    cout << "Credit hours (1 to 4): ";
    courseCredit[totalCourses]=getNumber(1,4);


    courseTeacher[totalCourses]="none";
    lecturesHeld[totalCourses]=0;
// changes student row 
// clears the cell for new course
    for(int s=0;s<MAXS;s++){
        clearCell(s,totalCourses);}

        totalCourses++;
    cout<<"Courses added.\n";    
}


// Function to assign instructors
void assignInstructor(){
    cout<<"Course code: ";
    // finds the course
    int c = findIndex(courseCode,totalCourses,getWord(),0);
// gets instructor id
    cout<<"Instructor ID: ";
    string id= getWord();
    int i=findIndex(instructorId,totalInstructors,id,0);
// checks if they exist
    if(c==-1||i==-1){
        cout<<"Course or Instructors not found.\n";
        return;
    }
// assigns them ids
    courseTeacher[c]=id;
    cout<<"Instructor Assigned.\n";
}

// Function handles both enrolling and dropping
void changeEnroll(int value){
    // finds the student and the course
    cout<<"Student ID: ";
    int s =findIndex(studentId,totalStudents,getWord(),0);
    cout<<"Course Code: ";
    int c=findIndex(courseCode,totalCourses,getWord(),0);

    //checks wether they exist
     if (s==-1||c==-1){
        cout<<"Student or course not found\n.";
        return;
     }
     //prevent duplicate actions
//if we are enrolling but its already enrolled
     if(value==1&&enrolled[s][c]==1){
        cout<<"Student is already enrolled. \n";
        return;
     }
     //if we are dropping but he is not enrolled
     if(value==0&&enrolled[s][c]==0){
        cout<<"Student is not enrolled in this course\n";
        return;

        // clear old records
     }
     clearCell(s,c);
     //set enrollement status
     //1--->enrolled
     //0--->dropped
     enrolled[s][c]=value;
     cout << (value == 1 ? "Student enrolled.\n" : "Student dropped.\n");


     }
     // allow sto admin to change the minimum attendance requiremnet 
     void setAttendance(int *p){
        cout<<"New minimum attendance% (50 to 99)";
        // pointer 
        *p=getNumber(50, 99);
        cout<<"Minimum attendance updated to "<<*p<<"%.\n";
         }

         void viewAll(){
           line('-');// prints horizontle seperator;
            cout<<"STUDENT("<<totalStudents<<")\n";// displays how many students are registered
            //printCol is just a helper function that prints text in fixed width and column
            // number 10 or 9 represents its width
            printCol("ID",10);
            printCol("PrevCr",9);
            printCol("CGPA",9);
            cout<<"Status\n";
            //visits every registered student
            for(int s=0;s<totalStudents;s++){
                float pts,cr;
                // local variables are created
                //this function calculate these value for the current student
                getCGPAData(s,pts,cr);
                // prints student id and previous credit
                printCol(studentId[s],10);
                printCol(to_string(prevCredits[s]),9);
                //to_string convert integer prevCredit into string so printcol can dsplay it
                // if credits are greater than zeri it calculates CGPA
                if(cr>0){
                    print2(pts/cr);
                    cout<<"  ";

                }
                else printCol("N/A",9);
                //calls riskstatus  to display current student academic risk status 
                cout<<riskStatus(s)<<"\n";
            }
            // INSTRUCTOR SECTION

        cout<<"\nINSTRUCTOR("<<totalInstructors<<")\n";
        // DISPLAY NUMBER OF REGISTERED INSTRUCTOR
        for(int i=0; i<totalInstructors;i++){
            cout<<instructorId[i]<<" ";
                }
                // COURSES SECTION
                cout<<"\n\nCOURSES("<<totalCourses<<")\n";
                //These are course table headings
                printCol("Code",9);printCol("Name",20);
                printCol("Cr",5);printCol("Teacher",11);
                cout<<"Lectures\n";
                //loops through every registered course
                for(int c=0; c<totalCourses;c++){
                    // for each coure it displays information
                    printCol(courseCode[c],9);
                    printCol(courseName[c],20);
                    printCol(to_string(courseCredit[c]),5);
                    printCol(courseTeacher[c],11);
                    cout<<lecturesHeld[c]<<"\n";
                }
                //displays current attendance requirement 
                cout<<"\nMinimum attendance: "<<attendanceMin<<"%\n";
                // final seperator
                line('-');
         }


         void adminMenu(){
            int choice;
            do{
                clearScreen();
                line('=');
                cout<<" ADMIN MENU\n";
                line('=');

                cout<<"1.Add student           2.Add instructor\n";
                cout<<"3.Delete Student        4.Delete Instructor\n";
                cout<<"5.Add course            6.Assign instructor\n";
                cout<<"7.Enroll student        8.Drop Student\n";
                cout<<"9.Set min attendance    10.View all data\n";
                cout<<"0.Logout\nChoice: ";

                    choice=getNumber(0,10);
                    switch(choice){
                        case 1: addStudent(); break;
                        case 2: addInstructor(instructorId,totalInstructors,MAXI); break;
                        case 3: deleteStudent(); break;
                        case 4: deleteInstructor(); break;
                        case 5: addCourse(); break;
                        case 6: assignInstructor(); break;
                        case 7: changeEnroll(1); break;
                        case 8: changeEnroll(0); break;
                        case 9: setAttendance(&attendanceMin); break;
                        case 10: viewAll(); break;

                                 }
                                 saveAll();
                                 if(choice!=0)pauseScreen();

        }
        while(choice!=0);
         }
// THE END OF HASHMANI.CPP :))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))
