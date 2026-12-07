#pragma once
#include <ntifs.h>
#include "ForceDelete.h"//定义强删保护
#include <ntddk.h>
#include <windef.h>
#include <intrin.h>
#include <ntimage.h>
#include <wdm.h>
//LARGE_INTEGER Cookie2 = { 0 };

/*
#define COMM_Mouseemulation            0x5547     //鼠标回调
#define COMM_Keyboardemulation         0x6097    //键盘回调
#define COMM_Judgmentloading           0x9975     //是否加载
#define COMM_Servicename               0x3227     //取服务名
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
*/

// 定义驱动设备名
#define DEVICE_NAME				L"\\Device\\DrunkenDYdaasdSKPA"
#define LINK_NAME	        L"\\DosDevices\\DrunkenDYdaasdSKPA"

// 定义通讯码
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
#define DrunkenDream_ReadPhyAddress                CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9877, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define DrunkenDream_WritePhyAddress               CTL_CODE(FILE_DEVICE_UNKNOWN, 0x4698, METHOD_BUFFERED, FILE_ANY_ACCESS)





#define ToRva(address, offset) address + (INT32)((*(INT32*)(address + offset) + offset) + sizeof(INT32))
#define ToLower(cChar) ((cChar >= 'A' && cChar <= 'Z') ? (cChar + 32) : cChar)

typedef struct _Driver {
	ULONG flag;
	ULONG pid;
	ULONG64 address;
	ULONG64 buffer;
	ULONG size;
} Driver, * PDriver;


typedef struct SearchSignCodeInfo {
	ULONG64 ProcessId;
	ULONG64 Address;
	ULONG64 Size;
	ULONG64 Buffer;
	ULONG64 Type;
	ULONG64 Code;
} _SearchSignCodeInfo, * PSearchSignCodeInfo;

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

typedef struct _DrKernelInjct {
	ULONG	ProcessId;
	BYTE DLLpath[0];
}DrKernelInjct, * PDrKernelInjct;

#pragma pack(4)




NTSTATUS HideProcess(IN ULONG ProcessID);//隐藏进程
NTSTATUS Inject_DLL(IN ULONG ProcessPid, IN  PVOID DLLAddress, IN ULONG DLLLength);//注入
NTKERNELAPI	NTSTATUS	PsLookupProcessByProcessId(_In_ HANDLE ProcessId, _Outptr_ PEPROCESS* Process);//修改进程PID的
NTSTATUS WindowHide(IN HWND hwnd);
NTSTATUS FeatureCodeSearch(ULONG64 ProcessId, ULONG64 Address, ULONG64 Code, ULONG64 CodeSize, ULONG64 Attribute, ULONG64 Buffer);


//内核函数公开
NTKERNELAPI PVOID  PsGetProcessWow64Process(IN PEPROCESS Process);
NTKERNELAPI PVOID  PsGetProcessPeb(IN PEPROCESS Process);
NTKERNELAPI NTSTATUS MmCopyVirtualMemory(
	PEPROCESS                SourceProcess,
	PVOID                    SourceAddress,
	PEPROCESS                TargetProcess,
	PVOID                    TargetAddress,
	SIZE_T                    BufferSize,
	KPROCESSOR_MODE            PreviousMode,
	PSIZE_T                    ReturnSize
);
NTKERNELAPI CHAR* PsGetProcessImageFileName(PEPROCESS Process);
NTKERNELAPI NTSTATUS RtlCreateUserThread
(
	HANDLE ProcessHandle,
	PSECURITY_DESCRIPTOR SecurityDescriptor,
	BOOLEAN CreateSuspended,
	ULONG StackZeroBits,
	SIZE_T StackReserve,
	SIZE_T StackCommit,
	PVOID startAddress,
	PVOID StartParameter,
	PHANDLE ThreadHandle,
	PVOID ClientID
);


//提权
UNICODE_STRING NAME, SYM_NAME;
PDEVICE_OBJECT PDriverObject;
HANDLE ObProtectId;
HANDLE ObHandle;
HANDLE AllHandle;
HANDLE AllProtectId; 
//提权







VOID RemoveProcess(PLIST_ENTRY pList);


