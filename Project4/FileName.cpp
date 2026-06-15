#include <iostream>
#include <vector>
#include <queue>
#include <fstream>      // 修正 fstream
#include <algorithm>
#include <iomanip>       // 修正 iomanip

using namespace std;

struct Person
{
    string id;
    string name;

    bool approved = false;
    bool qualified = false;
    bool received = false;

    bool mailApplied = false;
    bool mailPaid = false;
    bool mailed = false;

    bool waiting = false;

    int applyOrder = 0;
};

vector<Person> persons;
queue<int> waitingQueue;
int giftLimit = 0;
int applyCounter = 0;

// 查找人员
int findPerson(string id)
{
    for (int i = 0; i < persons.size(); i++)
    {
        if (persons[i].id == id)
            return i;
    }
    return -1;
}   // <-- 原来这里缺少了 '}'，现已补上

// 导入申请名单
void importApplicants()
{
    cout << "请输入申请名单" << endl;
    cout << "格式：编号 姓名" << endl;
    cout << "输入END结束" << endl;

    string id, name;
    while (true)
    {
        cin >> id;
        if (id == "END")
            break;
        cin >> name;

        Person p;
        p.id = id;
        p.name = name;
        applyCounter++;
        p.applyOrder = applyCounter;
        persons.push_back(p);
    }
    cout << "导入成功" << endl;
}

// 审核名单
void approveList()
{
    cout << "开始审核" << endl;
    string id;
    while (true)
    {
        cout << "输入编号(0退出)：";
        cin >> id;
        if (id == "0")
            break;

        int pos = findPerson(id);
        if (pos == -1)
        {
            cout << "未找到" << endl;
            continue;
        }

        int choice;
        cout << "1通过 2不通过：";
        cin >> choice;
        if (choice == 1)
        {
            persons[pos].approved = true;
            cout << "审核通过" << endl;
        }
        else
        {
            persons[pos].approved = false;
            cout << "审核未通过" << endl;
        }
    }
}

// 设置礼品数量
void setGiftLimit()
{
    cout << "请输入礼品数量：";
    cin >> giftLimit;
    cout << "设置成功" << endl;
}

// 生成资格名单
void generateQualifiedList()
{
    vector<int> approvedList;
    for (int i = 0; i < persons.size(); i++)
    {
        if (persons[i].approved)
            approvedList.push_back(i);
    }

    sort(approvedList.begin(), approvedList.end(),
        [](int a, int b) { return persons[a].applyOrder < persons[b].applyOrder; });

    while (!waitingQueue.empty())
        waitingQueue.pop();

    for (int i = 0; i < approvedList.size(); i++)
    {
        int idx = approvedList[i];
        persons[idx].qualified = false;
        persons[idx].waiting = false;
    }

    for (int i = 0; i < approvedList.size(); i++)
    {
        int idx = approvedList[i];
        if (i < giftLimit)
            persons[idx].qualified = true;
        else
        {
            persons[idx].waiting = true;
            waitingQueue.push(idx);
        }
    }

    cout << "最终资格名单生成成功" << endl;
}

// 查看资格名单
void showQualifiedList()
{
    cout << endl;
    cout << "=====资格名单=====" << endl;
    for (auto& p : persons)
    {
        if (p.qualified)
            cout << p.id << " " << p.name << endl;
    }
}

// 线下领取
void receiveGift()
{
    string id;
    cout << "输入领取人编号：";
    cin >> id;

    int pos = findPerson(id);
    if (pos == -1)
    {
        cout << "未找到" << endl;
        return;
    }
    if (!persons[pos].qualified)
    {
        cout << "没有领取资格" << endl;
        return;
    }
    if (persons[pos].received)
    {
        cout << "已经领取过" << endl;
        return;
    }

    persons[pos].received = true;
    if (persons[pos].mailApplied)
    {
        persons[pos].mailApplied = false;
        persons[pos].mailPaid = false;
        cout << "邮寄申请已自动取消" << endl;
    }
    cout << "领取成功" << endl;
}

// 申请邮寄
void applyMail()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int pos = findPerson(id);
    if (pos == -1)
    {
        cout << "未找到" << endl;
        return;
    }
    if (!persons[pos].approved)
    {
        cout << "审核未通过" << endl;
        return;
    }
    if (persons[pos].received)
    {
        cout << "已经线下领取" << endl;
        return;
    }
    if (persons[pos].mailApplied)
    {
        cout << "已经申请过邮寄" << endl;
        return;
    }

    persons[pos].mailApplied = true;
    cout << "申请成功" << endl;
}

// 缴纳邮费
void payMailFee()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int pos = findPerson(id);
    if (pos == -1)
    {
        cout << "未找到" << endl;
        return;
    }
    if (!persons[pos].mailApplied)
    {
        cout << "未申请邮寄" << endl;
        return;
    }

    persons[pos].mailPaid = true;
    cout << "缴费成功" << endl;
}

// 候补递补
void promoteWaiting()
{
    if (waitingQueue.empty())
    {
        cout << "没有候补人员" << endl;
        return;
    }

    int idx = waitingQueue.front();
    waitingQueue.pop();
    persons[idx].waiting = false;
    persons[idx].qualified = true;

    cout << "递补成功：" << persons[idx].name << endl;
}

