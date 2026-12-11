// 代码采用非抢占式静态优先级调度
#include <iostream>
#include <vector>
using namespace std;
struct Process {
    int id;
    int state;
    int needTime;
    int priority;
    int waitTime;
};
int main() {
    vector<Process> p;
    Process temp;
    // 仅留下就绪态进程
    while (cin >> temp.id >> temp.state >> temp.needTime >> temp.priority) {
        if (temp.state == 1) {
            temp.waitTime = 0;
            p.push_back(temp);
        }
    }
    // 按优先数从小到大排序
    // 优先数相同时，则按原来的输入的顺序
    for (int i = 0; i < p.size() - 1; i++) {
        for (int j = 0; j < p.size() - 1 - i; j++) {
            if (p[j].priority > p[j + 1].priority) {
                swap(p[j], p[j + 1]);
            }
        }
    }
    int currentTime = 0;
    int totalWait = 0;
    // 按优先级依次执行
    cout << "\n优先数调度执行序列:" << endl;
    for (int i = 0; i < p.size(); i++) {
        p[i].waitTime = currentTime;
        cout << "P" << p[i].id << " ";
        totalWait += p[i].waitTime;
        currentTime += p[i].needTime;
    }
    // 输出等待时间
    cout << "\n各进程等待时间:" << endl;
    for (int i = 0; i < p.size(); i++) {
        cout << "P" << p[i].id << ":"<< p[i].waitTime << endl;
    }
    if (p.size() > 0) {
        cout << "平均等待时间："<< (double)totalWait / p.size() << endl;
    }
    return 0;
}
