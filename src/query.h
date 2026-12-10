#pragma once
// 查询模块：按运单号、收件人、手机尾号、货架号、状态查询
// 负责人：成员C（xptawa）

#include <string>
#include "parcel.h"

// 查询子菜单调度
void queryMenu(Node* head);

// 按运单号精确查询
void queryByCode(Node* head);

// 按收件人模糊查询（子串匹配）
void queryByReceiver(Node* head);

// 按手机尾号查询
void queryByPhone(Node* head);

// 按货架号查询
void queryByShelf(Node* head);

// 按状态查询
void queryByStatus(Node* head);

// 显示全部记录
void queryAll(Node* head);
