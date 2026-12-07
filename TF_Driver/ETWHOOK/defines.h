#pragma once
#include "headers.hpp"

/* 微软官方文档定义
*   https://docs.microsoft.com/en-us/windows/win32/etw/wnode-header
*/
//typedef struct _WNODE_HEADER
//{
//        ULONG BufferSize;
//        ULONG ProviderId;
//        union {
//                ULONG64 HistoricalContext;
//                struct {
//                        ULONG Version;
//                        ULONG Linkage;
//                };
//        };
//        union {
//                HANDLE KernelHandle;
//                LARGE_INTEGER TimeStamp;
//        };
//        GUID Guid;
//        ULONG ClientContext;
//        ULONG Flags;
//} WNODE_HEADER, * PWNODE_HEADER;

/* 微软文档定义
*   https://docs.microsoft.com/en-us/windows/win32/api/evntrace/ns-evntrace-event_trace_properties
*/
typedef struct _EVENT_TRACE_PROPERTIES
{
        WNODE_HEADER Wnode;
        ULONG BufferSize;
        ULONG MinimumBuffers;
        ULONG MaximumBuffers;
        ULONG MaximumFileSize;
        ULONG LogFileMode;
        ULONG FlushTimer;
        ULONG EnableFlags;
        union {
                LONG AgeLimit;
                LONG FlushThreshold;
        } DUMMYUNIONNAME;
        ULONG NumberOfBuffers;
        ULONG FreeBuffers;
        ULONG EventsLost;
        ULONG BuffersWritten;
        ULONG LogBuffersLost;
        ULONG RealTimeBuffersLost;
        HANDLE LoggerThreadId;
        ULONG LogFileNameOffset;
        ULONG LoggerNameOffset;
} EVENT_TRACE_PROPERTIES, * PEVENT_TRACE_PROPERTIES;

/*
*  这结构是大佬逆向出来的
*/
typedef struct _CKCL_TRACE_PROPERIES : EVENT_TRACE_PROPERTIES
{
        ULONG64 Unknown[3];
        UNICODE_STRING ProviderName;
} CKCL_TRACE_PROPERTIES, * PCKCL_TRACE_PROPERTIES;

/*
*  操作类型
*/
typedef enum _ETWP_TRACE_TYPE
{
        EtwpStartTrace = 1,
        EtwpStopTrace = 2,
        EtwpQueryTrace = 3,
        EtwpUpdateTrace = 4,
        EtwpFlushTrace = 5
}ETWP_TRACE_TYPE;


typedef enum _SYSTEM_INFORMATION_CLASS {
        SystemBasicInformation = 0,
        SystemProcessorInformation = 1,
        SystemPerformanceInformation = 2,
        SystemTimeOfDayInformation = 3,
        SystemPathInformation = 4,
        SystemProcessInformation = 5,
        SystemCallCountInformation = 6,
        SystemDeviceInformation = 7,
        SystemProcessorPerformanceInformation = 8,
        SystemFlagsInformation = 9,
        SystemCallTimeInformation = 10,
        SystemModuleInformation = 11,
        SystemLocksInformation = 12,
        SystemStackTraceInformation = 13,
        SystemPagedPoolInformation = 14,
        SystemNonPagedPoolInformation = 15,
        SystemHandleInformation = 16,
        SystemObjectInformation = 17,
        SystemPageFileInformation = 18,
        SystemVdmInstemulInformation = 19,
        SystemVdmBopInformation = 20,
        SystemFileCacheInformation = 21,
        SystemPoolTagInformation = 22
} SYSTEM_INFORMATION_CLASS;

