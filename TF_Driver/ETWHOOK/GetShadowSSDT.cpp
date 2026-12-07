#include "defines.h"


typedef struct _RTL_PROCESS_MODULE_INFORMATION {
	HANDLE Section;                 // Not filled in
	PVOID MappedBase;
	PVOID ImageBase;
	ULONG ImageSize;
	ULONG Flags;
	USHORT LoadOrderIndex;
	USHORT InitOrderIndex;
	USHORT LoadCount;
	USHORT OffsetToFileName;
	UCHAR  FullPathName[256];
} RTL_PROCESS_MODULE_INFORMATION, * PRTL_PROCESS_MODULE_INFORMATION;

typedef struct _RTL_PROCESS_MODULES {
	ULONG NumberOfModules;
	RTL_PROCESS_MODULE_INFORMATION Modules[1];
} RTL_PROCESS_MODULES, * PRTL_PROCESS_MODULES;






typedef struct _FindCode
{
	UCHAR code[0x200];
	ULONG len;
	int offset;
	ULONG lastAddressOffset;
}FindCode, * PFindCode;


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

typedef struct _PEB_DATA_LDR
{
	ULONG32 Length;
	ULONG32 Initialized;
	PVOID SsHandle;
	LIST_ENTRY InLoadOrderModuleList;
	LIST_ENTRY InMemoryOrderModuleList;
	LIST_ENTRY InInitializationOrderModuleList;
	PVOID EntryInProgress;
	ULONG64 ShutdownInProgress;
	ULONG64 ShutdownThreadId;
}PEB_DATA_LDR, * PPEB_DATA_LDR;


typedef enum _WIN_VERSION {
	WINVER_7 = 0x0611,
	WINVER_8 = 0x0620,
	WINVER_8X = 0x0630,
	WINVER_1X = 0x0A00,
} WIN_VERSION;


// 定义 _SSDTStruct 结构体，此结构体用于表示系统服务描述符表（SSDT）的相关信息
typedef struct _SSDTStruct
{
	// pServiceTable 是一个指向 LONG 类型的指针
	// 它指向系统服务表（Service Table），该表存储了一系列系统服务函数的地址
	// 在 Windows 系统中，系统服务表记录了内核中各种系统调用对应的函数入口地址
	// 通过该表，用户模式的程序可以通过系统调用（如 int 2E 或 syscall 指令）来调用内核模式的服务函数
	LONG* pServiceTable;

	// pCounterTable 是一个通用指针（PVOID 类型）
	// 它指向系统服务调用计数器表（Counter Table）
	// 该表用于记录每个系统服务被调用的次数，可用于性能监控和分析等目的
	// 系统通过维护这个计数器表，可以统计不同系统服务的使用频率
	PVOID pCounterTable;

	// 根据编译环境是否为 64 位系统来选择不同的数据类型
	// 在 64 位 Windows 系统（_WIN64 被定义）中，使用 ULONGLONG 类型
	// ULONGLONG 是 64 位无符号整数类型，可表示更大范围的数值
	// 在 32 位 Windows 系统中，使用 ULONG 类型
	// ULONG 是 32 位无符号整数类型
	// NumberOfServices 表示系统服务表中系统服务的数量
	// 它指明了系统服务表中包含多少个系统服务函数的入口地址
#ifdef _WIN64
	ULONGLONG NumberOfServices;
#else
	ULONG NumberOfServices;
#endif

	// pArgumentTable 是一个指向字符类型的指针
	// 它指向系统服务参数表（Argument Table）
	// 该表存储了每个系统服务调用时所需传递的参数信息
	// 不同的系统服务可能需要不同数量和类型的参数，这个表记录了这些参数的相关信息
	PCHAR pArgumentTable;
} SSDTStruct, * PSSDTStruct;

//其他




//删除驱动
typedef struct _NON_PAGED_DEBUG_INFO_
{
	USHORT      Signature;
	USHORT      Flags;
	ULONG       Size;
	USHORT      Machine;
	USHORT      Characteristics;
	ULONG       TimeDateStamp;
	ULONG       CheckSum;
	ULONG       SizeOfImage;
	ULONGLONG   ImageBase;
} NON_PAGED_DEBUG_INFO_, * PNON_PAGED_DEBUG_INFO_;

typedef struct _KLDR_DATA_TABLE_ENTRY {
	LIST_ENTRY InLoadOrderLinks;
	PVOID ExceptionTable;
	ULONG ExceptionTableSize;
	// ULONG padding on IA64
	PVOID GpValue;
	PVOID NonPagedDebugInfo;
	PVOID DllBase;
	PVOID EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG Flags;
	USHORT LoadCount;
	USHORT __Unused5;
	PVOID SectionPointer;
	ULONG CheckSum;
	// ULONG padding on IA64
	PVOID LoadedImports;
	PVOID PatchInformation;
} KLDR_DATA_TABLE_ENTRY, * PKLDR_DATA_TABLE_ENTRY;


// 定义地址类型枚举
typedef enum _ADDRESS_TYPE {
	ADDRESS_TYPE_32BIT,
	ADDRESS_TYPE_64BIT
} ADDRESS_TYPE;

// 统一地址表示结构
typedef union _UNIFIED_ADDRESS {
	ULONG32 Address32;    // 32位地址
	ULONG64 Address64;    // 64位地址
} UNIFIED_ADDRESS, * PUNIFIED_ADDRESS;
//定义 MiProcessLoaderEntry 函数
typedef NTSTATUS(__fastcall* MiProcessLoaderEntry)(PVOID pDriverSection, BOOLEAN bLoad);

// 定义 LDR_DATA_TABLE_ENTRY 结构体
typedef struct _LDR_DATA_TABLE_ENTRYYY {
	LIST_ENTRY InLoadOrderLinks;
	LIST_ENTRY InMemoryOrderLinks;
	LIST_ENTRY InInitializationOrderLinks;
	PVOID DllBase;
	PVOID EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG Flags;
	USHORT LoadCount;
	USHORT TlsIndex;
	PVOID SectionPointer;
	ULONG CheckSum;
	PVOID LoadedImports;
	LIST_ENTRY64 ForwarderLinks;
	LIST_ENTRY64 ServiceTableLinks;
	LIST_ENTRY64 StaticLinks;
	PVOID ContextInformation;
	LARGE_INTEGER LoadTime;
} LDR_DATA_TABLE_ENTRYYY, * P_LDR_DATA_TABLE_ENTRYYY;

typedef struct _PROCESS_PID_HANDLE {

	ULONG64 pid;
	ULONG64 hand;
	ULONG64 zhand;

} PROCESS_PID_HANDLE, * PPROCESS_PID_HANDLE;


typedef struct _HookFunctionArgs
{
	void* target_address;
	void* proxy_function;
	void** origin_function;
	unsigned __int64 current_cr3;
	volatile SHORT statuses;
}HookFunctionArgs, * PHookFunctionArgs;

typedef struct _UnHookFunctionArgs
{
	BOOLEAN unhook_all_functions;
	void* function_to_unhook;
	unsigned __int64 current_cr3;
	volatile SHORT statuses;
}UnHookFunctionArgs, * PUnHookFunctionArgs;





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

typedef struct _PEB_LDR_DATA
{

	ULONG Length;                                                           //0x0
	UCHAR Initialized;                                                      //0x4
	VOID* SsHandle;                                                         //0x8
	LIST_ENTRY InLoadOrderModuleList;                               //0x10
	LIST_ENTRY InMemoryOrderModuleList;                             //0x20
	LIST_ENTRY InInitializationOrderModuleList;                     //0x30
	VOID* EntryInProgress;                                                  //0x40
	UCHAR ShutdownInProgress;                                               //0x48
	VOID* ShutdownThreadId;                                                 //0x50
}PEB_LDR_DATA, * PPEB_LDR_DATA;

typedef struct _PEB
{
	ULONG64 x;
	VOID* Mutant;                                                           //0x8
	VOID* ImageBaseAddress;                                                 //0x10
	PEB_LDR_DATA* Ldr;														 //0x18

}PEB, * PPEB;

typedef struct LDR_DATA_TABLE_ENTRY {

	struct _LIST_ENTRY InLoadOrderLinks;                                    //0x0
	VOID* ExceptionTable;                                                   //0x10
	ULONG ExceptionTableSize;                                               //0x18
	VOID* GpValue;                                                          //0x20
	void* NonPagedDebugInfo;                        //0x28
	VOID* DllBase;                                                          //0x30
	VOID* EntryPoint;                                                       //0x38
	ULONG SizeOfImage;                                                      //0x40
	struct _UNICODE_STRING FullDllName;                                     //0x48
	struct _UNICODE_STRING BaseDllName;                                     //0x58
	ULONG Flags;                                                            //0x68
	USHORT LoadCount;                                                       //0x6c
	union
	{
		USHORT SignatureLevel : 4;                                            //0x6e
		USHORT SignatureType : 3;                                             //0x6e
		USHORT Unused : 9;                                                    //0x6e
		USHORT EntireField;                                                 //0x6e
	} u1;                                                                   //0x6e
	VOID* SectionPointer;                                                   //0x70
	ULONG CheckSum;                                                         //0x78
	ULONG CoverageSectionSize;                                              //0x7c
	VOID* CoverageSection;                                                  //0x80
	VOID* LoadedImports;                                                    //0x88
	VOID* Spare;                                                            //0x90
	ULONG SizeOfImageNotRounded;                                            //0x98
	ULONG TimeDateStamp;                                                    //0x9c
	char padding[0x78];														//兼容WIN7 WIN8


}*PLDR_DATA_TABLE_ENTRY;

