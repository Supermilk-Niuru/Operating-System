#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct Process {
    int id;
    int state;//进程状态
    int needTime;
    int priority;
    int remainTime;// 剩余运行时间
    int finishTime;// 完成时间
};
int main() {
    vector<Process> p;
    Process temp;
    //时间片变量
    int q; 
    cout << "请输入时间片大小：";
    cin >> q;
    // 输入进程，就绪态进程参与调度
    while (cin >> temp.id >> temp.state>> temp.needTime >> temp.priority) {
        if (temp.state == 1) {
            temp.remainTime = temp.needTime;
            temp.finishTime = 0;
            p.push_back(temp);
        }
    }
    queue<int> ready;
    // 所有就绪进程依次进入队列
    for (int i = 0; i < p.size(); i++) {
        ready.push(i);
    }
    int currentTime = 0;
    cout << "\nRR进程执行序列:" << endl;
    while (!ready.empty()) {
        int i = ready.front();
        ready.pop();
        // 当前进程运行一个时间片
        int runTime = min(q, p[i].remainTime);
        cout << "P" << p[i].id << " ";
        currentTime += runTime;
        p[i].remainTime -= runTime;
        // 重新进入队尾
        if (p[i].remainTime > 0) {
            ready.push(i);
        }
        else {
            p[i].finishTime = currentTime;
        }
    }
    int totalWait = 0;
    cout << "\n各进程等待时间:" << endl;
    for (int i = 0; i < p.size(); i++) {
        int waitTime = p[i].finishTime - p[i].needTime;
        cout << "P" << p[i].id << ":"<< waitTime << endl;
        totalWait += waitTime;
    }
    cout << "平均等待时间:"<< (double)totalWait / p.size() << endl;
    return 0;
}
