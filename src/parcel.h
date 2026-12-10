#pragma once
// 公共数据结构与常量定义
// 维护：成员A

#include <string>

// ---------- 业务常量 ----------
const int SHELF_CAPACITY = 20;   // 每个货架的格位数
const int OVERDUE_DAYS   = 3;    // 滞留 >= 3 天判为超期
const int RETURN_DAYS    = 7;    // 滞留 >= 7 天建议退回

// 状态码
const int STATUS_WAITING  = 0;   // 待取
const int STATUS_PICKED   = 1;   // 已取
const int STATUS_RETURNED = 2;   // 退回

// ---------- 核心实体 ----------
// 一条包裹记录，字段顺序与数据文件一致
struct Parcel {
    std::string code;      // 运单号（主键，唯一）
    std::string receiver;  // 收件人
    std::string phone;     // 手机尾号 4 位
    std::string carrier;   // 快递公司
    std::string shelf;     // 货架号 A-01 ~ F-20
    std::string inDate;    // 入库日期 YYYY-MM-DD
    int         status;    // 0 待取 / 1 已取 / 2 退回
    std::string pickCode;  // 取件码 6 位
};

// ---------- 单链表结点 ----------
// 必须手写，禁止使用 std::list
struct Node {
    Parcel data;
    Node*  next;
};