typedef NTSTATUS(NTAPI* fn_NtCreateThreadEx)
(
	PHANDLE ThreadHandle,
	ACCESS_MASK DesiredAccess,
	PVOID ObjectAttributes,
	HANDLE ProcessHandle,
	PVOID StartAddress,
	PVOID Parameter,
	ULONG Flags,
	SIZE_T StackZeroBits,
	SIZE_T SizeOfStackCommit,
	SIZE_T SizeOfStackReserve,
	PVOID ByteBuffer);
fn_NtCreateThreadEx NtCreateThreadEx;


typedef struct
{
	PVOID section;
	PVOID MappedBase;
	PVOID ImageBase;
	ULONG ImageSize;
	ULONG Flags;
	USHORT LoadOrderIndex;
	USHORT InitOrderIndex;
	USHORT LoadCount;
	USHORT PathLength;
	char ImageName[MAXIMUM_FILENAME_LENGTH];

}SYSTEM_MODULE, * PSYSTEM_MODULE;






EXTERN_C_START

void NTAPI KeGenericCallDpc(_In_ PKDEFERRED_ROUTINE Routine, PVOID Context);
void NTAPI KeSignalCallDpcDone(_In_ PVOID SystemArgument1);
BOOLEAN NTAPI KeSignalCallDpcSynchronize(_In_ PVOID SystemArgument2);

NTSYSAPI
NTSTATUS
NTAPI
ZwQuerySystemInformation(
	__in SYSTEM_INFORMATION_CLASS SystemInformationClass,
	__out_bcount_opt(SystemInformationLength) PVOID SystemInformation,
	__in ULONG SystemInformationLength,
	__out_opt PULONG ReturnLength
);
NTKERNELAPI PCHAR NTAPI PsGetProcessImageFileName(PEPROCESS Process);

NTSTATUS NTAPI NtQuerySystemInformation(SYSTEM_INFORMATION_CLASS SystemInformationClass, PVOID SystemInformation, ULONG SystemInformationLength, PULONG ReturnLength);

NTSTATUS NTAPI ZwProtectVirtualMemory(
	IN HANDLE ProcessHandle,
	IN OUT PVOID* BaseAddress,
	IN OUT PULONG ProtectSize,
	IN ULONG NewProtect,
	OUT PULONG OldProtect
);
NTSTATUS PsReferenceProcessFilePointer(PEPROCESS Process, PFILE_OBJECT* OutFileObject);
NTKERNELAPI PPEB  NTAPI PsGetProcessPeb(__in PEPROCESS Process);
NTKERNELAPI PVOID NTAPI PsGetProcessWow64Process(_In_ PEPROCESS Process);
NTSTATUS  ObReferenceObjectByName(
	IN PUNICODE_STRING ObjectName,
	IN ULONG Attributes,
	IN PACCESS_STATE PassedAccessState OPTIONAL,
	IN ACCESS_MASK DesiredAccess OPTIONAL,
	IN POBJECT_TYPE ObjectType,
	IN KPROCESSOR_MODE AccessMode,
	IN OUT PVOID ParseContext OPTIONAL,
	OUT PVOID* Object
);

NTSTATUS
MmCopyVirtualMemory(
	IN PEPROCESS FromProcess,
	IN CONST VOID* FromAddress,
	IN PEPROCESS ToProcess,
	OUT PVOID ToAddress,
	IN SIZE_T BufferSize,
	IN KPROCESSOR_MODE PreviousMode,
	OUT PSIZE_T NumberOfBytesCopied
);
void* NTAPI PsGetThreadTeb(PETHREAD Thread);
NTKERNELAPI PVOID NTAPI RtlFindExportedRoutineByName(_In_ PVOID ImageBase, _In_ PCCH RoutineName);


EXTERN_C_END
typedef struct _SYSTEM_MODULEEX
{
	ULONG_PTR Reserved[2];
	PVOID Base;
	ULONG Size;
	ULONG Flags;
	USHORT Index;
	USHORT Unknown;
	USHORT LoadCount;
	USHORT ModuleNameOffset;
	CHAR ImageName[256];
} SYSTEM_MODULEEX, * PSYSTEM_MODULEEX;
typedef struct _SYSTEM_MODULE_INFORMATIONEX
{
	ULONG_PTR ulModuleCount;
	SYSTEM_MODULE Modules[1];
} SYSTEM_MODULE_INFORMATIONEX, * PSYSTEM_MODULE_INFORMATIONEX;
ULONG_PTR searchOtherCodeEX(ULONG_PTR startAdd, ULONG_PTR endAddr, char* code, int offset);
ULONG 获取系统版本号();
// 获取模块基址
BOOLEAN get_module_base_address(const char* name, unsigned long long* addr, unsigned long* size)
{
	unsigned long need_size = 0;
	ZwQuerySystemInformation(SystemModuleInformation, &need_size, 0, &need_size);
	if (need_size == 0) return FALSE;

	const unsigned long tag = 'VMON';
	PSYSTEM_MODULE_INFORMATIONEX sys_mods = (PSYSTEM_MODULE_INFORMATIONEX)ExAllocatePoolWithTag(NonPagedPool, need_size, tag);
	if (sys_mods == 0) return FALSE;

	NTSTATUS status = ZwQuerySystemInformation(SystemModuleInformation, sys_mods, need_size, 0);
	if (!NT_SUCCESS(status))
	{
		ExFreePoolWithTag(sys_mods, tag);
		return FALSE;
	}

	for (unsigned long long i = 0; i < sys_mods->ulModuleCount; i++)
	{
		PSYSTEM_MODULEEX mod = (PSYSTEM_MODULEEX)&sys_mods->Modules[i];
		if (strstr(mod->ImageName, name))
		{
			*addr = (unsigned long long)mod->Base;
			*size = (unsigned long)mod->Size;
			break;
		}
	}

	ExFreePoolWithTag(sys_mods, tag);
	return TRUE;
}

// 模式匹配
BOOLEAN pattern_check(const char* data, const char* pattern, const char* mask)
{
	size_t len = strlen(mask);

	for (size_t i = 0; i < len; i++)
	{
		if (data[i] == pattern[i] || mask[i] == '?')
			continue;
		else
			return FALSE;
	}

	return TRUE;
}
unsigned long long find_pattern(unsigned long long addr, unsigned long size, const char* pattern, const char* mask)
{
	size -= (unsigned long)strlen(mask);

	for (unsigned long i = 0; i < size; i++)
	{
		if (pattern_check((const char*)addr + i, pattern, mask))
			return addr + i;
	}

	return 0;
}
unsigned long long find_pattern_image(unsigned long long addr, const char* pattern, const char* mask)
{
	PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)addr;
	if (dos->e_magic != IMAGE_DOS_SIGNATURE)
		return 0;

	PIMAGE_NT_HEADERS64 nt = (PIMAGE_NT_HEADERS64)(addr + dos->e_lfanew);
	if (nt->Signature != IMAGE_NT_SIGNATURE)
		return 0;

	PIMAGE_SECTION_HEADER section = IMAGE_FIRST_SECTION(nt);

	for (unsigned short i = 0; i < nt->FileHeader.NumberOfSections; i++)
	{
		PIMAGE_SECTION_HEADER p = &section[i];

		if (strstr((const char*)p->Name, ".text") || *(ULONG*)p->Name == 'EGAP')
		{
			unsigned long long res = find_pattern(addr + p->VirtualAddress, p->Misc.VirtualSize, pattern, mask);
			if (res) return res;
		}
	}

	return 0;
}

// 获取导出函数

void* get_system_base_export(const char* module_name, const char* routine_name)
{
	//DbgBreakPoint();
	unsigned long long win32kbase_address = 0;
	unsigned long win32kbase_length = 0;
	get_module_base_address(module_name, &win32kbase_address, &win32kbase_length);
	//DbgPrintEx(0, 0, "[+] %s base address is 0x%llX \n", module_name, win32kbase_address);
	if (MmIsAddressValid((void*)win32kbase_address) == FALSE) return 0;

	return RtlFindExportedRoutineByName((void*)win32kbase_address, routine_name);
}


//----------------------------------------------------------------------------------

