#include <iostream>
#include <vector>
using namespace std;
struct Process {
    int id;         // 进程ID
    int state;      // 进程状态
    int needTime;   // 所需时间
    int priority;   // 优先数
    int waitTime;   // 等待时间
};
int main() {
    vector<Process> p;
    Process temp;
    // 输入进程信息
    while (cin >> temp.id >> temp.state>> temp.needTime >> temp.priority) {
        if (temp.state == 1) {
            temp.waitTime = 0;
            p.push_back(temp);
        }
    }
    int currentTime = 0;
    int totalWait = 0;
    // 按照输入顺序执行
    cout << "\nFIFO进程执行序列:" << endl;
    for (int i = 0; i < p.size(); i++) {
        p[i].waitTime = currentTime;
        cout << "P" << p[i].id << " ";
        totalWait += p[i].waitTime;
        currentTime += p[i].needTime;
    }
    // 输出等待时间
    cout << "\n各进程等待时间:" << endl;
    for (int i = 0; i < p.size(); i++) {
        cout << "P" << p[i].id << ": "
             << p[i].waitTime << endl;
    }
    if (p.size() > 0) {
        cout << "平均等待时间:"
             << (double)totalWait / p.size() << endl;
    }
    return 0;
}
