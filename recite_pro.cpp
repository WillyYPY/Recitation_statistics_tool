#include <iostream>
#include <fstream>
#include <windows.h>
#include <conio.h>
#include <string>
#include <sstream>

using namespace std;

const int MAX_STUDENT = 100;

// 学生结构体：学号 + 姓名 + 背诵状态
struct Student {
    string id;    // 学号
    string name;  // 姓名
    bool isRecited; // 状态
};

int main() {
    system("chcp 65001");
    system("cls");

    Student students[MAX_STUDENT];
    int studentCount = 0;

    // 读取名单（每行格式：学号 姓名）
    ifstream file("list.txt");
    if (!file.is_open()) {
        cout << "错误：未找到 list.txt 文件！" << endl;
        system("pause");
        return 1;
    }

    // 自动拆分 学号 + 姓名
    string line;
    while (getline(file, line) && studentCount < MAX_STUDENT) {
        istringstream ss(line);
        ss >> students[studentCount].id >> students[studentCount].name;
        students[studentCount].isRecited = false;
        studentCount++;
    }
    file.close();

    if (studentCount == 0) {
        cout << "名单为空！" << endl;
        system("pause");
        return 1;
    }

    int selectedIndex = 0;

    // 主循环
    while (true) {
        system("cls");
        cout << "====== 课文背诵统计系统 ======" << endl;
        cout <<"Willy_Yao制作\n"<< endl;
        cout << "↑/↓选择 | 空格切换 | S键查找学号 | ESC退出" << endl;
        cout << "----------------------------------------" << endl;

        // 显示学生列表
        for (int i = 0; i < studentCount; i++) {
            if (i == selectedIndex) cout << "→ ";
            else cout << "   ";

            cout << "[" << students[i].id << "] " << students[i].name << "\t";
            if (students[i].isRecited)
                cout << "[对欧！已背会]" << endl;
            else
                cout << "[不对欧！未背会]" << endl;
        }

        // 统计人数
        int recitedNum = 0;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].isRecited) recitedNum++;
        }

        cout << "----------------------------------------" << endl;
        cout << "总人数：" << studentCount
             << "  已背会：" << recitedNum
             << "  未背会：" << studentCount - recitedNum << endl;

        // 按键监听
        int key = _getch();

        // ======================
        // 新增：按 S 查找学号
        // ======================
        if (key == 's' || key == 'S') {
            cout << "\n请输入要查找的学号：";
            string searchId;
            cin >> searchId;

            // 遍历数组查找
            bool found = false;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].id == searchId) {
                    selectedIndex = i;
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "未找到该学号学生！" << endl;
                system("pause");
            }
            continue;
        }

        // 方向键
        if (key == 224) {
            key = _getch();
            if (key == 72 && selectedIndex > 0) selectedIndex--;
            if (key == 80 && selectedIndex < studentCount - 1) selectedIndex++;
        }
        //整活
        if (key==224){
            key ==_getch();
            if (key == 75)
            {
                cout<<"拿湿布把黑板擦一下"<<endl;
            }
            if (key == 77)
            {
                cout<<"cocosinsin"<<endl;
            } 
        }
        // 空格切换状态
        else if (key == 32) {
            students[selectedIndex].isRecited = !students[selectedIndex].isRecited;
        }
        // ESC退出
        else if (key == 27) {
            break;
        }
    }

    cout << "\n程序已退出！" << endl;
    system("pause");
    return 0;
}