// 核心函数：从 NtUserQueryWindow 中提取 ValidateHwnd 地址
PVOID GetValidateHwndFromNtUserQueryWindow(PVOID NtUserQueryWindowAddr)
{
	PUCHAR p = (PUCHAR)NtUserQueryWindowAddr;
	PUCHAR end = p + 0x200;                // 限制扫描范围（通常函数不会超过512字节）
	int callCount = 0;

	while (p < end && MmIsAddressValid(p))
	{
		if (*p == 0xE8)                     // x64 相对 call 指令
		{
			callCount++;
			if (callCount == 2)              // 假设第二个 call 就是 ValidateHwnd
			{
				LONG offset = *(LONG*)(p + 1);   // 有符号32位偏移
				PVOID target = (PVOID)((ULONG64)p + 5 + offset);

				// ---- 可选：特征码验证，确认找到的是 ValidateHwnd ----
				// ValidateHwnd 开头常见特征：48 8B C1 48 85 C0  (mov rax,rcx; test rax,rax)
				PUCHAR code = (PUCHAR)target;
				if (MmIsAddressValid(code) && MmIsAddressValid(code + 4))
				{
					// 匹配前 4 字节 48 8B C1 48
					if (*(UINT32*)code == 0x48C18B48)   // 小端序，对应 48 8B C1 48
					{
						return target;   // 特征匹配成功
					}
				}
				// 特征不匹配，返回 NULL 以防误用
				return NULL;
			}
			p += 5;                         // 跳过整个 call 指令
		}
		else
		{
			p++;
		}
	}
	return NULL;
}

BOOLEAN GetValidateHwnd()
{
	char validateHwndCode[] = { 0x48, 0x83, 0xEC, 0x28, 0x45, 0x33, 0xC0, 0x41, 0x8D, 0x50, 0x01 };

	ULONG_PTR validateHwndAddr = 0;//searchCode("win32kbase.sys", ".text", validateHwndCode, 0);

	if (validateHwndAddr)
	{
		//DbgPrintEx(0, 0, "[g_ValidateHwnd] Found at: %p\n", validateHwndAddr);
		return TRUE;
	}
	else
	{
		//DbgPrintEx(0, 0, "[g_ValidateHwnd] Not found.\n");
		return FALSE;
	}
}



BOOLEAN GetObReferenceObjectByHandleWithTag()
{
	G_PObReferenceObjectByHandleWithTag = ObReferenceObjectByHandleWithTag;

	if (!G_PObReferenceObjectByHandleWithTag)
	{
		return FALSE;
	}

	return TRUE;
}


BOOLEAN GetPspReferenceCidTableEntry()
{

	ULONG BuildNumber = 获取系统版本号();
	static PVOID PspReferenceCidTableEntryadd = NULL;

	UNICODE_STRING unName = { 0 };
	RtlInitUnicodeString(&unName, L"PsLookupProcessByProcessId");
	PUCHAR startFunc = (PUCHAR)MmGetSystemRoutineAddress(&unName);

	if (BuildNumber == 10240) //win10 1507
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****45**488BD848**74*", 0);

		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return NULL;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);
		//DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;



	}

	else if (BuildNumber == 15063) //win10 1703 修复
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****488BD848**74*", 0);
		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return FALSE;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;
		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);
		//DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;
	}
	else if (BuildNumber > 15063 && BuildNumber < 18363)
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****488BD848**74*", 0); //未变
		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return FALSE;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);

		//DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;
	}

	else if (BuildNumber == 18362 || BuildNumber == 18363) //win10 1903 1909 修复 
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****488BD848**74*", 0); //未变
		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return FALSE;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);

		//DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;

	}
	else if (BuildNumber > 18363 && BuildNumber < 19041)
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****488BD848**74*", 0);
		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return FALSE;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);
		////DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;
	}
	else if (BuildNumber == 10586 || BuildNumber == 14393 || BuildNumber == 16299 || BuildNumber == 17134 || BuildNumber == 17763 || BuildNumber == 19041 || BuildNumber == 19042 || BuildNumber == 19043 || BuildNumber == 19044 || BuildNumber == 19045 || BuildNumber == 22000 || BuildNumber == 22621)
	{

		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****48**48**74*", 0);

		if (!PspReferenceCidTableEntryadd)return FALSE;

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);

		if (!nextInstructionAddress)return FALSE;

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);

		if (!relativeOffset)return FALSE;

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);
		//DbgBreakPoint();
		//DbgPrint("[DrunkenDreamTest]PspReferenceCidTableEntry函数的地址是: 0x%p\n", PspReferenceCidTableEntryAddr);
		return TRUE;
	}
	else if (BuildNumber == 22631) //win11 23h2
	{
		PspReferenceCidTableEntryadd = (PVOID)searchOtherCodeEX((ULONG_PTR)startFunc, (ULONG_PTR)(startFunc + 100), "E8****488BD848**74*", 0);
		//DbgPrintEx(0,0,"A\n");

		if (!PspReferenceCidTableEntryadd)return FALSE;
		//DbgPrintEx(0, 0, "B\n");

		PVOID nextInstructionAddress = (PVOID)((ULONG_PTR)PspReferenceCidTableEntryadd + 5);
		//DbgPrintEx(0, 0, "C\n");

		if (!nextInstructionAddress)return FALSE;
		//DbgPrintEx(0, 0, "D\n");

		LONG relativeOffset = *(LONG*)((ULONG_PTR)PspReferenceCidTableEntryadd + 1);
		//DbgPrintEx(0, 0, "E\n");

		if (!relativeOffset)return FALSE;
		//DbgPrintEx(0, 0, "F\n");

		PspReferenceCidTableEntryAddr = (PFN_PspReferenceCidTableEntry)((ULONG_PTR)nextInstructionAddress + relativeOffset);
		//DbgPrintEx(0, 0, "G\n");

		////DbgPrint("PspReferenceCidTableEntry函数的地址是: 0x%p\n", targetAddress);
		return TRUE;

	}

	return FALSE;
}


BOOLEAN GetZwQuerySystemInformation()
{
	UNICODE_STRING unName = { 0 };
	RtlInitUnicodeString(&unName, L"ZwQuerySystemInformation");
	ZwQuerySystemInformationaddr = (PFN_ZwQuerySystemInformation)MmGetSystemRoutineAddress(&unName);

	//DbgBreakPoint();
	if (!ZwQuerySystemInformationaddr)
	{
		return FALSE;
	}
	return TRUE;
}

// 函数功能：获取 NT 内核模块（通常是 ntoskrnl.exe）的基地址和大小
// 参数：
//   pModule：指向 ULONG64 类型的指针，用于存储 NT 内核模块的基地址
//   pSize：指向 ULONG64 类型的指针，用于存储 NT 内核模块的大小
// 返回值：
//   NTSTATUS 类型的状态码，表示函数执行的结果
NTSTATUS GetNtModuleBaseAndSize(ULONG64* pModule, ULONG64* pSize);
// 函数 SSDTfind 用于查找系统服务描述符表 (SSDT) 的地址，并返回指向 SSDTStruct 结构体的指针
SSDTStruct* SSDTfind()
{
	// 定义一个静态指针 SSDT，用于存储找到的 SSDT 地址
	// 静态变量只会初始化一次，后续调用函数时会保留上次的值
	static SSDTStruct* SSDT = 0;

	// 检查 SSDT 是否已经被找到（即 SSDT 指针是否为空）
	// 如果为空，说明还未找到 SSDT，需要进行查找操作
	if (!SSDT)
	{
#ifndef _WIN64
		// 如果是 x86 系统（32 位系统），执行以下代码
		// 定义一个 UNICODE_STRING 类型的变量 routineName，用于存储要查找的系统例程名称
		UNICODE_STRING routineName;
		// 使用 RtlInitUnicodeString 函数初始化 routineName，将其值设置为 "KeServiceDescriptorTable"
		// KeServiceDescriptorTable 是 Windows 内核中表示系统服务描述符表的符号名称
		RtlInitUnicodeString(&routineName, L"KeServiceDescriptorTable");
		// 使用 MmGetSystemRoutineAddress 函数根据例程名称查找对应的系统例程地址
		// 并将返回的地址强制转换为 SSDTStruct* 类型，存储到 SSDT 指针中
		SSDT = (SSDTStruct*)MmGetSystemRoutineAddress(&routineName);
#else
		// 如果是 x64 系统（64 位系统），执行以下代码
		// 定义一个 ULONG64 类型的变量 kernelSize，用于存储内核模块的大小
		ULONG64 kernelSize;
		// 定义一个 ULONG_PTR 类型的变量 kernelBase，用于存储内核模块的基地址，初始化为 0
		ULONG_PTR kernelBase = 0;
		// 调用 GetNtModuleBaseAndSize 函数获取内核模块的基地址和大小
		// 该函数会将基地址和大小分别存储到 kernelBase 和 kernelSize 变量中
		GetNtModuleBaseAndSize(&kernelBase, &kernelSize);
		// 检查是否成功获取到内核模块的基地址
		// 如果 kernelBase 为 0，表示获取失败，返回 NULL
		if (!kernelBase)
		{
			return NULL;
		}

		// 查找函数的位置
		// 定义一个常量数组 KiSystemServiceStartPattern，存储 KiSystemServiceStart 函数的特征码
		const unsigned char KiSystemServiceStartPattern[] = { 0x8B, 0xF8, 0xC1, 0xEF, 0x07, 0x83, 0xE7, 0x20, 0x25, 0xFF, 0x0F, 0x00, 0x00 };
		// 计算特征码数组的大小
		const ULONG signatureSize = sizeof(KiSystemServiceStartPattern);
		// 定义一个布尔变量 found，用于标记是否找到 KiSystemServiceStart 函数，初始化为 FALSE
		BOOLEAN found = FALSE;
		// 定义一个 ULONG 类型的变量 KiSSSOffset，用于记录 KiSystemServiceStart 函数相对于内核基地址的偏移量
		ULONG KiSSSOffset;
		// 遍历内核模块的内存区域，查找特征码
		for (KiSSSOffset = 0; KiSSSOffset < kernelSize - signatureSize; KiSSSOffset++)
		{
			// 使用 RtlCompareMemory 函数比较当前位置的内存数据与特征码是否匹配
			// 如果匹配的字节数等于特征码的大小，说明找到了 KiSystemServiceStart 函数
			if (RtlCompareMemory(((unsigned char*)kernelBase + KiSSSOffset), KiSystemServiceStartPattern, signatureSize) == signatureSize)
			{
				// 标记为找到
				found = TRUE;
				// 跳出循环
				break;
			}
		}
		// 检查是否找到 KiSystemServiceStart 函数
		// 如果未找到，返回 NULL
		if (!found)
			return NULL;

		// 在找到 KiSystemServiceStart 函数后，继续查找 KeServiceDescriptorTable 的地址
		// 计算地址，从 KiSystemServiceStart 函数特征码之后开始
		ULONG_PTR address = kernelBase + KiSSSOffset + signatureSize;
		// 定义一个 LONG 类型的变量 relativeOffset，用于存储相对偏移量，初始化为 0
		LONG relativeOffset = 0;
		// 检查当前地址处的指令是否为 "lea r10, KeServiceDescriptorTable" 的指令模式
		// 即检查前三个字节是否为 0x4c, 0x8d, 0x15
		if ((*(unsigned char*)address == 0x4c) &&
			(*(unsigned char*)(address + 1) == 0x8d) &&
			(*(unsigned char*)(address + 2) == 0x15))
		{
			// 如果匹配，将地址向后移动 7 个字节
			address += 7;
			// 从该地址处读取 4 个字节的相对偏移量
			relativeOffset = *(LONG*)(address + 3);
		}
		// 检查相对偏移量是否为 0
		// 如果为 0，说明未找到有效的相对偏移量，返回 NULL
		if (relativeOffset == 0)
			return NULL;

		// 根据计算得到的地址和相对偏移量，计算 KeServiceDescriptorTable 的地址
		// 并将其强制转换为 SSDTStruct* 类型，存储到 SSDT 指针中
		SSDT = (SSDTStruct*)(address + relativeOffset + 7);
#endif
	}
	// 返回找到的 SSDT 地址
	return SSDT;
}


