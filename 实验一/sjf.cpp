#include <iostream>
using namespace std;
struct Job {
    int id;       // 作业号
    int arrive;   // 进入系统时间
    int run;      // 执行时间
};
int toMinutes(int t) {
    return t / 100 * 60 + t % 100;
}
int toTime(int t) {
    return t / 60 * 100 + t % 60;
}
int main() {
    Job jobs[100];
    bool finished[100] = {false}; //用来判断作业是否完成
    int n = 0;
    cout << "请输入作业信息：" << endl;
    while (cin >> jobs[n].id >> jobs[n].arrive >> jobs[n].run) {
        jobs[n].arrive = toMinutes(jobs[n].arrive);
        n++;
    }
    // 按到达时间排序
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (jobs[j].arrive > jobs[j + 1].arrive) {
                Job temp = jobs[j];
                jobs[j] = jobs[j + 1];
                jobs[j + 1] = temp;
            }
        }
    }
    // SJF算法
    int currentTime = 0;
    // 依次调度所有作业
    for (int i = 0; i < n; i++) {
        int k = -1; //用来判断作业是否到达
        // 找已经到达且未执行的最短作业
        for (int j = 0; j < n; j++) {
            if (!finished[j] && jobs[j].arrive <= currentTime) {
                if (k == -1 || jobs[j].run < jobs[k].run) {
                    k = j;
                }
            }
        }
        // 如果没有作业到达，时间到下一个作业的到达时间
        if (k == -1) {
            for (int j = 0; j < n; j++) {
                if (!finished[j]) {
                    currentTime = jobs[j].arrive;
                    break;
                }
            }
            i--;
            continue;
        }
        // 输出作业号和进入内存时间
        cout << jobs[k].id << "\t"<< toTime(currentTime) << endl;
        // 更新作业状态和当前时间
        currentTime += jobs[k].run;
        finished[k] = true;
    }
    return 0;
}
