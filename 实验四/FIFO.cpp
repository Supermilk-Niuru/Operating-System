#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    vector<int> memory;   // 存放内存中的页面，最前面是最早进入的，数据结构：队列
    vector<int> out;      // 记录被淘汰的页面
    int page, fault = 0;
    cout << "请输入页面请求序列\n";
    while (cin >> page) {
        // 判断页面是否已经在内存中
        cout<<"访问的页面："<<page<<" ";
        if (find(memory.begin(), memory.end(), page) != memory.end()){
            cout<<"不发生缺页";
            cout<<endl;
            continue;
        }
        fault++;  // 发生缺页
        if (memory.size() < 3) {
            memory.push_back(page);
            cout<<"缺页"<<" "<<"页面"<<page<<"进入";
        } else {
            // 内存满则淘汰最早进入的页面
            cout<<"缺页"<<" ";
            out.push_back(memory.front()); // out记录被淘汰的页面
            cout<<"淘汰页面"<<memory.front();
            memory.erase(memory.begin()); // 清除队首
            // 新页面放到队尾
            memory.push_back(page);
            cout<<" "<<"页面"<<page<<"进入";
        }
        cout<<endl;
    }
    cout << "淘汰页面：";
    for (int p : out){
        cout << p << " ";
    }
    cout << endl;
    cout << "缺页总次数：" << fault << endl;
    cout << "缺页中断率：" << fault << "/12 = "<< fault * 100.0 / 12 << "%" << endl;
    return 0;
}