// 函数 SSDTfind 用于查找系统服务描述符表 (SSDT) 的地址，并返回指向 SSDTStruct 结构体的指针
SYSTEM_SERVICE_TABLE* SSSDTfind()
{
	// 定义一个静态指针 SSDT，用于存储找到的 SSDT 地址
	// 静态变量只会初始化一次，后续调用函数时会保留上次的值
	static SYSTEM_SERVICE_TABLE* SSDT = 0;

	// 检查 SSDT 是否已经被找到（即 SSDT 指针是否为空）
	// 如果为空，说明还未找到 SSDT，需要进行查找操作
	if (!SSDT)
	{
#ifndef _WIN64
		// 如果是 x86 系统（32 位系统），执行以下代码
		// 定义一个 UNICODE_STRING 类型的变量 routineName，用于存储要查找的系统例程名称
		UNICODE_STRING routineName;
		// 使用 RtlInitUnicodeString 函数初始化 routineName，将其值设置为 "KeServiceDescriptorTable"
		// KeServiceDescriptorTable 是 Windows 内核中表示系统服务描述符表的符号名称
		RtlInitUnicodeString(&routineName, L"KeServiceDescriptorTable");
		// 使用 MmGetSystemRoutineAddress 函数根据例程名称查找对应的系统例程地址
		// 并将返回的地址强制转换为 SSDTStruct* 类型，存储到 SSDT 指针中
		SSDT = (SYSTEM_SERVICE_TABLE*)MmGetSystemRoutineAddress(&routineName);
#else
		// 如果是 x64 系统（64 位系统），执行以下代码
		// 定义一个 ULONG64 类型的变量 kernelSize，用于存储内核模块的大小
		unsigned long long kernelSize;
		// 定义一个 ULONG_PTR 类型的变量 kernelBase，用于存储内核模块的基地址，初始化为 0
		unsigned long long kernelBase = 0;
		// 调用 GetNtModuleBaseAndSize 函数获取内核模块的基地址和大小
		// 该函数会将基地址和大小分别存储到 kernelBase 和 kernelSize 变量中
		GetNtModuleBaseAndSize(&kernelBase, &kernelSize);
		// 检查是否成功获取到内核模块的基地址
		// 如果 kernelBase 为 0，表示获取失败，返回 NULL
		if (!kernelBase)
		{
			return NULL;
		}

		// 查找函数的位置
		// 定义一个常量数组 KiSystemServiceStartPattern，存储 KiSystemServiceStart 函数的特征码
		const unsigned char KiSystemServiceStartPattern[] = { 0x8B, 0xF8, 0xC1, 0xEF, 0x07, 0x83, 0xE7, 0x20, 0x25, 0xFF, 0x0F, 0x00, 0x00 };
		// 计算特征码数组的大小
		const unsigned long signatureSize = sizeof(KiSystemServiceStartPattern);
		// 定义一个布尔变量 found，用于标记是否找到 KiSystemServiceStart 函数，初始化为 FALSE
		BOOLEAN found = FALSE;
		// 定义一个 ULONG 类型的变量 KiSSSOffset，用于记录 KiSystemServiceStart 函数相对于内核基地址的偏移量
		unsigned long KiSSSOffset;
		// 遍历内核模块的内存区域，查找特征码
		for (KiSSSOffset = 0; KiSSSOffset < kernelSize - signatureSize; KiSSSOffset++)
		{
			// 使用 RtlCompareMemory 函数比较当前位置的内存数据与特征码是否匹配
			// 如果匹配的字节数等于特征码的大小，说明找到了 KiSystemServiceStart 函数
			if (RtlCompareMemory(((unsigned char*)kernelBase + KiSSSOffset), KiSystemServiceStartPattern, signatureSize) == signatureSize)
			{
				// 标记为找到
				found = TRUE;
				// 跳出循环
				break;
			}
		}
		// 检查是否找到 KiSystemServiceStart 函数
		// 如果未找到，返回 NULL
		if (!found)
			return NULL;

		// 在找到 KiSystemServiceStart 函数后，继续查找 KeServiceDescriptorTable 的地址
		// 计算地址，从 KiSystemServiceStart 函数特征码之后开始
		unsigned long long address = kernelBase + KiSSSOffset + signatureSize;
		// DbgPrint("[DrunkenDreamTest]KiSystemServiceStart获取成功:%p", address);
		 //DbgBreakPoint();
		 // 定义一个 LONG 类型的变量 relativeOffset，用于存储相对偏移量，初始化为 0
		long relativeOffset = 0;
		// 遍历查找 lea r11, [nt!KeServiceDescriptorTableShadow] 指令
		for (unsigned long long i = 0; i < 100; i++) { // 假设最多查找 100 个字节
			unsigned long long currentAddress = address + i;
			// 检查当前地址处的指令是否为 "lea r11,[nt!KeServiceDescriptorTableShadow" 的指令模式
			// 即检查前三个字节是否为 0x4c, 0x8d, 0x1d
			if ((*(unsigned char*)currentAddress == 0x4c) &&
				(*(unsigned char*)(currentAddress + 1) == 0x8d) &&
				(*(unsigned char*)(currentAddress + 2) == 0x1d))
			{
				// 提取相对偏移量，相对偏移量紧跟在操作码之后，占 4 个字节
				relativeOffset = *(long*)(currentAddress + 3);

				// 根据计算得到的地址和相对偏移量，计算 KeServiceDescriptorTableShadow 的地址
				// 并将其强制转换为 SSDTStruct* 类型，存储到 SSDT 指针中

				SSDT = (SYSTEM_SERVICE_TABLE*)(currentAddress + 7 + relativeOffset);
				break;
			}
		}

		// 检查相对偏移量是否为 0
		// 如果为 0，说明未找到有效的相对偏移量，返回 NULL
		if (relativeOffset == 0) {
			return NULL;
		}
#endif
		// 返回找到的 KeServiceDescriptorTableShadow 地址
		return SSDT;

	}
}
ULONG GetThreadModeOffset()
{
	static int offset = 0;
	if (offset) return offset;

	UNICODE_STRING funcName = { 0 };
	RtlInitUnicodeString(&funcName, L"ExGetPreviousMode");
	PUCHAR func = (PUCHAR)MmGetSystemRoutineAddress(&funcName);
	if (func == NULL) return 0;
	PUCHAR temp = func;

	for (int i = 10; i < 50; i++)
	{
		if (temp[i] == 0xC3)
		{
			if (temp[i + 1] == 0x90 || temp[i + 1] == 0x0 || temp[i + 1] == 0xcc)
			{
				temp += i;
				break;
			}
		}
	}

	if (temp != func)
	{
		temp -= 4;
		offset = *(PULONG)temp;
	}

	return offset;
}

