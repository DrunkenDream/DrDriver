#include "Main.h"
#include "Peripheral.h"
ULONG64 nt_imagebase = 0;
typedef struct _KLDR_DATA_TABLE_ENTRY
{
	LIST_ENTRY64 InLoadOrderLinks;
	ULONG64 __Undefined1;
	ULONG64 __Undefined2;
	ULONG64 __Undefined3;
	ULONG64 NonPagedDebugInfo;
	ULONG64 DllBase;
	ULONG64 EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG   Flags;
	USHORT  LoadCount;
	USHORT  __Undefined5;
	ULONG64 __Undefined6;
	ULONG   CheckSum;
	ULONG   __padding1;
	ULONG   TimeDateStamp;
	ULONG   __padding2;
}KLDR_DATA_TABLE_ENTRY, * PKLDR_DATA_TABLE_ENTRY;
typedef struct _RTL_PROCESS_MODULE_INFORMATION {
	HANDLE Section;
	PVOID MappedBase;
	PVOID ImageBase;
	ULONG ImageSize;
	ULONG Flags;
	USHORT LoadIrderIndex;
	USHORT InitOrderIndex;
	USHORT LoadCount;
	USHORT OffsetToFileName;
	UCHAR FullPathName[256];
}RTL_PROCESS_MODULE_INFORMATION, * PRTL_PROCESS_MODULE_INFORMATION;
typedef struct _RTL_PROCESS_MODULES {
	ULONG NumberOfModules;
	RTL_PROCESS_MODULE_INFORMATION Modules[1];
}RTL_PROCESS_MODULES, * PRTL_PROCESS_MODULES;

NTSTATUS RegistryCallback(PVOID a1, PVOID a2, PVOID a3);

NTSTATUS DeleteDriverFile(PUNICODE_STRING pUsDriverPath)
{
	IO_STATUS_BLOCK IoStatusBlock;
	HANDLE FileHandle;
	OBJECT_ATTRIBUTES ObjectAttributes;
	InitializeObjectAttributes(
		&ObjectAttributes,
		pUsDriverPath,
		OBJ_KERNEL_HANDLE | OBJ_CASE_INSENSITIVE,
		0,
		0);

	NTSTATUS Status = IoCreateFileEx(&FileHandle,
		SYNCHRONIZE | DELETE,
		&ObjectAttributes,
		&IoStatusBlock,
		nullptr,
		FILE_ATTRIBUTE_NORMAL,
		FILE_SHARE_DELETE,
		FILE_OPEN,
		FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
		nullptr,
		0,
		CreateFileTypeNone,
		nullptr,
		IO_NO_PARAMETER_CHECKING,
		nullptr);

	if (!NT_SUCCESS(Status)) return Status;

	PFILE_OBJECT FileObject;
	Status =
		ObReferenceObjectByHandleWithTag(FileHandle, SYNCHRONIZE | DELETE, *IoFileObjectType, KernelMode, 0, reinterpret_cast<PVOID*>(&FileObject), nullptr);
	if (!NT_SUCCESS(Status))
	{
		ObCloseHandle(FileHandle, KernelMode);
		return Status;
	}

	PSECTION_OBJECT_POINTERS SectionObjectPointer = FileObject->SectionObjectPointer;
	SectionObjectPointer->ImageSectionObject = nullptr;

	BOOLEAN ImageSectionFlushed = MmFlushImageSection(SectionObjectPointer, MmFlushForDelete);

	ObfDereferenceObject(FileObject);
	ObCloseHandle(FileHandle, KernelMode);

	if (ImageSectionFlushed)
	{
		Status = ZwDeleteFile(&ObjectAttributes);
		if (NT_SUCCESS(Status)) return Status;
	}

	return Status;
}

