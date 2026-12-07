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
#include "Function.h"
#include "驱动文件.h"
#include <tlhelp32.h>
#include <cstdio>
#include "绘制自定义字体.h"
#include "全局引用.h"
#define LINK_NAME	        L"\\\\.\\DrunkenDYdaasdSKPA"
#define LINK_NAME_反截图	        L"\\\\.\\DrunkenDYdaasdSKPAD"
HANDLE hDevice = NULL;//读写 （主功能）
HANDLE hDevice2 = NULL;//反截图
using namespace std;
extern int PID = 0;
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
#define DrunkenDream_ProtectProcessPro               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x4945, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define DrunkenDream_ProtectWindowPro               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x6983, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define TARGET_FILE "C:\\Program Files\\AntiCheatExpert\\ace-boot.dat"

#define 动态算法1 NULL
#define 动态算法2 NULL
#define 微云数值 NULL

typedef unsigned int        ImU32;
Color::Color()
{
    *((int*)this) = 0;
}
Color::Color(int _r, int _g, int _b)
{
    SetColor(_r, _g, _b, 255);
}
Color::Color(int _r, int _g, int _b, int _a)
{
    SetColor(_r, _g, _b, _a);
}
void Color::SetRawColor(int color32)
{
    *((int*)this) = color32;
}
int Color::GetRawColor() const
{
    return *((int*)this);
}
void Color::SetColor(int _r, int _g, int _b, int _a)
{
    _CColor[0] = (unsigned char)_r;
    _CColor[1] = (unsigned char)_g;
    _CColor[2] = (unsigned char)_b;
    _CColor[3] = (unsigned char)_a;
}
void Color::SetColor(float _r, float _g, float _b, float _a)
{
    _CColor[0] = static_cast<unsigned char>(_r * 255.0f);
    _CColor[1] = static_cast<unsigned char>(_g * 255.0f);
    _CColor[2] = static_cast<unsigned char>(_b * 255.0f);
    _CColor[3] = static_cast<unsigned char>(_a * 255.0f);
}
void Color::GetColor(int& _r, int& _g, int& _b, int& _a) const
{
    _r = _CColor[0];
    _g = _CColor[1];
    _b = _CColor[2];
    _a = _CColor[3];
}
bool Color::operator== (const Color& rhs) const
{
    return (*((int*)this) == *((int*)&rhs));
}
bool Color::operator!= (const Color& rhs) const
{
    return !(operator==(rhs));
}
Color& Color::operator=(const Color& rhs)
{
    SetRawColor(rhs.GetRawColor());
    return *this;
}

Color Color::黑色 = Color(0, 0, 0);
Color Color::白色 = Color(255, 255, 255);
Color Color::红色 = Color(255, 0, 0);
Color Color::绿色 = Color(0, 128, 0);
Color Color::蓝色 = Color(0, 255, 255);
Color Color::橙色 = Color(255, 165, 0);
Color Color::黄色 = Color(255, 255, 0);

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

BYTE* AnsiToUnicode(const char* ansiStr) {
    // 如果输入字符串为空，返回空字节集
    if (ansiStr == NULL || *ansiStr == '\0') {
        return NULL;
    }

    // 计算转换后所需的宽字符数（包括null终止符）
    int wideCharCount = MultiByteToWideChar(
        936,           // 代码页936（GB2312，中文简体）
        0,             // 标志位
        ansiStr,       // 要转换的ANSI字符串
        -1,            // 自动计算字符串长度
        NULL,          // 不接收转换结果
        0              // 请求计算所需缓冲区大小
    );

    if (wideCharCount == 0) {
        return NULL; // 转换失败
    }

    // 分配足够的空间存储UNICODE字符串（包括null终止符）
    // 注意：宽字符每个占2字节
    int bufferSize = wideCharCount * sizeof(wchar_t);
    BYTE* unicodeBytes = (BYTE*)malloc(bufferSize);

    if (unicodeBytes == NULL) {
        return NULL; // 内存分配失败
    }

    // 执行实际转换
    int result = MultiByteToWideChar(
        936,           // 代码页936（GB2312，中文简体）
        0,             // 标志位
        ansiStr,       // 要转换的ANSI字符串
        -1,            // 自动计算字符串长度
        (wchar_t*)unicodeBytes, // 输出缓冲区
        wideCharCount  // 缓冲区大小（以字符计）
    );

    if (result == 0) {
        free(unicodeBytes); // 转换失败，释放内存
        return NULL;
    }

    return unicodeBytes; // 返回UNICODE字节集
}
// 直接指针操作版本
uintptr_t asm_strcpyn_Bin_direct(void* byteArrayPtr) {
    // 检查空指针
    if (byteArrayPtr == NULL) {
        return 0;
    }

    // 获取字节集指针的指针（参考传递）
    void** ppByteArray = (void**)byteArrayPtr;

    // 获取实际的字节集地址
    void* pByteArray = *ppByteArray;

    // 跳过8字节头部，返回数据指针
    return (uintptr_t)pByteArray + 8;
}

//释放文件

BOOL 释放文件()
{
    size_t dataSize1 = sizeof(驱动读写);
    FILE* file1;

    size_t dataSize2 = sizeof(内核反截图);
    FILE* file2;

    size_t dataSize3 = sizeof(无畏dump);
    FILE* file3;

    fopen_s(&file1, "C:\\Windows\\DrunkenDYdaasdSKPA.sys", "wb");
    fopen_s(&file2, "C:\\Windows\\DrunkenDYdaasdSKPAD.sys", "wb");
    fopen_s(&file3, "C:\\Windows\\KittyDriDump.sys", "wb");
    if (file1 == nullptr || file2 == nullptr || file3 == nullptr) {
        return FALSE;
    }
    size_t elementsWritten1 = fwrite(驱动读写, sizeof(unsigned char), dataSize1, file1);
    size_t elementsWritten2 = fwrite(内核反截图, sizeof(unsigned char), dataSize2, file2);
    size_t elementsWritten3 = fwrite(无畏dump, sizeof(unsigned char), dataSize3, file3);

    if (elementsWritten1 != dataSize1 || elementsWritten2 != dataSize2 || elementsWritten3 != dataSize3) {
        return FALSE;
    }
    fclose(file1);
    fclose(file2);
    fclose(file3);
    return TRUE;
}