BOOLEAN SetThreadMode(PETHREAD thread, MODE newMode, MODE* oldMode)
{
	ULONG offset = GetThreadModeOffset();
	if (offset == 0) return FALSE;

	MODE mode = (MODE) * ((PUCHAR)thread + offset);
	*((PUCHAR)thread + offset) = newMode;
	if (oldMode) *oldMode = mode;
	return TRUE;
}





// 函数功能：获取 NT 内核模块（通常是 ntoskrnl.exe）的基地址和大小
// 参数：
//   pModule：指向 ULONG64 类型的指针，用于存储 NT 内核模块的基地址
//   pSize：指向 ULONG64 类型的指针，用于存储 NT 内核模块的大小
// 返回值：
//   NTSTATUS 类型的状态码，表示函数执行的结果
NTSTATUS GetNtModuleBaseAndSize(ULONG64* pModule, ULONG64* pSize)
{
	// 检查传入的指针是否为 NULL
	// 如果 pModule 或 pSize 为 NULL，说明调用者传入的参数无效，返回 STATUS_UNSUCCESSFUL 表示操作失败
	if (pModule == NULL || pSize == NULL) return STATUS_UNSUCCESSFUL;

	// 定义一个变量 BufferSize 用于指定分配内存的大小
	// PAGE_SIZE * 64 表示分配 64 页的内存空间，PAGE_SIZE 是系统定义的页面大小常量
	ULONG BufferSize = PAGE_SIZE * 64;

	// 使用 ExAllocatePool 函数从分页内存池中分配指定大小的内存
	// PagedPool 表示从分页内存池中分配，这意味着分配的内存可以被交换到磁盘上
	// 分配的内存地址存储在 Buffer 指针中
	PVOID Buffer = ExAllocatePool(PagedPool, BufferSize);

	// 定义一个变量 ReturnLength 用于存储 ZwQuerySystemInformation 函数实际返回的数据长度
	ULONG ReturnLength;

	// 调用 ZwQuerySystemInformation 函数查询系统模块信息
	// SystemModuleInformation 表示查询系统中所有加载模块的信息
	// Buffer 是用于存储查询结果的缓冲区
	// BufferSize 是缓冲区的大小
	// &ReturnLength 是用于接收实际返回数据长度的指针
	NTSTATUS Status = ZwQuerySystemInformation(SystemModuleInformation,
		Buffer,
		BufferSize,
		&ReturnLength
	);

	// 检查 ZwQuerySystemInformation 函数的返回状态是否为 STATUS_INFO_LENGTH_MISMATCH
	// 该状态码表示提供的缓冲区大小不足以容纳查询结果
	if (Status == STATUS_INFO_LENGTH_MISMATCH) {
		// 如果缓冲区大小不足，释放之前分配的内存
		ExFreePool(Buffer);
		// 返回 STATUS_INFO_LENGTH_MISMATCH 状态码，表示需要更大的缓冲区
		return STATUS_INFO_LENGTH_MISMATCH;
	}

	// 定义一个 PRTL_PROCESS_MODULES 类型的指针 Modules，用于指向存储系统模块信息的结构体
	PRTL_PROCESS_MODULES            Modules;
	// 定义一个 PRTL_PROCESS_MODULE_INFORMATION 类型的指针 ModuleInfo，用于指向第一个模块的信息
	PRTL_PROCESS_MODULE_INFORMATION ModuleInfo;

	// 将分配的内存缓冲区强制转换为 PRTL_PROCESS_MODULES 类型，并赋值给 Modules 指针
	Modules = (PRTL_PROCESS_MODULES)Buffer;
	// 获取 Modules 结构体中第一个模块的信息，并将其地址赋值给 ModuleInfo 指针
	ModuleInfo = &(Modules->Modules[0]);

	// 将第一个模块（通常是 NT 内核模块 ntoskrnl.exe）的基地址存储到 pModule 指针所指向的内存位置
	*pModule = (ULONG64)ModuleInfo->ImageBase;
	// 将第一个模块的大小存储到 pSize 指针所指向的内存位置
	*pSize = ModuleInfo->ImageSize;

	// 释放之前分配的内存，避免内存泄漏
	ExFreePool(Buffer);

	// 返回 ZwQuerySystemInformation 函数的执行状态码
	return Status;
}


#define DEREF( name )*(UINT_PTR *)(name)
#define DEREF_64( name )*(unsigned __int64 *)(name)
#define DEREF_32( name )*(unsigned long *)(name)
#define DEREF_16( name )*(unsigned short *)(name)
#define DEREF_8( name )*(UCHAR *)(name)

