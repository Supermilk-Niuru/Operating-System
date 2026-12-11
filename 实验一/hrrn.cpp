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
    bool done[100] = {false};
    int n = 0;
    cout << "请输入作业信息：" << endl;
    while (cin >> jobs[n].id >> jobs[n].arrive >> jobs[n].run) {
        jobs[n].arrive = toMinutes(jobs[n].arrive);
        n++;
    }
    int currentTime = jobs[0].arrive;
    // 依次调度所有作业
    for (int k = 0; k < n; k++) {
        int best = -1; //判断是否到达
        double maxRatio = -1;
        // 找出已经到达且未执行的作业中，响应比最高的作业
        for (int i = 0; i < n; i++) {
            if (!done[i] && jobs[i].arrive <= currentTime) {
                int waitTime = currentTime - jobs[i].arrive;
                double ratio = (double)(waitTime + jobs[i].run)/ jobs[i].run;
                if (ratio > maxRatio) {
                    maxRatio = ratio;
                    best = i;
                }
            }
        }
        // 如果没有作业到达，就等待下一个作业
        if (best == -1) {
            for (int i = 0; i < n; i++) {
                if (!done[i]) {
                    currentTime = jobs[i].arrive;
                    break;
                }
            }
            k--;
            continue;
        }
        // 输出作业号和进入内存时间
        cout << jobs[best].id << "\t"<< toTime(currentTime) << endl;
        // 标记作业已经完成
        done[best] = true;
        // 更新当前时间
        currentTime += jobs[best].run;
    }
    return 0;
}
