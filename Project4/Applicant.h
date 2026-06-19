#ifndef APPLICANT_H
#define APPLICANT_H

#include <string>

using namespace std;

/*
 * Applicant 类 - 封装单个申请人的所有数据与状态规则
 * 所有成员变量为 private，通过 getter/setter 访问
 * 提供状态查询方法，由 Applicant 负责自身状态管理
 */
class Applicant
{
private:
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

public:
    Applicant() = default;
    Applicant(const string& id, const string& name, int applyOrder);

    // ======== Getters ========
    const string& getId()        const { return id; }
    const string& getName()      const { return name; }
    bool isApproved()            const { return approved; }
    bool isQualified()           const { return qualified; }
    bool hasReceived()           const { return received; }
    bool hasMailApplied()        const { return mailApplied; }
    bool hasMailPaid()           const { return mailPaid; }
    bool isMailed()              const { return mailed; }
    bool isWaiting()             const { return waiting; }
    int  getApplyOrder()         const { return applyOrder; }

    // ======== Setters ========
    void setId(const string& val)        { id = val; }
    void setName(const string& val)      { name = val; }
    void setApproved(bool val)           { approved = val; }
    void setQualified(bool val)          { qualified = val; }
    void setReceived(bool val)           { received = val; }
    void setMailApplied(bool val)        { mailApplied = val; }
    void setMailPaid(bool val)           { mailPaid = val; }
    void setMailed(bool val)             { mailed = val; }
    void setWaiting(bool val)            { waiting = val; }
    void setApplyOrder(int val)          { applyOrder = val; }

    // ======== 状态查询 ========
    // 由 Applicant 根据自身状态判断是否允许某项操作
    bool canApplyMail()     const;
    bool canReceiveGift()   const;
    bool canPayMailFee()    const;
};

#endif