ULONG_PTR GetProcAddressR(ULONG_PTR hModule, const char* lpProcName, BOOLEAN x64Module)
{
	UINT_PTR uiLibraryAddress = 0;
	ULONG_PTR fpResult = NULL;

	if (hModule == NULL)
		return NULL;

	// a module handle is really its base address
	uiLibraryAddress = (UINT_PTR)hModule;

	__try
	{
		UINT_PTR uiAddressArray = 0;
		UINT_PTR uiNameArray = 0;
		UINT_PTR uiNameOrdinals = 0;
		PIMAGE_NT_HEADERS32 pNtHeaders32 = NULL;
		PIMAGE_NT_HEADERS64 pNtHeaders64 = NULL;
		PIMAGE_DATA_DIRECTORY pDataDirectory = NULL;
		PIMAGE_EXPORT_DIRECTORY pExportDirectory = NULL;

		// get the VA of the modules NT Header
		pNtHeaders32 = (PIMAGE_NT_HEADERS32)(uiLibraryAddress + ((PIMAGE_DOS_HEADER)uiLibraryAddress)->e_lfanew);
		pNtHeaders64 = (PIMAGE_NT_HEADERS64)(uiLibraryAddress + ((PIMAGE_DOS_HEADER)uiLibraryAddress)->e_lfanew);
		if (x64Module)
		{
			pDataDirectory = (PIMAGE_DATA_DIRECTORY)&pNtHeaders64->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
		}
		else
		{
			pDataDirectory = (PIMAGE_DATA_DIRECTORY)&pNtHeaders32->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
		}


		// get the VA of the export directory
		pExportDirectory = (PIMAGE_EXPORT_DIRECTORY)(uiLibraryAddress + pDataDirectory->VirtualAddress);

		// get the VA for the array of addresses
		uiAddressArray = (uiLibraryAddress + pExportDirectory->AddressOfFunctions);

		// get the VA for the array of name pointers
		uiNameArray = (uiLibraryAddress + pExportDirectory->AddressOfNames);

		// get the VA for the array of name ordinals
		uiNameOrdinals = (uiLibraryAddress + pExportDirectory->AddressOfNameOrdinals);

		// test if we are importing by name or by ordinal...
		if ((PtrToUlong(lpProcName) & 0xFFFF0000) == 0x00000000)
		{
			// import by ordinal...

			// use the import ordinal (- export ordinal base) as an index into the array of addresses
			uiAddressArray += ((IMAGE_ORDINAL(PtrToUlong(lpProcName)) - pExportDirectory->Base) * sizeof(unsigned long));

			// resolve the address for this imported function
			fpResult = (ULONG_PTR)(uiLibraryAddress + DEREF_32(uiAddressArray));
		}
		else
		{
			// import by name...
			unsigned long dwCounter = pExportDirectory->NumberOfNames;
			while (dwCounter--)
			{
				char* cpExportedFunctionName = (char*)(uiLibraryAddress + DEREF_32(uiNameArray));

				// test if we have a match...
				if (strcmp(cpExportedFunctionName, lpProcName) == 0)
				{
					// use the functions name ordinal as an index into the array of name pointers
					uiAddressArray += (DEREF_16(uiNameOrdinals) * sizeof(unsigned long));

					// calculate the virtual address for the function
					fpResult = (ULONG_PTR)(uiLibraryAddress + DEREF_32(uiAddressArray));

					// finish...
					break;
				}

				// get the next exported function name
				uiNameArray += sizeof(unsigned long);

				// get the next exported function name ordinal
				uiNameOrdinals += sizeof(unsigned short);
			}
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		fpResult = NULL;
	}

	return fpResult;
}


UCHAR charToHex(UCHAR* ch)
{
	unsigned char temps[2] = { 0 };
	for (int i = 0; i < 2; i++)
	{
		if (ch[i] >= '0' && ch[i] <= '9')
		{
			temps[i] = (ch[i] - '0');
		}
		else if (ch[i] >= 'A' && ch[i] <= 'F')
		{
			temps[i] = (ch[i] - 'A') + 0xA;
		}
		else if (ch[i] >= 'a' && ch[i] <= 'f')
		{
			temps[i] = (ch[i] - 'a') + 0xA;
		}
	}
	return ((temps[0] << 4) & 0xf0) | (temps[1] & 0xf);
}




void initFindCodeStruct(PFindCode findCode, PCHAR code, ULONG64 offset, ULONG64 lastAddrOffset)
{

	memset(findCode, 0, sizeof(FindCode));

	findCode->lastAddressOffset = lastAddrOffset;
	findCode->offset = offset;

	PCHAR pTemp = code;
	ULONG64 i = 0;
	for (i = 0; *pTemp != '\0'; i++)
	{
		if (*pTemp == '*' || *pTemp == '?')
		{
			findCode->code[i] = *pTemp;
			pTemp++;
			continue;
		}

		findCode->code[i] = charToHex((UCHAR*)pTemp);
		pTemp += 2;

	}

	findCode->len = i;
}


ULONG64 findAddressByCode(ULONG64 beginAddr, ULONG64 endAddr, PFindCode  findCode, ULONG size)
{
	ULONG64 j = 0;
	LARGE_INTEGER rtna = { 0 };

	for (ULONG64 i = beginAddr; i <= endAddr; i++)
	{
		if (!MmIsAddressValid((PVOID)i))continue;


		for (j = 0; j < size; j++)
		{
			FindCode  fc = findCode[j];
			ULONG64 tempAddress = i;

			UCHAR* code = (UCHAR*)(tempAddress + fc.offset);
			BOOLEAN isFlags = FALSE;

			for (ULONG64 k = 0; k < fc.len; k++)
			{
				if (!MmIsAddressValid((PVOID)(code + k)))
				{
					isFlags = TRUE;
					break;
				}

				if (fc.code[k] == '*' || fc.code[k] == '?') continue;

				if (code[k] != fc.code[k])
				{
					isFlags = TRUE;
					break;
				}
			}

			if (isFlags) break;

		}

		//找到了
		if (j == size)
		{
			rtna.QuadPart = i;
			rtna.LowPart += findCode[0].lastAddressOffset;
			break;
		}

	}

	return rtna.QuadPart;
}



ULONG GetWindowsVersionNumber()
{
	static ULONG gNumber = 0;
	if (gNumber != 0) return gNumber;

	RTL_OSVERSIONINFOW version = { 0 };
	RtlGetVersion(&version);

	if (version.dwMajorVersion <= 6) return 7;

	if (version.dwBuildNumber == 9600)
	{
		gNumber = 8;
	}
	else if (version.dwBuildNumber == 10240)
	{
		gNumber = 1507;
	}
	else if (version.dwBuildNumber == 10586)
	{
		gNumber = 1511;
	}
	else if (version.dwBuildNumber == 14393)
	{
		gNumber = 1607;
	}
	else if (version.dwBuildNumber == 15063)
	{
		gNumber = 1703;
	}
	else if (version.dwBuildNumber == 16299)
	{
		gNumber = 1709;
	}
	else if (version.dwBuildNumber == 17134)
	{
		gNumber = 1803;
	}
	else if (version.dwBuildNumber == 17763)
	{
		gNumber = 1809;
	}
	else if (version.dwBuildNumber == 18362)
	{
		gNumber = 1903;
	}
	else if (version.dwBuildNumber == 18363)
	{
		gNumber = 1909;
	}
	else if (version.dwBuildNumber == 19041)
	{
		gNumber = 2004;
	}
	else if (version.dwBuildNumber == 19042)
	{
		gNumber = 2009;
	}
	else if (version.dwBuildNumber == 19043)
	{
		gNumber = 2011;
	}
	else if (version.dwBuildNumber == 22200)
	{
		gNumber = 2012;
	}
	//DbgPrintEx(0, 0, "gNumber:%d\n", gNumber);

	return gNumber;
}

PEPROCESS FindProcess(char* processName)
{
	PEPROCESS eprocess = NULL;
	KAPC_STATE kapc = { 0 };
	for (int i = 8; i < 0x10000; i += 4)
	{
		PEPROCESS tempProcess = NULL;
		NTSTATUS status = PsLookupProcessByProcessId((HANDLE)i, &tempProcess);
		if (NT_SUCCESS(status))
		{
			char* name = PsGetProcessImageFileName(tempProcess);
			if (name && _stricmp(name, processName) == 0)
			{
				eprocess = tempProcess;
				break;
			}
			ObDereferenceObject(tempProcess);

		}
	}

	return eprocess;
}



void KernelSleep(ULONG ms, BOOLEAN alert)
{
#define DELAY_ONE_MICROSECOND 	(-10)
#define DELAY_ONE_MILLISECOND	(DELAY_ONE_MICROSECOND*1000)
	LARGE_INTEGER my_interval;
	my_interval.QuadPart = DELAY_ONE_MILLISECOND;
	my_interval.QuadPart *= ms;
	KeDelayExecutionThread(KernelMode, alert, &my_interval);
}

LONG SafeSearchString(IN PUNICODE_STRING source, IN PUNICODE_STRING target, IN BOOLEAN CaseInSensitive)
{
	ASSERT(source != NULL && target != NULL);
	if (source == NULL || target == NULL || source->Buffer == NULL || target->Buffer == NULL)
		return STATUS_INVALID_PARAMETER;

	// Size mismatch
	if (source->Length < target->Length)
		return -1;

	USHORT diff = source->Length - target->Length;
	for (USHORT i = 0; i <= (diff / sizeof(WCHAR)); i++)
	{
		if (RtlCompareUnicodeStrings(
			source->Buffer + i,
			target->Length / sizeof(WCHAR),
			target->Buffer,
			target->Length / sizeof(WCHAR),
			CaseInSensitive
		) == 0)
		{
			return i;
		}
	}

	return -1;
}


//特征码搜索
char* CharToUper(char* wstr, BOOLEAN isAllocateMemory)
{
	char* ret = NULL;

	if (isAllocateMemory)
	{
		int len = strlen(wstr) + 2;
		ret = (char*)ExAllocatePool(PagedPool, len);
		memset(ret, 0, len);
		memcpy(ret, wstr, len - 2);
	}
	else
	{
		ret = wstr;
	}

	_strupr(ret);

	return ret;
}

//返回值为模块的大小
ULONG_PTR QuerySysModule(char* MoudleName, _Out_opt_ ULONG_PTR* module)
{
	RTL_PROCESS_MODULES info;
	ULONG retPro = NULL;
	ULONG_PTR moduleSize = 0;



	NTSTATUS ststas = ZwQuerySystemInformation(SystemModuleInformation, &info, sizeof(info), &retPro);
	char* moduleUper = CharToUper(MoudleName, TRUE);

	if (ststas == STATUS_INFO_LENGTH_MISMATCH)
	{
		//申请长度
		ULONG len = retPro + sizeof(RTL_PROCESS_MODULES);
		PRTL_PROCESS_MODULES mem = (PRTL_PROCESS_MODULES)ExAllocatePool(PagedPool, len);
		memset(mem, 0, len);
		ststas = ZwQuerySystemInformation(SystemModuleInformation, mem, len, &retPro);

		if (!NT_SUCCESS(ststas))
		{
			ExFreePool(moduleUper);
			ExFreePool(mem);
			return 0;
		}

		//开始查询

		if (strstr(MoudleName, "ntkrnlpa.exe") || strstr(MoudleName, "ntoskrnl.exe"))
		{
			PRTL_PROCESS_MODULE_INFORMATION ModuleInfo = &(mem->Modules[0]);
			*module = (ULONG_PTR)ModuleInfo->ImageBase;
			moduleSize = ModuleInfo->ImageSize;
		}
		else
		{
			for (int i = 0; i < mem->NumberOfModules; i++)
			{
				PRTL_PROCESS_MODULE_INFORMATION processModule = &mem->Modules[i];
				CharToUper((char*)processModule->FullPathName, FALSE);
				if (strstr((char*)processModule->FullPathName, moduleUper))
				{
					if (module)
					{
						*module = (ULONG_PTR)processModule->ImageBase;

					}

					moduleSize = processModule->ImageSize;

					break;
				}

			}
		}




		ExFreePool(mem);
	}


	ExFreePool(moduleUper);
	return moduleSize;
}


ULONG searchNtCode(char* code, int offset)
{
	FindCode fs[1] = { 0 };
	initFindCodeStruct(&fs[0], code, 0, offset);


	SIZE_T moduleBase = 0;
	ULONG size = QuerySysModule("ntoskrnl.exe", &moduleBase);

	ULONG_PTR func = findAddressByCode(moduleBase, size + moduleBase, fs, 1);

	return func;
}




ULONG searchCode(char* moduleName, char* segmentName, char* code, int offset)
{
	FindCode fs[1] = { 0 };
	initFindCodeStruct(&fs[0], code, 0, offset);
	SIZE_T moduleBase = 0;
	ULONG size = QuerySysModule(moduleName, &moduleBase);

	if (!moduleBase)
	{
		return 0;
	}


	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)moduleBase;

	PIMAGE_NT_HEADERS pNts = (PIMAGE_NT_HEADERS)((PUCHAR)moduleBase + pDos->e_lfanew);

	PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION(pNts);

	PIMAGE_SECTION_HEADER pTemp = NULL;

	for (int i = 0; i < pNts->FileHeader.NumberOfSections; i++)
	{
		char bufName[9] = { 0 };
		memcpy(bufName, pSection->Name, 8);
		if (_stricmp(bufName, segmentName) == 0)
		{
			pTemp = pSection;
			break;
		}
		pSection++;
	}

	if (pTemp)
	{
		moduleBase = pSection->VirtualAddress + moduleBase;
		size = pSection->SizeOfRawData;
	}

	ULONG_PTR func = findAddressByCode(moduleBase, size + moduleBase, fs, 1);

	return func;
}



