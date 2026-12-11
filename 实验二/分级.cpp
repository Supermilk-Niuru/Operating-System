#include <iostream>
#include <vector>
#include <queue>
using namespace std;
struct Process {
    int id;
    int state;
    int needTime;
    int priority;
    int remainingTime;
    int finishTime;
};
int main() {
    queue<Process> q[4];  // 4个优先级队列
    vector<Process> result;
    Process temp;
    int timeSlice[4] = {2, 4, 8, 16};
    int currentTime = 0;
    // 所有就绪进程先进入最高级队列
    while (cin >> temp.id >> temp.state
               >> temp.needTime >> temp.priority) {
        if (temp.state == 1 && temp.needTime > 0) {
            temp.remainingTime = temp.needTime;
            temp.finishTime = 0;
            q[0].push(temp);
        }
    }
    // 依次调度各级队列
    while (!q[0].empty() || !q[1].empty()|| !q[2].empty() || !q[3].empty()) {
        int level = 0;
        // 找到最高级别的非空队列
        while (level < 4 && q[level].empty()) {
            level++;
        }
        Process p = q[level].front();
        q[level].pop();
        // 本次实际执行时间
        int runTime = min(p.remainingTime, timeSlice[level]);
        cout << "P" << p.id << "(" << level<< runTime << ")";
        currentTime += runTime;
        p.remainingTime -= runTime;
        if (p.remainingTime == 0) {
            p.finishTime = currentTime;
            result.push_back(p);
        }
        else if (level < 3) {
            // 时间片用完仍未完成，降到下一级
            q[level + 1].push(p);
        }
        else {
            // 最后一级不再降级，重新进入本级队尾
            q[level].push(p);
        }
    }
    // 输出等待时间
    int totalWait = 0;
    cout << "\n\n各进程等待时间:" << endl;
    for (int i = 0; i < result.size(); i++) {
        int waitTime = result[i].finishTime - result[i].needTime;
        cout << "P" << result[i].id << ":"
             << waitTime << endl;
        totalWait += waitTime;
    }
    // 输出平均等待时间
    if (!result.empty()) {
        cout << "平均等待时间:"
             << (double)totalWait / result.size() << endl;
    }
    return 0;
}
