#include<iostream>
#include<fstream>
using namespace std;
struct process {
    char id[20];
    int arrival;
    int burst;
    int priority;
};
process p[4];
void fileprocessing(){
    ifstream fin("process.txt");
    if(!fin.is_open()) {
        cout<<"Error opening file"<<endl;
    }
    else {
        cout<<"file opened"<<endl;
        int count=0;
        while(count<4 && fin>>p[count].id) {
            if (p[count].id[0] =='#') {
                fin.ignore(1000,'\n');
                continue;
            }
            fin>>p[count].arrival;
            fin>>p[count].burst;
            fin>>p[count].priority;

            count++ ;

        }
    }
    fin.close();
}
void sjf() {
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
    cout<<endl;
    cout<<"                   SJF                              \n";
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
    cout<<endl;

}
 int main() {
    fileprocessing();
     for (int i = 0; i<50; i++) {
         cout<<"=";
     }
     cout<<endl;
     cout<<"          CPU SCHEDULAR STIMULATOR           "<<endl;
     for (int i = 0; i<50; i++) {
         cout<<"=";
     }
     cout<<endl;
     cout<<"               MAIN MENU                \n";
     for (int i = 0; i<50; i++) {
         cout<<"=";
     }
     cout<<endl;
     cout<<"1. FCFS"<<endl;
     cout<<"2. SJS"<<endl;
     cout<<"3. Exit"<<endl;
     int choice;
    cout<<"Enter your choice: ";
    cin>>choice;
     switch (choice) {
         case 1:{
             cout<<"      [FCFS]       "<<endl;

         break;
         }
         case 2: {
            sjf();
         }

     }

 }