// 查看各种名单
void showAllLists()
{
    cout << endl;
    cout << "======审核通过名单======" << endl;
    for (auto& p : persons)
        if (p.approved) cout << p.id << " " << p.name << endl;

    cout << endl << "======资格名单======" << endl;
    for (auto& p : persons)
        if (p.qualified) cout << p.id << " " << p.name << endl;

    cout << endl << "======候补名单======" << endl;
    for (auto& p : persons)
        if (p.waiting) cout << p.id << " " << p.name << endl;

    cout << endl << "======线下领取名单======" << endl;
    for (auto& p : persons)
        if (p.received) cout << p.id << " " << p.name << endl;

    cout << endl << "======邮寄申请名单======" << endl;
    for (auto& p : persons)
        if (p.mailApplied) cout << p.id << " " << p.name << endl;

    cout << endl << "======已缴费名单======" << endl;
    for (auto& p : persons)
        if (p.mailPaid) cout << p.id << " " << p.name << endl;
}

// 查询个人状态
void queryPerson()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int pos = findPerson(id);
    if (pos == -1)
    {
        cout << "未找到" << endl;
        return;
    }

    Person& p = persons[pos];
    cout << "编号：" << p.id << endl;
    cout << "姓名：" << p.name << endl;
    cout << "审核：" << (p.approved ? "通过" : "未通过") << endl;
    cout << "资格：" << (p.qualified ? "有" : "无") << endl;
    cout << "领取：" << (p.received ? "已领取" : "未领取") << endl;
    cout << "邮寄：" << (p.mailApplied ? "已申请" : "未申请") << endl;
    cout << "缴费：" << (p.mailPaid ? "已缴费" : "未缴费") << endl;
}

// 修改人员状态
void modifyStatus()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int pos = findPerson(id);
    if (pos == -1)
    {
        cout << "未找到" << endl;
        return;
    }

    cout << "1 修改审核" << endl;
    cout << "2 修改资格" << endl;
    cout << "3 修改领取" << endl;
    cout << "4 修改邮寄" << endl;
    cout << "5 修改缴费" << endl;

    int choice;
    cin >> choice;

    int value;
    cout << "输入0或1：";
    cin >> value;
    bool flag = (value == 1);

    switch (choice)
    {
    case 1: persons[pos].approved = flag; break;
    case 2: persons[pos].qualified = flag; break;
    case 3: persons[pos].received = flag; break;
    case 4: persons[pos].mailApplied = flag; break;
    case 5: persons[pos].mailPaid = flag; break;
    }
    cout << "修改成功" << endl;
}

// 保存到文件
void saveToFile()
{
    ofstream out("persons.txt");
    for (auto& p : persons)
    {
        out << p.id << " " << p.name << " "
            << p.approved << " " << p.qualified << " "
            << p.received << " " << p.mailApplied << " "
            << p.mailPaid << " " << p.mailed << " "
            << p.waiting << " " << p.applyOrder << "\n";
    }
    out << giftLimit << "\n";
    out << applyCounter << "\n";
    cout << "保存成功" << endl;
}

// 从文件加载
void loadFromFile()
{
    ifstream in("persons.txt");
    if (!in.is_open())
    {
        cout << "没有历史数据文件" << endl;
        return;
    }

    persons.clear();
    Person p;
    while (in >> p.id)
    {
        in >> p.name >> p.approved >> p.qualified >> p.received
            >> p.mailApplied >> p.mailPaid >> p.mailed >> p.waiting
            >> p.applyOrder;
        persons.push_back(p);
    }

    in.clear();                      // 清除读取失败状态
    in >> giftLimit >> applyCounter; // 读取最后两行
    cout << "加载成功" << endl;
}

// 按申请顺序排序
void sortByApplyOrder()
{
    sort(persons.begin(), persons.end(),
        [](Person& a, Person& b) { return a.applyOrder < b.applyOrder; });
    cout << "排序完成（按申请顺序）" << endl;
}

// 主菜单
void menu()
{
    cout << "\n========== 礼品管理系统 ==========\n";
    cout << "1. 导入申请名单\n";
    cout << "2. 审核名单\n";
    cout << "3. 设置礼品数量\n";
    cout << "4. 生成资格名单\n";
    cout << "5. 查看资格名单\n";
    cout << "6. 线下领取\n";
    cout << "7. 申请邮寄\n";
    cout << "8. 缴纳邮费\n";
    cout << "9. 候补递补\n";
    cout << "10. 查看所有名单\n";
    cout << "11. 查询个人状态\n";
    cout << "12. 修改状态\n";
    cout << "13. 保存数据\n";
    cout << "14. 读取数据\n";
    cout << "15. 按申请顺序排序\n";
    cout << "0. 退出\n";
    cout << "==================================\n";
}

int main()
{
    int choice;
    loadFromFile();

    while (true)
    {
        menu();
        cout << "请输入选择：";
        cin >> choice;

        switch (choice)
        {
        case 1: importApplicants(); break;
        case 2: approveList(); break;
        case 3: setGiftLimit(); break;
        case 4: generateQualifiedList(); break;
        case 5: showQualifiedList(); break;
        case 6: receiveGift(); break;
        case 7: applyMail(); break;
        case 8: payMailFee(); break;
        case 9: promoteWaiting(); break;
        case 10: showAllLists(); break;
        case 11: queryPerson(); break;
        case 12: modifyStatus(); break;
        case 13: saveToFile(); break;
        case 14: loadFromFile(); break;
        case 15: sortByApplyOrder(); break;
        case 0:
            saveToFile();
            cout << "已退出系统" << endl;
            return 0;
        default:
            cout << "无效选择" << endl;
        }
    }
    return 0;
}