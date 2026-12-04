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
          cout<<p[count].id<<endl;
          cout<<p[count].arrival<<endl;
          cout<<p[count].burst<<endl;
          cout<<p[count].priority<<endl;
          count++;
        }
    }
    fin.close();
}
int main() {
    fileprocessing();




}
