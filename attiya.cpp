#include<iostream>
#include<fstream>
using namespace std;
void amenu();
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
    for (int i = 0; i <=3; i++) {

        int min = i;

        for (int j = i + 1; j < 4; j++) {

            if (p[j].burst < p[min].burst) {
                min = j;
            }
        }
        process temp = p[i];
        p[i] = p[min];
        p[min] = temp;

    }
    cout<<"EXECUTION ORDER: "<<endl;
    for (int i = 0; i < 4; i++) {
        cout << p[i].id;

        if (i < 3) {
            cout << "-------->";
        }
    }
    cout<<endl;
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
    cout<<endl;
    amenu();

}
void amenu() {
    cout<<"           ASCII GANTT CHART         "<<endl;
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
}
void menuprinting() {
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

}
 int main() {
    fileprocessing();
     menuprinting();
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