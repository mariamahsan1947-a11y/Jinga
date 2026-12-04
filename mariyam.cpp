#include<iostream>
#include<fstream>
#include <cstdlib>
using namespace std;
struct process {
    char id[20];
    int arrival;
    int burst;
    int priority;
};
process p[4];
int FCFS() {
    int sum;
    process FCFSscheduler[4];
    for (int i = 0; i < 4; i++) {
        int smallest = i;
        for (int j = i + 1; j < 4; j++) {
            if (p[j].arrival < p[smallest].arrival) {
                smallest = j;
            }
        }
        FCFSscheduler[i] = p[smallest];
        process temp = p[smallest];
        p[smallest] = p[i];
        p[i] = temp;
    }
    for(int i=0;i<3;i++) {
        cout<<FCFSscheduler[i].id<<"----->";
    }
    cout<<FCFSscheduler[3].id<<endl;
    for(int i=0;i<3;i++) {
        if ((p[i].arrival!=(p[i+1].arrival)+1 && p[i].arrival!=(p[i+1].arrival)-1 )) {
            sum=p[i].arrival-p[i+1].arrival;
            cout<<"There is an ideal time period of "<<abs(sum)<<" seconds between "<<p[i].id<<" and "<<p[i+1].id<<endl;
        }
    }
    int currentTime = 0;
    for (int i = 0; i < 4; i++) {
        if (currentTime < FCFSscheduler[i].arrival) {
            cout << "| IDLE ";
            currentTime = FCFSscheduler[i].arrival;
        }
        cout << "| " << FCFSscheduler[i].id << " ";
        currentTime = currentTime + FCFSscheduler[i].burst;
    }
    cout << "|" << endl;
    currentTime = 0;
    cout << currentTime;
    for (int i = 0; i < 4; i++) {
        if (currentTime < FCFSscheduler[i].arrival) {
            currentTime = FCFSscheduler[i].arrival;
            cout << "      " << currentTime;
        }
        currentTime = currentTime + FCFSscheduler[i].burst;
        cout << "      " << currentTime;
    }
    cout << endl;
}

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
          count++;

        }
        cout<<"File processing"<<endl;
    }
    fin.close();
}
int main() {
    fileprocessing();
    FCFS();





}
