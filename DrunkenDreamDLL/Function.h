#pragma once
#include <Windows.h>
#include <filesystem>
#include "绘制自定义字体.h"
#include <cstdio>
#include <iostream>
#include <tlhelp32.h>
#include <winternl.h>
#define CURL_STATICLIB
#pragma comment(lib,"libcurl_a.lib")
#pragma comment(lib,"Ws2_32.lib")
#pragma comment(lib,"Wldap32.lib")
#pragma comment(lib,"winmm.lib")
#pragma comment(lib,"Crypt32.lib")
#pragma comment(lib,"Normaliz.lib")
#include "D:/调试器启动器源代码/CURL_X64/curl_release/curl.h"
#include "ImGui/imconfig.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imstb_rectpack.h"
#include "ImGui/imstb_textedit.h"
#include "ImGui/imstb_truetype.h"
#include <d3d11.h>
#pragma comment(lib,"d3d11.lib")
#include<dwmapi.h>
#pragma comment(lib,"dwmapi.lib")
#include "D:/调试器启动器源代码/CURL_X64/curl_release/curl.h"
#define TARGET_FILE "C:\\Program Files\\AntiCheatExpert\\ace-boot.dat"
using namespace std;
class Color
{
public:
    Color();
    Color(int _r, int _g, int _b);
    Color(int _r, int _g, int _b, int _a);
    Color(float _r, float _g, float _b) : Color(_r, _g, _b, 1.0f)
    {
    }
    Color(float _r, float _g, float _b, float _a)
        : Color(
            static_cast<int>(_r * 255.0f),
            static_cast<int>(_g * 255.0f),
            static_cast<int>(_b * 255.0f),
            static_cast<int>(_a * 255.0f))
    {
    }
    explicit Color(float* rgb) : Color(rgb[0], rgb[1], rgb[2], 1.0f)
    {
    }
    explicit Color(unsigned long argb)
    {
        _CColor[2] = (unsigned char)((argb & 0x000000FF) >> (0 * 8));
        _CColor[1] = (unsigned char)((argb & 0x0000FF00) >> (1 * 8));
        _CColor[0] = (unsigned char)((argb & 0x00FF0000) >> (2 * 8));
        _CColor[3] = (unsigned char)((argb & 0xFF000000) >> (3 * 8));
    }

    void    SetRawColor(int color32);
    int     GetRawColor() const;
    void    SetColor(int _r, int _g, int _b, int _a = 0);
    void    SetColor(float _r, float _g, float _b, float _a = 0);
    void    GetColor(int& _r, int& _g, int& _b, int& _a) const;

    int r() const
    {
        return _CColor[0];
    }
    int g() const
    {
        return _CColor[1];
    }
    int b() const
    {
        return _CColor[2];
    }
    int a() const
    {
        return _CColor[3];
    }

    unsigned char& operator[](int index)
    {
        return _CColor[index];
    }
    const unsigned char& operator[](int index) const
    {
        return _CColor[index];
    }

    bool operator==(const Color& rhs) const;
    bool operator!=(const Color& rhs) const;
    Color& operator=(const Color& rhs);

    static Color FromHSB(float hue, float saturation, float brightness)
    {
        float h = hue == 1.0f ? 0 : hue * 6.0f;
        float f = h - (int)h;
        float p = brightness * (1.0f - saturation);
        float q = brightness * (1.0f - saturation * f);
        float t = brightness * (1.0f - (saturation * (1.0f - f)));

        if (h < 1)
        {
            return Color(
                (unsigned char)(brightness * 255),
                (unsigned char)(t * 255),
                (unsigned char)(p * 255)
            );
        }
        else if (h < 2)
        {
            return Color(
                (unsigned char)(q * 255),
                (unsigned char)(brightness * 255),
                (unsigned char)(p * 255)
            );
        }
        else if (h < 3)
        {
            return Color(
                (unsigned char)(p * 255),
                (unsigned char)(brightness * 255),
                (unsigned char)(t * 255)
            );
        }
        else if (h < 4)
        {
            return Color(
                (unsigned char)(p * 255),
                (unsigned char)(q * 255),
                (unsigned char)(brightness * 255)
            );
        }
        else if (h < 5)
        {
            return Color(
                (unsigned char)(t * 255),
                (unsigned char)(p * 255),
                (unsigned char)(brightness * 255)
            );
        }
        else
        {
            return Color(
                (unsigned char)(brightness * 255),
                (unsigned char)(p * 255),
                (unsigned char)(q * 255)
            );
        }
    }

