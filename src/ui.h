#pragma once
// 界面与工具模块：菜单、输入校验、表格输出
// 负责人：成员D（shziyexiao163）

#include <string>
#include "parcel.h"

// 初始化控制台为 UTF-8 代码页（Windows 必做，否则中文乱码）
void initConsole();

// 显示主菜单
void showMenu();

// 读取一个 [lo, hi] 范围内的整数，非法输入时提示并重输
int inputInt(const std::string& prompt, int lo, int hi);

// 读取一行非空字符串
std::string inputLine(const std::string& prompt);

// 校验 YYYY-MM-DD 格式与日期合法性（含闰年）
bool validDate(const std::string& s);

// 校验货架号格式 A-01 ~ F-20
bool validShelf(const std::string& s);

// 校验手机尾号：恰好 4 位数字
bool validPhone(const std::string& s);

// 输出表头
void printHeader();

// 按列对齐输出一条记录
void printOne(const Parcel& p);

// 暂停，等待用户按回车
void pauseScreen();