typedef struct _SYSTEM_MODULE_INFORMATION_ENTRY
{
        HANDLE  Section;
        PVOID  MappedBase;
        PVOID Base;
        ULONG Size;
        ULONG Flags;
        USHORT Index;
        USHORT Unknown;
        USHORT LoadCount;
        USHORT ModuleNameOffset;
        CHAR ImageName[256];
} SYSTEM_MODULE_INFORMATION_ENTRY, * PSYSTEM_MODULE_INFORMATION_ENTRY;
typedef struct _SYSTEM_THREAD_INFORMATION {
    LARGE_INTEGER           KernelTime;
    LARGE_INTEGER           UserTime;
    LARGE_INTEGER           CreateTime;
    ULONG                   WaitTime;
    PVOID                   StartAddress;
    CLIENT_ID               ClientId;
    KPRIORITY               Priority;
    LONG                    BasePriority;
    ULONG                   ContextSwitchCount;
    ULONG                   State;
    KWAIT_REASON            WaitReason;
}SYSTEM_THREAD_INFORMATION, * PSYSTEM_THREAD_INFORMATION;
typedef struct _SYSTEM_PROCESS_INFORMATION
{
    ULONG NextEntryOffset;                  // 指向下一个进程信息结构的偏移量（以字节为单位），若为0则表示当前是最后一个进程
    ULONG NumberOfThreads;                  // 该进程当前拥有的线程数量
    ULONGLONG WorkingSetPrivateSize;        // 进程当前已分配且实际驻留在物理内存中的私有内存总量（自Vista系统起支持）
    ULONG HardFaultCount;                   // 从磁盘而非内存页读取数据时发生的硬错误总数（自Windows 7起支持）
    ULONG NumberOfThreadsHighWatermark;     // 进程在运行过程中任意时刻的峰值线程数量，可用于识别线程管理相关的潜在性能瓶颈
    ULONGLONG CycleTime;                    // 进程中所有线程的CPU周期时间总和
    LARGE_INTEGER CreateTime;               // 进程创建时间（自1601年1月1日起的100纳秒间隔数），系统时区变更时不会更新
    LARGE_INTEGER UserTime;                 // 进程在用户模式下执行的时间（100纳秒间隔数）
    LARGE_INTEGER KernelTime;               // 进程在内核模式下执行的时间（100纳秒间隔数）
    UNICODE_STRING ImageName;               // 进程可执行文件的完整路径名（Unicode字符串）
    KPRIORITY BasePriority;                 // 进程的基础优先级
    HANDLE UniqueProcessId;                 // 进程的唯一标识符（PID）
    HANDLE InheritedFromUniqueProcessId;    // 创建此进程的父进程标识符（注意：该值不会更新，可能错误指向已回收标识符的进程）
    ULONG HandleCount;                      // 进程当前打开的句柄数量
    ULONG SessionId;                        // 进程所属的远程桌面服务会话标识符
    ULONG_PTR UniqueProcessKey;             // 进程的唯一键值（自Vista系统起支持，需要SystemExtendedProcessInformation级别）
    SIZE_T PeakVirtualSize;                 // 进程虚拟内存使用的峰值大小（以字节为单位）
    SIZE_T VirtualSize;                     // 进程当前使用的虚拟内存大小（以字节为单位）
    ULONG PageFaultCount;                   // 进程发生的页面错误总数（该值约每24小时会回绕为0）
    SIZE_T PeakWorkingSetSize;              // 进程工作集的峰值大小（以KB为单位）
    SIZE_T WorkingSetSize;                  // 进程在物理内存中可见的页面数量（这些页面驻留且可直接使用，不会触发页面错误）
    SIZE_T QuotaPeakPagedPoolUsage;         // 进程分页池使用的峰值配额（以字节为单位）
    SIZE_T QuotaPagedPoolUsage;             // 进程当前使用的分页池配额（以字节为单位）
    SIZE_T QuotaPeakNonPagedPoolUsage;      // 进程非分页池使用的峰值配额（以字节为单位）
    SIZE_T QuotaNonPagedPoolUsage;          // 进程当前使用的非分页池配额（以字节为单位）
    SIZE_T PagefileUsage;                   // 进程当前使用的页面文件存储总量（以字节为单位）
    SIZE_T PeakPagefileUsage;               // 进程使用的页面文件存储的最大量（以字节为单位）
    SIZE_T PrivatePageCount;                // 专为进程分配的内存页面数量
    LARGE_INTEGER ReadOperationCount;       // 进程执行的读取操作总数
    LARGE_INTEGER WriteOperationCount;      // 进程执行的写入操作总数
    LARGE_INTEGER OtherOperationCount;      // 进程执行的除读写操作之外的其他I/O操作总数
    LARGE_INTEGER ReadTransferCount;        // 进程在读取操作中传输的总字节数
    LARGE_INTEGER WriteTransferCount;       // 进程在写入操作中传输的总字节数
    LARGE_INTEGER OtherTransferCount;       // 进程在其他操作中传输的总字节数
    SYSTEM_THREAD_INFORMATION Threads[1];   // 进程的线程信息数组（实际大小动态可变，此处仅为占位符）
} SYSTEM_PROCESS_INFORMATION, * PSYSTEM_PROCESS_INFORMATION;

