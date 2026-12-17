#include<iostream>
#include<iomanip>
#include<fstream>
#include<cstring>
#include<string>
using namespace std;
void FCFS();
void priority();
void srtf();
void sjf();
void table();
void amenu();
void ganttchart();
struct process {
    char id[20];
    int arrival;
    int burst;
    int priority;
    int remaining;
    int start;
    int finish;
    int waiting;
    int turnaround;
    int response;
};
process p[4];
double avgWaiting;

void fileprocessing() {
    ifstream fin("process.txt");
    if (!fin.is_open()) {
        cout << "Error opening file" << endl;
        return;
    }
    else {
        cout << "File opened" << endl;
        int count = 0;
        while (count < 4 && fin >> p[count].id) {
            if (p[count].id[0] == '#') {
                fin.ignore(1000, '\n');
                continue;
            }
            if (!(fin >> p[count].arrival >> p[count].burst >> p[count].priority)) {
                cout << "Invalid data in file" << endl;
                break;
            }
            if (p[count].arrival < 0 || p[count].burst <= 0) {
                cout << "Invalid arrival or burst time" << endl;
                continue;
            }
            p[count].remaining = p[count].burst;
            p[count].start = -1;
            p[count].finish = 0;
            p[count].waiting = 0;
            p[count].turnaround = 0;
            p[count].response = 0;
            count++;
        }
    }
    fin.close();
}

void comparison() {
        process original[4];

        for (int i = 0; i < 4; i++) {
            original[i] = p[i];
        }

        double fcfsAvg, sjfAvg, priorityAvg, srtfAvg;

        cout << endl << "RUNNING FCFS" << endl;
        for (int i = 0; i < 4; i++) {
            p[i] = original[i];
        }
        FCFS();
        fcfsAvg = avgWaiting;

        cout << endl << "RUNNING SJF" << endl;
        for (int i = 0; i < 4; i++) {
            p[i] = original[i];
        }
        sjf();
        sjfAvg = avgWaiting;

        cout << endl << "RUNNING PRIORITY" << endl;
        for (int i = 0; i < 4; i++) {
            p[i] = original[i];
        }
        priority();
        priorityAvg = avgWaiting;

        cout << endl << "RUNNING SRTF" << endl;
        for (int i = 0; i < 4; i++) {
            p[i] = original[i];
        }
        srtf();
        srtfAvg = avgWaiting;

        cout << endl;
        cout << "====== COMPARISON REPORT ======" << endl;

        cout << fixed << setprecision(2);

        cout << "ALGORITHM\tAVERAGE WAITING TIME" << endl;
        cout << "FCFS\t\t" << fcfsAvg << endl;
        cout << "SJF\t\t" << sjfAvg << endl;
        cout << "PRIORITY\t" << priorityAvg << endl;
        cout << "SRTF\t\t" << srtfAvg << endl;

        double best=fcfsAvg;

        if (sjfAvg < best) {
            best = sjfAvg;
        }

        if (priorityAvg < best) {
            best = priorityAvg;
        }

        if (srtfAvg < best) {
            best = srtfAvg;
        }

        cout << endl;
         if (fcfsAvg == best)
        cout << "FCFS has the best average waiting time." << endl;

        if (sjfAvg == best)
        cout << "SJF has the best average waiting time." << endl;

        if (priorityAvg == best)
        cout << "Priority has the best average waiting time." << endl;

        if (srtfAvg == best)
        cout << "SRTF has the best average waiting time." << endl;
        cout << " (" << best << ")" << endl;

        for (int i = 0; i < 4; i++) {
            p[i] = original[i];
        }
    }
void reset() {
    for (int i = 0; i < 4; i++) {
        p[i].remaining = p[i].burst;
        p[i].start = -1;
        p[i].finish = 0;
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].response = 0;
    }
}