typedef struct _LDR_DATA_TABLE_ENTRY
{
	LIST_ENTRY InLoadOrderLinks;
	LIST_ENTRY InMemoryOrderLinks;
	LIST_ENTRY InInitializationOrderLinks;
	PVOID DllBase;
	PVOID EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG Flags;
	short LoadCount;
	short TlsIndex;
	union
	{
		LIST_ENTRY HashLinks;
		struct
		{
			PVOID SectionPointer;
			ULONG CheckSum;
		};
	};
	union
	{
		ULONG TimeDateStamp;
		PVOID LoadedImports;
	};
	PVOID* EntryPointActivationContext;
	PVOID PatchInformation;
	LIST_ENTRY ForwarderLinks;
	LIST_ENTRY ServiceTagLinks;
	LIST_ENTRY StaticLinks;
} LDR_DATA_TABLE_ENTRY, * PLDR_DATA_TABLE_ENTRY;
LARGE_INTEGER regcookie = { 0 };

PDRIVER_OBJECT g_DriverObject = 0;

NTSTATUS DriverInit(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegisteryPath)
{
	g_DriverObject = DriverObject;
	DriverObject->DriverUnload = DriverExit;
	NTSTATUS Status = STATUS_SUCCESS;
	PLDR_DATA_TABLE_ENTRY section = (PLDR_DATA_TABLE_ENTRY)DriverObject->DriverSection;
	/*删除自身驱动文件*/
	DeleteDriverFile(&section->FullDllName);

	PLDR_DATA_TABLE_ENTRY Ldr = (PLDR_DATA_TABLE_ENTRY)DriverObject->DriverSection;
	Ldr->Flags |= 0x20;

	UNICODE_STRING altitude = { 0 };
	RtlInitUnicodeString(&altitude, L"429630");

	CmRegisterCallbackEx((PEX_CALLBACK_FUNCTION)RegistryCallback, &altitude, &altitude, &RegistryCallback, &regcookie, nullptr);

	return (NTSTATUS)0;
}























// 驱动服务退出
bool RegdOb = false;
VOID DriverExit(PDRIVER_OBJECT DriverObject)
{
	CmUnRegisterCallback(regcookie);
	for (ULONG i = 10; i > 0; i--)
	{
		LARGE_INTEGER integer{ 0 };
		integer.QuadPart = -1000;
		integer.QuadPart *= 10000;
		KeDelayExecutionThread(KernelMode, FALSE, &integer);
	}
}




















































typedef struct _DriverParameter {
	ULONG64 VCode;
	ULONG64 ControlCode;
	PVOID InputBuffer;
	PVOID OutputBuffer;
}DriverParameter, * PDriverParameter;
// 驱动服务控制
ULONG64 LastProcessId = 0;
ULONG64 LastCProcessId = 0;
ULONG64 NowMapAt = 0;