#define PROCESS_TERMINATE                  (0x0001)  
#define PROCESS_CREATE_THREAD              (0x0002)  
#define PROCESS_SET_SESSIONID              (0x0004)  
#define PROCESS_VM_OPERATION               (0x0008)  
#define PROCESS_VM_READ                    (0x0010)  
#define PROCESS_VM_WRITE                   (0x0020)  
#define PROCESS_DUP_HANDLE                 (0x0040)  
#define PROCESS_CREATE_PROCESS             (0x0080)  
#define PROCESS_SET_QUOTA                  (0x0100)  
#define PROCESS_SET_INFORMATION            (0x0200)  
#define PROCESS_QUERY_INFORMATION          (0x0400)  
#define PROCESS_SUSPEND_RESUME             (0x0800)  
#define PROCESS_QUERY_LIMITED_INFORMATION  (0x1000)  
#define PROCESS_SET_LIMITED_INFORMATION    (0x2000)  

//-------------------提权
#define PROCESS_TERMINATE                  (0x0001)  
#define PROCESS_CREATE_THREAD              (0x0002)  
#define PROCESS_SET_SESSIONID              (0x0004)  
#define PROCESS_VM_OPERATION               (0x0008)  
#define PROCESS_VM_READ                    (0x0010)  
#define PROCESS_VM_WRITE                   (0x0020)  
#define PROCESS_DUP_HANDLE                 (0x0040)  
#define PROCESS_CREATE_PROCESS             (0x0080)  
#define PROCESS_SET_QUOTA                  (0x0100)  
#define PROCESS_SET_INFORMATION            (0x0200)  
#define PROCESS_QUERY_INFORMATION          (0x0400)  
#define PROCESS_SUSPEND_RESUME             (0x0800)  
#define PROCESS_QUERY_LIMITED_INFORMATION  (0x1000)  
#define PROCESS_SET_LIMITED_INFORMATION    (0x2000)  
//-------------------提权




enum kVar
{
	 bit32 = 0x18,
	 bit64 = 0x28
};



