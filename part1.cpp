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
    stable_sort(order.begin(), order.end(),[&](int a, int b) { return p[a].arrive < p[b].arrive; });// sort respect to arrive time
    vector<char> time(limit, '-');
    int idx = 0;
    int i;
    int serv = p[order[idx]].service;
    for (int i = 0; i < n; i++) {
            p[i].finish = -1;
    }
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
    p[order[idx]].service = serv; // restore the service time
    return time;
}

vector<char> rr(vector<process>& p, int limit, int q) {
    int n = p.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(),[&](int a, int b) { return p[a].arrive < p[b].arrive; });//sort respect to arrive time
    vector<int> serv(n);// original service times
    for (int i = 0; i < n; i++) {
        serv[i] = p[i].service;
        p[i].finish = -1;
    }
    vector<char> time(limit, '-');
    queue<int> ready;
    int idx = 0, current = -1, used = 0;
    for (int i = 0; i < limit; i++) {
        while (idx < n && p[order[idx]].arrive <= i) {
            ready.push(order[idx]);
            idx++;
        }
        if (current != -1 && used == q) {
            ready.push(current);
            current = -1;
        }
        if (current == -1) {
            if (ready.empty()){ // idle time
                continue;  
            }
            current = ready.front();
            ready.pop();
            used = 0;
        }
        time[i] = p[current].name;
        p[current].service--;
        used++;
        if (p[current].service == 0) {
            p[current].finish = i + 1;
            current = -1;
        }
    }
    for (int i = 0; i < n; i++){
        p[i].service = serv[i];  // restore the service
    } 
    return time;
}

vector<char> spn(vector<process>& p, int limit) {
    int n = p.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(),[&](int a, int b) { return p[a].arrive < p[b].arrive; });// sort respect to arrive time
    vector<int> serv(n);// original service times
    for (int i = 0; i < n; i++) {
        serv[i] = p[i].service;
        p[i].finish = -1;
    }
    vector<bool> done(n, false);
    vector<char> time(limit, '-');
    int current = -1;
    for (int i = 0; i < limit; i++) {
        if (current == -1) {
            int best = -1;
            for (int k = 0; k < n; k++) {
                int j = order[k];
                if (p[j].arrive > i){
                    break;
                }
                if (done[j]){
                    continue;  
                }
                if (best == -1 || p[j].service < p[best].service){
                    best = j;   
                }
            }
            current = best;
        }
        if (current == -1){
            continue;// idle
        }
        time[i] = p[current].name;
        p[current].service--;
        if (p[current].service == 0) {
            p[current].finish = i + 1;
            done[current] = true;
            current = -1;
        }
    }
    for (int i = 0; i < n; i++) {
        p[i].service = serv[i];// restore the service
    }
    return time;
}

vector<char> srt(vector<process>& p, int limit) {
    int n = p.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(),[&](int a, int b) { return p[a].arrive < p[b].arrive; });//sort respect to arrive time
    vector<int> serv(n);// original service times
    for (int i = 0; i < n; i++) {
        serv[i] = p[i].service;
        p[i].finish = -1;
    }
    vector<bool> done(n, false);
    vector<char> time(limit, '-');
    int current = -1;
    for (int i = 0; i < limit; i++) {
        int best = current;
        for (int k = 0; k < n; k++) {
            int j = order[k];
            if (p[j].arrive > i){
                break;

            }
            if (done[j]){
                continue;
            }
            if (best == -1 || p[j].service < p[best].service){
                best = j;
            }
        }
        current = best;
        if (current == -1){
                continue;// idle
        }
        time[i] = p[current].name;
        p[current].service--;
        if (p[current].service == 0) {
            p[current].finish = i + 1;
            done[current] = true;
            current = -1;
        }
    }
    for (int i = 0; i < n; i++) {
        p[i].service = serv[i]; // restore the service
    }
    return time;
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