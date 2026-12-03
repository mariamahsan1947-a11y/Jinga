#include<iostream>
#include<fstream>

using namespace std;
int main() {
    ofstream fout("process.txt");
    fout<<9;
    fout.close();
    return 0;
}