typedef struct _PEB32
{
	UCHAR InheritedAddressSpace;
	UCHAR ReadImageFileExecOptions;
	UCHAR BeingDebugged;
	UCHAR BitField;
	ULONG Mutant;
	ULONG ImageBaseAddress;
	ULONG Ldr;
	ULONG ProcessParameters;
	ULONG SubSystemData;
	ULONG ProcessHeap;
	ULONG FastPebLock;
	ULONG AtlThunkSListPtr;
	ULONG IFEOKey;
	ULONG CrossProcessFlags;
	ULONG UserSharedInfoPtr;
	ULONG SystemReserved;
	ULONG AtlThunkSListPtr32;
	ULONG ApiSetMap;
} PEB32, * PPEB32;
typedef struct _PEB_LDR_DATA32
{
	ULONG Length;
	UCHAR Initialized;
	ULONG SsHandle;
	LIST_ENTRY32 InLoadOrderModuleList;
	LIST_ENTRY32 InMemoryOrderModuleList;
	LIST_ENTRY32 InInitializationOrderModuleList;
} PEB_LDR_DATA32, * PPEB_LDR_DATA32;
typedef struct _LDR_DATA_TABLE_ENTRY32
{
	LIST_ENTRY32 InLoadOrderLinks;
	LIST_ENTRY32 InMemoryOrderLinks;
	LIST_ENTRY32 InInitializationOrderLinks;
	ULONG DllBase;
	ULONG EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING32 FullDllName;
	UNICODE_STRING32 BaseDllName;
	ULONG Flags;
	USHORT LoadCount;
	USHORT TlsIndex;
	LIST_ENTRY32 HashLinks;
	ULONG TimeDateStamp;
} LDR_DATA_TABLE_ENTRY32, * PLDR_DATA_TABLE_ENTRY32;
#pragma pack()
#pragma pack(8)
typedef struct _PEB64
{
	UCHAR InheritedAddressSpace;
	UCHAR ReadImageFileExecOptions;
	UCHAR BeingDebugged;
	UCHAR BitField;
	ULONG64 Mutant;
	ULONG64 ImageBaseAddress;
	ULONG64 Ldr;
	ULONG64 ProcessParameters;
	ULONG64 SubSystemData;
	ULONG64 ProcessHeap;
	ULONG64 FastPebLock;
	ULONG64 AtlThunkSListPtr;
	ULONG64 IFEOKey;
	ULONG64 CrossProcessFlags;
	ULONG64 UserSharedInfoPtr;
	ULONG SystemReserved;
	ULONG AtlThunkSListPtr32;
	ULONG64 ApiSetMap;
} PEB64, * PPEB64;
typedef struct _CURDIR              // 2 elements, 0x18 bytes (sizeof) 
{
	/*0x000*/     struct _UNICODE_STRING DosPath; // 3 elements, 0x10 bytes (sizeof) 
	/*0x010*/     VOID* Handle;
}CURDIR, * PCURDIR;
typedef struct _PEB_LDR_DATA                            // 9 elements, 0x58 bytes (sizeof) 
{
	/*0x000*/     ULONG32      Length;
	/*0x004*/     UINT8        Initialized;
	/*0x005*/     UINT8        _PADDING0_[0x3];
	/*0x008*/     VOID* SsHandle;
	/*0x010*/     struct _LIST_ENTRY InLoadOrderModuleList;           // 2 elements, 0x10 bytes (sizeof) 
	/*0x020*/     struct _LIST_ENTRY InMemoryOrderModuleList;         // 2 elements, 0x10 bytes (sizeof) 
	/*0x030*/     struct _LIST_ENTRY InInitializationOrderModuleList; // 2 elements, 0x10 bytes (sizeof) 
	/*0x040*/     VOID* EntryInProgress;
	/*0x048*/     UINT8        ShutdownInProgress;
	/*0x049*/     UINT8        _PADDING1_[0x7];
	/*0x050*/     VOID* ShutdownThreadId;
}PEB_LDR_DATA, * PPEB_LDR_DATA;
typedef struct _RTL_DRIVE_LETTER_CURDIR // 4 elements, 0x18 bytes (sizeof) 
{
	/*0x000*/     UINT16       Flags;
	/*0x002*/     UINT16       Length;
	/*0x004*/     ULONG32      TimeStamp;
	/*0x008*/     struct _STRING DosPath;             // 3 elements, 0x10 bytes (sizeof) 
}RTL_DRIVE_LETTER_CURDIR, * PRTL_DRIVE_LETTER_CURDIR;
typedef struct _RTL_USER_PROCESS_PARAMETERS                // 37 elements, 0x440 bytes (sizeof) 
{
	/*0x000*/     ULONG32      MaximumLength;
	/*0x004*/     ULONG32      Length;
	/*0x008*/     ULONG32      Flags;
	/*0x00C*/     ULONG32      DebugFlags;
	/*0x010*/     VOID* ConsoleHandle;
	/*0x018*/     ULONG32      ConsoleFlags;
	/*0x01C*/     UINT8        _PADDING0_[0x4];
	/*0x020*/     VOID* StandardInput;
	/*0x028*/     VOID* StandardOutput;
	/*0x030*/     VOID* StandardError;
	/*0x038*/     struct _CURDIR CurrentDirectory;                       // 2 elements, 0x18 bytes (sizeof)   
	/*0x050*/     struct _UNICODE_STRING DllPath;                        // 3 elements, 0x10 bytes (sizeof)   
	/*0x060*/     struct _UNICODE_STRING ImagePathName;                  // 3 elements, 0x10 bytes (sizeof)   
	/*0x070*/     struct _UNICODE_STRING CommandLine;                    // 3 elements, 0x10 bytes (sizeof)   
	/*0x080*/     VOID* Environment;
	/*0x088*/     ULONG32      StartingX;
	/*0x08C*/     ULONG32      StartingY;
	/*0x090*/     ULONG32      CountX;
	/*0x094*/     ULONG32      CountY;
	/*0x098*/     ULONG32      CountCharsX;
	/*0x09C*/     ULONG32      CountCharsY;
	/*0x0A0*/     ULONG32      FillAttribute;
	/*0x0A4*/     ULONG32      WindowFlags;
	/*0x0A8*/     ULONG32      ShowWindowFlags;
	/*0x0AC*/     UINT8        _PADDING1_[0x4];
	/*0x0B0*/     struct _UNICODE_STRING WindowTitle;                    // 3 elements, 0x10 bytes (sizeof)   
	/*0x0C0*/     struct _UNICODE_STRING DesktopInfo;                    // 3 elements, 0x10 bytes (sizeof)   
	/*0x0D0*/     struct _UNICODE_STRING ShellInfo;                      // 3 elements, 0x10 bytes (sizeof)   
	/*0x0E0*/     struct _UNICODE_STRING RuntimeData;                    // 3 elements, 0x10 bytes (sizeof)   
	/*0x0F0*/     struct _RTL_DRIVE_LETTER_CURDIR CurrentDirectores[32];
	/*0x3F0*/     UINT64       EnvironmentSize;
	/*0x3F8*/     UINT64       EnvironmentVersion;
	/*0x400*/     VOID* PackageDependencyData;
	/*0x408*/     ULONG32      ProcessGroupId;
	/*0x40C*/     ULONG32      LoaderThreads;
	/*0x410*/     struct _UNICODE_STRING RedirectionDllName;             // 3 elements, 0x10 bytes (sizeof)   
	/*0x420*/     struct _UNICODE_STRING HeapPartitionName;              // 3 elements, 0x10 bytes (sizeof)   
	/*0x430*/     UINT64* DefaultThreadpoolCpuSetMasks;
	/*0x438*/     ULONG32      DefaultThreadpoolCpuSetMaskCount;
	/*0x43C*/     UINT8        _PADDING2_[0x4];
}RTL_USER_PROCESS_PARAMETERS, * PRTL_USER_PROCESS_PARAMETERS;
typedef struct _DDPEB64
{
	UCHAR InheritedAddressSpace;
	UCHAR ReadImageFileExecOptions;
	UCHAR BeingDebugged;
	UCHAR BitField;
	ULONG64 Mutant;
	ULONG64 ImageBaseAddress;
	PPEB_LDR_DATA Ldr;
	PRTL_USER_PROCESS_PARAMETERS ProcessParameters;
	ULONG64 SubSystemData;
	ULONG64 ProcessHeap;
	ULONG64 FastPebLock;
	ULONG64 AtlThunkSListPtr;
	ULONG64 IFEOKey;
	ULONG64 CrossProcessFlags;
	ULONG64 UserSharedInfoPtr;
	ULONG SystemReserved;
	ULONG AtlThunkSListPtr32;
	ULONG64 ApiSetMap;
} DDPEB64, * DDPPEB64;
typedef struct _PEB_LDR_DATA64
{
	ULONG Length;
	BOOLEAN Initialized;
	ULONG64 SsHandle;
	LIST_ENTRY64 InLoadOrderModuleList;
	LIST_ENTRY64 InMemoryOrderModuleList;
	LIST_ENTRY64 InInitializationOrderModuleList;
	ULONG64 EntryInProgress;
} PEB_LDR_DATA64, * PPEB_LDR_DATA64;
typedef struct _LDR_DATA_TABLE_ENTRY64
{
	LIST_ENTRY64 InLoadOrderLinks;
	LIST_ENTRY64 InMemoryOrderModuleList;
	LIST_ENTRY64 InInitializationOrderModuleList;
	ULONG64 DllBase;
	ULONG64 EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING64 FullDllName;
	UNICODE_STRING64 BaseDllName;
	ULONG Flags;
	USHORT LoadCount;
	USHORT TlsIndex;
	LIST_ENTRY64 HashLinks;
	ULONG64 SectionPointer;
	ULONG CheckSum;
	ULONG TimeDateStamp;
	ULONG64 LoadedImports;
	ULONG64 EntryPointActivationContext;
	ULONG64 PatchInformation;
} LDR_DATA_TABLE_ENTRY64, * PLDR_DATA_TABLE_ENTRY64;
#pragma pack()
typedef struct _LDR_DATA_TABLE_ENTRY
{
	LIST_ENTRY InLoadOrderLinks;
	LIST_ENTRY InMemoryOrderLinks;
	LIST_ENTRY InInitializationOrderLinks;
	PVOID DllBase;
	PVOID EntryPoint;
	union
	{
		ULONG SizeOfImage;
		PVOID dummy01;
	};
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG Flags;
	USHORT LoadCount;
	USHORT TlsIndex;

} LDR_DATA_TABLE_ENTRY, * PLDR_DATA_TABLE_ENTRY;
typedef struct _SYSTEM_THREADS
{
	LARGE_INTEGER  KernelTime;
	LARGE_INTEGER  UserTime;
	LARGE_INTEGER  CreateTime;
	ULONG    WaitTime;
	PVOID    StartAddress;
	CLIENT_ID   ClientID;
	KPRIORITY   Priority;
	KPRIORITY   BasePriority;
	ULONG    ContextSwitchCount;
	ULONG    ThreadState;
	KWAIT_REASON  WaitReason;
	ULONG    Reserved; //Add
}SYSTEM_THREADS, * PSYSTEM_THREADS;
typedef struct _SYSTEM_PROCESSES
{
	ULONG    NextEntryDelta;
	ULONG    ThreadCount;
	ULONG    Reserved[6];
	LARGE_INTEGER  CreateTime;
	LARGE_INTEGER  UserTime;
	LARGE_INTEGER  KernelTime;
	UNICODE_STRING  ProcessName;
	KPRIORITY   BasePriority;
	HANDLE   ProcessId;  //Modify
	HANDLE   InheritedFromProcessId;//Modify
	ULONG    HandleCount;
	ULONG    SessionId;
	ULONG_PTR  PageDirectoryBase;
	VM_COUNTERS VmCounters;
	SIZE_T    PrivatePageCount;//Add
	IO_COUNTERS  IoCounters; //windows 2000 only
	struct _SYSTEM_THREADS Threads[1];
}SYSTEM_PROCESSES, * PSYSTEM_PROCESSES;