// 安装驱动
BOOL installDvrDr(CONST WCHAR drvPath[50], CONST WCHAR serviceName[20]) {

    // 打开服务控制管理器数据库
    SC_HANDLE schSCManager = OpenSCManager(
        NULL,                   // 目标计算机的名称,NULL：连接本地计算机上的服务控制管理器
        NULL,                   // 服务控制管理器数据库的名称，NULL：打开 SERVICES_ACTIVE_DATABASE 数据库
        SC_MANAGER_ALL_ACCESS   // 所有权限
    );
    if (schSCManager == NULL) {
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 创建服务对象，添加至服务控制管理器数据库
    SC_HANDLE schService = CreateService(
        schSCManager,               // 服务控件管理器数据库的句柄
        serviceName,                // 要安装的服务的名称
        serviceName,                // 用户界面程序用来标识服务的显示名称
        SERVICE_ALL_ACCESS,         // 对服务的访问权限：所有全权限
        SERVICE_KERNEL_DRIVER,      // 服务类型：驱动服务
        SERVICE_DEMAND_START,       // 服务启动选项：进程调用 StartService 时启动
        SERVICE_ERROR_IGNORE,       // 如果无法启动：忽略错误继续运行
        drvPath,                    // 驱动文件绝对路径，如果包含空格需要多加双引号
        NULL,                       // 服务所属的负载订购组：服务不属于某个组
        NULL,                       // 接收订购组唯一标记值：不接收
        NULL,                       // 服务加载顺序数组：服务没有依赖项
        NULL,                       // 运行服务的账户名：使用 LocalSystem 账户
        NULL                        // LocalSystem 账户密码
    );
    if (schService == NULL) {
        CloseServiceHandle(schService);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return TRUE;
}

// 启动服务
BOOL startDvrDr(CONST WCHAR serviceName[20]) {

    // 打开服务控制管理器数据库
    SC_HANDLE schSCManager = OpenSCManager(
        NULL,                   // 目标计算机的名称,NULL：连接本地计算机上的服务控制管理器
        NULL,                   // 服务控制管理器数据库的名称，NULL：打开 SERVICES_ACTIVE_DATABASE 数据库
        SC_MANAGER_ALL_ACCESS   // 所有权限
    );
    if (schSCManager == NULL) {
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 打开服务
    SC_HANDLE hs = OpenService(
        schSCManager,           // 服务控件管理器数据库的句柄
        serviceName,            // 要打开的服务名
        SERVICE_ALL_ACCESS      // 服务访问权限：所有权限
    );
    if (hs == NULL) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }
    if (StartService(hs, 0, 0) == 0) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }


    CloseServiceHandle(hs);
    CloseServiceHandle(schSCManager);
    return TRUE;
}

// 停止服务
BOOL stopDvrDr(CONST WCHAR serviceName[20]) {

    // 打开服务控制管理器数据库
    SC_HANDLE schSCManager = OpenSCManager(
        NULL,                   // 目标计算机的名称,NULL：连接本地计算机上的服务控制管理器
        NULL,                   // 服务控制管理器数据库的名称，NULL：打开 SERVICES_ACTIVE_DATABASE 数据库
        SC_MANAGER_ALL_ACCESS   // 所有权限
    );
    if (schSCManager == NULL) {
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 打开服务
    SC_HANDLE hs = OpenService(
        schSCManager,           // 服务控件管理器数据库的句柄
        serviceName,            // 要打开的服务名
        SERVICE_ALL_ACCESS      // 服务访问权限：所有权限
    );
    if (hs == NULL) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 如果服务正在运行
    SERVICE_STATUS status;
    if (QueryServiceStatus(hs, &status) == 0) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }
    if (status.dwCurrentState != SERVICE_STOPPED &&
        status.dwCurrentState != SERVICE_STOP_PENDING
        ) {
        // 发送关闭服务请求
        if (ControlService(
            hs,                         // 服务句柄
            SERVICE_CONTROL_STOP,       // 控制码：通知服务应该停止
            &status                     // 接收最新的服务状态信息
        ) == 0) {
            CloseServiceHandle(hs);
            CloseServiceHandle(schSCManager);
            return FALSE;
        }

        // 判断超时
        INT timeOut = 0;
        while (status.dwCurrentState != SERVICE_STOPPED) {
            timeOut++;
            QueryServiceStatus(hs, &status);
            Sleep(50);
        }
        if (timeOut > 80) {
            CloseServiceHandle(hs);
            CloseServiceHandle(schSCManager);
            return FALSE;
        }
    }

    CloseServiceHandle(hs);
    CloseServiceHandle(schSCManager);
    return TRUE;
}

// 卸载驱动
BOOL unloadDvrDr(CONST WCHAR serviceName[20]) {

    // 打开服务控制管理器数据库
    SC_HANDLE schSCManager = OpenSCManager(
        NULL,                   // 目标计算机的名称,NULL：连接本地计算机上的服务控制管理器
        NULL,                   // 服务控制管理器数据库的名称，NULL：打开 SERVICES_ACTIVE_DATABASE 数据库
        SC_MANAGER_ALL_ACCESS   // 所有权限
    );
    if (schSCManager == NULL) {
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 打开服务
    SC_HANDLE hs = OpenService(
        schSCManager,           // 服务控件管理器数据库的句柄
        serviceName,            // 要打开的服务名
        SERVICE_ALL_ACCESS      // 服务访问权限：所有权限
    );
    if (hs == NULL) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    // 删除服务
    if (DeleteService(hs) == 0) {
        CloseServiceHandle(hs);
        CloseServiceHandle(schSCManager);
        return FALSE;
    }

    CloseServiceHandle(hs);
    CloseServiceHandle(schSCManager);
    return TRUE;
}

//读写基础
/*
template <class type> type MDL_Read(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(type);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(type), 0, 0);
    if (读取状态)
        return type(InputData.Buffer);
    return 0;
}
template <class type> BOOL MDL_Write(uint64_t Address, type WriteBuffer)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(type);
    InputData.Buffer = PVOID(WriteBuffer);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (读取状态)
        return 读取状态;
    return 读取状态;
}
template <class type> type 附加_Read(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(type);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return type(InputData.Buffer);
    return 0;
}
template <class type> BOOL 附加_Write(uint64_t Address, type WriteBuffer)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(type);
    InputData.Buffer = PVOID(WriteBuffer);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (读取状态)
        return 读取状态;
    return 读取状态;
}
template <class type> type CR3_Read(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(type);
    InputData.Address = PVOID(Address);
    union {
        type value;
        UCHAR bytes[sizeof(type)];
    } converter;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return converter.value;
    return type(0);
}
template <class type> BOOL CR3_Write(uint64_t Address, type WriteBuffer)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(type);
    InputData.Buffer = PVOID(WriteBuffer);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (读取状态)
        return 读取状态;
    return 读取状态;
}
template <class type> type 内核拷贝_Read(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(type);
    InputData.Address = PVOID(Address);
    union {
        type value;
        UCHAR bytes[sizeof(type)];
    } converter;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return converter.value;
    return type(0);
}
template <class type> BOOL 内核拷贝_Write(uint64_t Address, type WriteBuffer)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(type);
    InputData.Buffer = PVOID(WriteBuffer);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (读取状态)
        return 读取状态;
    return 读取状态;
}
*/


BOOL DrunkenDreamDriver::安装驱动(ULONG 验证码)
{
    ULONG 微云笔记数值 = Dr::取微云笔记数值(微云数值);
    ULONG 验证数值 = Dr::微云解密(微云笔记数值);
    if (验证数值 != 验证码)
        return FALSE;
    验证状态 = TRUE;
    //驱动模式开(588);
    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPA.sys");
    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPAD.sys");
    size_t dataSize1 = sizeof(ACE签名文件);
    FILE* file1;
    fopen_s(&file1, TARGET_FILE, "wb");
    if (file1 != nullptr) {
        size_t elementsWritten1 = fwrite(ACE签名文件, sizeof(unsigned char), dataSize1, file1);
        if (elementsWritten1 != dataSize1) {
            fclose(file1);
            return FALSE;
        }
        fclose(file1);
    }
    hDevice = CreateFile(LINK_NAME, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    hDevice2 = CreateFile(LINK_NAME_反截图, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    //printf("hDevice:%d\n", int(hDevice));
    //printf("hDevice2:%d\n", int(hDevice2));
    if (!(hDevice == INVALID_HANDLE_VALUE))
    {
        //驱动模式关();
        return TRUE;
    }

    /*
    BOOL EXE是否存在 = filesystem::exists("C:\\Windows\\taqde.exe");
    if (!EXE是否存在)
    {
        size_t dataSize1 = sizeof(EXE文件);
        FILE* file1;
        fopen_s(&file1, "C:\\Windows\\taqde.exe", "wb");
        if (file1 == nullptr) {
            return FALSE;
        }
        size_t elementsWritten1 = fwrite(EXE文件, sizeof(unsigned char), dataSize1, file1);
        if (elementsWritten1 != dataSize1) {
            return FALSE;
        }
        fclose(file1);
    }*/
    /*
    WinExec("C:\\Windows\\taqde.exe", SW_HIDE);
    Sleep(150);
    WinExec("taskkill /f /t /im taqde.exe", SW_HIDE);
    Sleep(50);
    DeleteFileW(L"C:\\Windows\\taqde.exe");*/
    //UnloadDriver
    //等待驱动卸载完毕
    卸载驱动();
    Sleep(10);

    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPA.sys");
    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPAD.sys");

    Sleep(10);
    BOOL 文件释放状态 = 释放文件();
    //printf("文件释放状态:%d\n", int(文件释放状态));
    if (!文件释放状态)
    {
        //驱动模式关();
        return 文件释放状态;
    }
    Sleep(10);
    //安装驱动

    bool Driver_Load_State = installDvrDr(L"C:\\Windows\\DrunkenDYdaasdSKPA.sys", L"DrunkenDYdaasdSKPADSER");
    bool Driver_Load_State2 = installDvrDr(L"C:\\Windows\\DrunkenDYdaasdSKPAD.sys", L"DrunkenDYdaasdSKPADSERA");
    //printf("Driver_Load_State:%d\n", int(Driver_Load_State));
    //printf("Driver_Load_State2:%d\n", int(Driver_Load_State2));
    if (!(Driver_Load_State && Driver_Load_State2))
    {
        //驱动模式关();
        return FALSE;
    }

    //启动服务
    bool Service_Start_State = startDvrDr(L"DrunkenDYdaasdSKPADSER");
    bool Service_Start_State2 = startDvrDr(L"DrunkenDYdaasdSKPADSERA");
    //printf("Service_Start_State:%d\n", int(Service_Start_State));
    //printf("Service_Start_State2:%d\n", int(Service_Start_State2));
    if (!(Service_Start_State && Service_Start_State2))
    {
        //驱动模式关();
        return FALSE;
    }
    hDevice = CreateFile(LINK_NAME, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    hDevice2 = CreateFile(LINK_NAME_反截图, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    //printf("hDevice:%d\n", int(hDevice));
    //printf("hDevice2:%d\n", int(hDevice2));
    //驱动模式关();
    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPA.sys");
    驱动强删文件("C:\\Windows\\DrunkenDYdaasdSKPAD.sys");

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        CloseHandle(hDevice);
        CloseHandle(hDevice2);
        return FALSE;
    }
    return TRUE;
}
BOOL DrunkenDreamDriver::卸载驱动()
{
    //关闭服务
    bool Stop_State = stopDvrDr(L"DrunkenDYdaasdSKPADSER");
    bool Stop_State2 = stopDvrDr(L"DrunkenDYdaasdSKPADSERA");
    //UnloadDriver
    bool Unload_State = unloadDvrDr(L"DrunkenDYdaasdSKPADSER");
    bool Unload_State2 = unloadDvrDr(L"DrunkenDYdaasdSKPADSERA");
    return TRUE;
}
BOOL DrunkenDreamDriver::设置进程ID(int ProcessId)
{
    PID = ProcessId;
    return TRUE;
}
ULONG64 DrunkenDreamDriver::取模块地址(const char* ModuleName)
{
    _DataStruct InputModuleData;
    InputModuleData.ProcessId = PID;
    InputModuleData.Address = PVOID(ModuleName);
    bool 读取是否成功 = DeviceIoControl(hDevice, DrunkenDream_GetModuleBase, &InputModuleData, sizeof(_DataStruct) + 1, &(InputModuleData.Buffer), 8, 0, 0);
    if (!(读取是否成功))
        return 0;
    return (ULONG64)InputModuleData.Buffer;
}
BOOL DrunkenDreamDriver::保护进程(int ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_SetProtectProcessId, PVOID(&(InPutData.ProcessId)), sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::保护文件(const char* FilePath)
{
    if (hDevice == INVALID_HANDLE_VALUE) {
        return FALSE;
    }

    // 将ANSI路径转换为UNICODE
    int wideLen = MultiByteToWideChar(CP_ACP, 0, FilePath, -1, NULL, 0);
    if (wideLen == 0) {
        return FALSE;
    }

    // 计算需要的总缓冲区大小：UNICODE_STRING结构 + 字符串数据
    DWORD structSize = sizeof(UNICODE_STRING);
    DWORD stringSize = wideLen * sizeof(WCHAR);
    DWORD totalSize = structSize + stringSize;

    // 分配内存
    PBYTE buffer = (PBYTE)malloc(totalSize);
    if (!buffer) {
        return FALSE;
    }

    // 设置UNICODE_STRING结构
    PUNICODE_STRING pUniString = (PUNICODE_STRING)buffer;
    PWCHAR pStringData = (PWCHAR)(buffer + structSize);

    // 复制字符串数据
    MultiByteToWideChar(CP_ACP, 0, FilePath, -1, pStringData, wideLen);

    // 填充UNICODE_STRING结构（与驱动期望的格式一致）
    // Length: 字符串字节数（不含终止符）
    // MaximumLength: 缓冲区总字节数
    pUniString->Length = (wideLen - 1) * sizeof(WCHAR);  // 去掉终止符
    pUniString->MaximumLength = stringSize;
    pUniString->Buffer = pStringData;  // 指向字符串数据

    DWORD bytesReturned = 0;
    BOOL 状态 = DeviceIoControl(
        hDevice,
        DrunkenDream_LockFile,  // 使用你的实际控制码
        buffer,
        totalSize,
        NULL,
        0,
        &bytesReturned,
        NULL
    );
    free(buffer);
    return 状态;
}
BOOL DrunkenDreamDriver::修改进程ID(int 原PID, int 改后PID)
{
    原进程标识 = 原PID;
    _DataStruct InPutData;
    InPutData.ProcessPid_定义 = (PVOID)原PID;
    InPutData.SetLongPid_定义 = PVOID(改后PID);
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_SetPROTECT, PVOID(&InPutData), sizeof(_DataStruct) + 1, 0, 8, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::还原进程ID()
{
    _DataStruct InPutData;
    InPutData.ProcessPid_定义 = PVOID(原进程标识);
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_ReSetPROTECT, PVOID(&InPutData), sizeof(_DataStruct) + 1, 0, 8, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::杀死进程(int ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_KILL, PVOID(&(InPutData.ProcessId)), 4, 0, 20, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::进程降权(int ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_ObProtectAll, PVOID(&(InPutData)), sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::内存注入(int ProcessID, unsigned char* DLL数据, ULONG DLL真实长度)
{
    // 1. 初始化结构体（清空脏数据）
    DataStruct InPutData = { 0 };

    // 2. 赋值（关键：Size传真实的DLL长度，不是sizeof(指针)）
    InPutData.ProcessId = ProcessID;
    InPutData.Address = (PVOID)DLL数据;  // DLL数据的首地址
    InPutData.Size = DLL真实长度;        // ✅ 传真实长度，解决内存越界

    // 3. 定义返回字节数（DeviceIoControl必填）
    DWORD dwBytesReturned = 0;

    // 4. 调用DeviceIoControl（修复2个错误）
    BOOL RetState = DeviceIoControl(
        hDevice,                        // 驱动设备句柄
        DrunkenDream_InjectDLL,         // 控制码
        &InPutData,                     // 输入数据
        sizeof(DataStruct),             // ✅ 去掉+1，传结构体真实大小
        NULL,                           // 无输出数据
        0,                              // 输出缓冲区大小
        &dwBytesReturned,               // 返回字节数（不能传0）
        NULL                            // 非重叠IO
    );

    return RetState;
}

BOOL DrunkenDreamDriver::内核注入(ULONG PID, PCWSTR DLLPath)
{
    // 计算所需缓冲区总大小：结构体头部 + 路径字符串（含终止符）
    size_t pathLen = wcslen(DLLPath) + 1;                     // 字符数
    size_t pathSize = pathLen * sizeof(WCHAR);                // 字节数
    size_t totalSize = sizeof(DrKernelInjct) + pathSize;      // 总大小

    // 动态分配内存（使用 new[]）
    BYTE* buf = new BYTE[totalSize];
    if (!buf) return FALSE;

    DrKernelInjct* 注入数据 = reinterpret_cast<DrKernelInjct*>(buf);
    注入数据->ProcessId = PID;
    memcpy(注入数据->DLLpath, DLLPath, pathSize);              // 复制路径（含 '\0'）

    DWORD bytesReturned = 0;
    BOOL RetState = DeviceIoControl(
        hDevice,
        DrunkenDream_KernelInjct,
        buf,
        static_cast<DWORD>(totalSize),                         // 输入缓冲区大小
        NULL,
        0,
        &bytesReturned,
        NULL
    );

    delete[] buf;   // 正确释放动态内存
    return RetState;
}

BOOL DrunkenDreamDriver::驱动强删文件(const char* FilePath)
{
    if (hDevice == INVALID_HANDLE_VALUE) {
        return FALSE;
    }

    // 将ANSI路径转换为UNICODE
    int wideLen = MultiByteToWideChar(CP_ACP, 0, FilePath, -1, NULL, 0);
    if (wideLen == 0) {
        return FALSE;
    }

    // 计算需要的总缓冲区大小：UNICODE_STRING结构 + 字符串数据
    DWORD structSize = sizeof(UNICODE_STRING);
    DWORD stringSize = wideLen * sizeof(WCHAR);
    DWORD totalSize = structSize + stringSize;

    // 分配内存
    PBYTE buffer = (PBYTE)malloc(totalSize);
    if (!buffer) {
        return FALSE;
    }

    // 设置UNICODE_STRING结构
    PUNICODE_STRING pUniString = (PUNICODE_STRING)buffer;
    PWCHAR pStringData = (PWCHAR)(buffer + structSize);

    // 复制字符串数据
    MultiByteToWideChar(CP_ACP, 0, FilePath, -1, pStringData, wideLen);

    // 填充UNICODE_STRING结构（与驱动期望的格式一致）
    // Length: 字符串字节数（不含终止符）
    // MaximumLength: 缓冲区总字节数
    pUniString->Length = (wideLen - 1) * sizeof(WCHAR);  // 去掉终止符
    pUniString->MaximumLength = stringSize;
    pUniString->Buffer = pStringData;  // 指向字符串数据

    DWORD bytesReturned = 0;
    BOOL 状态 = DeviceIoControl(
        hDevice,
        DrunkenDream_DeleteFile,  // 使用你的实际控制码
        buffer,
        totalSize,
        NULL,
        0,
        &bytesReturned,
        NULL
    );
    free(buffer);
    return 状态;
}
ULONG64 DrunkenDreamDriver::申请内存(int 申请目标PID, int 申请长度)
{
    _DataStruct InputModuleData;
    InputModuleData.ProcessId = 申请目标PID;
    InputModuleData.Size = 申请长度;
    bool 读取是否成功 = DeviceIoControl(hDevice, DrunkenDream_AllocMemory, (PVOID) & (InputModuleData), sizeof(_DataStruct) + 1, &(InputModuleData.Buffer), 8, 0, 0);
    if (!(读取是否成功))
        return 0;
    return (uint64_t)InputModuleData.Buffer;
}
BOOL DrunkenDreamDriver::释放内存(int 释放目标PID, ULONG64 释放内存地址)
{
    _DataStruct InputModuleData;
    InputModuleData.ProcessId = 释放目标PID;
    InputModuleData.Address = PVOID(释放内存地址);
    bool retState = DeviceIoControl(hDevice, DrunkenDream_FreeMemory, (PVOID)&InputModuleData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (!(retState))
        return retState;
    return retState;
}
BOOL DrunkenDreamDriver::隐藏进程(int ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_HIDE_PROCESS, PVOID(&(InPutData.ProcessId)), 8, 0, 4, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::暂停进程(ULONG ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_PauseProcess, PVOID(&(InPutData.ProcessId)), 8, 0, 4, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::恢复进程(ULONG ProcessID)
{
    _DataStruct InPutData;
    InPutData.ProcessId = ProcessID;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_ResumeProcess, PVOID(&(InPutData.ProcessId)), 8, 0, 4, 0, 0);
    return RetState;
}
BOOL DrunkenDreamDriver::隐藏驱动模块(const char* FilePath)
{
    return TRUE;
}
void DrunkenDreamDriver::无畏契约Dump()
{
    const wchar_t* DriverName = L"DrKerDump";
    const wchar_t* DriverPath = L"C:\\Windows\\KittyDriDump.sys";
    stopDvrDr(DriverName);
    unloadDvrDr(DriverName);
    installDvrDr(DriverPath, DriverName);
    startDvrDr(DriverName);
}
void DrunkenDreamDriver::反截图1(int 窗口句柄)
{
    message64 InPutData;
    InPutData.window_handle = 窗口句柄;
    InPutData.window_attributes = 17;
    DeviceIoControl(hDevice2, Dream_HIDE_WINDOW, PVOID(&InPutData), 24, PVOID(&InPutData), 24, 0, 0);
}
void DrunkenDreamDriver::反截图2(int 窗口句柄)
{
    message64 InPutData;
    InPutData.window_handle = 窗口句柄;
    InPutData.window_attributes = 21;
    DeviceIoControl(hDevice2, Dream_HIDE_WINDOW, PVOID(&InPutData), 24, PVOID(&InPutData), 24, 0, 0);
}
DWORD DrunkenDreamDriver::取进程ID(const char* processName){
    if (!验证状态)
        return 0;
    // 将多字节字符串转换为宽字符
    int wideSize = MultiByteToWideChar(CP_ACP, 0, processName, -1, NULL, 0);
    if (wideSize == 0) return 0;

    WCHAR* wideProcessName = new WCHAR[wideSize];
    MultiByteToWideChar(CP_ACP, 0, processName, -1, wideProcessName, wideSize);

    DWORD processId = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (hSnapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W processEntry;
        processEntry.dwSize = sizeof(PROCESSENTRY32W);

        if (Process32FirstW(hSnapshot, &processEntry)) {
            do {
                if (_wcsicmp(processEntry.szExeFile, wideProcessName) == 0) {
                    processId = processEntry.th32ProcessID;
                    break;
                }
            } while (Process32NextW(hSnapshot, &processEntry));
        }
        CloseHandle(hSnapshot);
    }

    delete[] wideProcessName;
    return processId;
}
BOOL DrunkenDreamDriver::修改窗口标题(LPCWSTR 窗口标题名, LPCWSTR 修改后窗口标题)
{
    if (!验证状态)
        return FALSE;
    HWND myHwnd = FindWindowW(NULL, 窗口标题名);
    if (!myHwnd)
        return false;
    BOOL 返回状态 = SetWindowTextW(myHwnd, 修改后窗口标题);
    return 返回状态;
}

BOOL DrunkenDreamDriver::窗口隐藏(HWND hwnd)
{
    DWORD retBytes;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_HideWindow, (PVOID)&hwnd, sizeof(HWND), NULL, 0, &retBytes, NULL);
    return RetState;
}
BOOL DrunkenDreamDriver::键盘按下(USHORT keyCode)
{
    DWORD retBytes;
    IOCTL_TRANS_KBD  trans = { 0 };
    trans.MakeCode = (USHORT)MapVirtualKey(keyCode, 0);
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_KeyBoard, (PVOID)&trans, sizeof(IOCTL_TRANS_KBD), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::键盘弹起(USHORT keyCode)
{
    DWORD retBytes;
    IOCTL_TRANS_KBD  trans = { 0 };
    trans.MakeCode = (USHORT)MapVirtualKey(keyCode, 0);
    trans.Flags = 1;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_KeyBoard, (PVOID)&trans, sizeof(IOCTL_TRANS_KBD), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标左键按下()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0001;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标左键弹起()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0002;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标右键按下()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0004;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标右键弹起()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0008;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标滚轮按下()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0010;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标滚轮弹起()
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.ButtonFlags = 0x0020;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标相对移动(LONG dx,LONG dy)
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.Flags = 0;
    trans.LastX = dx;
    trans.LastY = dy;
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::鼠标绝对移动(LONG dx, LONG dy)
{
    DWORD retBytes;
    IOCTL_TRANS_MOU  trans = { 0 };
    trans.Flags = 1;
    trans.LastX = dx * 0xffff / GetSystemMetrics(SM_CXSCREEN);
    trans.LastY = dy * 0xffff / GetSystemMetrics(SM_CYSCREEN);
    BOOL RetState = DeviceIoControl(hDevice, DrunkenDream_Mouse, (PVOID)&trans, sizeof(IOCTL_TRANS_MOU), NULL, 0, &retBytes, NULL);
    if (RetState)
        return TRUE;
    return FALSE;
}
ULONG64 Memory_FeatureCodeSearch(DWORD dwPID, LONGLONG llAddress,
    const std::vector<BYTE>& vCode, DWORD dwAttribute)
{
    // 验证属性参数是否有效
    if (dwAttribute == 0 ||  dwAttribute == 1)
    {
        return 0;
    }

    // 准备返回缓冲区
    LONGLONG llResultBuffer = 0;

    // 准备通信结构体
    SearchSignCodeInfo commStruct;
    ZeroMemory(&commStruct, sizeof(commStruct));

    commStruct.ProcessId = dwPID;
    commStruct.Address = llAddress;
    commStruct.Code = (ULONG64)vCode.data();
    commStruct.Size = vCode.size();
    commStruct.Type = dwAttribute;        // 使用自定义的属性标志
    commStruct.Buffer = (ULONG64)&llResultBuffer;

    // 准备输出缓冲区
    ULONG64 ulOutput = 0;
    DWORD dwBytesReturned = 0;

    // 调用驱动
    BOOL bSuccess = DeviceIoControl(hDevice,
        DrunkenDream_SearchSignCode,
        &commStruct,
        sizeof(commStruct),
        &ulOutput,
        8,
        0,
        0);
    if (!bSuccess)
    {
        return 0;
    }
    return llResultBuffer;
}
ULONG64 DrunkenDreamDriver::特征码搜索_只读(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode) {
    ULONG64 Buffer = 0;
    Buffer = Memory_FeatureCodeSearch(ProcessId, 起始搜索地址, vCode,PAGE_READONLY);
    if (Buffer)
        return Buffer;
    return 0;
}
ULONG64 DrunkenDreamDriver::特征码搜索_可读可写(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode) {
    ULONG64 Buffer = 0;
    Buffer = Memory_FeatureCodeSearch(ProcessId, 起始搜索地址, vCode, PAGE_READWRITE);
    if (Buffer)
        return Buffer;
    return 0;
}
ULONG64 DrunkenDreamDriver::特征码搜索_可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode) {
    ULONG64 Buffer = 0;
    Buffer = Memory_FeatureCodeSearch(ProcessId, 起始搜索地址, vCode, PAGE_EXECUTE);
    if (Buffer)
        return Buffer;
    return 0;
}
ULONG64 DrunkenDreamDriver::特征码搜索_可读可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode) {
    ULONG64 Buffer = 0;
    Buffer = Memory_FeatureCodeSearch(ProcessId, 起始搜索地址, vCode, PAGE_EXECUTE_READ);
    if (Buffer)
        return Buffer;
    return 0;
}
ULONG64 DrunkenDreamDriver::特征码搜索_可读可写可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode) {
    ULONG64 Buffer = 0;
    Buffer = Memory_FeatureCodeSearch(ProcessId, 起始搜索地址, vCode, PAGE_EXECUTE_READWRITE);
    if (Buffer)
        return Buffer;
    return 0;
}
//MDL读写函数
ULONG64 DrunkenDreamDriver::MDL_读长整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(ULONG64);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), sizeof(ULONG64), 0, 0);

    if (读取状态)
        return ULONG64(InputData.Buffer);
    return 0;
}
DOUBLE  DrunkenDreamDriver::MDL_读双浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    DOUBLE bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(bufferValue), 8, 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
FLOAT  DrunkenDreamDriver::MDL_读单浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    FLOAT bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(bufferValue), sizeof(FLOAT), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
int  DrunkenDreamDriver::MDL_读整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(int), 0, 0);
    if (读取状态)
        return int(InputData.Buffer);
    return 0;
}
BYTE  DrunkenDreamDriver::MDL_读字节(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(BYTE), 0, 0);
    if (读取状态)
        return BYTE(InputData.Buffer);
    return 0;
}
PBYTE DrunkenDreamDriver::MDL_读字节数组(uint64_t Address, uint64_t MySize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = MySize;
    InputData.Address = PVOID(Address);
    PBYTE outputBuffer = (PBYTE)malloc(MySize);
    if (!outputBuffer) {
        return 0;
    }
    DWORD bytesReturned = 0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, outputBuffer, DWORD(MySize), &bytesReturned, 0);
    if (读取状态 && bytesReturned == MySize) {
        return outputBuffer;
    }
    free(outputBuffer);
    return 0;
}
BOOL  DrunkenDreamDriver::MDL_写长整数(uint64_t Address, ULONG64 WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(ULONG64);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::MDL_写双浮点(uint64_t Address, DOUBLE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(DOUBLE);
    BYTE buffer[sizeof(DOUBLE)];
    memcpy(buffer, &WriteValue, sizeof(DOUBLE));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::MDL_写单浮点(uint64_t Address, FLOAT WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(float);
    BYTE buffer[sizeof(FLOAT)];
    memcpy(buffer, &WriteValue, sizeof(FLOAT));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::MDL_写整数(uint64_t Address, int WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(int);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::MDL_写字节(uint64_t Address, BYTE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(BYTE);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::MDL_写字节数组(uint64_t Address, unsigned char* WriteValue,int WriteSize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = WriteSize;
    InputData.Buffer = PVOID(WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
//附加读写函数
ULONG64 DrunkenDreamDriver::附加_读长整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(ULONG64);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return ULONG64(InputData.Buffer);
    return 0;
}
DOUBLE  DrunkenDreamDriver::附加_读双浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    DOUBLE bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, 64, &(bufferValue), sizeof(DOUBLE), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
FLOAT  DrunkenDreamDriver::附加_读单浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    FLOAT bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, 64, &(bufferValue), sizeof(FLOAT), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
int  DrunkenDreamDriver::附加_读整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(int), 0, 0);
    if (读取状态)
        return int(InputData.Buffer);
    return 0;
}
BYTE  DrunkenDreamDriver::附加_读字节(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(BYTE), 0, 0);
    if (读取状态)
        return BYTE(InputData.Buffer);
    return 0;
}
PBYTE  DrunkenDreamDriver::附加_读字节数组(uint64_t Address, uint64_t MySize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = MySize;
    InputData.Address = PVOID(Address);
    PBYTE outputBuffer = (PBYTE)malloc(MySize);
    if (!outputBuffer) {
        return 0;
    }
    DWORD bytesReturned = 0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_附加, (PVOID)&InputData, 64, outputBuffer, DWORD(MySize), &bytesReturned, 0);
    if (读取状态 && bytesReturned == MySize) {
        return outputBuffer;
    }
    free(outputBuffer);
    return 0;
}
BOOL  DrunkenDreamDriver::附加_写长整数(uint64_t Address, ULONG64 WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(uint64_t);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::附加_写双浮点(uint64_t Address, DOUBLE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(DOUBLE);
    BYTE buffer[sizeof(DOUBLE)];
    memcpy(buffer, &WriteValue, sizeof(DOUBLE));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::附加_写单浮点(uint64_t Address, FLOAT WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(FLOAT);
    BYTE buffer[sizeof(FLOAT)];
    memcpy(buffer, &WriteValue, sizeof(FLOAT));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::附加_写整数(uint64_t Address, int WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(int);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::附加_写字节(uint64_t Address, BYTE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(BYTE);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::附加_写字节数组(uint64_t Address, unsigned char* WriteValue,int WriteSize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = WriteSize;
    InputData.Buffer = PVOID(WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_附加, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
//CR3读写函数
ULONG64 DrunkenDreamDriver::CR3_读长整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return ULONG64(InputData.Buffer);
    return 0;
}
DOUBLE  DrunkenDreamDriver::CR3_读双浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    DOUBLE bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(bufferValue), sizeof(DOUBLE), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
FLOAT  DrunkenDreamDriver::CR3_读单浮点(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    FLOAT bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(bufferValue), sizeof(FLOAT), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
int  DrunkenDreamDriver::CR3_读整数(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(int);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(int), 0, 0);
    if (读取状态)
        return int(InputData.Buffer);
    return 0;
}
BYTE  DrunkenDreamDriver::CR3_读字节(uint64_t Address)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(BYTE), 0, 0);
    if (读取状态)
        return BYTE(InputData.Buffer);
    return 0;
}
unsigned char* DrunkenDreamDriver::CR3_读字节数组(uint64_t Address, uint64_t MySize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = MySize;
    InputData.Address = PVOID(Address);
    PBYTE outputBuffer = (PBYTE)malloc(MySize);
    if (!outputBuffer) {
        return 0;
    }
    DWORD bytesReturned = 0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory, (PVOID)&InputData, 64, outputBuffer, DWORD(MySize), &bytesReturned, 0);
    if (读取状态 && bytesReturned == MySize) {
        return outputBuffer;
    }
    free(outputBuffer);
    return 0;
}
BOOL  DrunkenDreamDriver::CR3_写长整数(uint64_t Address, ULONG64 WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(uint64_t);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::CR3_写双浮点(uint64_t Address, DOUBLE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(DOUBLE);
    BYTE buffer[sizeof(DOUBLE)];
    memcpy(buffer, &WriteValue, sizeof(DOUBLE));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::CR3_写单浮点(uint64_t Address, FLOAT WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(FLOAT);
    BYTE buffer[sizeof(FLOAT)];
    memcpy(buffer, &WriteValue, sizeof(FLOAT));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::CR3_写整数(uint64_t Address, int WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(int);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::CR3_写字节(uint64_t Address, BYTE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(BYTE);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::CR3_写字节数组(uint64_t Address, unsigned char* WriteValue,int WriteSize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = WriteSize;
    InputData.Buffer = PVOID(WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_CR3, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
//内核拷贝读写函数
ULONG64 DrunkenDreamDriver::内核拷贝_读长整数(uint64_t Address)
{
    if (Address < 65536)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, &(InputData.Buffer), 64, 0, 0);
    if (读取状态)
        return ULONG64(InputData.Buffer);
    return 0;
}
DOUBLE  DrunkenDreamDriver::内核拷贝_读双浮点(uint64_t Address)
{
    if (Address < 65536)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    DOUBLE bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, 64, &(bufferValue), sizeof(DOUBLE), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
FLOAT  DrunkenDreamDriver::内核拷贝_读单浮点(uint64_t Address)
{
    if (Address < 65536)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    FLOAT bufferValue = 0.0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, 64, &(bufferValue), sizeof(FLOAT), 0, 0);
    if (读取状态)
        return bufferValue;
    return 0;
}
int  DrunkenDreamDriver::内核拷贝_读整数(uint64_t Address)
{
    if (Address < 65536)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(int), 0, 0);
    if (读取状态)
        return int(InputData.Buffer);
    return 0;
}
BYTE  DrunkenDreamDriver::内核拷贝_读字节(uint64_t Address)
{
    if (Address < 65536)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(BYTE), 0, 0);
    if (读取状态)
        return BYTE(InputData.Buffer);
    return 0;
}
PBYTE DrunkenDreamDriver::内核拷贝_读字节数组(uint64_t Address, uint64_t MySize)
{
    if (Address < 65536 || MySize < 1)
        return 0;
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Size = MySize;
    InputData.Address = PVOID(Address);
    PBYTE outputBuffer = (PBYTE)malloc(MySize);
    if (!outputBuffer) {
        return 0;
    }
    DWORD bytesReturned = 0;
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadMemory_内核拷贝, (PVOID)&InputData, 64, outputBuffer, DWORD(MySize), &bytesReturned, 0);
    if (读取状态 && bytesReturned == MySize) {
        return outputBuffer;
    }
    free(outputBuffer);
    return 0;
}
BOOL  DrunkenDreamDriver::内核拷贝_写长整数(uint64_t Address, ULONG64 WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(uint64_t);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::内核拷贝_写双浮点(uint64_t Address, DOUBLE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(DOUBLE);
    BYTE buffer[sizeof(DOUBLE)];
    memcpy(buffer, &WriteValue, sizeof(DOUBLE));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::内核拷贝_写单浮点(uint64_t Address, FLOAT WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(FLOAT);
    BYTE buffer[sizeof(FLOAT)];
    memcpy(buffer, &WriteValue, sizeof(FLOAT));
    InputData.Buffer = buffer;
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::内核拷贝_写整数(uint64_t Address, int WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(int);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::内核拷贝_写字节(uint64_t Address, BYTE WriteValue)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(BYTE);
    InputData.Buffer = PVOID(&WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL  DrunkenDreamDriver::内核拷贝_写字节数组(uint64_t Address, unsigned char* WriteValue,int WriteSize)
{
    _DataStruct InputData;
    InputData.ProcessId = PID;
    InputData.Address = PVOID(Address);
    InputData.Size = WriteSize;
    InputData.Buffer = PVOID(WriteValue);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WriteMemory_内核拷贝, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}
BOOL DrunkenDreamDriver::读物理内存(ULONG64 Address, PVOID& Buffer, SIZE_T Length)
{
    _DataStruct InputData;
    InputData.Size = sizeof(uint64_t);
    InputData.Address = PVOID(Address);
    bool 读取状态 = DeviceIoControl(hDevice, DrunkenDream_ReadPhyAddress, (PVOID)&InputData, 64, &(InputData.Buffer), sizeof(int), 0, 0);
    Buffer = PVOID(InputData.Buffer);
    if (读取状态)
        return TRUE;
    return FALSE;
}
BOOL DrunkenDreamDriver::写物理内存(ULONG64 Address, PVOID Buffer, SIZE_T Length)
{

    _DataStruct InputData;
    InputData.Address = PVOID(Address);
    InputData.Size = sizeof(uint64_t);
    InputData.Buffer = PVOID(Buffer);
    bool 写入状态 = DeviceIoControl(hDevice, DrunkenDream_WritePhyAddress, (PVOID)&InputData, sizeof(_DataStruct) + 1, 0, 0, 0, 0);
    if (写入状态)
        return 写入状态;
    return 写入状态;
}

//提供调用的函数
int DrunkenDreamDriver::求距离(D3D坐标 自身坐标, D3D坐标 对象坐标)
{
    if (!验证状态)
        return 0;
    float X的差 = 自身坐标.x - 对象坐标.x;
    if(X的差 < 0)
        X的差 = -X的差;
    float Y的差 = 自身坐标.y - 对象坐标.y;
    if(Y的差 < 0)
        Y的差 = -Y的差;
    float Z的差 = 自身坐标.z - 对象坐标.z;
    if(Z的差 < 0)
        Z的差 = -Z的差;
    int 距离 = int(sqrt(X的差 * X的差 + Y的差 * Y的差 + Z的差 * Z的差));
    return 距离;
}

void DrunkenDreamDriver::读矩阵(uint64_t 矩阵地址, float(&返回矩阵)[4][4])
{
    if (!验证状态)
        return;
    返回矩阵[0][0] = DrunkenDreamDriver::读<float>(矩阵地址);
    返回矩阵[0][1] = DrunkenDreamDriver::读<float>(矩阵地址 + 4);
    返回矩阵[0][2] = DrunkenDreamDriver::读<float>(矩阵地址 + 8);
    返回矩阵[0][3] = DrunkenDreamDriver::读<float>(矩阵地址 + 12);

    返回矩阵[1][0] = DrunkenDreamDriver::读<float>(矩阵地址 + 16);
    返回矩阵[1][1] = DrunkenDreamDriver::读<float>(矩阵地址 + 20);
    返回矩阵[1][2] = DrunkenDreamDriver::读<float>(矩阵地址 + 24);
    返回矩阵[1][3] = DrunkenDreamDriver::读<float>(矩阵地址 + 28);

    返回矩阵[2][0] = DrunkenDreamDriver::读<float>(矩阵地址 + 32);
    返回矩阵[2][1] = DrunkenDreamDriver::读<float>(矩阵地址 + 36);
    返回矩阵[2][2] = DrunkenDreamDriver::读<float>(矩阵地址 + 40);
    返回矩阵[2][3] = DrunkenDreamDriver::读<float>(矩阵地址 + 44);

    返回矩阵[3][0] = DrunkenDreamDriver::读<float>(矩阵地址 + 48);
    返回矩阵[3][1] = DrunkenDreamDriver::读<float>(矩阵地址 + 52);
    返回矩阵[3][2] = DrunkenDreamDriver::读<float>(矩阵地址 + 56);
    返回矩阵[3][3] = DrunkenDreamDriver::读<float>(矩阵地址 + 60);
}


//绘制函数


int 窗口宽度 = 0;
int 窗口高度 = 0;
int 窗口中心X = 0;
int 窗口中心Y = 0;

ImFont* 文本绘制字体 = nullptr;
struct 窗口信息				//窗口信息结构体
{
    HWND 窗口句柄 = nullptr;					//窗口句柄
    LPCSTR 窗口类名 = nullptr;		//窗口类名
    LPCSTR 窗口标题名 = nullptr;		//窗口标题名
    ImVec2 窗口位置 = { 0,0 };					//窗口位置
    ImVec2 窗口尺寸 = { 0,0 };				//窗口尺寸
};
窗口信息 我的窗口;		//透明窗口的窗口信息
窗口信息 游戏窗口;		//游戏窗口的窗口信息

ID3D11Device* g_pd3dDevice = nullptr;
ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
IDXGISwapChain* g_pSwapChain = nullptr;
unsigned int                     g_ResizeWidth = 0, g_ResizeHeight = 0;
ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

void UpdateWindow(); //更新窗口
bool CreateDeviceD3D(HWND hWnd);  //创建D3D设备
void CleanupDeviceD3D();  //清理D3D设备
void CreateRenderTarget();  //创建目标渲染视图
void CleanupRenderTarget();  //清理目标渲染视图
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);  //Win32窗口消息处理函数
ImU32 GetU32(Color _color);
void DrunkenDreamDriver::绘制射线(const float x1, const float y1, const float x2, const float y2, Color color, float thickness)
{
    if (!验证状态)
        return;
    ImGui::GetOverlayDrawList()->AddLine(ImVec2(x1, y1), ImVec2(x2, y2), GetU32(color), thickness);
}
void DrunkenDreamDriver::绘制文本(const float x,const float y, const char* 绘制文本, Color color, bool outline, float fontSize)
{
    if (!验证状态)
        return;
    ImVec2 vec2 = ImVec2(x,y);
    ImVec2 textSize = 文本绘制字体->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, 绘制文本);
    vec2.x -= textSize.x / 2.f;
    if (outline)
    {
        ImGui::GetOverlayDrawList()->AddText(文本绘制字体, fontSize, ImVec2(vec2.x + 1, vec2.y + 1), GetU32(Color(0, 0, 0)), 绘制文本);
        ImGui::GetOverlayDrawList()->AddText(文本绘制字体, fontSize, ImVec2(vec2.x - 1, vec2.y - 1), GetU32(Color(0, 0, 0)), 绘制文本);
        ImGui::GetOverlayDrawList()->AddText(文本绘制字体, fontSize, ImVec2(vec2.x + 1, vec2.y - 1), GetU32(Color(0, 0, 0)), 绘制文本);
        ImGui::GetOverlayDrawList()->AddText(文本绘制字体, fontSize, ImVec2(vec2.x - 1, vec2.y + 1), GetU32(Color(0, 0, 0)), 绘制文本);
    }
    ImGui::GetOverlayDrawList()->AddText(文本绘制字体, fontSize, vec2, GetU32(color), 绘制文本);
}
void DrunkenDreamDriver::绘制空心圆(const float x,const float y, float radius, int numSegments, Color color, float thickness)
{
    if (!验证状态)
        return;
    ImGui::GetOverlayDrawList()->AddCircle(ImVec2(x,y), radius, GetU32(color), numSegments, thickness);
}
void DrunkenDreamDriver::绘制实心圆(const float x, const float y, float radius, int numSegments, Color color)
{
    if (!验证状态)
        return;
    ImGui::GetOverlayDrawList()->AddCircleFilled(ImVec2(x, y), radius, GetU32(color), numSegments);
}
void DrunkenDreamDriver::绘制矩形(const float 左边,const float 顶边,const float 宽度,const float 高度,Color color, float thickness)
{
    if (!验证状态)
        return;
    ImGui::GetOverlayDrawList()->AddRect(ImVec2(左边, 顶边), ImVec2(左边 + 宽度, 顶边 + 高度), GetU32(color), 0, 0, thickness);
}
void DrunkenDreamDriver::绘制实心矩形(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color)
{
    if (!验证状态)
        return;
    ImGui::GetOverlayDrawList()->AddRectFilled(ImVec2(左边, 顶边), ImVec2(左边 + 宽度, 顶边 + 高度), GetU32(color), 0, 0);
}
void UpdateWindow()
{
    POINT Point{};
    RECT Rect{};

    //查找目标窗口
    游戏窗口.窗口句柄 = FindWindowA(游戏窗口.窗口类名, 游戏窗口.窗口标题名);
    if (!游戏窗口.窗口句柄) {
        return;
    }

    //获取目标窗口位置
    GetClientRect(游戏窗口.窗口句柄, &Rect);
    ClientToScreen(游戏窗口.窗口句柄, &Point);

    //更新透明窗口位置和大小
    我的窗口.窗口位置 = 游戏窗口.窗口位置 = ImVec2((float)Point.x, (float)Point.y);
    我的窗口.窗口尺寸 = 游戏窗口.窗口尺寸 = ImVec2((float)Rect.right, (float)Rect.bottom);
    SetWindowPos(我的窗口.窗口句柄, HWND_TOPMOST, (int)我的窗口.窗口位置.x, (int)我的窗口.窗口位置.y, (int)我的窗口.窗口尺寸.x, (int)我的窗口.窗口尺寸.y, SWP_SHOWWINDOW);

    //获取鼠标位置 同步到imgui中
    POINT MousePos;
    GetCursorPos(&MousePos);
    ScreenToClient(我的窗口.窗口句柄, &MousePos);
    ImGui::GetIO().MousePos.x = (float)MousePos.x;
    ImGui::GetIO().MousePos.y = (float)MousePos.y;
    窗口宽度 = Rect.right;
    窗口高度 = Rect.bottom;
    窗口中心X = 窗口宽度 / 2;
    窗口中心Y = 窗口高度 / 2;
    //鼠标穿透
    if (ImGui::GetIO().WantCaptureMouse)
    {
        //如果鼠标在imgui菜单区域中   那就不把他设置成分层窗口
        //printf("WantCaptureMouse=true\n");        //0xfff7ffff 会剩下当前的属性 但是会筛掉WS_EX_LAYERED属性
        SetWindowLong(我的窗口.窗口句柄, GWL_EXSTYLE, GetWindowLong(我的窗口.窗口句柄, GWL_EXSTYLE) & (~WS_EX_LAYERED));
    }
    else
    {
        //如果不鼠标在imgui菜单区域中  那就把他设置成分层窗口
        //printf("WantCaptureMouse=false\n");
        SetWindowLong(我的窗口.窗口句柄, GWL_EXSTYLE, GetWindowLong(我的窗口.窗口句柄, GWL_EXSTYLE) | WS_EX_LAYERED);
    }
}
//创建D3D设备
bool CreateDeviceD3D(HWND hWnd)
{
    // Setup swap chain
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    //createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED) // Try high-performance WARP software driver if hardware is not available.
        res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

//清理D3D设备
void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

//创建目标渲染视图
void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

//清理目标渲染视图
void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

//Win32窗口消息处理函数
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_CREATE:
    {
        MARGINS Margin = { -1 };
        DwmExtendFrameIntoClientArea(hWnd, &Margin);
        break;
    }
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_ResizeWidth = (UINT)LOWORD(lParam); // Queue resize
        g_ResizeHeight = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}
ImU32 GetU32(Color _color)
{
    return ((_color[3] & 0xff) << 24) + ((_color[2] & 0xff) << 16) + ((_color[1] & 0xff) << 8) + (_color[0] & 0xff);
}
int DrunkenDreamDriver::创建绘制窗口(LPCSTR class_name, LPCSTR title_name, DrunkenDreamDriver::功能回调 Fun, const char* Fontsname, float Fonts_size, bool Synclnterval, int Menustyle)
{
    if (!验证状态)
        return 0;
    游戏窗口.窗口类名 = class_name;
    游戏窗口.窗口标题名 = title_name;

    WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"Tensor", nullptr };
    ::RegisterClassExW(&wc);
    我的窗口.窗口句柄 = ::CreateWindowExW(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
        wc.lpszClassName, L"Tensor", WS_POPUP, 100, 100, 1280, 800, nullptr, nullptr, wc.hInstance, nullptr);


    if (!CreateDeviceD3D(我的窗口.窗口句柄))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(我的窗口.窗口句柄, SW_SHOWDEFAULT);
    ::UpdateWindow(我的窗口.窗口句柄);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    //菜单样式
    if (Menustyle == 0) { ImGui::StyleColorsDark(); }
    if (Menustyle == 1) { ImGui::StyleColorsClassic(); }
    if (Menustyle == 2) { ImGui::StyleColorsLight(); }
    if (Menustyle == 3) { ImGui::典雅风格(); }
    if (Menustyle == 4) { ImGui::暗紫色(); }
    ImGui_ImplWin32_Init(我的窗口.窗口句柄);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);
    ImFontConfig f_cfg1;
    f_cfg1.FontDataOwnedByAtlas = false;
    ImFont* font = io.Fonts->AddFontFromMemoryTTF((void*)自定义字体数据, 自定义字体大小, 25.0f, &f_cfg1, io.Fonts->GetGlyphRangesChineseSimplifiedCommon());

    ImFontConfig f_cfg2;
    f_cfg2.FontDataOwnedByAtlas = false;
    文本绘制字体 = io.Fonts->AddFontFromFileTTF(Fontsname, Fonts_size, &f_cfg2, io.Fonts->GetGlyphRangesChineseSimplifiedCommon());
    ImVec4 clear_color = ImVec4(0.f, 0.f, 0.f, 0.f);
    bool done = false;
    while (!done)
    {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            exit(0);
        //更新窗口
        UpdateWindow();
        if (g_ResizeWidth != 0 && g_ResizeHeight != 0)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
            g_ResizeWidth = g_ResizeHeight = 0;
            CreateRenderTarget();
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        {
            Fun(); //自定义...绘制区
        }
        ImGui::Render();
        const float clear_color_with_alpha[4] = { clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        if (Synclnterval)
        {
            g_pSwapChain->Present(1, 0);
        }
        else
        {
            g_pSwapChain->Present(0, 0);
        }

    }

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(我的窗口.窗口句柄);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}
bool DrunkenDreamDriver::开始绘制(const char* name, bool* p_open, int flags)
{
    if (ImGui::Begin(name, p_open, flags))
        return TRUE;
    return FALSE;
}
void DrunkenDreamDriver::设置窗口透明度(float alpha)
{
    ImGui::SetNextWindowBgAlpha(alpha);
}
bool DrunkenDreamDriver::选择框(const char* label, bool* v)
{
    if (!验证状态)
        return FALSE;
    if (ImGui::Checkbox(label, v))
        return TRUE;
    return FALSE;
}
bool DrunkenDreamDriver::按钮(const char* label)
{
    if (!验证状态)
        return FALSE;
    if (ImGui::Button(label))
        return TRUE;
    return FALSE;
}
void DrunkenDreamDriver::彩色文本(const 颜色转换& col, const char* fmt, ...)
{
    if (!验证状态)
        return;
    va_list args;
    va_start(args, fmt);
    ImGui::TextColoredV(ImVec4(col.x,col.y,col.z,col.w), fmt, args);
    va_end(args);
}
void DrunkenDreamDriver::相同行()
{
    if (!验证状态)
        return;
    ImGui::SameLine();
}
void DrunkenDreamDriver::列表结束()
{
    if (!验证状态)
        return;
    ImGui::EndTable();
}
bool DrunkenDreamDriver::列表开始(const char* str_id, int columns, int flags, float inner_width)
{
    if (!验证状态)
        return FALSE;
    if (ImGui::BeginTable(str_id, columns, flags, ImVec2(0.0f, 0.0f), inner_width))
        return TRUE;
    return FALSE;
}
bool DrunkenDreamDriver::列表换行()
{
    if (!验证状态)
        return FALSE;
    if (ImGui::TableNextColumn())
        return TRUE;
    return FALSE;
}
bool DrunkenDreamDriver::选择列表(const char* label, int* current_item, const char* const items[], int items_count, int popup_max_height_in_items)
{
    if (!验证状态)
        return FALSE;
    if (ImGui::Combo(label, current_item, items, items_count, popup_max_height_in_items))
        return TRUE;
    return FALSE;
}
bool DrunkenDreamDriver::选择列表(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items)
{
    if (!验证状态)
        return FALSE;
    if (ImGui::Combo(label, current_item, items_separated_by_zeros, popup_max_height_in_items))
        return TRUE;
    return FALSE;
}
void TextV(const char* fmt, va_list args)
{

    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return;

    const char* text, * text_end;
    ImFormatStringToTempBufferV(&text, &text_end, fmt, args);
    ImGui::TextEx(text, text_end, ImGuiTextFlags_NoWidthForLargeClippedText);
}
void DrunkenDreamDriver::文本(const char* fmt, ...)
{
    if (!验证状态)
        return;
    va_list args;
    va_start(args, fmt);
    TextV(fmt, args);
    va_end(args);
}
bool DrunkenDreamDriver::整数滑动条(const char* label, int* v, int v_min, int v_max, const char* format, int flags)
{
    if (!验证状态)
        return FALSE;
    return ImGui::SliderScalar(label, ImGuiDataType_S32, v, &v_min, &v_max, format, flags);
}
bool DrunkenDreamDriver::小数滑动条(const char* label, float* v, float v_min, float v_max, const char* format, int flags)
{
    if (!验证状态)
        return FALSE;
    return ImGui::SliderScalar(label, ImGuiDataType_Float, v, &v_min, &v_max, format, flags);
}
bool DrunkenDreamDriver::单选框(const char* label, int* v, int v_button)
{
    if (!验证状态)
        return FALSE;
    return ImGui::RadioButton(label, v, v_button);
}
void DrunkenDreamDriver::结束绘制()
{
    ImGui::End();
}

void DrunkenDreamDriver::黑色风格()
{
    if (!验证状态)
        return;
    ImGui::StyleColorsDark();
}
void DrunkenDreamDriver::经典风格()
{
    if (!验证状态)
        return;
    ImGui::StyleColorsClassic();
}
void DrunkenDreamDriver::白色风格()
{
    if (!验证状态)
        return;
    ImGui::StyleColorsLight();
}
void DrunkenDreamDriver::典雅风格()
{
    if (!验证状态)
        return;
    ImGui::典雅风格();
}
void DrunkenDreamDriver::暗紫色风格()
{
    if (!验证状态)
        return;
    ImGui::暗紫色();
}