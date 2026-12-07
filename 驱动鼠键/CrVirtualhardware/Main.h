#pragma once
//本驱动程序采用注册表通讯,回调虚拟硬件内核键鼠 防止特定环境下键鼠设备被屏蔽,无任何基础检测点,CRACKER驱动交流群:866207692
#include <ntifs.h>
#include <ntimage.h>

#pragma warning (disable: 4201)

#define COMM_Mouseemulation            0x9795    //鼠标回调
#define COMM_Keyboardemulation         0x5790   //键盘回调
#define COMM_Judgmentloading           0x3468     //是否加载
#define COMM_Servicename               0x6875     //取服务名
// 状态码
#define SUCCESS              0         // 成功
#define FAILURE              1		   // 失败

// 结构体定义
typedef struct _RWMEMDATA                
{
    ULONG64 ProcessId;                   // 进程ID
    ULONG64 Address;                     // 虚拟内存地址
    ULONG64 Size;                        // 大小
    ULONG64 Buffer;                      // 缓冲区
    ULONG64 Type;                        // 类型

}RWMEMDATA, * PRWMEMDATA;

NTSTATUS DriverInit(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
VOID DriverExit(PDRIVER_OBJECT DriverObject);
