#include <iostream>
int getNumber(int low, int high);
using namespace std;

//so this is also for the purpose of experimentation





//main admin functions
void adminMenu(){

int choice;
do{
    cout<<"\n ----Admin Menu---- \n";
cout<<"1. Add student        2. Add instructor"<<endl;
cout<<"3. Delete student     3. Delete instructor"<<endl;
cout<<"5. Assign course      6. Assign instructor to course"<<endl;
cout<<"7. Enroll student     8. Drop student from course"<<endl;
cout<<"9. Set minimum attendance"<<endl;
cout<<"10. View all data     0. Logout"<<endl;
cout<<"Choice : ";
choice = getNumber(0, 10);
switch(choice){
case 1: break;
case 2: break;
case 3: break;
case 4: break;
case 5: break;
case 6: break;
case 7: break;
case 8: break;
case 9: break;
case 10: break;


    
}






}while(choice!=0);


}