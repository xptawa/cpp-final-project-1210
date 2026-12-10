#pragma once
// 文件模块：数据加载、保存、操作日志
// 负责人：成员B（myh-1026）
// 注意：本模块必须手写 ifstream / ofstream 实现，不引第三方库

#include <string>
#include "parcel.h"

// 从文件加载数据并建表
// 成功返回加载条数；文件打不开返回 -1
// 需跳过空行与 # 注释行，字段数不为 8 的行跳过并记录
int loadFromFile(Node*& head, const std::string& path);

// 把链表按当前顺序写回文件，覆盖写入
// 成功返回 true
bool saveToFile(Node* head, const std::string& path);

// 追加一条操作日志，格式：[时间] 操作内容
bool appendLog(const std::string& action);