void table() {
    cout << "ID\tARRIVAL\tBURST\tSTART\tEND\tTURNAROUND\tWAITING\tRESPONSE" << endl;

    for (int i = 0; i < 90; i++) {
        cout << "=";
    }

    cout << endl;

    int time = 0;
    int totalTurnaround = 0;
    int totalWaiting = 0;
    int totalResponse = 0;

    for (int i = 0; i < 4; i++) {

        if (p[i].arrival > time) {
            time = p[i].arrival;
        }

        p[i].start = time;

        time = time + p[i].burst;

        p[i].finish = time;

        p[i].turnaround = p[i].finish - p[i].arrival;

        p[i].waiting = p[i].turnaround - p[i].burst;

        p[i].response = p[i].start - p[i].arrival;

        cout << p[i].id << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].start << "\t"
             << p[i].finish << "\t"
             << p[i].turnaround << "\t\t"
             << p[i].waiting << "\t"
             << p[i].response << endl;

        totalTurnaround += p[i].turnaround;
        totalWaiting += p[i].waiting;
        totalResponse += p[i].response;
    }
    cout<<endl;
    avgWaiting = (double)totalWaiting / 4;
    cout << "Average Waiting Time: " << avgWaiting << endl;
    cout << endl;
    cout << fixed << setprecision(2);
    cout << "Average Turnaround Time: " << (double)totalTurnaround / 4 << endl;
    cout << "Average Waiting Time: " << (double)totalWaiting / 4 << endl;
    cout << "Average Response Time: " << (double)totalResponse / 4 << endl;
}
void FCFS() {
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
    table();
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
    int currentTime = 0;

    for (int i = 0; i < 4; i++) {
        int min = -1;

        for (int j = i; j < 4; j++) {
            if (p[j].arrival <= currentTime) {
                if (min == -1 || p[j].burst < p[min].burst) {
                    min = j;
                }
            }
        }

        if (min == -1) {
            min = i;
            for (int j = i + 1; j < 4; j++) {
                if (p[j].arrival < p[min].arrival) {
                    min = j;
                }
            }
            currentTime = p[min].arrival;
        }

        process temp = p[i];
        p[i] = p[min];
        p[min] = temp;

        currentTime = currentTime + p[i].burst;
    }

    cout << "EXECUTION ORDER:" << endl;

    for (int i = 0; i < 4; i++) {
        cout << p[i].id;

        if (i < 3) {
            cout << "-------->";
        }
    }
    cout << endl;

    amenu();
    ganttchart();
    table();
    cout<<"Shortest job first algorithm completed successfully!"<<endl;
}
void priority()
{
    int currentTime = 0;
    int selected;

    for (int i = 0; i < 4; i++)
    {
        selected = -1;

        for (int j = i; j < 4; j++)
        {
            if (p[j].arrival <= currentTime)
            {
                if (selected == -1)
                {
                    selected = j;
                }
                else if (p[j].priority < p[selected].priority)
                {
                    selected = j;
                }
                else if (p[j].priority == p[selected].priority &&
                         p[j].arrival < p[selected].arrival)
                {
                    selected = j;
                }
            }
        }
        if (selected == -1)
        {
            selected = i;

            for (int j = i + 1; j < 4; j++)
            {
                if (p[j].arrival < p[selected].arrival)
                {
                    selected = j;
                }
            }

            currentTime = p[selected].arrival;
        }
        process temp;

        temp = p[i];
        p[i] = p[selected];
        p[selected] = temp;
        if (currentTime < p[i].arrival)
        {
            currentTime = p[i].arrival;
        }

        currentTime = currentTime + p[i].burst;
    }

    amenu();
    ganttchart();
    table();
}

