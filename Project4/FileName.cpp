#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <algorithm>
#include <iomanip>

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

// ==================== 业务层 ====================

// 查找人员
int findPerson(string id)
{
    for (int i = 0; i < persons.size(); i++)
    {
        if (persons[i].id == id)
            return i;
    }
    return -1;
}

// 添加单个申请人
bool addApplicant(string id, string name)
{
    Person p;
    p.id = id;
    p.name = name;
    applyCounter++;
    p.applyOrder = applyCounter;
    persons.push_back(p);
    return true;
}

// 审核人员：返回 -1 未找到, 0 成功
int approvePerson(string id, bool approved)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    persons[pos].approved = approved;
    return 0;
}

// 设置礼品数量
void setGiftLimitFunc(int limit)
{
    giftLimit = limit;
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
}

// 线下领取：返回 -1 未找到, -2 无资格, -3 已领取, 0 成功, 1 成功且邮寄已取消
int receiveGift(string id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!persons[pos].qualified) return -2;
    if (persons[pos].received) return -3;

    persons[pos].received = true;
    if (persons[pos].mailApplied)
    {
        persons[pos].mailApplied = false;
        persons[pos].mailPaid = false;
        return 1;
    }
    return 0;
}

// 申请邮寄：返回 -1 未找到, -2 审核未通过, -3 已线下领取, -4 已申请, 0 成功
int applyMail(string id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!persons[pos].approved) return -2;
    if (persons[pos].received) return -3;
    if (persons[pos].mailApplied) return -4;

    persons[pos].mailApplied = true;
    return 0;
}

// 缴纳邮费：返回 -1 未找到, -2 未申请邮寄, 0 成功
int payMailFee(string id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!persons[pos].mailApplied) return -2;

    persons[pos].mailPaid = true;
    return 0;
}

// 候补递补：返回 -1 没有候补, 其他值表示被递补人员的索引
int promoteWaiting()
{
    if (waitingQueue.empty()) return -1;

    int idx = waitingQueue.front();
    waitingQueue.pop();
    persons[idx].waiting = false;
    persons[idx].qualified = true;
    return idx;
}

// 查询个人状态：返回信息字符串，空串表示未找到
string getPersonInfo(string id)
{
    int pos = findPerson(id);
    if (pos == -1) return "";

    Person& p = persons[pos];
    string info;
    info += "编号：" + p.id + "\n";
    info += "姓名：" + p.name + "\n";
    info += "审核：" + string(p.approved ? "通过" : "未通过") + "\n";
    info += "资格：" + string(p.qualified ? "有" : "无") + "\n";
    info += "领取：" + string(p.received ? "已领取" : "未领取") + "\n";
    info += "邮寄：" + string(p.mailApplied ? "已申请" : "未申请") + "\n";
    info += "缴费：" + string(p.mailPaid ? "已缴费" : "未缴费") + "\n";
    return info;
}

// 修改人员状态：返回 -1 未找到, 0 成功
int modifyPersonStatus(string id, int field, bool value)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;

    switch (field)
    {
    case 1: persons[pos].approved = value; break;
    case 2: persons[pos].qualified = value; break;
    case 3: persons[pos].received = value; break;
    case 4: persons[pos].mailApplied = value; break;
    case 5: persons[pos].mailPaid = value; break;
    }
    return 0;
}

// 保存到文件
bool saveToFile()
{
    ofstream out("persons.txt");
    if (!out.is_open()) return false;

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
    out.close();
    return true;
}

// 从文件加载
bool loadFromFile()
{
    ifstream in("persons.txt");
    if (!in.is_open()) return false;

    persons.clear();
    Person p;
    while (in >> p.id)
    {
        in >> p.name >> p.approved >> p.qualified >> p.received
            >> p.mailApplied >> p.mailPaid >> p.mailed >> p.waiting
            >> p.applyOrder;
        persons.push_back(p);
    }

    in.clear();
    in >> giftLimit >> applyCounter;
    in.close();
    return true;
}

// 按申请顺序排序
void sortByApplyOrder()
{
    sort(persons.begin(), persons.end(),
        [](Person& a, Person& b) { return a.applyOrder < b.applyOrder; });
}

// ==================== 界面层 ====================

// 导入申请名单
void menuImportApplicants()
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
        addApplicant(id, name);
    }
    cout << "导入成功" << endl;
}

