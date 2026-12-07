#pragma once
#define CURL_STATICLIB
#include <Windows.h>
#include <iostream>
#include <filesystem>
#pragma comment(lib,"libcurl_a.lib")
#pragma comment(lib,"Ws2_32.lib")
#pragma comment(lib,"Wldap32.lib")
#pragma comment(lib,"winmm.lib")
#pragma comment(lib,"Crypt32.lib")
#pragma comment(lib,"Normaliz.lib")
#include "C:/Users/Drunken Dream/Desktop/驱动读写源代码/CURL_X64/curl_release/curl.h"
using namespace std;
#define 动态算法1 "https://share.weiyun.com/uExpQZEx"
#define 动态算法2 "https://share.weiyun.com/lXzZdv77"
#define 微云数值验证 "https://share.weiyun.com/QeY7QtXV"
inline DWORD_PTR dwWrite = 0x0;
inline DWORD_PTR dwRestore = 0x0;
BOOL ExploitWin10(HANDLE hDevice);
BOOL ExploitWin11(HANDLE hDevice);
inline HANDLE DrvDevice = NULL;
inline DWORD_PTR dwPhysical_Win11 = 0x100000000;
inline DWORD_PTR dwCIOptions_Win10 = 0x0;
inline DWORD dwSize = 0;
using namespace std;
namespace Dr {
	BOOL 驱动模式开(uint64_t Key);
	BOOL 驱动模式关();
	ULONG 取微云笔记数值(const char* Url);
	string 取微云字符串(const char* Url);
	int 微云解密(int 加密的数值);
	bool 检查文件(const std::string& 文件路径);
}
BOOL installDvrDr(CONST WCHAR drvPath[50], CONST WCHAR serviceName[20]);
BOOL startDvrDr(CONST WCHAR serviceName[20]);
BOOL stopDvrDr(CONST WCHAR serviceName[20]);
BOOL unloadDvrDr(CONST WCHAR serviceName[20]);