typedef struct _SYSTEM_SERVICE_TABLE {
	PVOID       ServiceTableBase;
	PVOID       ServiceCounterTableBase;
	ULONGLONG   NumberOfServices;
	PVOID       ParamTableBase;
} SYSTEM_SERVICE_TABLE, * PSYSTEM_SERVICE_TABLE;
PSYSTEM_SERVICE_TABLE KeServiceDescriptorTable;

typedef struct _KLDR_DATA_TABLE_ENTRY
{
	/* 0x0000 */ struct _LIST_ENTRY InLoadOrderLinks;
	/* 0x0010 */ void* ExceptionTable;
	/* 0x0018 */ unsigned long ExceptionTableSize;
	/* 0x001c */ long Padding_687;
	/* 0x0020 */ void* GpValue;
	/* 0x0028 */ struct _NON_PAGED_DEBUG_INFO* NonPagedDebugInfo;
	/* 0x0030 */ void* dllBase;
	/* 0x0038 */ void* EntryPoint;
	/* 0x0040 */ unsigned long SizeOfImage;
	/* 0x0044 */ long Padding_688;
	/* 0x0048 */ struct _UNICODE_STRING FullDllName;
	/* 0x0058 */ struct _UNICODE_STRING BaseDllName;
	/* 0x0068 */ unsigned long Flags;
	/* 0x006c */ unsigned short LoadCount;
	union
	{
		union
		{
			struct /* bitfield */
			{
				/* 0x006e */ unsigned short SignatureLevel : 4; /* bit position: 0 */
				/* 0x006e */ unsigned short SignatureType : 3; /* bit position: 4 */
				/* 0x006e */ unsigned short Unused : 9; /* bit position: 7 */
			}; /* bitfield */
			/* 0x006e */ unsigned short EntireField;
		}; /* size: 0x0002 */
	} /* size: 0x0002 */ u1;
	/* 0x0070 */ void* SectionPointer;
	/* 0x0078 */ unsigned long CheckSum;
	/* 0x007c */ unsigned long CoverageSectionSize;
	/* 0x0080 */ void* CoverageSection;
	/* 0x0088 */ void* LoadedImports;
	/* 0x0090 */ void* Spare;
	/* 0x0098 */ unsigned long SizeOfImageNotRounded;
	/* 0x009c */ unsigned long TimeDateStamp;
} KLDR_DATA_TABLE_ENTRY, * PKLDR_DATA_TABLE_ENTRY; /* size: 0x00a0 */

