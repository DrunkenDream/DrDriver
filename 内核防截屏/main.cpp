#include <ntifs.h>
#include <ntddk.h>
#include <ntimage.h>

#define Dream_HIDE_WINDOW CTL_CODE(FILE_DEVICE_UNKNOWN, 0x9493, METHOD_BUFFERED, FILE_ANY_ACCESS)

UNICODE_STRING g_device_name = RTL_CONSTANT_STRING(L"\\Device\\DrunkenDYdaasdSKPAD");
UNICODE_STRING g_symbolic_link = RTL_CONSTANT_STRING(L"\\DosDevices\\DrunkenDYdaasdSKPAD");
PDEVICE_OBJECT g_device_object = nullptr;

typedef __int64(__fastcall* FChangeWindowTreeProtection)(void* a1, int a2);
FChangeWindowTreeProtection g_ChangeWindowTreeProtection = 0;

typedef __int64(__fastcall* FValidateHwnd)(__int64 a1);
FValidateHwnd g_ValidateHwnd = 0;

typedef struct _message64
{
	__int64 window_result;			// 执行结果
	__int64 window_handle;			// 窗口句柄
	int window_attributes;				// 窗口属性
}message64;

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

#ifdef __cplusplus
extern "C"
{
#endif

	typedef struct _SYSTEM_MODULE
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
	} SYSTEM_MODULE, * PSYSTEM_MODULE;

	typedef struct _SYSTEM_MODULE_INFORMATION
	{
		ULONG_PTR ulModuleCount;
		SYSTEM_MODULE Modules[1];
	} SYSTEM_MODULE_INFORMATION, * PSYSTEM_MODULE_INFORMATION;

	NTKERNELAPI PVOID NTAPI RtlFindExportedRoutineByName(_In_ PVOID ImageBase, _In_ PCCH RoutineName);

	NTSTATUS
		NTAPI
		ZwQuerySystemInformation(
			DWORD32 systemInformationClass,
			PVOID systemInformation,
			ULONG systemInformationLength,
			PULONG returnLength);

#ifdef __cplusplus
}
#endif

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

bool get_module_base_address(const char* name, unsigned long long& addr, unsigned long& size)
{
	unsigned long need_size = 0;
	ZwQuerySystemInformation(11, &need_size, 0, &need_size);
	if (need_size == 0) return false;

	const unsigned long tag = 'VMON';
	PSYSTEM_MODULE_INFORMATION sys_mods = (PSYSTEM_MODULE_INFORMATION)ExAllocatePoolWithTag(NonPagedPool, need_size, tag);
	if (sys_mods == 0) return false;

	NTSTATUS status = ZwQuerySystemInformation(11, sys_mods, need_size, 0);
	if (!NT_SUCCESS(status))
	{
		ExFreePoolWithTag(sys_mods, tag);
		return false;
	}

	for (unsigned long long i = 0; i < sys_mods->ulModuleCount; i++)
	{
		PSYSTEM_MODULE mod = &sys_mods->Modules[i];
		if (strstr(mod->ImageName, name))
		{
			addr = (unsigned long long)mod->Base;
			size = (unsigned long)mod->Size;
			break;
		}
	}

	ExFreePoolWithTag(sys_mods, tag);
	return true;
}

// 模式匹配
bool pattern_check(const char* data, const char* pattern, const char* mask)
{
	size_t len = strlen(mask);

	for (size_t i = 0; i < len; i++)
	{
		if (data[i] == pattern[i] || mask[i] == '?')
			continue;
		else
			return false;
	}

	return true;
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

		if (strstr((const char*)p->Name, ".text") || 'EGAP' == *reinterpret_cast<int*>(p->Name))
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
	unsigned long long win32kbase_address = 0;
	unsigned long win32kbase_length = 0;
	get_module_base_address(module_name, win32kbase_address, win32kbase_length);
	DbgPrintEx(0, 0, "[+] %s base address is 0x%llX \n", module_name, win32kbase_address);
	if (MmIsAddressValid((void*)win32kbase_address) == FALSE) return 0;

	return RtlFindExportedRoutineByName((void*)win32kbase_address, routine_name);
}