typedef struct _SYSTEM_MODULE_INFORMATION
{ 
        ULONG_PTR ulModuleCount;
        SYSTEM_MODULE_INFORMATION_ENTRY Modules[1];
} SYSTEM_MODULE_INFORMATION, * PSYSTEM_MODULE_INFORMATION;
typedef void(__fastcall* InfinityCallbackPtr)(unsigned long nCallIndex, PVOID* pCallAddress);
typedef __int64 (*HvlGetQpcBiasPtr)();
typedef LONG_PTR(FASTCALL* ObfDereferenceObjectPtr)(PVOID);
typedef LONG_PTR(NTAPI* ObDereferenceObjectPtr)(PVOID);
typedef NTSTATUS(__fastcall* NtOpenProcessPtr)(PHANDLE ProcessHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes, PCLIENT_ID ClientId);
typedef HWND(__fastcall* OriginalNtUserFindWindowEx)(HWND a1, HWND a2, PUNICODE_STRING a3, PUNICODE_STRING a4, ULONG a5);
extern OriginalNtUserFindWindowEx g_NtUserFindWindowExAddr;
typedef HWND(__fastcall* PFN_NTUSERWINDOWFROMPOINT)(POINT Point);
extern PFN_NTUSERWINDOWFROMPOINT g_NtUserWindowFromPoint;

extern PVOID NtUserQueryWindowAddr;
typedef struct _THRDESKHEAD
{
    /* 0x0000 */ void* h;
    /* 0x0008 */ unsigned long cLockObj;
    /* 0x000c */ long Padding_21;
    /* 0x0010 */ struct tagTHREADINFO* pti;
    /* 0x0018 */ struct tagDESKTOP* rpdesk;
    /* 0x0020 */ unsigned char* pSelf;
} THRDESKHEAD, * PTHRDESKHEAD; /* size: 0x0028 */
typedef struct tagWND
{
    struct _THRDESKHEAD head;
}WND, * PWND;
typedef PWND(__fastcall* PFN_VALIDATEHWND)(_In_ HWND hwnd);
extern PFN_VALIDATEHWND g_ValidateHwnd;
typedef NTSTATUS(__fastcall* PObReferenceObjectByHandleWithTag)(
    _In_ HANDLE Handle,
    _In_ ACCESS_MASK DesiredAccess,
    _In_opt_ POBJECT_TYPE ObjectType,
    _In_ KPROCESSOR_MODE AccessMode,
    _In_ ULONG Tag,
    _Out_ PVOID* Object,
    _Out_opt_ POBJECT_HANDLE_INFORMATION HandleInformation
    );
extern PObReferenceObjectByHandleWithTag G_PObReferenceObjectByHandleWithTag;

typedef PVOID(__fastcall* PFN_PspReferenceCidTableEntry)(HANDLE CidHandle, UCHAR ObjectType);
extern PFN_PspReferenceCidTableEntry PspReferenceCidTableEntryAddr;
typedef NTSTATUS(__fastcall* PFN_ZwQuerySystemInformation)(SYSTEM_INFORMATION_CLASS SystemInformationClass, PVOID SystemInformation, ULONG SystemInformationLength, PULONG ReturnLength
    );
extern PFN_ZwQuerySystemInformation ZwQuerySystemInformationaddr;

typedef ULONG64(__fastcall* NtUserGetPointerProprietaryIdPtr)(unsigned int a1,ULONG64 a2);
extern NtUserGetPointerProprietaryIdPtr NtUserGetPointerProprietaryId;

typedef ULONG64(__fastcall* NtUserCreateMenuPtr)();
extern NtUserCreateMenuPtr NtUserCreateMenu;


NTSTATUS GetCsrssSSSDT();
BOOLEAN GetValidateHwnd();
BOOLEAN GetZwQuerySystemInformation();
BOOLEAN GetPspReferenceCidTableEntry();
BOOLEAN GetObReferenceObjectByHandleWithTag();
//typedef struct _GLOBAL_INFORMATION
//{
//        bool DetectThreadTerminated;
//        CLIENT_ID ClientId;
//        InfinityCallbackPtr InfinityCallback;
//        unsigned long BuildNumber;
//        void* SystemCallTable;
//        void* EtwpDebuggerData;
//        void* CkclWmiLoggerContext;
//        void** EtwpDebuggerDataSilo;
//        void** GetCpuClock;
//        PETHREAD DetectThreadObject;
//        unsigned long long OriginalGetCpuClock;
//        unsigned long long HvlpReferenceTscPage;
//        unsigned long long HvlGetQpcBias;
//        unsigned long long HvlpGetReferenceTimeUsingTscPage;
//        unsigned long long HalpPerformanceCounter;
//        unsigned long long HalpOriginalPerformanceCounter;
//        unsigned long long HalpOriginalPerformanceCounterCopy;
//        unsigned long* HalpPerformanceCounterType;
//        unsigned char VmHalpPerformanceCounterType;
//        unsigned long OriginalHalpPerformanceCounterType;
//        unsigned long long OriginalHvlpGetReferenceTimeUsingTscPage;
//        HvlGetQpcBiasPtr  OriginalHvlGetQpcBias;
//}GLOBAL_INFORMATION;
#define 醉梦_调用NTAPI 0x31759