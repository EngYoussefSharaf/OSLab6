#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <cstdio>
using namespace std;
struct process{
    char name;
    int arrive;
    int service;
};
struct tokens{
    vector<process> p;
    string mode;
    vector<string> scedule;
    int num_of_process;
    int limit_time;
};
vector<char> fcfs(vector<process>& p, int limit){ // used as the process provided is sorted by the arrival time
    int n = p.size();
    vector<char> time(limit);
    int idx = 0;
    int i;
    int serv = p[idx].service;
    for (i=0;i<limit;i++){
        if(p[idx].service == 0){
            p[idx].service = serv;
            idx+=1;
            if(idx >= n){
                idx-=1; // to help in resore the service time for the last process
                break; // if the processes complete before thr limit
            }
            serv = p[idx].service; 
        }
        if(p[idx].arrive <= i){
            time[i] = p[idx].name;
            p[idx].service-=1;
        }
        else {
            time[i] = '-'; // this mean idle time
        }
    }
    while(i<limit){
            time[i] = '-';
            i+=1;
    }
    p[idx].service = serv;// restore the service time
    return time;
}
vector<char> rr(vector<process>& p, int limit, int q){
    //pass
}
vector<char> spn(vector<process>& p, int limit){
    //pass
}
vector<char> srt(vector<process>& p, int limit){
    //pass
}