// 初始化
bool initialize()
{
	/*
	unsigned long long win32kfull_address = 0;
	unsigned long win32kfull_length = 0;
	get_module_base_address("win32kfull.sys", win32kfull_address, win32kfull_length);
	DbgPrintEx(0, 0, "[+] win32kfull base address is 0x%llX \n", win32kfull_address);
	DbgPrintEx(0, 0, "199 \n");

	if (MmIsAddressValid((void*)win32kfull_address) == FALSE) return false;
	DbgPrintEx(0, 0, "1 \n");

	/*
	call    ?ChangeWindowTreeProtection@@YAHPEAUtagWND@@H@Z ; ChangeWindowTreeProtection(tagWND *,int)
	mov     esi, eax
	test    eax, eax
	jnz     short loc_1C0245002
	*/
	/*
	unsigned long long address = find_pattern_image(win32kfull_address,
		"\xE8\x00\x00\x00\x00\x8B\xF0\x85\xC0\x75\x00\x44\x8B\x44",
		"x????xxxxx?xxx");
	DbgPrintEx(0, 0, "[+] pattern address is 0x%llX \n", address);
	DbgPrintEx(0, 0, "2 \n");

	if (address == 0) return false;

	// 5=汇编指令长度
	// 1=偏移
	g_ChangeWindowTreeProtection = reinterpret_cast<FChangeWindowTreeProtection>(reinterpret_cast<char*>(address) + 5 + *reinterpret_cast<int*>(reinterpret_cast<char*>(address) + 1));
	DbgPrintEx(0, 0, "[+] g_ChangeWindowTreeProtection address is 0x%llX \n", g_ChangeWindowTreeProtection);
	if (MmIsAddressValid(g_ChangeWindowTreeProtection) == FALSE) return false;*/
	unsigned long long win32kbase_address = 0;
	unsigned long win32kbase_length = 0;
	get_module_base_address("win32kbase.sys", win32kbase_address, win32kbase_length);
	DbgPrintEx(0, 0, "[+] win32kbase_address base address is 0x%llX \n", win32kbase_address);
	if (MmIsAddressValid((void*)win32kbase_address) == FALSE) return 0;
	g_ValidateHwnd = (FValidateHwnd)find_pattern_image(win32kbase_address,
		"\x48\x83\xEC\x28\x45\x33\xC0\x41\x8D\x50\x01\xE8",
		"xxxxxxxxxxxx");
	DbgPrintEx(0, 0, "[+] g_ValidateHwnd address is 0x%llX \n", g_ValidateHwnd);
	if (MmIsAddressValid(g_ValidateHwnd) == FALSE) return false;

	return true;
}

// // 内核级反截图，反录屏，直播，禁止任何软件非法录屏，截图，泄露传播公司软件机密内容
__int64 change_window_attributes(__int64 handler, int attributes) // 0：黑屏反截图 1：部分透明反截图 27：完全透明反图
{
	if (MmIsAddressValid(g_ChangeWindowTreeProtection) == FALSE) return 0;
	if (MmIsAddressValid(g_ValidateHwnd) == FALSE) return 0;

	void* wnd_ptr = (void*)g_ValidateHwnd(handler);
	if (MmIsAddressValid(wnd_ptr) == FALSE) return 0;

	return g_ChangeWindowTreeProtection(wnd_ptr, attributes);
}

// 创建设备
NTSTATUS create_device(PDRIVER_OBJECT driver)
{
	NTSTATUS status = IoCreateDevice(driver, 0, &g_device_name, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &g_device_object);
	if (!NT_SUCCESS(status))
		return status;

	status = IoCreateSymbolicLink(&g_symbolic_link, &g_device_name);
	if (!NT_SUCCESS(status))
	{
		IoDeleteDevice(g_device_object);
		return status;
	}

	g_device_object->Flags |= DO_DIRECT_IO;
	g_device_object->Flags &= ~DO_DEVICE_INITIALIZING;

	return STATUS_SUCCESS;
}

// 释放设备
void release_device()
{
	if (g_device_object != nullptr)
	{
		IoDeleteSymbolicLink(&g_symbolic_link);
		IoDeleteDevice(g_device_object);
		g_device_object = nullptr;
	}
}

