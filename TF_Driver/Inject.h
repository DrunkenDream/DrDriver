#include <ntifs.h>
#include <ntimage.h>
#include <windef.h>
#include <ntddk.h>
#include "Injection.h"
ULONG64 ProcessPid;
ULONG64 UNIQUEPROCESSID_OFFSET;
//SellCode注入DLL
NTSTATUS Inject_DLL(IN ULONG ProcessPid, IN  PVOID DLLAddress, IN ULONG DLLLength);




ULONG GetIndexByName(UCHAR* sdName);
ULONGLONG GetSSDTFuncCurAddr(ULONG id);
ULONG Get_Prevmode_offset();
int dv_SearchMem(char* memSourc, int memSize, char* searchdata, int len, int searchstart, BOOLEAN reversesearch);
ULONGLONG GetKeServiceDescriptorTable64();
ULONGLONG GetKeServiceDescriptorTable64_2();
PINJECT_BUFFER GetNativeCode1(IN PVOID DllBase);
PINJECT_BUFFER GetWow64Code1(IN PVOID DllBase);


//内核函数公开
NTKERNELAPI PVOID  PsGetProcessWow64Process(IN PEPROCESS Process);
NTKERNELAPI PVOID  PsGetProcessPeb(IN PEPROCESS Process);
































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


typedef enum _SYSTEM_INFORMATION_CLASS
{
	SystemBasicInformation,        //  0
	SystemProcessorInformation,        //  1
	SystemPerformanceInformation,        //  2
	SystemTimeOfDayInformation,        //  3
	SystemPathInformation,        //  4
	SystemProcessInformation,               //5
	SystemCallCountInformation,        //  6
	SystemDeviceInformation,        //  7
	SystemProcessorPerformanceInformation,        //  8
	SystemFlagsInformation,        //  9
	SystemCallTimeInformation,        //  10
	SystemModuleInformation,        //  11
	SystemLocksInformation,        //  12
	SystemStackTraceInformation,        //  13
	SystemPagedPoolInformation,        //  14
	SystemNonPagedPoolInformation,        //  15
	SystemHandleInformation,        //  16
	SystemObjectInformation,        //  17
	SystemPageFileInformation,        //  18
	SystemVdmInstemulInformation,        //  19
	SystemVdmBopInformation,        //  20
	SystemFileCacheInformation,        //  21
	SystemPoolTagInformation,        //  22
	SystemInterruptInformation,        //  23
	SystemDpcBehaviorInformation,        //  24
	SystemFullMemoryInformation,        //  25
	SystemLoadGdiDriverInformation,        //  26
	SystemUnloadGdiDriverInformation,        //  27
	SystemTimeAdjustmentInformation,        //  28
	SystemSummaryMemoryInformation,        //  29
	SystemMirrorMemoryInformation,        //  30
	SystemPerformanceTraceInformation,        //  31
	SystemObsolete0,        //  32
	SystemExceptionInformation,        //  33
	SystemCrashDumpStateInformation,        //  34
	SystemKernelDebuggerInformation,        //  35
	SystemContextSwitchInformation,        //  36
	SystemRegistryQuotaInformation,        //  37
	SystemExtendServiceTableInformation,        //  38
	SystemPrioritySeperation,        //  39
	SystemVerifierAddDriverInformation,        //  40
	SystemVerifierRemoveDriverInformation,        //  41
	SystemProcessorIdleInformation,        //  42
	SystemLegacyDriverInformation,        //  43
	SystemCurrentTimeZoneInformation,        //  44
	SystemLookasideInformation,        //  45
	SystemTimeSlipNotification,        //  46
	SystemSessionCreate,        //  47
	SystemSessionDetach,        //  48
	SystemSessionInformation,        //  49
	SystemRangeStartInformation,        //  50
	SystemVerifierInformation,        //  51
	SystemVerifierThunkExtend,        //  52
	SystemSessionProcessInformation,        //  53
	SystemLoadGdiDriverInSystemSpace,        //  54
	SystemNumaProcessorMap,        //  55
	SystemPrefetcherInformation,        //  56
	SystemExtendedProcessInformation,        //  57
	SystemRecommendedSharedDataAlignment,        //  58
	SystemComPlusPackage,        //  59
	SystemNumaAvailableMemory,        //  60
	SystemProcessorPowerInformation,        //  61
	SystemEmulationBasicInformation,        //  62
	SystemEmulationProcessorInformation,        //  63
	SystemExtendedHandleInformation,        //  64
	SystemLostDelayedWriteInformation,        //  65
	SystemBigPoolInformation,        //  66
	SystemSessionPoolTagInformation,        //  67
	SystemSessionMappedViewInformation,        //  68
	SystemHotpatchInformation,        //  69
	SystemObjectSecurityMode,        //  70
	SystemWatchdogTimerHandler,        //  71
	SystemWatchdogTimerInformation,        //  72
	SystemLogicalProcessorInformation,        //  73
	SystemWow64SharedInformation,        //  74
	SystemRegisterFirmwareTableInformationHandler,        //  75
	SystemFirmwareTableInformation,        //  76
	SystemModuleInformationEx,        //  77
	SystemVerifierTriageInformation,        //  78
	SystemSuperfetchInformation,        //  79
	SystemMemoryListInformation,        //  80
	SystemFileCacheInformationEx,        //  81
	MaxSystemInfoClass                      //82

} SYSTEM_INFORMATION_CLASS;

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

typedef struct
{
	ULONG ModuleCount;
	SYSTEM_MODULE Module[1];
}SYSTEM_MODULE_INFORMATION, * PSYSTEM_MODULE_INFORMATION;