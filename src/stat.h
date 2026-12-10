#pragma once
// 统计模块：按状态、快递公司、货架统计，平均滞留天数，日期区间
// 负责人：成员C（xptawa）

#include <string>
#include "parcel.h"

// 统计子菜单调度
void statMenu(Node* head);

// 统计待取/已取/退回数量及占比
void countByStatus(Node* head);

// 按快递公司统计
void countByCarrier(Node* head);

// 按货架统计（含占用率）
void countByShelf(Node* head);

// 待取包裹的平均滞留天数
void avgStayDays(Node* head);

// 按日期区间统计入库量
void statByDateRange(Node* head);