void srtf() {
    int blockProc[100], bStart[100], bEnd[100];
    int bc = 0, done = 0, time = 0;

    for (int i = 0; i < 4; i++) {
        p[i].remaining = p[i].burst;
        p[i].start = -1;
        p[i].finish = 0;
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].response = 0;
    }

    while (done < 4) {
        int best = -1;

        for (int i = 0; i < 4; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                if (best == -1 || p[i].remaining < p[best].remaining) {
                    best = i;
                }
                else if (p[i].remaining == p[best].remaining) {

                    if (p[i].arrival < p[best].arrival) {
                        best = i;
                    }
                    else if (p[i].arrival == p[best].arrival && strcmp(p[i].id, p[best].id) < 0) {
                        best = i;
                    }
                }
            }
        }

        if (best == -1) {
            int next = -1;

            for (int i = 0; i < 4; i++) {
                if (p[i].remaining > 0 && (next == -1 || p[i].arrival < next)) {
                    next = p[i].arrival;
                }
            }

            blockProc[bc] = -1;
            bStart[bc] = time;
            bEnd[bc] = next;
            bc++;
            time = next;
        }
        else {
            if (p[best].start == -1) {
                p[best].start = time;
            }

            if (bc > 0 && blockProc[bc - 1] == best && bEnd[bc - 1] == time) {
                bEnd[bc - 1] = time + 1;
            }
            else {
                blockProc[bc] = best;
                bStart[bc] = time;
                bEnd[bc] = time + 1;
                bc++;
            }

            p[best].remaining--;
            time++;

            if (p[best].remaining == 0) {
                p[best].finish = time;

                p[best].turnaround = p[best].finish - p[best].arrival;
                p[best].waiting = p[best].turnaround - p[best].burst;
                p[best].response = p[best].start - p[best].arrival;

                done++;
            }
        }
    }

    cout << "ASCII GANTT CHART" << endl;

    for (int i = 0; i < bc; i++) {
        if (blockProc[i] == -1)
            cout << "| IDLE\t";
        else
            cout << "| " << p[blockProc[i]].id << "\t";
    }

    cout << "|" << endl;

    for (int i = 0; i < bc; i++) {
        cout << bStart[i] << "\t";
    }

    cout << bEnd[bc - 1] << endl << endl;

    cout << "ID\tARRIVAL\tBURST\tSTART\tEND\tTURNAROUND\tWAITING\tRESPONSE" << endl;

    int totalTurnaround = 0;
    int totalWaiting = 0;
    int totalResponse = 0;

    for (int i = 0; i < 4; i++) {

        cout << p[i].id << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].start << "\t" << p[i].finish << "\t" << p[i].turnaround << "\t\t"
             << p[i].waiting << "\t" << p[i].response << endl;

        totalTurnaround = totalTurnaround + p[i].turnaround;
        totalWaiting = totalWaiting + p[i].waiting;
        totalResponse = totalResponse + p[i].response;
    }

    avgWaiting = (double)totalWaiting / 4;

    cout << endl;
    cout << fixed << setprecision(2);

    cout << "Average Turnaround Time: " << (double)totalTurnaround / 4 << endl;
    cout << "Average Waiting Time: " << (double)totalWaiting / 4 << endl;
    cout << "Average Response Time: " << (double)totalResponse / 4 << endl;
    cout << "Average Waiting Time: " << avgWaiting << endl;
}


void amenu() {
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
    cout<<endl;
    cout<<"           ASCII GANTT CHART        "<<endl;
    for (int i = 0; i<50; i++) {
        cout<<"=";
    }
    cout<<endl;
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
void ganttchart() {
    cout<<"+-------+-------+-------+-------+"<<endl;
    for (int i = 0; i<1; i++) {
        cout << "| " << p[0].id << "\t| " << p[1].id << "\t| " << p[2].id << "\t| " << p[3].id << "\t|" << endl;
    }
    cout<<"+-------+-------+-------+-------+"<<endl;
    int time = p[0].arrival;
    cout << time;

    for (int i = 0; i < 4; i++) {
        if (p[i].arrival > time) {
            time = p[i].arrival;
        }
        time = time + p[i].burst;
        cout << "\t" << time;
    }
    cout << endl;
    for (int i=0; i<90; i++) {
        cout<<"=";
    }
cout<<endl;
}
 int main(){
    fileprocessing();
     menuprinting();
     cout<<"1. FCFS"<<endl;
     cout<<"2. SJS"<<endl;
     cout<<"3. Priority"<<endl;
     cout<<"4. SRTF"<<endl;
     cout<<"5. Comparison report"<<endl;
     cout<<"6. Exit"<<endl;
     int choice;
    cout<<"Enter your choice: ";
    cin>>choice;
     switch (choice) {
          case 1:{
             for (int i = 0; i<50; i++) {
                 cout<<"=";
             }
             cout<<endl;
             cout<<"                 [FCFS]                "<<endl;
             for (int i = 0; i<50; i++) {
                 cout<<"=";
             }
             cout<<endl;
              reset();
             FCFS();
              reset();
             break;
         }
          case 2: {
              reset();
             sjf();
              reset();
             break;
         }
          case 3: {
              reset();
             priority();
              reset();
             break;
          }
             case 4: {
                 reset();
                 srtf();
                 reset();
                 break;
             }
         case 5: {
             comparison();
             break;
         }
             case 6: {
                 cout<<"The program has been sucessfully exited!!"<<endl;
                 break;
             }
             default: {
                 cout<<"Invalid choice!"<<endl;
             }
         }
         return 0 ;
     }
