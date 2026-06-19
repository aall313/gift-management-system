#include <iostream>
#include "GiftManagementSystem.h"

using namespace std;

// ============================================================================
// 界面层：菜单函数
// 负责用户输入/输出，调用 GiftManagementSystem 执行业务逻辑
// ============================================================================

// 导入申请名单
void menuImportApplicants(GiftManagementSystem& gms)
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
        gms.addApplicant(id, name);
    }
    cout << "导入成功" << endl;
}

// 审核名单
void menuApproveList(GiftManagementSystem& gms)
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

        int ret = gms.approvePerson(id, choice == 1);
        if (ret == -1)
            cout << "未找到" << endl;
        else if (choice == 1)
            cout << "审核通过" << endl;
        else
            cout << "审核未通过" << endl;
    }
}

// 设置礼品数量
void menuSetGiftLimit(GiftManagementSystem& gms)
{
    int n;
    cout << "请输入礼品数量：";
    cin >> n;
    gms.setGiftLimit(n);
    cout << "设置成功" << endl;
}

// 生成资格名单
void menuGenerateQualifiedList(GiftManagementSystem& gms)
{
    gms.generateQualifiedList();
    cout << "最终资格名单生成成功" << endl;
}

// 查看资格名单
void menuShowQualifiedList(GiftManagementSystem& gms)
{
    cout << endl;
    cout << "=====资格名单=====" << endl;
    const auto& applicants = gms.getApplicants();
    for (auto& a : applicants)
    {
        if (a.isQualified())
            cout << a.getId() << " " << a.getName() << endl;
    }
}

// 线下领取
void menuReceiveGift(GiftManagementSystem& gms)
{
    string id;
    cout << "输入领取人编号：";
    cin >> id;

    int ret = gms.receiveGift(id);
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
void menuApplyMail(GiftManagementSystem& gms)
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int ret = gms.applyMail(id);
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
void menuPayMailFee(GiftManagementSystem& gms)
{
    string id;
    cout << "输入编号：";
    cin >> id;

    int ret = gms.payMailFee(id);
    switch (ret)
    {
    case -1: cout << "未找到" << endl; break;
    case -2: cout << "未申请邮寄" << endl; break;
    case 0:  cout << "缴费成功" << endl; break;
    }
}

// 候补递补
void menuPromoteWaiting(GiftManagementSystem& gms)
{
    int ret = gms.promoteWaiting();
    if (ret == -1)
        cout << "没有候补人员" << endl;
    else
    {
        const auto& applicants = gms.getApplicants();
        cout << "递补成功：" << applicants[ret].getName() << endl;
    }
}

// 查看各种名单
void menuShowAllLists(GiftManagementSystem& gms)
{
    const auto& applicants = gms.getApplicants();

    cout << endl;
    cout << "======审核通过名单======" << endl;
    for (auto& a : applicants)
        if (a.isApproved()) cout << a.getId() << " " << a.getName() << endl;

    cout << endl << "======资格名单======" << endl;
    for (auto& a : applicants)
        if (a.isQualified()) cout << a.getId() << " " << a.getName() << endl;

    cout << endl << "======候补名单======" << endl;
    for (auto& a : applicants)
        if (a.isWaiting()) cout << a.getId() << " " << a.getName() << endl;

    cout << endl << "======线下领取名单======" << endl;
    for (auto& a : applicants)
        if (a.hasReceived()) cout << a.getId() << " " << a.getName() << endl;

    cout << endl << "======邮寄申请名单======" << endl;
    for (auto& a : applicants)
        if (a.hasMailApplied()) cout << a.getId() << " " << a.getName() << endl;

    cout << endl << "======已缴费名单======" << endl;
    for (auto& a : applicants)
        if (a.hasMailPaid()) cout << a.getId() << " " << a.getName() << endl;
}

// 查询个人状态
void menuQueryPerson(GiftManagementSystem& gms)
{
    string id;
    cout << "输入编号：";
    cin >> id;

    string info = gms.getPersonInfo(id);
    if (info == "")
        cout << "未找到" << endl;
    else
        cout << info;
}

// 修改人员状态
void menuModifyStatus(GiftManagementSystem& gms)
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

    int ret = gms.modifyPersonStatus(id, choice, value == 1);
    if (ret == -1)
        cout << "未找到" << endl;
    else
        cout << "修改成功" << endl;
}

// 保存到文件
void menuSaveToFile(GiftManagementSystem& gms)
{
    if (gms.saveToFile())
        cout << "保存成功" << endl;
    else
        cout << "保存失败" << endl;
}

// 从文件加载
void menuLoadFromFile(GiftManagementSystem& gms)
{
    if (gms.loadFromFile())
        cout << "加载成功" << endl;
    else
        cout << "没有历史数据文件" << endl;
}

// 按申请顺序排序
void menuSortByApplyOrder(GiftManagementSystem& gms)
{
    gms.sortByApplyOrder();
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
    GiftManagementSystem gms;
    menuLoadFromFile(gms);

    int choice;
    while (true)
    {
        showMenu();
        cout << "请输入选择：";
        cin >> choice;

        switch (choice)
        {
        case 1: menuImportApplicants(gms); break;
        case 2: menuApproveList(gms); break;
        case 3: menuSetGiftLimit(gms); break;
        case 4: menuGenerateQualifiedList(gms); break;
        case 5: menuShowQualifiedList(gms); break;
        case 6: menuReceiveGift(gms); break;
        case 7: menuApplyMail(gms); break;
        case 8: menuPayMailFee(gms); break;
        case 9: menuPromoteWaiting(gms); break;
        case 10: menuShowAllLists(gms); break;
        case 11: menuQueryPerson(gms); break;
        case 12: menuModifyStatus(gms); break;
        case 13: menuSaveToFile(gms); break;
        case 14: menuLoadFromFile(gms); break;
        case 15: menuSortByApplyOrder(gms); break;
        case 0:
            menuSaveToFile(gms);
            cout << "已退出系统" << endl;
            return 0;
        default:
            cout << "无效选择" << endl;
        }
    }
    return 0;
}
