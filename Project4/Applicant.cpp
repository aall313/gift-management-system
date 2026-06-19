#include "Applicant.h"

/*
 * 构造函数
 * 初始化编号、姓名和申请顺序号
 */
Applicant::Applicant(const string& id, const string& name, int applyOrder)
    : id(id), name(name), applyOrder(applyOrder) {}

/*
 * 判断是否允许申请邮寄
 * 条件：审核通过 且 未线下领取 且 未申请过邮寄
 */
bool Applicant::canApplyMail() const
{
    return approved && !received && !mailApplied;
}

/*
 * 判断是否允许线下领取
 * 条件：具有资格 且 未领取
 */
bool Applicant::canReceiveGift() const
{
    return qualified && !received;
}

/*
 * 判断是否允许缴纳邮费
 * 条件：已申请邮寄 且 未缴费
 */
bool Applicant::canPayMailFee() const
{
    return mailApplied && !mailPaid;
}
