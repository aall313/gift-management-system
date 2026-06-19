#ifndef GIFT_MANAGEMENT_SYSTEM_H
#define GIFT_MANAGEMENT_SYSTEM_H

#include <vector>
#include <queue>
#include <string>
#include "Applicant.h"

using namespace std;

/*
 * GiftManagementSystem 类
 * 负责管理所有申请人、审核、资格生成、候补递补、文件读写等系统级操作
 * 不负责具体申请人状态规则（由 Applicant 管理）
 */
class GiftManagementSystem
{
private:
    vector<Applicant> applicants;       // 所有申请人
    queue<int>        waitingQueue;     // 候补队列（存储 applicants 中的索引）
    int               giftLimit = 0;    // 礼品总数上限
    int               applyCounter = 0; // 申请计数器，用于生成申请顺序号

public:
    // ======== 查找 ========
    int findPerson(const string& id);

    // ======== 添加申请人 ========
    bool addApplicant(const string& id, const string& name);

    // ======== 审核 ========
    int approvePerson(const string& id, bool approved);

    // ======== 礼品数量设置 ========
    void setGiftLimit(int limit);

    // ======== 生成资格名单 ========
    void generateQualifiedList();

    // ======== 线下领取 ========
    int receiveGift(const string& id);

    // ======== 申请邮寄 ========
    int applyMail(const string& id);

    // ======== 缴纳邮费 ========
    int payMailFee(const string& id);

    // ======== 候补递补 ========
    int promoteWaiting();

    // ======== 查询状态 ========
    string getPersonInfo(const string& id);

    // ======== 修改状态 ========
    int modifyPersonStatus(const string& id, int field, bool value);

    // ======== 文件操作 ========
    bool saveToFile();
    bool loadFromFile();

    // ======== 排序 ========
    void sortByApplyOrder();

    // ======== 只读访问器（供界面层使用） ========
    const vector<Applicant>& getApplicants() const { return applicants; }
};

#endif
