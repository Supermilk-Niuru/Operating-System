#include <iostream>
using namespace std;
struct Job {
    int id;       // 作业号
    int arrive;   // 进入系统时间
    int run;      // 执行时间
};
// 时间转化成分钟
int toMinutes(int t) {
    return t / 100 * 60 + t % 100;
}
// 分钟转化成时间
int toTime(int t) {
    return t / 60 * 100 + t % 60;
}
int main() {
    Job jobs[100];
    int n = 0;
    cout << "请输入作业信息" << endl;
    while (cin >> jobs[n].id >> jobs[n].arrive >> jobs[n].run) {
        jobs[n].arrive = toMinutes(jobs[n].arrive);
        n++;
    }
    // 按到达时间从小到大排序
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (jobs[j].arrive > jobs[j + 1].arrive) {
                Job temp = jobs[j];
                jobs[j] = jobs[j + 1];
                jobs[j + 1] = temp;
            }
        }
    }
    // FIFO 调度
    int currentTime = 0;
    cout << endl;
    for (int i = 0; i < n; i++) {
        int startTime = max(jobs[i].arrive, currentTime);
        cout << jobs[i].id << "\t" << toTime(startTime) << endl;
        currentTime = startTime + jobs[i].run;
    }
    return 0;
}