//------------------------------------------特征码搜索ex版---------------------------------------------//

ULONG_PTR findAddressByCodeEX(ULONG_PTR beginAddr, ULONG_PTR endAddr, PFindCode  findCode, ULONG numbers)
{
	ULONG64 j = 0;
	LARGE_INTEGER rtna = { 0 };

	for (ULONG_PTR i = beginAddr; i <= endAddr; i++)
	{
		if (!MmIsAddressValid((PVOID)i))
		{
			i = i & (~0xfff) + PAGE_SIZE - 1;
			continue;
		}



		for (j = 0; j < numbers; j++)
		{
			FindCode  fc = findCode[j];
			ULONG_PTR tempAddress = i;

			UCHAR* code = (UCHAR*)(tempAddress + fc.offset);
			BOOLEAN isFlags = FALSE;

			for (ULONG_PTR k = 0; k < fc.len; k++)
			{
				if (!MmIsAddressValid((PVOID)(code + k)))
				{
					isFlags = TRUE;
					break;
				}

				if (fc.code[k] == '*' || fc.code[k] == '?') continue;

				if (code[k] != fc.code[k])
				{
					isFlags = TRUE;
					break;
				}
			}

			if (isFlags) break;

		}

		//找到了
		if (j == numbers)
		{
			rtna.QuadPart = i;
			rtna.LowPart += findCode[0].lastAddressOffset;
			break;
		}

	}

	return rtna.QuadPart;
}


UCHAR charToHexEX(UCHAR* ch)
{
	unsigned char temps[2] = { 0 };
	for (int i = 0; i < 2; i++)
	{
		if (ch[i] >= '0' && ch[i] <= '9')
		{
			temps[i] = (ch[i] - '0');
		}
		else if (ch[i] >= 'A' && ch[i] <= 'F')
		{
			temps[i] = (ch[i] - 'A') + 0xA;
		}
		else if (ch[i] >= 'a' && ch[i] <= 'f')
		{
			temps[i] = (ch[i] - 'a') + 0xA;
		}
	}
	return ((temps[0] << 4) & 0xf0) | (temps[1] & 0xf);
}


void initFindCodeStructEX(PFindCode findCode, PCHAR code, ULONG_PTR offset, ULONG_PTR lastAddrOffset)
{

	memset(findCode, 0, sizeof(FindCode));

	findCode->lastAddressOffset = lastAddrOffset;
	findCode->offset = offset;

	PCHAR pTemp = code;
	ULONG_PTR i = 0;
	for (i = 0; *pTemp != '\0'; i++)
	{
		if (*pTemp == '*' || *pTemp == '?')
		{
			findCode->code[i] = *pTemp;
			pTemp++;
			continue;
		}

		findCode->code[i] = charToHexEX((UCHAR*)pTemp);
		pTemp += 2;

	}

	findCode->len = i;
}




ULONG_PTR searchOtherCodeEX(ULONG_PTR startAdd, ULONG_PTR endAddr, char* code, int offset)
{
	FindCode fs[1] = { 0 };
	initFindCodeStructEX(&fs[0], code, 0, offset);


	ULONG_PTR func = findAddressByCodeEX(startAdd, endAddr, fs, 1);

	return func;
}
ULONG 获取系统版本号() {
	ULONG MajorVersion, MinorVersion, BuildNumber;
	UNICODE_STRING CSDVersion;

	// 调用 PsGetVersion 获取操作系统版本信息
	PsGetVersion(&MajorVersion, &MinorVersion, &BuildNumber, &CSDVersion);

	// 返回 BuildNumber
	return BuildNumber;
}


PSYSTEM_SERVICE_TABLE pSSSDT = NULL;
unsigned long long GetSSSDTFunctionAddress(unsigned long long index)
{

	if (pSSSDT == NULL)
	{
		pSSSDT = SSSDTfind();
	}
	if (pSSSDT == NULL) {
		// DbgPrint(" 无法获取 SSSDT 表基地址，SSSDTfind() 返回 NULL.\n");
		return 0;
	}


	unsigned long long W32pServiceTable = 0, qwTemp = 0;
	long dwTemp = 0;
	PSYSTEM_SERVICE_TABLE SSSDT;


	SSSDT = (PSYSTEM_SERVICE_TABLE)((unsigned long long)pSSSDT + sizeof(SYSTEM_SERVICE_TABLE));


	if (SSSDT == NULL) {
		// DbgPrint("[DrunkenDreamTest] 偏移后的 SSSDT 基地址为 NULL，无法继续.\n");
		return 0;
	}

	// 获取 SSSDT 表的基地址
	W32pServiceTable = (unsigned long long)SSSDT->ServiceTableBase;

	// 检查 SSSDT 表基地址是否为 0
	if (W32pServiceTable == 0) {
		// DbgPrint("[DrunkenDreamTest] SSSDT 表基地址为 0，无法继续.\n");
		return 0;
	}

	//DbgPrint("[DrunkenDreamTest]SSSDT 个数:%d.\n", SSSDT->NumberOfServices);
	//DbgPrint("[DrunkenDreamTest]SSSDT 表地址:%llx.\n", W32pServiceTable);
   // DbgPrint("[DrunkenDreamTest]SSSDT索引:%llu.\n", index);

	// 计算 qwTemp
	qwTemp = W32pServiceTable + 4 * (index - 0x1000);

	// 检查指针解引用是否正确
	if ((void*)qwTemp == NULL) {
		// DbgPrint("[DrunkenDreamTest] 计算后的 qwTemp 为 NULL，无法解引用.\n");
		return 0;
	}

	// 解引用 qwTemp
	dwTemp = *(long*)qwTemp;
	//DbgPrint("[DrunkenDreamTest] 解引用后的 dwTemp:%ld.\n", dwTemp);

	// 右移 dwTemp
	dwTemp = dwTemp >> 4;
	//DbgPrint("[DrunkenDreamTest] 右移后的 dwTemp:%ld.\n", dwTemp);

	// 计算最终的 qwTemp
	qwTemp = W32pServiceTable + (long long)dwTemp;
	//DbgBreakPoint();
	// 检查最终的 qwTemp 是否为 NULL
	if (qwTemp != 0) {
		// DbgPrint("[DrunkenDreamTest]SSSDT 函数基地址:%llx.\n", qwTemp);
		return qwTemp;
	}

	return 0;
}

int ReadIndex(ULONG64 addr, int offset)
{
	PUCHAR base = NULL;
	SIZE_T size = PAGE_SIZE;
	NTSTATUS status = ZwAllocateVirtualMemory(NtCurrentProcess(), (PVOID*)&base, 0, &size, MEM_COMMIT, PAGE_READWRITE);

	if (!NT_SUCCESS(status)) return -1;

	ULONG proc = NULL;

	memset(base, 0, size);

	status = MmCopyVirtualMemory(IoGetCurrentProcess(), (const void*)addr, IoGetCurrentProcess(), base, 0x300, UserMode, (PSIZE_T)&proc);

	if (!NT_SUCCESS(status))
	{
		ZwFreeVirtualMemory(NtCurrentProcess(), (PVOID*)&base, &size, MEM_RELEASE);
		return -1;
	}

	//int index = *(int*)(base + 0x4);
	ULONG number = GetWindowsVersionNumber(); 
	//DbgPrintEx(0, 0, "number:%d\n", number);

	int index = 0;
	if (!offset)
	{
		index = *(int*)(base + 0x4);
	}
	else
	{
		if (number != 7)
		{
			index = *(int*)(base + 0x4);
			//DbgPrintEx(0, 0, "index:%d\n", index);

		}
		else
		{
			PUCHAR temp = base + offset;
			for (int i = 0; i < 200; i++)
			{
				if (temp[i] == 0x4C && temp[i + 1] == 0x8B && temp[i + 2] == 0xD1)
				{
					index = *(int*)(temp + i + 4);
					break;
				}
			}
		}
	}

	ZwFreeVirtualMemory(NtCurrentProcess(), (PVOID*)&base, &size, MEM_RELEASE);

	return index;
}