// Same as KEYBOARD_INPUT_DATA
struct IOCTL_TRANS_KBD {
	USHORT UnitId;
	USHORT MakeCode;
	USHORT Flags;
	USHORT Reserved;
	ULONG ExtraInformation;
};

// Same as MOUSE_INPUT_DATA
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
typedef struct _HandlerContext
{
	PIO_STACK_LOCATION pIrpStack;
	ULONG uIoControlCode;
	PVOID pIoBuffer;
	ULONG uInSize;
	ULONG uOutSize;
}HandlerContext, * PHandlerContext;
NTSTATUS(NTAPI* pNtQueryVirtualMemory)(HANDLE, PVOID, MEMORY_INFORMATION_CLASS, PVOID, ULONG, PULONG);
NTKERNELAPI PVOID  PsGetProcessWow64Process(PEPROCESS Process);
NTKERNELAPI PVOID  PsGetProcessPeb(PEPROCESS Process);
NTKERNELAPI PLIST_ENTRY  PsLoadedModuleList;
NTKERNELAPI NTSTATUS PsSuspendProcess(PEPROCESS proc);  //暂停进程
NTKERNELAPI NTSTATUS PsResumeProcess(PEPROCESS proc);   //恢复进程
BOOLEAN DeleteRegEditEntry(PUNICODE_STRING RegPath);