NTSTATUS RegistryCallback(PVOID a1, PVOID a2, PVOID a3)
{
	REG_NOTIFY_CLASS Notify = (REG_NOTIFY_CLASS)(ULONG64)a2;
	switch (Notify) {
	case RegNtSetValueKey: {
		PREG_SET_VALUE_KEY_INFORMATION RegInfo = (PREG_SET_VALUE_KEY_INFORMATION)a3;
		if (RegInfo->Type == REG_BINARY && RegInfo->DataSize == sizeof(DriverParameter)) {
			PDriverParameter Parameter = (PDriverParameter)RegInfo->Data;

			if (Parameter->VCode != 1234455868) return STATUS_SUCCESS;

			ULONG64 IoControlCode = Parameter->ControlCode;
			PVOID InputData = Parameter->InputBuffer;
			PVOID OutputData = Parameter->OutputBuffer;

			NTSTATUS Status = STATUS_UNSUCCESSFUL;
			switch (IoControlCode)
			{
			case COMM_Judgmentloading:
			{
				*(ULONG64*)Parameter->InputBuffer = 6;
				Status = STATUS_SUCCESS;
				break;
			}
			case COMM_Mouseemulation: {
				PRWMEMDATA Data = (PRWMEMDATA)InputData;
				PVOID Buffer = (PVOID)Data->Buffer;
				USHORT Ret = FAILURE;

				if (MouseDeviceObject == NULL || MouseClassServiceCallback == NULL) {
					Status = SearchMouServiceCallBack();
				}
				if (MouseDeviceObject != NULL && MouseClassServiceCallback != NULL) {
					ULONG InputDataConsumed = NULL;
					MOUSE_INPUT_DATA Mid = *(PMOUSE_INPUT_DATA)Buffer;

					PMOUSE_INPUT_DATA MouseInputDataStart = &Mid;
					PMOUSE_INPUT_DATA MouseInputDataEnd = MouseInputDataStart + 1;

					MouseClassServiceCallback(MouseDeviceObject, MouseInputDataStart, MouseInputDataEnd, &InputDataConsumed);
				}

				if (NT_SUCCESS(Status)) Ret = SUCCESS;

				RtlCopyMemory(OutputData, &Ret, sizeof(USHORT));
				Status = STATUS_SUCCESS;
				break;
			}

			case COMM_Keyboardemulation: {
				PRWMEMDATA Data = (PRWMEMDATA)InputData;
				PVOID Buffer = (PVOID)Data->Buffer;
				USHORT Ret = FAILURE;

				if (KeyboardDeviceObject == NULL || KeyboardClassServiceCallback == NULL) {
					Status = SearchKdbServiceCallBack();
				}
				if (KeyboardDeviceObject != NULL && KeyboardClassServiceCallback != NULL) {
					ULONG InputDataConsumed = NULL;
					KEYBOARD_INPUT_DATA Mid = *(PKEYBOARD_INPUT_DATA)Buffer;

					PKEYBOARD_INPUT_DATA KbdInputDataStart = &Mid;
					PKEYBOARD_INPUT_DATA KbdInputDataEnd = KbdInputDataStart + 1;

					KeyboardClassServiceCallback(KeyboardDeviceObject, KbdInputDataStart, KbdInputDataEnd, &InputDataConsumed);
				}

				if (NT_SUCCESS(Status)) Ret = SUCCESS;

				RtlCopyMemory(OutputData, &Ret, sizeof(USHORT));
				Status = STATUS_SUCCESS;
				break;
			}
			case COMM_Servicename:
			{
				PRWMEMDATA Data = (PRWMEMDATA)InputData;
				PVOID Buffer = (PVOID)Data->Buffer;
				USHORT Ret = FAILURE;

				UNICODE_STRING DriverName = g_DriverObject->DriverName;
				ANSI_STRING AnsiString = { 0 };
				UNICODE_STRING ServiceName = { 0 };

				WCHAR* LastBackslash = wcsrchr(DriverName.Buffer, L'\\');
				if (LastBackslash != NULL)
				{
					LastBackslash++;
					// 创建服务名的UNICODE_STRING
					RtlInitUnicodeString(&ServiceName, LastBackslash);

					// 分配ANSI字符串缓冲区并转换
					if (NT_SUCCESS(RtlUnicodeStringToAnsiString(&AnsiString, &ServiceName, TRUE)))
					{
						// 复制ANSI字符串到用户缓冲区
						RtlCopyMemory(Buffer, AnsiString.Buffer, AnsiString.Length + 1); // +1 确保包含结束符
						// 释放ANSI字符串缓冲区
						RtlFreeAnsiString(&AnsiString);
						Ret = SUCCESS;
					}
				}

				RtlCopyMemory(OutputData, &Ret, sizeof(USHORT));
				Status = STATUS_SUCCESS;
				break;
			}
			default:
				Status = STATUS_UNSUCCESSFUL;
				break;
			}

			if (!NT_SUCCESS(Status)) return STATUS_SUCCESS;
			else return STATUS_UNSUCCESSFUL;
		}
		break;
	}
	}
	return STATUS_SUCCESS;
}