// 默认irp处理例程
NTSTATUS defalut_irp(PDEVICE_OBJECT device, PIRP irp)
{
	UNREFERENCED_PARAMETER(device);

	irp->IoStatus.Status = STATUS_SUCCESS;
	irp->IoStatus.Information = 0;

	IoCompleteRequest(irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;
}

// 通信irp处理例程
NTSTATUS communication_irp(PDEVICE_OBJECT device, PIRP irp)
{
	UNREFERENCED_PARAMETER(device);

	PIO_STACK_LOCATION io = IoGetCurrentIrpStackLocation(irp);
	ULONG control = io->Parameters.DeviceIoControl.IoControlCode;
	message64* info = (message64*)irp->AssociatedIrp.SystemBuffer;

	if (control == Dream_HIDE_WINDOW && MmIsAddressValid(info))
	{
		// 初始化
		static bool init = false;
		if (!init) init = initialize();

		info->window_result = change_window_attributes(info->window_handle, info->window_attributes);
	}

	irp->IoStatus.Status = STATUS_SUCCESS;
	irp->IoStatus.Information = 0;
	IoCompleteRequest(irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;
}

// 驱动卸载例程
VOID DriverUnload(PDRIVER_OBJECT driver_object)
{
	UNREFERENCED_PARAMETER(driver_object);

	// 关闭通信设备
	release_device();
}


// 使用 SYSTEM_INFORMATION_CLASS 枚举值，增加代码可读性
#define SystemModuleInformation 0xB

typedef struct _SYSTEM_MODULE_ENTRYTT {
	HANDLE Section;
	PVOID MappedBase;
	PVOID ImageBase;
	ULONG ImageSize;
	ULONG Flags;
	USHORT LoadOrderIndex;
	USHORT InitOrderIndex;
	USHORT LoadCount;
	USHORT ModuleNameOffset;
	CHAR ImageName[256];
} SYSTEM_MODULE_ENTRYTT, * PSYSTEM_MODULE_ENTRYTT;

typedef struct _SYSTEM_MODULE_INFORMATIONTT {
	ULONG Count;
	SYSTEM_MODULE_ENTRYTT Module[1];
} SYSTEM_MODULE_INFORMATIONTT, * PSYSTEM_MODULE_INFORMATIONTT;

PVOID GetWin32kBaseAddress() {
	NTSTATUS status;
	ULONG bytes = 0;
	PSYSTEM_MODULE_INFORMATIONTT pModules = NULL;
	PVOID win32kBase = NULL;

	// 1. 第一次调用，仅用于获取所需缓冲区大小 (第二个参数为 NULL)
	status = ZwQuerySystemInformation(11,
		NULL, 0, &bytes);
	if (bytes == 0) {
		DbgPrint("[-] Failed to get module info size.\n");
		return NULL;
	}

	// 2. 分配足够的内存
	pModules = (PSYSTEM_MODULE_INFORMATIONTT)ExAllocatePoolWithTag(
		NonPagedPool, bytes, '32kW'); // '32kW' 是自定义内存标签，用于调试
	if (!pModules) {
		DbgPrint("[-] Failed to allocate memory for module info.\n");
		return NULL;
	}

	// 3. 第二次调用，获取实际的模块信息
	status = ZwQuerySystemInformation(11,
		pModules, bytes, NULL);
	if (!NT_SUCCESS(status)) {
		DbgPrint("[-] ZwQuerySystemInformation failed with status: 0x%X\n", status);
		ExFreePoolWithTag(pModules, '32kW');
		return NULL;
	}

	// 4. 遍历模块列表，寻找 win32kbase.sys
	for (ULONG i = 0; i < pModules->Count; i++) {
		PSYSTEM_MODULE_ENTRYTT pEntry = &pModules->Module[i];
		// 搜索模块完整路径名中是否包含 "win32kbase.sys"
		if (strstr(pEntry->ImageName, "win32kbase.sys") != NULL) {
			win32kBase = pEntry->ImageBase;
			DbgPrint("[+] Found win32kbase.sys at 0x%p, Size: 0x%X\n",
				win32kBase, pEntry->ImageSize);
			break;
		}
	}

	// 5. 清理并返回结果
	ExFreePoolWithTag(pModules, '32kW');
	return win32kBase;
}
// 驱动入口函数
EXTERN_C
NTSTATUS
DriverEntry(
	PDRIVER_OBJECT driver_object,
	PUNICODE_STRING registry_path)
{
	// 移除警告
	UNREFERENCED_PARAMETER(registry_path);

	// 设置卸载函数
	driver_object->DriverUnload = DriverUnload;
	unsigned long long win32kbase_address = 0;
	unsigned long win32kbase_length = 0;
	get_module_base_address("win32kbase.sys", win32kbase_address, win32kbase_length);
	DbgPrintEx(0, 0, "[+] win32kbase_address base address is 0x%llX \n", win32kbase_address);
	win32kbase_address = (unsigned long long)GetWin32kBaseAddress();
	DbgPrintEx(0, 0, "[+] win32kbase_address base address is 0x%llX \n", win32kbase_address);
	if (MmIsAddressValid((void*)win32kbase_address) == FALSE) return 0;
	g_ValidateHwnd = (FValidateHwnd)find_pattern_image(win32kbase_address,
		"\x48\x83\xEC\x28\x45\x33\xC0\x41\x8D\x50\x01\xE8",
		"xxxxxxxxxxxx");
	DbgPrintEx(0, 0, "[+] g_ValidateHwnd address is 0x%llX \n", g_ValidateHwnd);
	// 创建通信设备
	NTSTATUS status = create_device(driver_object);
	if (!NT_SUCCESS(status))
		return status;
	//initialize();
	// 设置全部派遣例程为默认
	for (int i = 0; i < IRP_MJ_MAXIMUM_FUNCTION; i++)
		driver_object->MajorFunction[i] = defalut_irp;

	// 设置通信派遣函数
	driver_object->MajorFunction[IRP_MJ_DEVICE_CONTROL] = communication_irp;
	PLDR_DATA_TABLE_ENTRY section = (PLDR_DATA_TABLE_ENTRY)driver_object->DriverSection;
	/*删除自身驱动文件*/
	//DeleteDriverFile(&section->FullDllName);

	return status;
}