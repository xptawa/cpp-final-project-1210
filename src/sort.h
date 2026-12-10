#pragma once
// 排序模块：按入库日期、货架号、滞留天数排序
// 负责人：成员C（xptawa）
// 约定：交换数据域，不重接指针（见 docs/03-功能模块图.md 4.5 的设计说明）

#include "parcel.h"

// 排序子菜单调度
void sortMenu(Node*& head);

// 按入库日期升序
void sortByDate(Node* head);

// 按货架号升序
void sortByShelf(Node* head);

// 按滞留天数降序
void sortByStayDays(Node* head);