// 审核名单
void menuApproveList()
{
    cout << "开始审核" << endl;
    string id;
    while (true)
    {
        cout << "输入编号(0退出)：";
        cin >> id;
        if (id == "0")
            break;

        int choice;
        cout << "1通过 2不通过：";
        cin >> choice;

        int ret = approvePerson(id, choice == 1);
        if (ret == -1)
            cout << "未找到" << endl;
        else if (choice == 1)
            cout << "审核通过" << endl;
        else
            cout << "审核未通过" << endl;
    }
}

// 设置礼品数量
void menuSetGiftLimit()
{
    int n;
    cout << "请输入礼品数量：";
    cin >> n;
    setGiftLimitFunc(n);
    cout << "设置成功" << endl;
}

// 生成资格名单
void menuGenerateQualifiedList()
{
    generateQualifiedList();
    cout << "最终资格名单生成成功" << endl;
}

// 查看资格名单
void menuShowQualifiedList()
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
void menuReceiveGift()
{
    string id;
    cout << "输入领取人编号：";
    cin >> id;

    int ret = receiveGift(id);
    switch (ret)
    {
    case -1: cout << "未找到" << endl; break;
    case -2: cout << "没有领取资格" << endl; break;
    case -3: cout << "已经领取过" << endl; break;
    case 1:  cout << "邮寄申请已自动取消" << endl; cout << "领取成功" << endl; break;
    case 0:  cout << "领取成功" << endl; break;
    }
}

// 申请邮寄
void menuApplyMail()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int ret = applyMail(id);
    switch (ret)
    {
    case -1: cout << "未找到" << endl; break;
    case -2: cout << "审核未通过" << endl; break;
    case -3: cout << "已经线下领取" << endl; break;
    case -4: cout << "已经申请过邮寄" << endl; break;
    case 0:  cout << "申请成功" << endl; break;
    }
}

// 缴纳邮费
void menuPayMailFee()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int ret = payMailFee(id);
    switch (ret)
    {
    case -1: cout << "未找到" << endl; break;
    case -2: cout << "未申请邮寄" << endl; break;
    case 0:  cout << "缴费成功" << endl; break;
    }
}

// 候补递补
void menuPromoteWaiting()
{
    int ret = promoteWaiting();
    if (ret == -1)
        cout << "没有候补人员" << endl;
    else
        cout << "递补成功：" << persons[ret].name << endl;
}

// 查看各种名单
void menuShowAllLists()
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
void menuQueryPerson()
{
    string id;
    cout << "输入编号：";
    cin >> id;

    string info = getPersonInfo(id);
    if (info == "")
        cout << "未找到" << endl;
    else
        cout << info;
}

// 修改人员状态
void menuModifyStatus()
{
    string id;
    cout << "输入编号：";
    cin >> id;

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

    int ret = modifyPersonStatus(id, choice, value == 1);
    if (ret == -1)
        cout << "未找到" << endl;
    else
        cout << "修改成功" << endl;
}

// 保存到文件
void menuSaveToFile()
{
    if (saveToFile())
        cout << "保存成功" << endl;
    else
        cout << "保存失败" << endl;
}

// 从文件加载
void menuLoadFromFile()
{
    if (loadFromFile())
        cout << "加载成功" << endl;
    else
        cout << "没有历史数据文件" << endl;
}

// 按申请顺序排序
void menuSortByApplyOrder()
{
    sortByApplyOrder();
    cout << "排序完成（按申请顺序）" << endl;
}

// 主菜单
void showMenu()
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
    menuLoadFromFile();

    int choice;
    while (true)
    {
        showMenu();
        cout << "请输入选择：";
        cin >> choice;

        switch (choice)
        {
        case 1: menuImportApplicants(); break;
        case 2: menuApproveList(); break;
        case 3: menuSetGiftLimit(); break;
        case 4: menuGenerateQualifiedList(); break;
        case 5: menuShowQualifiedList(); break;
        case 6: menuReceiveGift(); break;
        case 7: menuApplyMail(); break;
        case 8: menuPayMailFee(); break;
        case 9: menuPromoteWaiting(); break;
        case 10: menuShowAllLists(); break;
        case 11: menuQueryPerson(); break;
        case 12: menuModifyStatus(); break;
        case 13: menuSaveToFile(); break;
        case 14: menuLoadFromFile(); break;
        case 15: menuSortByApplyOrder(); break;
        case 0:
            menuSaveToFile();
            cout << "已退出系统" << endl;
            return 0;
        default:
            cout << "无效选择" << endl;
        }
    }
    return 0;
}