ULONG_PTR GetModuleX64(PEPROCESS Process, PPEB peb, PUNICODE_STRING moudleName, PULONG_PTR sizeImage)
{
	SIZE_T retSize = 0;
	MmCopyVirtualMemory(Process, peb, Process, peb, 0x1, UserMode, &retSize);
	PPEB_LDR_DATA pebldr = peb->Ldr;

	PLIST_ENTRY pList = (PLIST_ENTRY)&pebldr->InLoadOrderModuleList;
	PLDR_DATA_TABLE_ENTRY plistNext = (PLDR_DATA_TABLE_ENTRY)(pList->Flink);

	ULONG_PTR module = 0;

	while (pList != (PLIST_ENTRY)plistNext)
	{
		if (RtlCompareUnicodeString(&plistNext->BaseDllName, moudleName, TRUE) == 0)
		{
			//DbgPrintEx(77, 0, "[hotge]:imageBase = %llx,sizeofimage = %llx,%wZ\r\n", plistNext->DllBase, plistNext->SizeOfImage, &plistNext->BaseDllName);
			module = (ULONG_PTR)plistNext->DllBase;
			if (sizeImage) *sizeImage = plistNext->SizeOfImage;
			break;
		}


		plistNext = (PLDR_DATA_TABLE_ENTRY)plistNext->InLoadOrderLinks.Flink;
	}

	return module;
}

ULONG_PTR GetModuleX86(PEPROCESS Process, PPEB32 peb32, PUNICODE_STRING moudleName, PULONG_PTR sizeImage)
{
	SIZE_T retSize = 0;
	MmCopyVirtualMemory(Process, peb32, Process, peb32, 0x1, UserMode, &retSize);
	PPEB_LDR_DATA32 pebldr = (PPEB_LDR_DATA32)UlongToPtr(peb32->Ldr);

	PLIST_ENTRY32 pList32 = (PLIST_ENTRY32)&pebldr->InLoadOrderModuleList;
	PLDR_DATA_TABLE_ENTRY32 plistNext = (PLDR_DATA_TABLE_ENTRY32)UlongToPtr(pList32->Flink);

	ULONG_PTR module = 0;

	while (pList32 != (PLIST_ENTRY32)plistNext)
	{

		PWCH baseDllName = (PWCH)plistNext->BaseDllName.Buffer;

		UNICODE_STRING uBaseName = { 0 };
		RtlInitUnicodeString(&uBaseName, baseDllName);

		if (RtlCompareUnicodeString(&uBaseName, moudleName, TRUE) == 0)
		{
			//DbgPrintEx(77, 0, "[hotge]:imageBase = %llx,sizeofimage = %llx,%wZ\r\n", plistNext->DllBase, plistNext->SizeOfImage, &uBaseName);
			module = plistNext->DllBase;
			if (sizeImage) *sizeImage = plistNext->SizeOfImage;
			break;
		}


		plistNext = (PLDR_DATA_TABLE_ENTRY32)UlongToPtr(plistNext->InLoadOrderLinks.Flink);
	}

	return module;
}

ULONG_PTR GetModuleR3(HANDLE pid, CHAR* moduleName, PULONG_PTR sizeImage)
{
	if (!moduleName) return 0;

	PEPROCESS Process = NULL;
	KAPC_STATE kApcState = { 0 };
	ULONG_PTR moudule = 0;

	NTSTATUS status = PsLookupProcessByProcessId(pid, &Process);
	if (!NT_SUCCESS(status))
	{
		return 0;
	}

	STRING aModuleName = { 0 };
	RtlInitAnsiString(&aModuleName, moduleName);

	UNICODE_STRING uModuleName = { 0 };
	status = RtlAnsiStringToUnicodeString(&uModuleName, &aModuleName, TRUE);

	if (!NT_SUCCESS(status))
	{
		return 0;
	}


	_wcsupr(uModuleName.Buffer);



	KeStackAttachProcess(Process, &kApcState);

	PPEB peb = PsGetProcessPeb(Process);

	PPEB32 peb32 = (PPEB32)PsGetProcessWow64Process(Process);



	if (peb32)
	{
		moudule = GetModuleX86(Process, peb32, &uModuleName, sizeImage);
	}
	else
	{
		moudule = GetModuleX64(Process, peb, &uModuleName, sizeImage);
	}


	KeUnstackDetachProcess(&kApcState);

	RtlFreeUnicodeString(&uModuleName);

	return moudule;
}



int GetFuncIndexPlus(char* funcName, int subAddr, int offset)
{
	int index = -1;
	PEPROCESS Process = FindProcess("explorer.exe");
	if (Process == NULL) return index;

	ULONG number = GetWindowsVersionNumber();
	char* moudleName = "win32u.dll";
	char* FuncName = funcName;
	ULONG_PTR imageBase = 0;
	ULONG_PTR imageSize = 0;
	KAPC_STATE kApcState = { 0 };

	KeStackAttachProcess(Process, &kApcState);

	do
	{

		imageBase = GetModuleR3(PsGetProcessId(Process), moudleName, &imageSize);

		if (!imageBase) break;

		ULONG_PTR funcAddr = GetProcAddressR(imageBase, FuncName, TRUE);

		if (!funcAddr) break;

		if (subAddr)
		{
			funcAddr -= subAddr;
		}

		index = ReadIndex(funcAddr, offset);

	} while (0);



	KeUnstackDetachProcess(&kApcState);

	ObDereferenceObject(Process);
	//DbgPrint("索引=%lu\n", index);
	//DbgBreakPoint();
	return index;
}

ULONG64 GetFuncIndex(char* funcName, int offset)
{
	return (ULONG64)GetFuncIndexPlus(funcName, 0, offset);
}

ULONG_PTR NameGetSSSDTFunc(char* FuncName)
{
	ULONG64 func = 0;
	ULONG64 index = 0;

	index = GetFuncIndex(FuncName, 0);
	if (!index)
	{
		return 0;
	}
	func = GetSSSDTFunctionAddress(index);
	if (!func)
	{
		return 0;
	}

	return func;
}
//获取SSSDT函数地址
BOOLEAN GetNumberSSSDT()
{

	g_NtUserFindWindowExAddr = (OriginalNtUserFindWindowEx)NameGetSSSDTFunc("NtUserFindWindowEx");  //枚举窗口
	//DbgPrintEx(0, 0, " to g_NtUserFindWindowExAddr : %p\n", g_NtUserFindWindowExAddr);

	g_NtUserWindowFromPoint = (PFN_NTUSERWINDOWFROMPOINT)NameGetSSSDTFunc("NtUserWindowFromPoint"); //鼠标指定窗口
	//DbgPrintEx(0, 0, " to g_NtUserWindowFromPoint : %p\n", g_NtUserWindowFromPoint);

	//NtUserGetPointerProprietaryId = (NtUserGetPointerProprietaryIdPtr)NameGetSSSDTFunc("NtUserGetPointerProprietaryId"); //通讯函数
	//DbgPrintEx(0, 0, " to NtUserGetPointerProprietaryId : %p\n", NtUserGetPointerProprietaryId);

	NtUserCreateMenu = (NtUserCreateMenuPtr)NameGetSSSDTFunc("NtUserCreateMenu"); //通讯函数
	//DbgPrintEx(0, 0, " to NtUserCreateMenu : %p\n", NtUserCreateMenu);

	//NtUserQueryWindowAddr = (PVOID)NameGetSSSDTFunc("NtUserQueryWindow"); //通讯函数
	//DbgPrintEx(0, 0, " to NtUserQueryWindowAddr : %p\n", NtUserQueryWindowAddr);

	if (!g_NtUserFindWindowExAddr || !g_NtUserWindowFromPoint  ||!NtUserCreateMenu)
	{
		return FALSE;
	}
	return TRUE;
}

NTSTATUS GetCsrssSSSDT()
{
	NTSTATUS status = STATUS_SUCCESS; // 避免变量名冲突
	PEPROCESS pEprocess = NULL;
	KAPC_STATE apcState;

	for (ULONG i = 8; i <= 100000; i += 4) 
	{

		status = PsLookupProcessByProcessId((HANDLE)i, &pEprocess);
		if (NT_SUCCESS(status)) {
			PCHAR processName = PsGetProcessImageFileName(pEprocess);
			if (_stricmp(processName, "winlogon.exe") == 0) {
				// DbgPrint("获取成功!explorer:%p\n", pEprocess);
				 // 附加到目标进程
				KeStackAttachProcess(pEprocess, &apcState);
				__try {
					// 在这里可以获取进程的上下文信息，例如获取线程上下文

					if (GetNumberSSSDT() == FALSE)
					{
						//DbgPrintEx(0, 0, "Failed to GetNumberSSSDT\n");
						status = STATUS_ACCESS_DENIED;
					}
					//GetNumberSSDT();
				}
				__except (EXCEPTION_EXECUTE_HANDLER) {
					status = GetExceptionCode();
					//DbgPrint("[DrunkenDreamTest]异常发生，异常码: 0x%X\n", status);
				}

				// 脱离目标进程
				KeUnstackDetachProcess(&apcState);
				// 释放进程引用
				ObDereferenceObject(pEprocess);
				break;
			}
		}
	}
	return status;
}