NTSTATUS ReadPhysicalAddress(PVOID address, PVOID buffer, SIZE_T size, SIZE_T* BytesTransferred);
NTSTATUS WritePhysicalAddress(PVOID address, PVOID buffer, SIZE_T size, SIZE_T* BytesTransferred);
NTSTATUS GetModuleBase(HANDLE ProcessId, UNICODE_STRING ModuleName, PVOID Buffer);
NTSTATUS WriteMemory(IN ULONG ProcessID, IN  PVOID BaseAddress, IN ULONG Length, IN PVOID Buffer);
NTSTATUS ReadMemory(IN ULONG ProcessID, IN  PVOID BaseAddress, IN ULONG Length, OUT PVOID Buffer);
NTSTATUS ReadMemory_附加(IN ULONG ProcessPid, IN  PVOID BaseAddress, IN ULONG Length, OUT PVOID Buffer);
NTSTATUS WriteMemory_附加(IN ULONG ProcessPid, IN  PVOID BaseAddress, IN ULONG Length, IN PVOID Buffer);
NTSTATUS MmCopy(PEPROCESS targetProcess, PVOID localBuffer, PVOID targetPointer, ULONG64 size, BOOLEAN write);
NTSTATUS MmCopyNew(HANDLE processId, PVOID localBuffer, PVOID targetPointer, ULONG64 size, BOOLEAN write);
NTSTATUS MmRead(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID Buffer);
NTSTATUS MmWrite(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID Buffer);
NTSTATUS CR3_Read(HANDLE ProcessID, PVOID Address, ULONG64 size, PVOID Buffer);
NTSTATUS CR3_Write(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID* Buffer);
NTSTATUS SearchSignCode(ULONG64 ProcessId, PVOID64 SignCode, ULONG32 SignCodeSize, ULONG32 Protect, PVOID64 Address, PVOID64 OutBuffer);
NTSTATUS PauseProcess(ULONG pid);
NTSTATUS ResumeProcess(ULONG pid);
BOOL InjectDll(HANDLE processId, UNICODE_STRING dllPath);


NTSTATUS StartObCallBack();
VOID StopObCallBack();
NTSTATUS SetProtectProcessId(HANDLE ProcessId);



/*
typedef PPEB32(*PsGetProcessWow64ProcessT)(IN PEPROCESS Process);
typedef PPEB64(*PsGetProcessPebT)(IN PEPROCESS Process);
PsGetProcessWow64ProcessT pPsGetProcessWow64ProcessT;
PsGetProcessPebT pPsGetProcessPebT;
*/

