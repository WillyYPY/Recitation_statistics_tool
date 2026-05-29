#include <iostream>
#include <fstream>
#include <windows.h>  // 用于键盘监听和控制台操作
#include <conio.h>    // 用于_getch()获取按键

using namespace std;

const int MAX_STUDENT = 50;

// 学生结构体：存储姓名 + 背诵状态
struct Student {
    string name;    // 学生姓名
    bool isRecited; // 背诵状态：true=已背会，false=未背会
};

int main() {
    system("chcp 65001");  // 让控制台支持UTF-8中文
    // 1. 定义数组存储学生信息（核心要求：数组存储）
    Student students[MAX_STUDENT];
    int studentCount = 0; // 实际学生人数

    // 2. 从文件读取班级名单（文件名为：list.txt）
    //！注意此处输入输出文件都应该为英文文件名，英文路径，否则会出先乱码（utf-8不支持）！
    ifstream file("list.txt");
    if (!file.is_open()) {
        cout << "错误：未找到 list.txt 文件！请将文件放在程序同目录下" << endl;
        system("pause");
        return 1;
    }

    // 读取所有学生姓名，初始化状态为未背诵
    while (getline(file, students[studentCount].name) && studentCount < MAX_STUDENT) {
        students[studentCount].isRecited = false;
        studentCount++;
    }
    file.close();

    if (studentCount == 0) {
        cout << "错误：名单文件为空！" << endl;
        system("pause");
        return 1;
    }

    // 3. 操作变量
    int selectedIndex = 0; // 当前选中的学生下标

    // 4. 主循环：键盘操作 + 实时显示
    while (true) {
        system("cls"); // 清屏，刷新界面
        cout << "====== 课文背诵统计系统 ======" << endl;
        cout <<"本软件由Willy_Yao制作" << endl;
        cout << "操作：↑/↓ 选择学生 | 空格 切换背诵状态 | ESC 退出程序" << endl;
        cout << "----------------------------------------" << endl;

        // 遍历数组，打印所有学生和状态
        for (int i = 0; i < studentCount; i++) {
            // 标记当前选中的学生
            if (i == selectedIndex) {
                cout << "→ "; // 选中标记
            } else {
                cout << "   ";
            }

            // 打印姓名 + 背诵状态
            cout << students[i].name << "\t";
            if (students[i].isRecited) {
                cout << "[对欧已背会]" << endl;
            } else {
                cout << "[不对欧未背会]" << endl;
            }
        }

        cout << "----------------------------------------" << endl;
        cout << "总人数：" << studentCount << "\t已背会：";
        
        // 统计已背会人数
        int recitedNum = 0;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].isRecited) recitedNum++;
        }
        cout << recitedNum << "\t未背会：" << studentCount - recitedNum << endl;

        // 5. 监听键盘按键
        int key = _getch();
        if (key == 224) { // 方向键前缀
            key = _getch();
            if (key == 72 && selectedIndex > 0) {        // 上箭头
                selectedIndex--;
            }
            if (key == 80 && selectedIndex < studentCount - 1) { // 下箭头
                selectedIndex++;
            }
        } else if (key == 32) { // 空格键：切换背诵状态
            students[selectedIndex].isRecited = !students[selectedIndex].isRecited;
        } else if (key == 27) { // ESC键：退出程序
            break;
        }
    }

    cout << "拜拜欧！\n" << endl;
    system("pause");
    return 0;
}