    static Color 黑色;
    static Color 白色;
    static Color 红色;
    static Color 绿色;
    static Color 蓝色;
    static Color 橙色;
    static Color 黄色;

private:
    unsigned char _CColor[4];
};
typedef struct D3D坐标
{
    float x;
    float y;
    float z;
};
struct 颜色转换
{
    float                                                     x, y, z, w;
    constexpr 颜色转换() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    constexpr 颜色转换(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

#define LINK_NAME	        L"\\\\.\\DrunkenDYdaasdSKPA"
#define LINK_NAME_反截图	        L"\\\\.\\DrunkenDYdaasdSKPAD"
HANDLE hDevice = NULL;//读写 （主功能）
HANDLE hDevice2 =NULL;//反截图
using namespace std;
int PID = 0;
int 原进程标识 = 0;
BOOL 验证状态 = FALSE;
// 定义通讯码
#define DrunkenDream_Check                         CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9586, METHOD_BUFFERED, FILE_ANY_ACCESS) //驱动验证
#define DrunkenDream_ReadMemory_附加		       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x7963, METHOD_BUFFERED, FILE_ANY_ACCESS)//附加读
#define DrunkenDream_WriteMemory_附加		       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3473, METHOD_BUFFERED, FILE_ANY_ACCESS)//附加写
#define DrunkenDream_ReadMemory_内核拷贝		   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9866, METHOD_BUFFERED, FILE_ANY_ACCESS)//内核拷贝读
#define DrunkenDream_WriteMemory_内核拷贝		   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9974, METHOD_BUFFERED, FILE_ANY_ACCESS)//内核拷贝写
#define DrunkenDream_ReadMemory_CR3		           CTL_CODE(FILE_DEVICE_UNKNOWN, 0x8897, METHOD_BUFFERED, FILE_ANY_ACCESS)//CR3读
#define DrunkenDream_WriteMemory_CR3		       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x4249, METHOD_BUFFERED, FILE_ANY_ACCESS)//CR3写
#define DrunkenDream_GetModuleBase                 CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5766, METHOD_BUFFERED, FILE_ANY_ACCESS)//获取模块基址   2236416
#define DrunkenDream_ReadMemory                    CTL_CODE(FILE_DEVICE_UNKNOWN, 0x7178, METHOD_BUFFERED, FILE_ANY_ACCESS)//MDL读内存  2236420
#define DrunkenDream_WriteMemory                   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9783, METHOD_BUFFERED, FILE_ANY_ACCESS)//MDL写内存  2236424
#define DrunkenDream_SetProtectProcessId           CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3378, METHOD_BUFFERED, FILE_ANY_ACCESS)//保护    2236428
#define DrunkenDream_AllocMemory		           CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6244, METHOD_BUFFERED, FILE_ANY_ACCESS)//申请内存  2236432
#define DrunkenDream_FreeMemory		               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5964, METHOD_BUFFERED, FILE_ANY_ACCESS)  //释放内存
#define DrunkenDream_KILL                          CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3748, METHOD_BUFFERED, FILE_ANY_ACCESS)//结束进程 2236436
#define DrunkenDream_HIDE_PROCESS                  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5345, METHOD_BUFFERED, FILE_ANY_ACCESS)//隐藏进程 2236440
#define DrunkenDream_InjectDLL		               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5244, METHOD_BUFFERED, FILE_ANY_ACCESS)//注入DLL 2236444
#define DrunkenDream_ObProtectAll                  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3768, METHOD_BUFFERED, FILE_ANY_ACCESS) //进程降权 2236484
#define DrunkenDream_SetPROTECT		               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5694, METHOD_BUFFERED, FILE_ANY_ACCESS)	
#define DrunkenDream_ReSetPROTECT                  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6388, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define DrunkenDream_DeleteFile			           CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6265, METHOD_BUFFERED, FILE_ANY_ACCESS) //强删文件 2236496
#define DrunkenDream_LockFile			           CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6044, METHOD_BUFFERED, FILE_ANY_ACCESS) //保护文件 2236500
#define DrunkenDream_PauseProcess			       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3375, METHOD_BUFFERED, FILE_ANY_ACCESS) //暂停进程 2236500
#define DrunkenDream_ResumeProcess			       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9425, METHOD_BUFFERED, FILE_ANY_ACCESS) //恢复进程 2236500
#define DrunkenDream_KernelInjct			       CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5648, METHOD_BUFFERED, FILE_ANY_ACCESS) //内核注入 2236500
#define DrunkenDream_SearchSignCode                CTL_CODE(FILE_DEVICE_UNKNOWN, 0x5952, METHOD_BUFFERED, FILE_ANY_ACCESS) //特征码搜索
#define DrunkenDream_HideWindow                    CTL_CODE(FILE_DEVICE_UNKNOWN, 0x3043, METHOD_BUFFERED, FILE_ANY_ACCESS) //隐藏窗口
#define DrunkenDream_Mouse                         CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6979, METHOD_BUFFERED, FILE_ANY_ACCESS) //驱动鼠标
#define DrunkenDream_KeyBoard                      CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6635, METHOD_BUFFERED, FILE_ANY_ACCESS) //驱动键盘
#define Dream_HIDE_WINDOW                          CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9493, METHOD_BUFFERED, FILE_ANY_ACCESS) //反截图
#define DrunkenDream_ReadPhyAddress                CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9877, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define DrunkenDream_WritePhyAddress               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x4698, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define 动态算法1 "https://share.weiyun.com/uExpQZEx"
#define 动态算法2 "https://share.weiyun.com/lXzZdv77"
#define 微云数值 "https://share.weiyun.com/gZ4rsBM6"
typedef unsigned int        ImU32;


//定义结构
typedef struct _DataStruct {
	ULONG	ProcessId;
	PVOID	Address;
	ULONG	Size;
	PVOID	Buffer;

	HANDLE	GAIProcessPid;//修改进程PID的
	HANDLE	SetLongPid;//修改进程PID的
	HANDLE	ProcessPid_定义;
	HANDLE	SetLongPid_定义;
} DataStruct, * PDataStruct;
typedef struct SearchSignCodeInfo {
    ULONG64 ProcessId;
    ULONG64 Address;
    ULONG64 Size;
    ULONG64 Buffer;
    ULONG64 Type;
    ULONG64 Code;
} _SearchSignCodeInfo, * PSearchSignCodeInfo;

typedef struct _DrKernelInjct {
    ULONG	ProcessId;
    BYTE DLLpath[0];
}DrKernelInjct, * PDrKernelInjct;


typedef struct _message64
{
	__int64 window_result;			// 执行结果
	__int64 window_handle;			// 窗口句柄
	int window_attributes;				// 窗口属性
}message64;

struct IOCTL_TRANS_KBD {
    USHORT UnitId;
    USHORT MakeCode;
    USHORT Flags;
    USHORT Reserved;
    ULONG ExtraInformation;
};

struct IOCTL_TRANS_MOU {
    USHORT UnitId;
    USHORT Flags;
    union {
        ULONG Buttons;
        struct {
            USHORT  ButtonFlags;
            USHORT  ButtonData;
        };
    };
    ULONG RawButtons;
    LONG LastX;
    LONG LastY;
    ULONG ExtraInformation;
};
BOOL 释放文件();

BOOL installDvrDr(CONST WCHAR drvPath[50], CONST WCHAR serviceName[20]);// 安装驱动

BOOL startDvrDr(CONST WCHAR serviceName[20]);// 启动服务

BOOL stopDvrDr(CONST WCHAR serviceName[20]);// 停止服务

BOOL unloadDvrDr(CONST WCHAR serviceName[20]);// 卸载驱动
/*//读写基础
template <class type>  type __stdcall MDL_Read(uint64_t Address);
template <class type>  BOOL __stdcall MDL_Write(uint64_t Address, type WriteBuffer);
template <class type>  type __stdcall Attach_Read(uint64_t Address);
template <class type>  BOOL __stdcall Attach_Write(uint64_t Address, type WriteBuffer);
template <class type>  type __stdcall CR3_Read(uint64_t Address);
template <class type>  BOOL __stdcall CR3_Write(uint64_t Address, type WriteBuffer);
template <class type>  type __stdcall KernelCopy_Read(uint64_t Address);
template <class type>  BOOL __stdcall KernelCopy_Write(uint64_t Address, type WriteBuffer);*/


extern "C" __declspec(dllexport) BOOL __stdcall LoadDriver(ULONG 验证码);
extern "C" __declspec(dllexport) BOOL __stdcall UnloadDriver();
extern "C" __declspec(dllexport) BOOL __stdcall SetPID(int ProcessID);
extern "C" __declspec(dllexport) ULONG64 __stdcall GetModuleBase(const char* ModuleName);
extern "C" __declspec(dllexport) BOOL __stdcall ProtectProcess(int ProcessID);
extern "C" __declspec(dllexport) BOOL __stdcall ProtectFile(const char* FilePath);
extern "C" __declspec(dllexport) BOOL __stdcall ChangePID(int 原PID,int 改后PID);
extern "C" __declspec(dllexport) BOOL __stdcall RechangePID();
extern "C" __declspec(dllexport) BOOL __stdcall KillProcess(int ProcessID);
extern "C" __declspec(dllexport) BOOL __stdcall LowerProcessAccess(int ProcessID);
extern "C" __declspec(dllexport) BOOL __stdcall MemoryInject(int ProcessID, unsigned char DLL数据[]);
extern "C" __declspec(dllexport) BOOL __stdcall KernelInjct(ULONG PID, PCWSTR DLLPath);
extern "C" __declspec(dllexport) BOOL __stdcall DriverDeleteFile(const char* FilePath);
extern "C" __declspec(dllexport) ULONG64 __stdcall AllocateMemory(int 申请目标PID,int 申请长度);
extern "C" __declspec(dllexport) BOOL __stdcall FreeMemory(int 释放目标PID, ULONG64 释放内存地址);
extern "C" __declspec(dllexport) BOOL __stdcall HideProcess(int ProcessID);
extern "C" __declspec(dllexport) NTSTATUS __stdcall PauseProcess(ULONG PID);
extern "C" __declspec(dllexport) NTSTATUS __stdcall ResumeProcess(ULONG PID);
extern "C" __declspec(dllexport) BOOL __stdcall HideDriverModule(const char* FilePath);//未完成待完善 
extern "C" __declspec(dllexport) void __stdcall ValorantDump();
extern "C" __declspec(dllexport) void __stdcall AntiScreenshot_1(int 窗口句柄);
extern "C" __declspec(dllexport) void __stdcall AntiScreenshot_2(int 窗口句柄);
extern "C" __declspec(dllexport) DWORD __stdcall GetProcessIdByName(const char* processName);
extern "C" __declspec(dllexport) BOOL __stdcall ChangeTitle(LPCWSTR 窗口标题名, LPCWSTR 修改后窗口标题);
extern "C" __declspec(dllexport) BOOL __stdcall ReadPhyAddress(ULONG64 Address, PVOID& Buffer, SIZE_T Length);
extern "C" __declspec(dllexport) BOOL __stdcall WritePhyAddress(ULONG64 Address, PVOID Buffer, SIZE_T Length);






//MDL读写
extern "C" __declspec(dllexport) ULONG64 __stdcall MDL_ReadLong(uint64_t Address);
extern "C" __declspec(dllexport) DOUBLE __stdcall MDL_ReadDouble(uint64_t Address);
extern "C" __declspec(dllexport) FLOAT __stdcall MDL_ReadFloat(uint64_t Address);
extern "C" __declspec(dllexport) int __stdcall MDL_ReadInt(uint64_t Address);
extern "C" __declspec(dllexport) BYTE __stdcall MDL_ReadByte(uint64_t Address);
extern "C" __declspec(dllexport) PBYTE __stdcall MDL_ReadByteArray(uint64_t Address, uint64_t MySize);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteLong(uint64_t Address, ULONG64 WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteDouble(uint64_t Address, DOUBLE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteFloat(uint64_t Address, FLOAT WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteInt(uint64_t Address, int WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteByte(uint64_t Address, BYTE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall MDL_WriteByteArray(uint64_t Address, unsigned char* WriteValue,int WriteSize);
//附加读写
extern "C" __declspec(dllexport) ULONG64 __stdcall Attach_ReadLong(uint64_t Address);
extern "C" __declspec(dllexport) DOUBLE __stdcall Attach_ReadDouble(uint64_t Address);
extern "C" __declspec(dllexport) FLOAT __stdcall Attach_ReadFloat(uint64_t Address);
extern "C" __declspec(dllexport) int __stdcall Attach_ReadInt(uint64_t Address);
extern "C" __declspec(dllexport) BYTE __stdcall Attach_ReadByte(uint64_t Address);
extern "C" __declspec(dllexport) PBYTE __stdcall Attach_ReadByteArray(uint64_t Address, uint64_t MySize);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteLong(uint64_t Address, ULONG64 WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteDouble(uint64_t Address, DOUBLE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteFloat(uint64_t Address, FLOAT WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteInt(uint64_t Address, int WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteByte(uint64_t Address, BYTE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall Attach_WriteByteArray(uint64_t Address, unsigned char* WriteValue,int WriteSize);
//内核拷贝读写
extern "C" __declspec(dllexport) ULONG64 __stdcall KernelCopy_ReadLong(uint64_t Address);
extern "C" __declspec(dllexport) DOUBLE __stdcall KernelCopy_ReadDouble(uint64_t Address);
extern "C" __declspec(dllexport) FLOAT __stdcall KernelCopy_ReadFloat(uint64_t Address);
extern "C" __declspec(dllexport) int __stdcall KernelCopy_ReadInt(uint64_t Address);
extern "C" __declspec(dllexport) BYTE __stdcall KernelCopy_ReadByte(uint64_t Address);
extern "C" __declspec(dllexport) PBYTE __stdcall KernelCopy_ReadByteArray(uint64_t Address, uint64_t MySize);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteLong(uint64_t Address, ULONG64 WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteDouble(uint64_t Address, DOUBLE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteFloat(uint64_t Address, FLOAT WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteInt(uint64_t Address, int WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteByte(uint64_t Address, BYTE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall KernelCopy_WriteByteArray(uint64_t Address, unsigned char* WriteValue,int WriteSize);
//CR3读写
extern "C" __declspec(dllexport) ULONG64 __stdcall CR3_ReadLong(uint64_t Address);
extern "C" __declspec(dllexport) DOUBLE __stdcall CR3_ReadDouble(uint64_t Address);
extern "C" __declspec(dllexport) FLOAT __stdcall CR3_ReadFloat(uint64_t Address);
extern "C" __declspec(dllexport) int __stdcall CR3_ReadInt(uint64_t Address);
extern "C" __declspec(dllexport) BYTE __stdcall CR3_ReadByte(uint64_t Address);
extern "C" __declspec(dllexport) PBYTE __stdcall CR3_ReadByteArray(uint64_t Address, uint64_t MySize);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteLong(uint64_t Address, ULONG64 WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteDouble(uint64_t Address, DOUBLE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteFloat(uint64_t Address, FLOAT WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteInt(uint64_t Address, int WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteByte(uint64_t Address, BYTE WriteValue);
extern "C" __declspec(dllexport) BOOL __stdcall CR3_WriteByteArray(uint64_t Address, unsigned char* WriteValue,int WriteSize);


extern "C" __declspec(dllexport) ULONG64 __stdcall SearchSignCode_READONLY(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
extern "C" __declspec(dllexport) ULONG64 __stdcall SearchSignCode_READWRITE(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
extern "C" __declspec(dllexport) ULONG64 __stdcall SearchSignCode_EXECUTE(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
extern "C" __declspec(dllexport) ULONG64 __stdcall SearchSignCode_EXECUTE_READ(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
extern "C" __declspec(dllexport) ULONG64 __stdcall SearchSignCode_EXECUTE_READWRITE(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);

extern "C" __declspec(dllexport)BOOL __stdcall WindowHide(HWND hwnd);
extern "C" __declspec(dllexport)BOOL __stdcall KeyDown(USHORT keyCode);
extern "C" __declspec(dllexport)BOOL __stdcall KeyUp(USHORT keyCode);
extern "C" __declspec(dllexport)BOOL __stdcall MouseLeftButtonDown();
extern "C" __declspec(dllexport)BOOL __stdcall MouseLeftButtonUp();
extern "C" __declspec(dllexport)BOOL __stdcall MouseRightButtonDown();
extern "C" __declspec(dllexport)BOOL __stdcall MouseRightButtonUp();
extern "C" __declspec(dllexport)BOOL __stdcall MouseMiddleButtonDown();
extern "C" __declspec(dllexport)BOOL __stdcall MouseMiddleButtonUp();
extern "C" __declspec(dllexport)BOOL __stdcall MouseMoveRelative(LONG dx, LONG dy);
extern "C" __declspec(dllexport)BOOL __stdcall MouseMoveAbsolute(LONG dx, LONG dy);


//绘制函数
typedef void(*功能回调)(void);
//参数1:类名 参数2:标题名 参数3:回调 参数4:字体路径 参数5:字体大小 参数6:垂直同步 参数7:菜单样式 0为黑色,1为白色，2为蓝色，3为典雅
extern "C" __declspec(dllexport)int __stdcall CreateDrawWindow(LPCSTR class_name, LPCSTR title_name, 功能回调 Fun, const char* Fontsname, float Fonts_size, bool Synclnterval, int Menustyle);
extern "C" __declspec(dllexport)void __stdcall DrDrawLine(const float x1, const float y1, const float x2, const float y2, Color color, float thickness);
extern "C" __declspec(dllexport)void __stdcall DrDrawText(const float x, const float y, const char* 绘制文本, Color color, bool outline = false, float fontSize = 15.0f);
extern "C" __declspec(dllexport)void __stdcall DrDrawHollowCircle(const float x, const float y, float radius, int numSegments, Color color, float thickness);
extern "C" __declspec(dllexport)void __stdcall DrDrawCircle(const float x, const float y, float radius, int numSegments, Color color);
extern "C" __declspec(dllexport)void __stdcall DrDrawRect(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color, float thickness);
extern "C" __declspec(dllexport)void __stdcall DrDrawSolidRect(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color);

//窗口风格
extern "C" __declspec(dllexport)void __stdcall DarkStyle();
extern "C" __declspec(dllexport)void __stdcall ClassicStyle();
extern "C" __declspec(dllexport)void __stdcall LightStyle();
extern "C" __declspec(dllexport)void __stdcall ElegantStyle();
extern "C" __declspec(dllexport)void __stdcall DarkPurpleStyle();

extern "C" __declspec(dllexport)bool __stdcall Start(const char* name, bool* p_open = NULL, int flags = 0);
extern "C" __declspec(dllexport)void __stdcall SetNextWindowBgAlpha(float alpha);
extern "C" __declspec(dllexport)bool __stdcall Checkbox(const char* label, bool* v);
extern "C" __declspec(dllexport)bool __stdcall Button(const char* label);
extern "C" __declspec(dllexport)void __stdcall TextColored(const 颜色转换& col, const char* fmt, ...);
extern "C" __declspec(dllexport)void __stdcall SameLine();
extern "C" __declspec(dllexport)bool __stdcall BeginTable(const char* str_id, int columns, int flags = 0, float inner_width = 0.0f);
extern "C" __declspec(dllexport)bool __stdcall TableNextColumn();
extern "C" __declspec(dllexport)void __stdcall EndTable();
extern "C" __declspec(dllexport)bool __stdcall Combo(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items = -1);
extern "C" __declspec(dllexport)void __stdcall Text(const char* fmt, ...);
extern "C" __declspec(dllexport)bool __stdcall SliderInt(const char* label, int* v, int v_min, int v_max);
extern "C" __declspec(dllexport)bool __stdcall SliderFloat(const char* label, float* v, float v_min, float v_max);
extern "C" __declspec(dllexport)bool __stdcall RadioButton(const char* label, int* v, int v_button);
extern "C" __declspec(dllexport)void __stdcall End();
//提供的调用函数
extern "C" __declspec(dllexport)int __stdcall GetDistance(D3D坐标 自身坐标, D3D坐标 对象坐标);
extern "C" __declspec(dllexport)void __stdcall ReadMatrix(uint64_t 矩阵地址, float(&返回矩阵)[4][4]);