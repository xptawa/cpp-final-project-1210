#pragma once
// 业务模块：入库、删除、修改、取件、退件
// 负责人：成员B（myh-1026）+ 成员D（shziyexiao163）

#include "parcel.h"

// 包裹入库：录入各字段 → 校验 → 查重 → 建议货架 → 生成取件码 → 入链表
// 成功返回 true
bool addParcel(Node*& head);

// 删除包裹：按运单号查找后删除
bool removeParcel(Node*& head);

// 修改包裹信息：可改收件人、手机尾号、快递公司、货架号
bool modifyParcel(Node*& head);

// 取件：输入取件码 → 校验 → 状态改为已取
bool pickupParcel(Node*& head);

// 退件：把包裹标记为退回
bool returnParcel(Node*& head);
