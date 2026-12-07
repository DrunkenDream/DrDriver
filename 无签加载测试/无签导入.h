#pragma once
#include <Windows.h>
#include <iostream>
class DrunkenDream
{
public:
	BOOL 驱动模式开(uint64_t Key);
	BOOL 驱动模式关();
	ULONG 取微云笔记数值(const char* Url);
	int 微云解密(int 加密的数值);
	std::string 取微云字符串(const char* Url);
};