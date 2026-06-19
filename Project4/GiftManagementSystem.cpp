#include "GiftManagementSystem.h"
#include <fstream>
#include <algorithm>

/*
 * 查找人员在 applicants 中的索引
 * 返回 -1 表示未找到
 */
int GiftManagementSystem::findPerson(const string& id)
{
    for (int i = 0; i < applicants.size(); i++)
    {
        if (applicants[i].getId() == id)
            return i;
    }
    return -1;
}

/*
 * 添加单个申请人
 */
bool GiftManagementSystem::addApplicant(const string& id, const string& name)
{
    applyCounter++;
    Applicant a(id, name, applyCounter);
    applicants.push_back(a);
    return true;
}

/*
 * 审核人员
 * 返回 -1 未找到, 0 成功
 */
int GiftManagementSystem::approvePerson(const string& id, bool approved)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    applicants[pos].setApproved(approved);
    return 0;
}

/*
 * 设置礼品数量
 */
void GiftManagementSystem::setGiftLimit(int limit)
{
    giftLimit = limit;
}

/*
 * 生成资格名单
 * 按申请顺序从已审核通过的人员中选取前 giftLimit 名
 * 其余进入候补队列
 */
void GiftManagementSystem::generateQualifiedList()
{
    vector<int> approvedList;
    for (int i = 0; i < applicants.size(); i++)
    {
        if (applicants[i].isApproved())
            approvedList.push_back(i);
    }

    // 按申请时间排序（先申请的先获得资格）
    // 【修复】lambda 捕获 this 以访问成员变量 applicants
    sort(approvedList.begin(), approvedList.end(),
        [this](int a, int b) { return applicants[a].getApplyOrder() < applicants[b].getApplyOrder(); });

    // 清空调拨队列
    while (!waitingQueue.empty())
        waitingQueue.pop();

    // 重置所有已审核人员的资格/候补状态
    for (int i = 0; i < approvedList.size(); i++)
    {
        int idx = approvedList[i];
        applicants[idx].setQualified(false);
        applicants[idx].setWaiting(false);
    }

    // 分配资格和候补
    for (int i = 0; i < approvedList.size(); i++)
    {
        int idx = approvedList[i];
        if (i < giftLimit)
            applicants[idx].setQualified(true);
        else
        {
            applicants[idx].setWaiting(true);
            waitingQueue.push(idx);
        }
    }
}

/*
 * 线下领取
 * 返回 -1 未找到, -2 无资格, -3 已领取, 0 成功, 1 成功且邮寄已取消
 */
int GiftManagementSystem::receiveGift(const string& id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!applicants[pos].isQualified()) return -2;
    if (applicants[pos].hasReceived()) return -3;

    applicants[pos].setReceived(true);
    if (applicants[pos].hasMailApplied())
    {
        // 已申请邮寄 → 自动取消邮寄申请
        applicants[pos].setMailApplied(false);
        applicants[pos].setMailPaid(false);
        return 1;
    }
    return 0;
}

/*
 * 申请邮寄
 * 返回 -1 未找到, -2 审核未通过, -3 已线下领取, -4 已申请, 0 成功
 */
int GiftManagementSystem::applyMail(const string& id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!applicants[pos].isApproved())  return -2;
    if (applicants[pos].hasReceived())  return -3;
    if (applicants[pos].hasMailApplied()) return -4;

    applicants[pos].setMailApplied(true);
    return 0;
}

/*
 * 缴纳邮费
 * 返回 -1 未找到, -2 未申请邮寄, 0 成功
 */
int GiftManagementSystem::payMailFee(const string& id)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;
    if (!applicants[pos].hasMailApplied()) return -2;

    applicants[pos].setMailPaid(true);
    return 0;
}

/*
 * 候补递补
 * 返回 -1 没有候补, 其他值表示被递补人员在 applicants 中的索引
 */
int GiftManagementSystem::promoteWaiting()
{
    if (waitingQueue.empty()) return -1;

    int idx = waitingQueue.front();
    waitingQueue.pop();
    applicants[idx].setWaiting(false);
    applicants[idx].setQualified(true);
    return idx;
}

/*
 * 查询个人状态
 * 返回格式化的状态字符串，空串表示未找到
 */
string GiftManagementSystem::getPersonInfo(const string& id)
{
    int pos = findPerson(id);
    if (pos == -1) return "";

    const Applicant& a = applicants[pos];
    string info;
    info += "编号：" + a.getId() + "\n";
    info += "姓名：" + a.getName() + "\n";
    info += "审核：" + string(a.isApproved() ? "通过" : "未通过") + "\n";
    info += "资格：" + string(a.isQualified() ? "有" : "无") + "\n";
    info += "领取：" + string(a.hasReceived() ? "已领取" : "未领取") + "\n";
    info += "邮寄：" + string(a.hasMailApplied() ? "已申请" : "未申请") + "\n";
    info += "缴费：" + string(a.hasMailPaid() ? "已缴费" : "未缴费") + "\n";
    return info;
}

/*
 * 修改人员状态
 * 返回 -1 未找到, 0 成功
 */
int GiftManagementSystem::modifyPersonStatus(const string& id, int field, bool value)
{
    int pos = findPerson(id);
    if (pos == -1) return -1;

    switch (field)
    {
    case 1: applicants[pos].setApproved(value);    break;
    case 2: applicants[pos].setQualified(value);   break;
    case 3: applicants[pos].setReceived(value);    break;
    case 4: applicants[pos].setMailApplied(value); break;
    case 5: applicants[pos].setMailPaid(value);    break;
    }
    return 0;
}

/*
 * 保存到文件（格式与之前一致）
 */
bool GiftManagementSystem::saveToFile()
{
    ofstream out("persons.txt");
    if (!out.is_open()) return false;

    for (auto& a : applicants)
    {
        out << a.getId() << " " << a.getName() << " "
            << a.isApproved() << " " << a.isQualified() << " "
            << a.hasReceived() << " " << a.hasMailApplied() << " "
            << a.hasMailPaid() << " " << a.isMailed() << " "
            << a.isWaiting() << " " << a.getApplyOrder() << "\n";
    }
    out << giftLimit << "\n";
    out << applyCounter << "\n";
    out.close();
    return true;
}

/*
 * 从文件加载
 */
bool GiftManagementSystem::loadFromFile()
{
    ifstream in("persons.txt");
    if (!in.is_open()) return false;

    applicants.clear();
    string id, name;
    bool approved, qualified, received, mailApplied, mailPaid, mailed, waiting;
    int order;
    while (in >> id)
    {
        in >> name >> approved >> qualified >> received
            >> mailApplied >> mailPaid >> mailed >> waiting
            >> order;

        Applicant a(id, name, order);
        a.setApproved(approved);
        a.setQualified(qualified);
        a.setReceived(received);
        a.setMailApplied(mailApplied);
        a.setMailPaid(mailPaid);
        a.setMailed(mailed);
        a.setWaiting(waiting);
        applicants.push_back(a);
    }

    in.clear();
    in >> giftLimit >> applyCounter;
    in.close();

    return true;
}

/*
 * 按申请顺序排序
 */
void GiftManagementSystem::sortByApplyOrder()
{
    sort(applicants.begin(), applicants.end(),
        [](const Applicant& a, const Applicant& b) { return a.getApplyOrder() < b.getApplyOrder(); });
}

