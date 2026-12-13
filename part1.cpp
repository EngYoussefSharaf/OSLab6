#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <cstdio>
#include <algorithm>
#include <numeric>
using namespace std;

struct process {
    char name;
    int arrive;
    int service;
    int finish = -1;
};

vector<char> fcfs(vector<process>& p, int limit) {
    int n = p.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(),[&](int a, int b) { return p[a].arrive < p[b].arrive; });  //sort respect to arrive time
    vector<char> time(limit, '-');
    int idx = 0;
    int i;
    int serv = p[order[idx]].service;
    for (i = 0; i < limit; i++) {
        if (p[order[idx]].service == 0) {   
            p[order[idx]].finish = i; 
            p[order[idx]].service = serv;
            idx += 1;
            if (idx >= n) {
                idx -= 1;
                break;
            }
            serv = p[order[idx]].service;
        }
        if (p[order[idx]].arrive <= i) {
            time[i] = p[order[idx]].name;
            p[order[idx]].service -= 1;
        }
    }
    if (p[order[idx]].service == 0 && p[order[idx]].finish == -1){
        p[order[idx]].finish = i;
    }
    p[order[idx]].service = serv;             // restore the service time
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

void trace(vector<process>& p, vector<char>& time) {
    int n = p.size();
    int t = time.size();
    for (int i = 0; i < n; i++) {
        printf("%c  |", p[i].name);
        for (int j = 0; j < t; j++) {
            if (time[j] == p[i].name) {
                printf("*|");
            }
            else if (j >= p[i].arrive && (p[i].finish == -1 || j < p[i].finish)) {
                printf(".|");
            }
            else {
                printf(" |");
            }
        }
        printf("\n");
    }
}