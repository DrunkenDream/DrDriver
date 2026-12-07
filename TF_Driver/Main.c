#include "Tf.h"
#include <ntddk.h>//改进程
#include <windef.h>//改进程
#include <ntimage.h>
#include "KeyMouse.h"
#include "Inject.h"



INT64(*gGreProtectSpriteContent)(INT64, UINT64, INT32, CHAR) = NULL;

/*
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
		NULL,
		FILE_ATTRIBUTE_NORMAL,
		FILE_SHARE_DELETE,
		FILE_OPEN,
		FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
		NULL,
		0,
		CreateFileTypeNone,
		NULL,
		IO_NO_PARAMETER_CHECKING,
		NULL);

	if (!NT_SUCCESS(Status)) return Status;

	PFILE_OBJECT FileObject;
	Status =
		ObReferenceObjectByHandleWithTag(FileHandle, SYNCHRONIZE | DELETE, *IoFileObjectType, KernelMode, 0, (PVOID*)(&FileObject), NULL);
	if (!NT_SUCCESS(Status))
	{
		ObCloseHandle(FileHandle, KernelMode);
		return Status;
	}

	PSECTION_OBJECT_POINTERS SectionObjectPointer = FileObject->SectionObjectPointer;
	SectionObjectPointer->ImageSectionObject = NULL;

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

LARGE_INTEGER regcookie = { 0 };

PDRIVER_OBJECT g_DriverObject = 0;
*/
PDEVICE_OBJECT DeviceObject;
UNICODE_STRING DeviceName, LineName;
NTSTATUS DispatchCreate(PDEVICE_OBJECT DriverObject, PIRP Irp);
NTSTATUS DispatchIoctl(PDEVICE_OBJECT DriverObject, PIRP Irp);
VOID DriverUnload(PDRIVER_OBJECT DriverObject);


// 修改PID进程隐藏
PEPROCESS gHidedProcess = NULL;
static DWORD FindEprocessActiveProcessLinksOffset() // 获取ActiveProcessLinks偏移
{
	DWORD ofs = 0; // The offset we're looking for
	int idx = 0;                // index 
	DWORD pids[3];				// List of PIDs for our 3 processes
	PEPROCESS eprocs[3];		// Process list, will contain 3 processes

	//Select 3 process PIDs and get their EPROCESS Pointer
	for (int i = 16; idx < 3; i += 4)
	{
		if (NT_SUCCESS(PsLookupProcessByProcessId((HANDLE)i, &eprocs[idx])))
		{
			pids[idx] = i;
			idx++;
		}
	}

	/*
	Go through the EPROCESS structure and look for the PID
	we can start at 0x20 because UniqueProcessId should
	not be in the first 0x20 bytes,
	also we should stop after 0x600 bytes with no success
	*/

	for (int i = 0x20; i < 0x600; i += 4)
	{
		if ((*(DWORD*)((UCHAR*)eprocs[0] + i) == pids[0])
			&& (*(DWORD*)((UCHAR*)eprocs[1] + i) == pids[1])
			&& (*(DWORD*)((UCHAR*)eprocs[2] + i) == pids[2]))
		{
			//+ 0x440 UniqueProcessId  : Ptr64 Void
			//+ 0x448 ActiveProcessLinks : _LIST_ENTRY
			// UniqueProcessId next is ActiveProcessLinks 
			ofs = i + sizeof(PVOID);
			break;
		}
	}

	ObDereferenceObject(eprocs[0]);
	ObDereferenceObject(eprocs[1]);
	ObDereferenceObject(eprocs[2]);
	return ofs;
}
BOOL ProcessHide(IN DWORD pid, IN BOOL hide)
{
	// 修改ID版
	DWORD offset = FindEprocessActiveProcessLinksOffset();
	if (hide)
	{
		if (gHidedProcess)
			return FALSE;
		PEPROCESS pEProcess = NULL;
		PsLookupProcessByProcessId((HANDLE)pid, &pEProcess);
		if (pEProcess == NULL)
		{
			return FALSE;
		}
		PHANDLE processIdAddress = (PHANDLE)((ULONG64)pEProcess + offset - sizeof(PVOID));
		*processIdAddress = 0;
		gHidedProcess = pEProcess;
		return TRUE;
	}
	else
	{
		if (!gHidedProcess)
			return FALSE;
		PHANDLE processIdAddress = (PHANDLE)((ULONG64)gHidedProcess + offset - sizeof(PVOID));
		*processIdAddress = (HANDLE)pid;
		gHidedProcess = NULL;
		return TRUE;
	}
}
// 窗口隐藏
static UNICODE_STRING AnsiToUnicode(PCCHAR str)
{

	UNICODE_STRING unicode;
	ANSI_STRING ansiStr;

	RtlInitAnsiString(&ansiStr, str);
	RtlAnsiStringToUnicodeString(&unicode, &ansiStr, TRUE);

	return unicode;
}
static PKLDR_DATA_TABLE_ENTRY GetLdrDataByName(PCCHAR szmodule)
{
	PKLDR_DATA_TABLE_ENTRY ldrEntry = NULL;
	UNICODE_STRING mod;

	if (!szmodule)
		return NULL;

	// 直接获取 UNICODE_STRING 结构体
	mod = AnsiToUnicode(szmodule);

	// 检查 Buffer 是否有效
	if (!mod.Buffer)
		return NULL;

	PLIST_ENTRY psLoadedModuleList = PsLoadedModuleList;
	if (!psLoadedModuleList)
		goto Cleanup;

	PLIST_ENTRY currentEntry = psLoadedModuleList->Flink;

	while (currentEntry != psLoadedModuleList)
	{
		// 使用 CONTAINING_RECORD 宏从 LIST_ENTRY 获取包含的结构
		PKLDR_DATA_TABLE_ENTRY currentLdrEntry = CONTAINING_RECORD(
			currentEntry,
			KLDR_DATA_TABLE_ENTRY,
			InLoadOrderLinks
		);

		// 使用 &mod 获取 UNICODE_STRING 的指针
		if (RtlCompareUnicodeString(&currentLdrEntry->BaseDllName, &mod, TRUE) == 0)
		{
			ldrEntry = currentLdrEntry;
			break;
		}

		currentEntry = currentEntry->Flink;
	}

Cleanup:
	// 清理 mod.Buffer 内存
	if (mod.Buffer)
	{
		// 根据 AnsiToUnicode 的实现释放内存
		// 如果 AnsiToUnicode 分配了 Buffer，需要释放
		ExFreePool(mod.Buffer);
	}

	return ldrEntry;
}
__forceinline BOOL CrtStrcmp(auto* str, auto* inStr, BOOL two)
{
	//DbgPrint("[ZfDriver] Window Hide: CrtStrcmp");
	if (!str || !inStr)
		return FALSE;

	WCHAR c1, c2;
	do
	{
		c1 = *str++; c2 = *inStr++;
		c1 = ToLower(c1); c2 = ToLower(c2);

		if (!c1 && (two ? !c2 : 1))
			return TRUE;

	} while (c1 == c2);

	return FALSE;
}
static PIMAGE_SECTION_HEADER GetSectionHeader(const ULONGLONG imageBase, PCCHAR sectionName)
{
	if (!imageBase || !sectionName)
		return NULL;

	// 转换为DOS头指针
	PIMAGE_DOS_HEADER pimageDosHeader = (PIMAGE_DOS_HEADER)(ULONG_PTR)imageBase;

	// 验证DOS头签名
	if (pimageDosHeader->e_magic != IMAGE_DOS_SIGNATURE)
		return NULL;

	// 转换为NT头指针
	PIMAGE_NT_HEADERS64 pimageNtHeader = (PIMAGE_NT_HEADERS64)(ULONG_PTR)(imageBase + pimageDosHeader->e_lfanew);

	// 验证NT头签名
	if (pimageNtHeader->Signature != IMAGE_NT_SIGNATURE)
		return NULL;

	// 正确计算节区头位置 - 使用IMAGE_FIRST_SECTION宏
	PIMAGE_SECTION_HEADER psection = IMAGE_FIRST_SECTION(pimageNtHeader);
	PIMAGE_SECTION_HEADER psectionHdr = NULL;

	const USHORT numberOfSections = pimageNtHeader->FileHeader.NumberOfSections;

	for (USHORT i = 0; i < numberOfSections; ++i)
	{
		// 比较节区名 - 使用标准字符串比较
		if (strncmp((const char*)psection->Name, sectionName, IMAGE_SIZEOF_SHORT_NAME) == 0)
		{
			psectionHdr = psection;
			break;
		}

		// 移动到下一个节区头
		psection++;
	}

	return psectionHdr;
}
static BOOL DataCompare(PCCHAR pdata, PCCHAR bmask, PCCHAR szmask)
{
	for (; *szmask; ++szmask, ++pdata, ++bmask)
	{
		if (*szmask == 'x' && *pdata != *bmask)
			return FALSE;
	}

	return !*szmask;
}
static ULONGLONG FindPattern(const ULONGLONG base, const size_t size, PCCHAR bmask, PCCHAR szmask)
{
	for (size_t i = 0; i < size; ++i)
		if (DataCompare((PCCHAR)(base + i), bmask, szmask))
			return base + i;

	return 0;
}
static ULONGLONG FindPatternPageKm(PCCHAR szmodule, PCCHAR szsection, PCCHAR bmask, PCCHAR szmask)
{
	if (!szmodule || !szsection || !bmask || !szmask)
		return 0;

	// 调试输出
	//DbgPrint("FindPatternPageKm: Looking for module %s, section %s\n", szmodule, szsection);

	// 获取模块入口并转换类型
	PVOID pLdrRaw = GetLdrDataByName(szmodule);
	if (!pLdrRaw) {
		//DbgPrint("FindPatternPageKm: Module not found\n");
		return 0;
	}

	PLDR_DATA_TABLE_ENTRY pldrEntry = (PLDR_DATA_TABLE_ENTRY)pLdrRaw;

	// 检查结构体成员是否存在
	if (!pldrEntry->DllBase) {
		//DbgPrint("FindPatternPageKm: Invalid module base\n");
		return 0;
	}

	const ULONGLONG moduleBase = (ULONGLONG)(pldrEntry->DllBase);
	//DbgPrint("FindPatternPageKm: Module base: 0x%llX\n", moduleBase);

	// 获取节区头
	PVOID pSectionRaw = GetSectionHeader(moduleBase, szsection);
	if (!pSectionRaw) {
		//DbgPrint("FindPatternPageKm: Section not found\n");
		return 0;
	}

	PIMAGE_SECTION_HEADER psection = (PIMAGE_SECTION_HEADER)pSectionRaw;
	//DbgPrint("FindPatternPageKm: Section VA: 0x%X, Size: 0x%X\n",
		//psection->VirtualAddress, psection->Misc.VirtualSize);

	// 搜索模式
	ULONGLONG result = FindPattern(
		moduleBase + psection->VirtualAddress,
		psection->Misc.VirtualSize,
		bmask, szmask
	);

	//DbgPrint("FindPatternPageKm: Pattern found at: 0x%llX\n", result);
	return result;
}
static BOOL WindowHideInitialize()// 初始化
{
	//DbgPrint("[ZfDriver] Window Hide Initializing");
	PVOID greProtectSpriteContentAddress = (PVOID)(FindPatternPageKm("win32kfull.sys", ".text",
		"\xE8\x00\x00\x00\x00\x8B\xF8\x85\xC0\x75\x0E", "x????xxxxxx"));

	if (greProtectSpriteContentAddress == 0)
		return FALSE;

	greProtectSpriteContentAddress = (PVOID)(ToRva((ULONGLONG)(greProtectSpriteContentAddress), 1));

	*(PVOID*)&gGreProtectSpriteContent = greProtectSpriteContentAddress;

	return TRUE;
}
NTSTATUS WindowHide(IN HWND hwnd)
{
	// 初始化
	static BOOL init = FALSE;
	if (!init) init = WindowHideInitialize();
	if (init)
	{
		INT attributes = 0x00000011; // WDA_EXCLUDEFROMCAPTURE

		if (gGreProtectSpriteContent(0, (INT64)hwnd, 1, attributes))
			return STATUS_SUCCESS;
		return STATUS_UNSUCCESSFUL;
	}
	else
	{
		return STATUS_UNSUCCESSFUL;
	}
}





//---------------------------------------------------修改进程ID的
UNICODE_STRING NAME, SYM_NAME;
PDEVICE_OBJECT PDriverObject;
ULONG64 GAIProcessPid;//加的修改进程的
ULONG64 UNIQUEPROCESSID_OFFSET;//加的修改进程的
//---------------------------------------------------修改进程ID的




ULONG64 Get64bitValue(PVOID p)
{
	//判断写入该地址是否会发生页面错误
	if (MmIsAddressValid(p) == FALSE)
		return 0;
	return *(PULONG64)p;
}

VOID Set64bitValue(PVOID p, ULONG64 v)
{
	KIRQL OldIrql;
	//判断写入该地址是否会发生页面错误
	if (MmIsAddressValid(p) == FALSE)
		return;
	OldIrql = KeRaiseIrqlToDpcLevel();
	*(PULONG64)p = v;
	KeLowerIrql(OldIrql);
}

//获取隐藏进程偏移
ULONG 获取隐藏进程偏移() {
	RTL_OSVERSIONINFOW Version;
	RtlGetVersion(&Version);
	switch (Version.dwBuildNumber)
	{
	case 16299:    //1709
		return 0x2e8;
		break;
	case 17134:    //1803
		return 0x2e8;
		break;
	case 17763:        //1809
		return 0x2e8;
		break;
	case 18363:		//1909
		return 0x2f0;
		break;
	case 18362:		//1903
		return 0x2f0;
		break;
	case 19041:		//2004
		return 0x448;
		break;	
	case 19042:		//2004
		return 0x448;
		break;
	case 19043:		//2004
		return 0x448;
		break;
	case 19569:		//20H2
		return 0x448;
		break;
	case 20180:		//21H1
		return 0x448;
		break;
	case 26100:
		return 0x1d8;
		break;
	}
	return 0x448;
}


//注入DLL

PINJECT_BUFFER GetNativeCode1(IN PVOID DllBase) 
{
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Code[] = {
		0x48, 0x83, 0xEC, 0x28,							// sub rsp,0x28
		0xB9, 0, 0, 0, 0,								// mov ecx,Type			offset +5
		0x48, 0xBA, 0, 0, 0, 0, 0, 0, 0, 0,				// mov rdx,ModuleBase	offset +11
		0x49, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,				// mov r8,bCallEntry	offset +21
		0x49, 0xB9, 0, 0, 0, 0, 0, 0, 0, 0,				// mov r9,pdwError		offset +31
		0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,			    // mov rax, shellcode	offset +41
		0xFF, 0xD0,										// call rax
		0x48, 0xBA, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rdx, COMPLETE_OFFSET     offset +53
		0xC7, 0x02, 0x7E, 0x1E, 0x37, 0xC0,				// mov [rdx], CALL_COMPLETE     
		0x48, 0xBA, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rdx, Handle_OFFSET       offset +69
		0x48, 0x89, 0x02,								// mov [rdx], rax
		0x48, 0x83, 0xC4, 0x28,							//add rsp,0x28
		0xC3											// ret 
	};

	PINJECT_BUFFER InjectBuffer = NULL;
	SIZE_T Size = PAGE_SIZE;
	Status = ZwAllocateVirtualMemory(ZwCurrentProcess(), &InjectBuffer, 0, &Size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	if (NT_SUCCESS(Status)) {
		memcpy(InjectBuffer, Code, sizeof(Code));

		PVOID shellcode = NULL;
		SIZE_T shellcodeSize = sizeof(mmLoaderShellCode_x64);
		Status = ZwAllocateVirtualMemory(ZwCurrentProcess(), &shellcode, 0, &shellcodeSize, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		if (NT_SUCCESS(Status)) {
			memcpy(shellcode, mmLoaderShellCode_x64, sizeof(mmLoaderShellCode_x64));

			InjectBuffer->ShellCode = shellcode;
			InjectBuffer->ShellCodeSize = shellcodeSize;
			*(ULONG*)((PUCHAR)InjectBuffer + 5) = 0;
			*(ULONG_PTR*)((PUCHAR)InjectBuffer + 11) = (ULONG_PTR)DllBase;
			*(ULONG*)((PUCHAR)InjectBuffer + 21) = 1;
			*(ULONG_PTR*)((PUCHAR)InjectBuffer + 31) = (ULONG_PTR)&InjectBuffer->Status;//这个参数是输出参数，返回句柄
			*(ULONG_PTR*)((PUCHAR)InjectBuffer + 41) = (ULONG_PTR)InjectBuffer->ShellCode;
			*(ULONG_PTR*)((PUCHAR)InjectBuffer + 53) = (ULONG_PTR)&InjectBuffer->Complete;//这个没什么用，这个是一个固定的值，可能是检测当前是否执行到了这里，完整性检测？从名字来看的话
			*(ULONG_PTR*)((PUCHAR)InjectBuffer + 69) = (ULONG_PTR)&InjectBuffer->ModuleHandle;
			return InjectBuffer;
		}
		else {
			ZwFreeVirtualMemory(NtCurrentProcess(), &InjectBuffer, &Size, MEM_RELEASE);
		}
	}
	return NULL;
}

PINJECT_BUFFER GetWow64Code1(IN PVOID DllBase) 
{
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Code[] = {
		0x68, 0, 0, 0, 0,                       // push pdwError            offset +1 
		0x68, 0, 0, 0, 0,                       // push bCallEntry          offset +6
		0x68, 0, 0, 0, 0,                       // push ModuleBase          offset +11
		0x68, 0, 0, 0, 0,                       // push type				offset +16
		0xE8, 0, 0, 0, 0,                       // call shellcode           offset +21
		0x83, 0xC4, 0x10,						// add esp,16
		0xBA, 0, 0, 0, 0,                       // mov edx, COMPLETE_OFFSET     offset +29
		0xC7, 0x02, 0x7E, 0x1E, 0x37, 0xC0,     // mov [edx], CALL_COMPLETE     
		0xBA, 0, 0, 0, 0,                       // mov edx, Handle_OFFSET       offset +40
		0x89, 0x02,                             // mov [edx], eax
		0xC3									// ret 4
	};

	PINJECT_BUFFER InjectBuffer = NULL;
	SIZE_T Size = PAGE_SIZE;
	Status = ZwAllocateVirtualMemory(ZwCurrentProcess(), &InjectBuffer, 0, &Size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	if (NT_SUCCESS(Status)) {
		memcpy(InjectBuffer, Code, sizeof(Code));

		PVOID shellcode = NULL;
		SIZE_T shellcodeSize = sizeof(mmLoaderShellCode_x86);
		Status = ZwAllocateVirtualMemory(ZwCurrentProcess(), &shellcode, 0, &shellcodeSize, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		if (NT_SUCCESS(Status)) {
			memcpy(shellcode, mmLoaderShellCode_x86, sizeof(mmLoaderShellCode_x86));

			InjectBuffer->ShellCode = shellcode;
			InjectBuffer->ShellCodeSize = shellcodeSize;
			*(ULONG*)((PUCHAR)InjectBuffer + 1) = (ULONG)(ULONG_PTR)&InjectBuffer->Status;//这个参数是输出参数，返回句柄
			*(ULONG*)((PUCHAR)InjectBuffer + 6) = 1;
			*(ULONG*)((PUCHAR)InjectBuffer + 11) = (ULONG)(ULONG_PTR)DllBase;
			*(ULONG*)((PUCHAR)InjectBuffer + 16) = 0;
			*(ULONG*)((PUCHAR)InjectBuffer + 21) = (ULONG)((ULONG_PTR)InjectBuffer->ShellCode - ((ULONG_PTR)InjectBuffer + 21) - 5 + 1);
			*(ULONG*)((PUCHAR)InjectBuffer + 29) = (ULONG)(ULONG_PTR)&InjectBuffer->Complete;//这个没什么用，这个是一个固定的值，可能是检测当前是否执行到了这里，完整性检测？从名字来看的话
			*(ULONG*)((PUCHAR)InjectBuffer + 40) = (ULONG)(ULONG_PTR)&InjectBuffer->ModuleHandle;
			return InjectBuffer;
		}
		else {
			ZwFreeVirtualMemory(NtCurrentProcess(), &InjectBuffer, &Size, MEM_RELEASE);
		}
	}
	return NULL;
}

//SSDT
ULONG GetIndexByName(UCHAR* sdName)
{
	NTSTATUS Status;
	HANDLE FileHandle;
	IO_STATUS_BLOCK ioStatus;
	FILE_STANDARD_INFORMATION FileInformation;
	//设置NTDLL路径
	UNICODE_STRING uniFileName;
	RtlInitUnicodeString(&uniFileName, L"\\SystemRoot\\system32\\ntdll.dll");

	//初始化打开文件的属性
	OBJECT_ATTRIBUTES objectAttributes;
	InitializeObjectAttributes(&objectAttributes, &uniFileName,
		OBJ_KERNEL_HANDLE | OBJ_CASE_INSENSITIVE, NULL, NULL);
	//创建文件

	Status = IoCreateFile(&FileHandle, FILE_READ_ATTRIBUTES | SYNCHRONIZE, &objectAttributes,
		&ioStatus, 0, FILE_READ_ATTRIBUTES, FILE_SHARE_READ, FILE_OPEN, FILE_SYNCHRONOUS_IO_NONALERT,
		NULL, 0, CreateFileTypeNone, NULL, IO_NO_PARAMETER_CHECKING);
	if (!NT_SUCCESS(Status))
		return 0;
	//获取文件信息

	Status = ZwQueryInformationFile(FileHandle, &ioStatus, &FileInformation,
		sizeof(FILE_STANDARD_INFORMATION), FileStandardInformation);
	if (!NT_SUCCESS(Status)) {
		ZwClose(FileHandle);
		return 0;
	}
	//判断文件大小是否过大
	if (FileInformation.EndOfFile.HighPart != 0) {
		ZwClose(FileHandle);
		return 0;
	}
	//取文件大小
	ULONG uFileSize = FileInformation.EndOfFile.LowPart;


	//分配内存
	PVOID pBuffer = ExAllocatePoolWithTag(PagedPool, (ULONG64)uFileSize + 0x100, 0);
	if (pBuffer == NULL) {
		ZwClose(FileHandle);
		return 0;
	}

	//从头开始读取文件
	LARGE_INTEGER byteOffset;
	byteOffset.LowPart = 0;
	byteOffset.HighPart = 0;
	Status = ZwReadFile(FileHandle, NULL, NULL, NULL, &ioStatus, pBuffer, uFileSize, &byteOffset, NULL);
	if (!NT_SUCCESS(Status)) {
		ZwClose(FileHandle);
		return 0;
	}
	//取出导出表
	PIMAGE_DOS_HEADER  pDosHeader;
	PIMAGE_NT_HEADERS  pNtHeaders;
	PIMAGE_SECTION_HEADER pSectionHeader;
	ULONGLONG     FileOffset;//这里是64位数的，所以这里不是32个字节
	PIMAGE_EXPORT_DIRECTORY pExportDirectory;
	//DLL内存数据转成DOS头结构
	pDosHeader = (PIMAGE_DOS_HEADER)pBuffer;
	//取出PE头结构
	pNtHeaders = (PIMAGE_NT_HEADERS)((ULONGLONG)pBuffer + pDosHeader->e_lfanew);
	//判断PE头导出表表是否为空


	if (pNtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress == 0)
		return 0;

	//取出导出表偏移
	FileOffset = pNtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;

	//取出节头结构
	pSectionHeader = (PIMAGE_SECTION_HEADER)((ULONGLONG)pNtHeaders + sizeof(IMAGE_NT_HEADERS));
	PIMAGE_SECTION_HEADER pOldSectionHeader = pSectionHeader;
	//遍历节结构进行地址运算
	for (UINT16 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
		if (pSectionHeader->VirtualAddress <= FileOffset && FileOffset <= (ULONG64)(pSectionHeader->VirtualAddress) + (ULONG64)(pSectionHeader->SizeOfRawData))
			FileOffset = FileOffset - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
	}

	//导出表地址
	pExportDirectory = (PIMAGE_EXPORT_DIRECTORY)((ULONGLONG)pBuffer + FileOffset);
	//取出导出表函数地址
	PULONG AddressOfFunctions;
	FileOffset = pExportDirectory->AddressOfFunctions;
	//遍历节结构进行地址运算
	pSectionHeader = pOldSectionHeader;
	for (UINT16 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
		if (pSectionHeader->VirtualAddress <= FileOffset && FileOffset <= (ULONG64)(pSectionHeader->VirtualAddress) + (ULONG64)(pSectionHeader->SizeOfRawData))
			FileOffset = FileOffset - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
	}
	AddressOfFunctions = (PULONG)((ULONGLONG)pBuffer + FileOffset);//这里注意一下foa和rva

	//取出导出表函数名字
	PUSHORT AddressOfNameOrdinals;
	FileOffset = pExportDirectory->AddressOfNameOrdinals;

	//遍历节结构进行地址运算
	pSectionHeader = pOldSectionHeader;
	for (UINT16 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
		if (pSectionHeader->VirtualAddress <= FileOffset && FileOffset <= (ULONG64)(pSectionHeader->VirtualAddress) + (ULONG64)(pSectionHeader->SizeOfRawData))
			FileOffset = FileOffset - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
	}
	AddressOfNameOrdinals = (PUSHORT)((ULONGLONG)pBuffer + FileOffset);//注意一下foa和rva

	//取出导出表函数序号
	PULONG AddressOfNames;
	FileOffset = pExportDirectory->AddressOfNames;

	//遍历节结构进行地址运算
	pSectionHeader = pOldSectionHeader;
	for (UINT16 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
		if (pSectionHeader->VirtualAddress <= FileOffset && FileOffset <= (ULONG64)(pSectionHeader->VirtualAddress) + (ULONG64)(pSectionHeader->SizeOfRawData))
			FileOffset = FileOffset - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
	}
	AddressOfNames = (PULONG)((ULONGLONG)pBuffer + FileOffset);//注意一下foa和rva

	//DbgPrint("\n AddressOfFunctions %llX AddressOfNameOrdinals %llX AddressOfNames %llX  \n", (ULONGLONG)AddressOfFunctions- (ULONGLONG)pBuffer, (ULONGLONG)AddressOfNameOrdinals- (ULONGLONG)pBuffer, (ULONGLONG)AddressOfNames- (ULONGLONG)pBuffer);
	//DbgPrint("\n AddressOfFunctions %llX AddressOfNameOrdinals %llX AddressOfNames %llX  \n", pExportDirectory->AddressOfFunctions, pExportDirectory->AddressOfNameOrdinals, pExportDirectory->AddressOfNames);

	//分析导出表
	ULONG uNameOffset = 0;
	ULONG uOffset = 0;
	LPSTR FunName;
	PVOID pFuncAddr;
	ULONG uServerIndex;
	ULONG uAddressOfNames;
	for (ULONG uIndex = 0; uIndex < pExportDirectory->NumberOfNames; uIndex++, AddressOfNames++, AddressOfNameOrdinals++) {
		uAddressOfNames = *AddressOfNames;
		pSectionHeader = pOldSectionHeader;
		for (UINT32 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
			if (pSectionHeader->VirtualAddress <= uAddressOfNames && uAddressOfNames <= pSectionHeader->VirtualAddress + pSectionHeader->SizeOfRawData)
				uOffset = uAddressOfNames - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
		}
		FunName = (LPSTR)((ULONGLONG)pBuffer + uOffset);
		if (FunName[0] == 'Z' && FunName[1] == 'w') {
			pSectionHeader = pOldSectionHeader;
			uOffset = (ULONG)AddressOfFunctions[*AddressOfNameOrdinals];
			for (UINT32 Index = 0; Index < pNtHeaders->FileHeader.NumberOfSections; Index++, pSectionHeader++) {
				if (pSectionHeader->VirtualAddress <= uOffset && uOffset <= pSectionHeader->VirtualAddress + pSectionHeader->SizeOfRawData)
					uNameOffset = uOffset - pSectionHeader->VirtualAddress + pSectionHeader->PointerToRawData;
			}
			pFuncAddr = (PVOID)((ULONGLONG)pBuffer + uNameOffset);
			uServerIndex = *(PULONG)((ULONGLONG)pFuncAddr + 4);
			FunName[0] = 'N';
			FunName[1] = 't';
			if (!_stricmp(FunName, (const char*)sdName)) {//获得指定的编号
				ExFreePoolWithTag(pBuffer, 0);
				ZwClose(FileHandle);
				return uServerIndex;
			}
		}
	}

	ExFreePoolWithTag(pBuffer, 0);
	ZwClose(FileHandle);
	return 0;
}

ULONGLONG GetSSDTFuncCurAddr(ULONG id)
{
	ULONG dwtmp = 0;
	PULONG ServiceTableBase = NULL;
	ServiceTableBase = (PULONG)KeServiceDescriptorTable->ServiceTableBase;
	dwtmp = ServiceTableBase[id];
	dwtmp = dwtmp >> 4;
	return (ULONG64)dwtmp + (ULONG64)ServiceTableBase;//需要先右移4位之后加上基地址，就可以得到ssdt的地址
}

ULONG Get_Prevmode_offset()
{
	ULONG PreviousModeOffset = 0;
	for (ULONG64 addr = (ULONG64)ExGetPreviousMode; addr < (ULONG64)ExGetPreviousMode + 20; addr++)
	{
		if (MmIsAddressValid((PVOID)addr) && *(unsigned char*)(addr) == 0x80 && MmIsAddressValid((PVOID)(addr + 5)) && *(unsigned char*)(addr + 5) == 0xC3)
		{
			PreviousModeOffset = *(ULONG*)(addr + 1);
			break;
		}
	}

	if (PreviousModeOffset == 0)
	{
		RTL_OSVERSIONINFOEXW    osverinfo;
		memset(&osverinfo, 0, sizeof(RTL_OSVERSIONINFOEXW));
		osverinfo.dwOSVersionInfoSize = sizeof(RTL_OSVERSIONINFOEXW);

		if (RtlGetVersion((RTL_OSVERSIONINFOW*)&osverinfo) == STATUS_SUCCESS)
		{
			//DbgPrint("[MyDrv]     dwMajorVersion = %d   dwMinorVersion = %d  \n", osverinfo.dwMajorVersion, osverinfo.dwMinorVersion);
			if (osverinfo.dwMajorVersion == 6 && osverinfo.dwMinorVersion == 1)
			{
				PreviousModeOffset = 0x1F6;  //Win7 x64
			}
			else
			{
				PreviousModeOffset = 0x232;  //Win10 - Win11  x64
			}
		}
	}
	return PreviousModeOffset;
}

int dv_SearchMem(char* memSourc, int memSize, char* searchdata, int len, int searchstart, BOOLEAN reversesearch)
{
	int dataindex = -1;
	if (memSourc == NULL || memSize <= len || len <= 0 || searchstart < 0)
	{
		return dataindex;
	}
	char* startp = memSourc + searchstart;
	char* endp = memSourc + memSize - len;

	char* curp = startp;
	while (curp >= memSourc && curp <= endp)
	{
		if (memcmp(curp, searchdata, len) == 0)
		{
			dataindex = (int)(curp - memSourc);
			break;
		}
		if (reversesearch)
			curp = curp - 1;
		else
			curp = curp + 1;
	}
	return dataindex;
}

ULONGLONG GetKeServiceDescriptorTable64_2()
{
	char KiSystemServiceStart_pattern[] = "\x8B\xF8\xC1\xEF\x07\x83\xE7\x20\x25\xFF\x0F\x00\x00";    //特征码
	PUCHAR StartSearchAddress = (PUCHAR)ZwClose;
	PUCHAR CodeScanStart = (PUCHAR)NtClose;
	int  searchsize = (int)(CodeScanStart - StartSearchAddress);
	PUCHAR ssdtaddr = 0, memaddr = 0;
	//dv_SearchMem功能就是从StartSearchAddress开始搜索searchsize大小的内存块有没有KiSystemServiceStart_pattern特征,有就返回特征所在偏移
	int of = dv_SearchMem((char*)StartSearchAddress, searchsize, KiSystemServiceStart_pattern, sizeof(KiSystemServiceStart_pattern) - 1, 0, FALSE);
	if (of > 0)
	{
		of = dv_SearchMem((char*)StartSearchAddress, searchsize, "\x4C\x8D\x15", 3, of, FALSE);
		if (of > 0)
		{
			memaddr = StartSearchAddress + of;
			ssdtaddr = memaddr + 7 + ((*(LONG*)(memaddr + 3)));
		}
	}
	return (ULONGLONG)ssdtaddr;
}

ULONGLONG GetKeServiceDescriptorTable64()
{
	PUCHAR StartSearchAddress = (PUCHAR)__readmsr(0xC0000082);
	PUCHAR EndSearchAddress = StartSearchAddress + 0x500;
	PUCHAR i = NULL;
	UCHAR b1 = 0, b2 = 0, b3 = 0;
	ULONG templong = 0;
	ULONGLONG addr = 0;
	for (i = StartSearchAddress; i < EndSearchAddress; i++)
	{
		if (MmIsAddressValid(i) && MmIsAddressValid(i + 1) && MmIsAddressValid(i + 2))
		{
			b1 = *i;
			b2 = *(i + 1);
			b3 = *(i + 2);
			if (b1 == 0x4c && b2 == 0x8d && b3 == 0x15) //4c8d15
			{
				memcpy(&templong, i + 3, 4);
				addr = (ULONGLONG)templong + (ULONGLONG)i + 7;
				return addr;
			}
		}
	}
	return 0;
}

NTSTATUS Inject_DLL(IN ULONG ProcessPid, IN  PVOID DLLAddress, IN ULONG DLLLength)
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS pEProcess = NULL;
	KAPC_STATE ApcState = { 0 };
	BOOLEAN IsWow64 = FALSE;
	PUCHAR pPrevMode;
	UCHAR prevMode;
	HANDLE ThreadHandle = NULL;
	OBJECT_ATTRIBUTES ObjectAttributes = { 0 };
	LARGE_INTEGER Timeout = { 0 };
	InitializeObjectAttributes(&ObjectAttributes, NULL, OBJ_KERNEL_HANDLE, NULL, NULL);




	PVOID dll_buff = ExAllocatePool(NonPagedPool, DLLLength);  //申请内核地址
	if (dll_buff == NULL)
	{
		//DbgPrint("[+]ExAllocatePool:Fail\n");
		return STATUS_UNSUCCESSFUL;
	}
	RtlCopyMemory(dll_buff, DLLAddress, DLLLength);//把要写入的数据存在内核地址里


	Status = PsLookupProcessByProcessId((HANDLE)ProcessPid, &pEProcess);
	if (!NT_SUCCESS(Status))
	{
		//DbgPrint("[+]PsLookupProcessByProcessId:Fail\n");
		ExFreePool(dll_buff); //释放内核地址
		return STATUS_UNSUCCESSFUL;
	}
	IsWow64 = (PsGetProcessWow64Process(pEProcess) != NULL) ? TRUE : FALSE;


	KeStackAttachProcess(pEProcess, &ApcState);

	PVOID DllBase = NULL;
	SIZE_T dllSize = DLLLength;
	PINJECT_BUFFER InjectBuffer = NULL;

	Status = ZwAllocateVirtualMemory(ZwCurrentProcess(), &DllBase, 0, &dllSize, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	if (NT_SUCCESS(Status))
	{
		memcpy(DllBase, dll_buff, dllSize);

		if (IsWow64) // x32注入
		{
			InjectBuffer = GetWow64Code1(DllBase);

		}
		else // x64注入
		{
			InjectBuffer = GetNativeCode1(DllBase);
		}
		if (InjectBuffer)
		{
			pPrevMode = (PUCHAR)PsGetCurrentThread() + Get_Prevmode_offset();
			prevMode = *pPrevMode;
			*pPrevMode = KernelMode;
			Status = NtCreateThreadEx(&ThreadHandle, THREAD_ALL_ACCESS, NULL, NtCurrentProcess(), InjectBuffer->Code, NULL, THREAD_CREATE_FLAGS_HIDE_FROM_DEBUGGER, 0, 0, 0, 0);
			*pPrevMode = prevMode;
			if (NT_SUCCESS(Status))
			{
				Timeout.QuadPart = -(60ll * 10 * 1000 * 1000);
				ZwWaitForSingleObject(ThreadHandle, TRUE, &Timeout);
				ZwClose(ThreadHandle);
			}
			if (IsWow64)
			{
				ULONG MyDLL_Address = *(ULONG*)InjectBuffer->ModuleHandle;
				RtlZeroMemory((PVOID)MyDLL_Address, 0x1000);//清除PE头
			}
			else
			{
				ULONG64 MyDLL_Address = *(ULONG64*)InjectBuffer->ModuleHandle;
				RtlZeroMemory((PVOID)MyDLL_Address, 0x1000);//清除PE头
			}
			SIZE_T Size = PAGE_SIZE;
			ZwFreeVirtualMemory(NtCurrentProcess(), &InjectBuffer->ShellCode, &InjectBuffer->ShellCodeSize, MEM_RELEASE);
			ZwFreeVirtualMemory(NtCurrentProcess(), &InjectBuffer, &Size, MEM_RELEASE);
			ZwFreeVirtualMemory(NtCurrentProcess(), &DllBase, &dllSize, MEM_RELEASE);
		}
	}
	KeUnstackDetachProcess(&ApcState);
	ObDereferenceObject(pEProcess);
	ExFreePool(dll_buff); //释放内核地址
	return Status;
}


VOID SetProcess(HANDLE GAIProcessId, HANDLE SETULONGPID)
{
	PEPROCESS eProcess;

	//取进程EPROCESS结构指针
	PsLookupProcessByProcessId(GAIProcessId, &eProcess);

	GAIProcessPid = Get64bitValue((PULONG64)((ULONG64)eProcess + UNIQUEPROCESSID_OFFSET)); //保存原来的进程PID  

	Set64bitValue((PULONG64)((ULONG64)eProcess + UNIQUEPROCESSID_OFFSET), (ULONG64)SETULONGPID);//写入新的PID值

	ObDereferenceObject(eProcess);
}

VOID ReSetProcess(HANDLE GAIProcessId)
{
	PEPROCESS eProcess;
	if (GAIProcessPid != 0)
	{
		//取进程EPROCESS结构指针
		PsLookupProcessByProcessId(GAIProcessId, &eProcess);

		Set64bitValue((PULONG64)((ULONG64)eProcess + UNIQUEPROCESSID_OFFSET), GAIProcessPid);//写入原来的PID值

		ObDereferenceObject(eProcess);
	}
}







OB_PREOP_CALLBACK_STATUS preCallACCESS(PVOID RegistrationContext, POB_PRE_OPERATION_INFORMATION pOperationInformation)//降权回调
{
	HANDLE pid = PsGetProcessId((PEPROCESS)pOperationInformation->Object);
	if (pid == AllProtectId)
	{
		pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess = PROCESS_ALL_ACCESS;

		pOperationInformation->Parameters->DuplicateHandleInformation.OriginalDesiredAccess = PROCESS_ALL_ACCESS;
	}
	return OB_PREOP_SUCCESS;
}
OB_PREOP_CALLBACK_STATUS preCall(PVOID RegistrationContext, POB_PRE_OPERATION_INFORMATION pOperationInformation)//提权回调
{
	HANDLE pid = PsGetProcessId((PEPROCESS)pOperationInformation->Object);
	if (pid == ObProtectId)
	{
		if (pOperationInformation->Operation == OB_OPERATION_HANDLE_CREATE)
		{
			if (pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_TERMINATE)
				pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_TERMINATE);
			if (pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_OPERATION)
				pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_OPERATION);
			if (pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_READ)
				pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_READ);
			if (pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_WRITE)
				pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_WRITE);
			if (pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_SUSPEND_RESUME)
				pOperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_SUSPEND_RESUME);
		}
		if (pOperationInformation->Operation == OB_OPERATION_HANDLE_DUPLICATE)
		{
			if (pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess & PROCESS_TERMINATE)
				pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess &= (~PROCESS_TERMINATE);
			if (pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess & PROCESS_VM_OPERATION)
				pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess &= (~PROCESS_VM_OPERATION);
			if (pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess & PROCESS_VM_READ)
				pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess &= (~PROCESS_VM_READ);
			if (pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess & PROCESS_VM_WRITE)
				pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess &= (~PROCESS_VM_WRITE);
			if (pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess & PROCESS_SUSPEND_RESUME)
				pOperationInformation->Parameters->DuplicateHandleInformation.DesiredAccess &= (~PROCESS_SUSPEND_RESUME);
		}
	}
	return OB_PREOP_SUCCESS;
}


NTSTATUS AllocMemory(IN ULONG ProcessPid, IN SIZE_T Size, OUT PVOID Buffer)
{
	NTSTATUS	Status = STATUS_SUCCESS;
	PEPROCESS	pEProcess = NULL;
	KAPC_STATE	ApcState = { 0 };
	PVOID BaseAddress = NULL;

	Status = PsLookupProcessByProcessId((HANDLE)ProcessPid, &pEProcess);
	if (!NT_SUCCESS(Status) && !MmIsAddressValid(pEProcess)) { return STATUS_UNSUCCESSFUL; }
	__try
	{
		KeStackAttachProcess(pEProcess, &ApcState);
		Status = ZwAllocateVirtualMemory(NtCurrentProcess(), &BaseAddress, 0, &Size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		RtlZeroMemory(BaseAddress, Size);
		*(PVOID*)Buffer = BaseAddress;
		KeUnstackDetachProcess(&ApcState);
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		KeUnstackDetachProcess(&ApcState);
		Status = STATUS_UNSUCCESSFUL;
	}
	ObDereferenceObject(pEProcess);
	return Status;
}

NTSTATUS FreeMemory(IN ULONG ProcessPid, IN PVOID BaseAddress)
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS pEProcess = NULL;
	KAPC_STATE ApcState = { 0 };
	SIZE_T alloc_lenght = 0;

	Status = PsLookupProcessByProcessId((HANDLE)ProcessPid, &pEProcess);
	if (!NT_SUCCESS(Status))
	{
		//DbgPrint("[+]PsLookupProcessByProcessId:Fail\n");
		return STATUS_UNSUCCESSFUL;
	}
	KeStackAttachProcess(pEProcess, &ApcState);

	Status = ZwFreeVirtualMemory(NtCurrentProcess(), &BaseAddress, &alloc_lenght, MEM_RELEASE);

	KeUnstackDetachProcess(&ApcState);
	ObDereferenceObject(pEProcess);
	return Status;
}


// 杀死进程函数
BOOLEAN KillProcess(LONG pid)
{
	HANDLE ProcessHandle;
	NTSTATUS status;
	OBJECT_ATTRIBUTES ObjectAttributes;
	CLIENT_ID Cid;

	// 初始化ObjectAttributes和Cid
	InitializeObjectAttributes(&ObjectAttributes, 0, 0, 0, 0);
	Cid.UniqueProcess = (HANDLE)pid;
	Cid.UniqueThread = 0;
	// 打开进程句柄
	status = ZwOpenProcess(&ProcessHandle, PROCESS_ALL_ACCESS, &ObjectAttributes, &Cid);
	if (NT_SUCCESS(status))
	{
		//DbgPrint("Open Process %d Successful!\n", pid);
		// 结束进程
		ZwTerminateProcess(ProcessHandle, status);
		// 关闭句柄
		ZwClose(ProcessHandle);
		return TRUE;
	}
	//DbgPrint("Open Process %d Failed!\n", pid);
	return FALSE;
}



NTSTATUS HideProcess(IN ULONG ProcessID) {
	PEPROCESS eprocess;
	if (NT_SUCCESS(PsLookupProcessByProcessId((HANDLE)ProcessID, &eprocess))) {
		ObDereferenceObject(eprocess);
		RemoveProcess((PLIST_ENTRY)((ULONG64)eprocess + 获取隐藏进程偏移()));//这个偏移 需要随系统更新
	}
	return STATUS_SUCCESS;
}

//驱动鼠键

NTSTATUS 驱动键盘(PHandlerContext hContext)
{
	PKEYBOARD_INPUT_DATA pTransStart = (PKEYBOARD_INPUT_DATA)hContext->pIoBuffer;
	PKEYBOARD_INPUT_DATA pTransEnd = pTransStart + 1;
	ULONG inputDataConsumed;
	gKoMCallBack.KeyboardClassServiceCallback(
		gKoMCallBack.KdbDeviceObject,
		pTransStart,
		pTransEnd,
		&inputDataConsumed);
	return STATUS_SUCCESS;
}

NTSTATUS 驱动鼠标(PHandlerContext hContext)
{
	PMOUSE_INPUT_DATA pTransStart = (PMOUSE_INPUT_DATA)hContext->pIoBuffer;
	PMOUSE_INPUT_DATA pTransEnd = pTransStart + 1;
	ULONG inputDataConsumed;
	gKoMCallBack.MouseClassServiceCallback(
		gKoMCallBack.MouDeviceObject,
		pTransStart,
		pTransEnd,
		&inputDataConsumed);
	return STATUS_SUCCESS;
}


// 设备I/O控制函数
NTSTATUS DispatchIoctl(PDEVICE_OBJECT DriverObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DriverObject);
	NTSTATUS Status = STATUS_SUCCESS;
	PDataStruct pInputData;//加的修改pid的
	
	PIO_STACK_LOCATION  IoStackLocation = NULL;
	PDataStruct InputData = NULL, OutputData = NULL;
	PDrKernelInjct DrInjectData = NULL;
	PDriver InputDataTwo = NULL, OutputDataTwo = NULL;
	PVOID pIoBuffer;
	ULONG OutputDataLength = 0, IoControlCode = 0;
	ULONG OutputDataLengthTwo = 0;
	ULONG uInSize = 0;
	ULONG uOutSize;

	// 获取IRP消息的数据
	IoStackLocation = IoGetCurrentIrpStackLocation(Irp);

	pInputData = Irp->AssociatedIrp.SystemBuffer;//加的修改pid的
	IoControlCode = IoStackLocation->Parameters.DeviceIoControl.IoControlCode;//加的修改pid的
	OutputDataLength = IoStackLocation->Parameters.DeviceIoControl.OutputBufferLength;//加的修改pid的
	OutputDataLengthTwo = IoStackLocation->Parameters.DeviceIoControl.OutputBufferLength;
	// 获取传过来的控制码
	IoControlCode = IoStackLocation->Parameters.DeviceIoControl.IoControlCode;
	InputData = Irp->AssociatedIrp.SystemBuffer;
	DrInjectData = Irp->AssociatedIrp.SystemBuffer;
	pIoBuffer = Irp->AssociatedIrp.SystemBuffer;
	OutputData = Irp->AssociatedIrp.SystemBuffer;
	InputDataTwo = Irp->AssociatedIrp.SystemBuffer;
	OutputDataTwo = Irp->AssociatedIrp.SystemBuffer;

	OutputDataLength = IoStackLocation->Parameters.DeviceIoControl.OutputBufferLength;
	uInSize = IoStackLocation->Parameters.DeviceIoControl.InputBufferLength;
	PIO_STACK_LOCATION pIrpStack;
	pIrpStack = IoStackLocation;
	// I/O Buffer
	// DeviceIoControl nInBufferSize
	// DeviceIoControl nOutBufferSize
	uOutSize = OutputDataLength;
	HandlerContext handlerContext = { pIrpStack,IoControlCode,pIoBuffer,uInSize,uOutSize };


	

	switch (IoControlCode)
	{
	case DrunkenDream_GetModuleBase:
	{
		ANSI_STRING AnsiBuffer = { 0 };
		UNICODE_STRING ModuleName = { 0 };
		AnsiBuffer.Buffer = ((PDataStruct)InputData)->Address;
		AnsiBuffer.Length = AnsiBuffer.MaximumLength = (USHORT)strlen(((PDataStruct)InputData)->Address);
		RtlAnsiStringToUnicodeString(&ModuleName, &AnsiBuffer, TRUE);
		Status = GetModuleBase((HANDLE)((PDataStruct)InputData)->ProcessId, ModuleName, OutputData);
		RtlFreeUnicodeString(&ModuleName);
		break;
	}
	case DrunkenDream_ReadMemory:
	{
		Status = ReadMemory((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, OutputData);
		break;
	}
	case DrunkenDream_WriteMemory:
	{
		Status = WriteMemory((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, InputData->Buffer);
		break;
	}
	case DrunkenDream_ReadMemory_附加:
	{
		ReadMemory_附加((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, OutputData);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_WriteMemory_附加:
	{

		WriteMemory_附加((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, InputData->Buffer);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_ReadMemory_内核拷贝:
	{

		Status = MmRead((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, OutputData);
		break;
	}
	case DrunkenDream_WriteMemory_内核拷贝:
	{

		Status = MmWrite((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, InputData->Buffer);
		break;
	}
	case DrunkenDream_ReadMemory_CR3:
	{

		//DbgPrint("DrunkenDream_ReadMemory_CR3进入");
		Status = CR3_Read((HANDLE)InputDataTwo->pid, InputDataTwo->address, InputDataTwo->size, OutputData);
		break;
	}
	case DrunkenDream_WriteMemory_CR3:
	{

		Status = CR3_Write((HANDLE)InputData->ProcessId, InputData->Address, InputData->Size, InputData->Buffer);
		break;
	}
	case DrunkenDream_Mouse:
	{
		HandlerContext handlerContext = { pIrpStack,IoControlCode,pIoBuffer,uInSize,uOutSize };
		Status = 驱动鼠标(&handlerContext);
		break;
	}
	case DrunkenDream_KeyBoard:
	{
		Status = 驱动键盘(&handlerContext);
		break;
	}
	case DrunkenDream_SetProtectProcessId:
	{

		Status = SetProtectProcessId(*(PULONG)InputData);
		break;
	}
	case DrunkenDream_SetPROTECT:
	{

		//调用修改PID
		SetProcess(((PDataStruct)InputData)->ProcessPid_定义, ((PDataStruct)InputData)->SetLongPid_定义);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_ReSetPROTECT:
	{

		//调用还原PID
		ReSetProcess(((PDataStruct)InputData)->ProcessPid_定义);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_AllocMemory:
	{

		AllocMemory(((PDataStruct)InputData)->ProcessId, ((PDataStruct)InputData)->Size, OutputData);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_FreeMemory:
	{

		FreeMemory(((PDataStruct)InputData)->ProcessId, ((PDataStruct)InputData)->Address);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_KILL:
	{

		//DbgPrint("Enter the IO \n");
		// 获取要杀死的进程的PID
		LONG pid = *(PLONG)(Irp->AssociatedIrp.SystemBuffer);
		//DbgPrint("Get PID : %d\n", pid);
		if (KillProcess(pid))
		{
			//DbgPrint("Kill Successful\n");
		}
		else
		{
			//DbgPrint("Kill Failed\n");
		}
		Status = STATUS_SUCCESS;
		break;
	}
	/*default:
		DbgPrint("Unknown CODE!\n");
		Status = STATUS_UNSUCCESSFUL;
		break;
	}
	*/



	case DrunkenDream_HIDE_PROCESS:
	{
		Status = HideProcess(*(PULONG)InputData);//隐藏进程
		break;
	}





	case DrunkenDream_InjectDLL:
	{

		NtCreateThreadEx = (fn_NtCreateThreadEx)(GetSSDTFuncCurAddr(GetIndexByName((UCHAR*)"NtCreateThreadEx")));
		Inject_DLL(((PDataStruct)InputData)->ProcessId, ((PDataStruct)InputData)->Address, ((PDataStruct)InputData)->Size);
		Status = STATUS_SUCCESS;
		break;
	}


	//进程降权 破图标
	case DrunkenDream_ObProtectAll:
	{

		AllProtectId = InputData->ProcessId;
		break;
	}
	case DrunkenDream_DeleteFile://强删文件
	{

		UNICODE_STRING DeleteFilePath = { 0 };
		RtlInitUnicodeString(&DeleteFilePath, InputData);
		ForceDeleteFile(DeleteFilePath);
		//DbgPrint("[Orange64] DeleteFilePath:%wZ\n", &DeleteFilePath);
		Status = STATUS_SUCCESS;
		break;
	}


	case DrunkenDream_LockFile://保护文件
	{

		UNICODE_STRING LockFilePath = { 0 };
		RtlInitUnicodeString(&LockFilePath, InputData);
		//DbgPrint("[Orange64] LockFilePath:%wZ\n", &LockFilePath);
		ProtectFile(LockFilePath);
		Status = STATUS_SUCCESS;
		break;
	}
	case DrunkenDream_PauseProcess:
	{

		Status = PauseProcess(*(PULONG)InputData);//暂停进程
		break;
	}
	case DrunkenDream_ResumeProcess:
	{

		Status = ResumeProcess(*(PULONG)InputData);//恢复进程
		break;
	}
	case DrunkenDream_KernelInjct:
	{

		WCHAR dllNameBuf[1024] = { 0 };
		DrKernelInjct* pTrans = (DrKernelInjct*)InputData;
		wcscat(dllNameBuf, (PCWCHAR)pTrans->DLLpath);
		UNICODE_STRING dllName;
		RtlInitUnicodeString(&dllName, dllNameBuf);
		BOOL 状态 = InjectDll((HANDLE)DrInjectData->ProcessId, dllName);
		if (状态)
		{
			Status = STATUS_SUCCESS;
		}
		else
		{
			Status = STATUS_UNSUCCESSFUL;
		}
		break;
	}
	case DrunkenDream_HideWindow:
	{
		Status = WindowHide(*(HWND*)InputData);
		break;
	}
	case DrunkenDream_ReadPhyAddress:
	{
		SIZE_T BytesTransferred = 0;
		Status = ReadPhysicalAddress(InputData->Address, OutputData, InputData->Size, &BytesTransferred);
		break;
	}
	case DrunkenDream_WritePhyAddress:
	{
		SIZE_T BytesTransferred = 0;
		Status = WritePhysicalAddress(InputData->Address, InputData->Buffer, InputData->Size, &BytesTransferred);
		break;
	}
	case DrunkenDream_SearchSignCode:
	{
		PSearchSignCodeInfo SearchData = (PSearchSignCodeInfo)InputData;
		Status = FeatureCodeSearch(SearchData->ProcessId, SearchData->Address, SearchData->Code, SearchData->Size, SearchData->Type, SearchData->Buffer);
		break;
	}
	default:
		Status = STATUS_UNSUCCESSFUL;
		break;
	}
	if (Status == STATUS_SUCCESS)
	{
		Irp->IoStatus.Information = OutputDataLength;
	}
	else
	{
		Irp->IoStatus.Information = 0;
	}
	Irp->IoStatus.Status = Status;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return Status;
}
// 驱动入口函数
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
	//DbgPrint("进入内核");
	NTSTATUS Status = STATUS_SUCCESS;
	
	
	//改进程
	PBYTE apiaddr = NULL;
	UNICODE_STRING	routineName;
	//改进程

	UNREFERENCED_PARAMETER(RegistryPath);




	Status = searchKdbServiceCallBack(DriverObject);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}
	Status = searchMouServiceCallBack(DriverObject);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}
	//NTSTATUS Status = STATUS_SUCCESS;
	DriverObject->MajorFunction[IRP_MJ_CREATE] = DispatchCreate;
	DriverObject->MajorFunction[IRP_MJ_CLOSE] = DispatchCreate;
	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DispatchIoctl; 
	DriverObject->DriverUnload = DriverUnload;
	// 通过循环将设备创建、读写、关闭等函数设置为通用的DeviceApi


	//取函数地址
	RtlInitUnicodeString(&routineName, L"PsGetProcessId");//修改进程ID
	//改进程
	apiaddr = MmGetSystemRoutineAddress(&routineName);
	UNIQUEPROCESSID_OFFSET = *(PDWORD)(apiaddr + 3);
	//改进程
	/*
	*/
	
	/*获取未导出函数的地址*/
	/*
	UNICODE_STRING NotExportedFunctionAddress = { 0 };
	RtlInitUnicodeString(&NotExportedFunctionAddress, L"PsGetProcessWow64Process");
	pPsGetProcessWow64ProcessT = (PsGetProcessWow64ProcessT)MmGetSystemRoutineAddress(&NotExportedFunctionAddress);
	RtlInitUnicodeString(&NotExportedFunctionAddress, L"PsGetProcessPeb");
	pPsGetProcessPebT = (PsGetProcessPebT)MmGetSystemRoutineAddress(&NotExportedFunctionAddress);*/
	

	
	// 将设备名转换为Unicode字符串  取设备名称
	RtlInitUnicodeString(&DeviceName, DEVICE_NAME);


	// 创建设备对象
	Status = IoCreateDevice(DriverObject, 0, &DeviceName, FILE_DEVICE_UNKNOWN, 0, FALSE, &DeviceObject);
	//DbgPrint("Iocreate:%d", Status);
	if (!NT_SUCCESS(Status)) return Status;
	RtlInitUnicodeString(&LineName, LINK_NAME);

	//创建符号链接
	Status = IoCreateSymbolicLink(&LineName, &DeviceName);
	//DbgPrint("IoCreateSymbolicLink:%d", Status);
	if (!NT_SUCCESS(Status))
	{
		IoDeleteDevice(DeviceObject);
		return Status;
	}

	PLDR_DATA_TABLE_ENTRY section = (PLDR_DATA_TABLE_ENTRY)DriverObject->DriverSection;
	/*删除自身驱动文件*/
	DeleteDriverFile(&section->FullDllName);

	
	PLDR_DATA_TABLE_ENTRY Ldr = (PLDR_DATA_TABLE_ENTRY)DriverObject->DriverSection;
	Ldr->Flags |= 0x20;
	/*UNICODE_STRING altitude = {0};

	RtlInitUnicodeString(&altitude, L"429630");
	CmRegisterCallbackEx((PEX_CALLBACK_FUNCTION)RegistryCallback, &altitude, &altitude, &RegistryCallback, &regcookie, NULL);*/
	Status = StartObCallBack();
	


	/*
	//注册表通讯初始化
	UNICODE_STRING altitude = { 0 };
	RtlInitUnicodeString(&altitude, L"321008");
	Status = CmRegisterCallbackEx((PEX_CALLBACK_FUNCTION)Callback, &altitude, DriverObject, NULL, &Cookie2, NULL);*/
	DeleteRegEditEntry(RegistryPath);
	//DbgPrint("StartObCallBack:%d", Status);
	return Status;
	
	

}

NTSTATUS DispatchCreate(PDEVICE_OBJECT DriverObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DriverObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;


}


/*
//注册表通讯
NTSTATUS Callback(PVOID a1, PVOID a2, PVOID a3) {
	
	UNREFERENCED_PARAMETER(a1);
	if (a2 == NULL || a3 == NULL) return STATUS_UNSUCCESSFUL;
	NTSTATUS Status = STATUS_SUCCESS;
	
	REG_NOTIFY_CLASS Notify = (REG_NOTIFY_CLASS)(ULONG64)a2;
	switch (Notify)
	{
	case RegNtSetValueKey: {
		
		PREG_SET_VALUE_KEY_INFORMATION RegInfo = reinterpret_cast<PREG_SET_VALUE_KEY_INFORMATION>(a3);
		if (RegInfo->Type == REG_BINARY && RegInfo->DataSize == sizeof(Driver))
		{
			
			PDriver InputData = reinterpret_cast<PDriver>(RegInfo->Data);
			
			if (KeGetCurrentIrql() != PASSIVE_LEVEL) return STATUS_UNSUCCESSFUL;
			switch (InputData->flag)
			{
			case READ: {
			
				if (InputData->pid <= 0 || InputData->address <= 0 || InputData->address > 0x7FFFFFFFFFFF || InputData->size <= 0 || InputData->buffer <= 0) break;
				
				PEPROCESS pEProcess = NULL;
				Status = PsLookupProcessByProcessId((HANDLE)InputData->pid, &pEProcess);
			
				if (NT_SUCCESS(Status) && pEProcess != NULL)
				{
					ULONG64 TargetAddress = InputData->address;
					SIZE_T TargetSize = InputData->size;
					SIZE_T read = 0;
				
					PUCHAR Var = reinterpret_cast<PUCHAR>(pEProcess);
					ULONG64 CR3 = *(ULONG64*)(Var + bit64);
					if (!CR3) CR3 = *(ULONG64*)(Var + GetDirectoryTableOffset());
					while (TargetSize)
					{
					
						ULONG64 PhysicalAddress = TransformationCR3(CR3, TargetAddress + read);
						if (!PhysicalAddress) break;
					
						ULONG64 ReadSize = min(PAGE_SIZE - (PhysicalAddress & 0xfff), TargetSize);
						SIZE_T BytesTransferred = 0;
						Status = ReadPhysicalAddress(reinterpret_cast<PVOID>(PhysicalAddress), reinterpret_cast<PVOID>(InputData->buffer + read), ReadSize, &BytesTransferred);
						TargetSize -= BytesTransferred;
						read += BytesTransferred;
						if (!NT_SUCCESS(Status)) break;
						if (!BytesTransferred) break;
					}
					
					ObDereferenceObject(pEProcess);
				}
				break;
			}
			case WRITE: {
				
				if (InputData->pid <= 0 || InputData->address <= 0 || InputData->address > 0x7FFFFFFFFFFF || InputData->size <= 0 || InputData->buffer <= 0) break;
				
				PEPROCESS pEProcess = NULL;
				Status = PsLookupProcessByProcessId((HANDLE)InputData->pid, &pEProcess);
				
				if (NT_SUCCESS(Status) && pEProcess != NULL)
				{
					ULONG64 TargetAddress = InputData->address;
					SIZE_T TargetSize = InputData->size;
					SIZE_T read = 0;
					
					PUCHAR Var = reinterpret_cast<PUCHAR>(pEProcess);
					ULONG64 CR3 = *(ULONG64*)(Var + bit64);
					if (!CR3) CR3 = *(ULONG64*)(Var + GetDirectoryTableOffset());
					while (TargetSize)
					{
					
						ULONG64 PhysicalAddress = TransformationCR3(CR3, TargetAddress + read);
						if (!PhysicalAddress) break;
					
						ULONG64 WriteSize = min(PAGE_SIZE - (PhysicalAddress & 0xfff), TargetSize);
						SIZE_T BytesTransferred = 0;
						Status = WritePhysicalAddress(reinterpret_cast<PVOID>(PhysicalAddress), reinterpret_cast<PVOID>(InputData->buffer + read), WriteSize, &BytesTransferred);
						TargetSize -= BytesTransferred;
						read += BytesTransferred;
						if (!NT_SUCCESS(Status)) break;
						if (!BytesTransferred) break;
					}
					
					ObDereferenceObject(pEProcess);
				}
				break;
			}
			case GETMODULE: {
				
				if (InputData->pid <= 0 || InputData->buffer <= 0) break;
				KAPC_STATE apc;
				PEPROCESS pEProcess = NULL;
				PPEB32 PEB32 = NULL;
				PPEB64 PEB64 = NULL;
				ULONG64 ModulesBase = 0;
				PLDR_DATA_TABLE_ENTRY32 LdrDataEntry32 = NULL;
				PLDR_DATA_TABLE_ENTRY64 LdrDataEntry64 = NULL;
				PLIST_ENTRY32 ListEntryStart32 = NULL, ListEntryEnd32 = NULL;
				PLIST_ENTRY64 ListEntryStart64 = NULL, ListEntryEnd64 = NULL;
				
				Status = PsLookupProcessByProcessId((HANDLE)InputData->pid, &pEProcess);

			
				if (NT_SUCCESS(Status) && pEProcess != NULL)
				{
					
					PMDL mdl = IoAllocateMdl((PVOID)InputData->buffer, InputData->size, 0, 0, NULL);
					if (!mdl) break;
					MmBuildMdlForNonPagedPool(mdl);
					PVOID Map = MmMapLockedPages(mdl, KernelMode);
					if (!Map)
					{
						IoFreeMdl(mdl);
						break;
					}
				
					KeStackAttachProcess(pEProcess, &apc);
					PEB32 = pPsGetProcessWow64Process(pEProcess);
					UNICODE_STRING ModuleName;
					RtlInitUnicodeString(&ModuleName, (PCWSTR)Map);
					
					if (PEB32 != NULL)
					{
						
						ListEntryStart32 = ListEntryEnd32 = (PLIST_ENTRY32)(((PEB_LDR_DATA32*)PEB32->Ldr)->InMemoryOrderModuleList.Flink);
						do {
							LdrDataEntry32 = (PLDR_DATA_TABLE_ENTRY32)CONTAINING_RECORD(ListEntryStart32, LDR_DATA_TABLE_ENTRY32, InMemoryOrderLinks);
						
							UNICODE_STRING QueryModuleName = { 0 };
							RtlInitUnicodeString(&QueryModuleName, (PWCHAR)LdrDataEntry32->BaseDllName.Buffer);
							
							if (RtlEqualUnicodeString(&ModuleName, &QueryModuleName, TRUE))
							{
								ModulesBase = (ULONG64)LdrDataEntry32->DllBase;
								RtlCopyMemory(Map, &ModulesBase, sizeof(ModulesBase));
								break;
							}
							ListEntryStart32 = (PLIST_ENTRY32)ListEntryStart32->Flink;
						} while (ListEntryStart32 != ListEntryEnd32);
					}
					else {
						PEB64 = pPsGetProcessPeb(pEProcess);
					
						ListEntryStart64 = ListEntryEnd64 = (PLIST_ENTRY64)(((PEB_LDR_DATA64*)PEB64->Ldr)->InMemoryOrderModuleList.Flink);
						do {
							LdrDataEntry64 = (PLDR_DATA_TABLE_ENTRY64)CONTAINING_RECORD(ListEntryStart64, LDR_DATA_TABLE_ENTRY64, InMemoryOrderLinks);
							
							UNICODE_STRING QueryModuleName = { 0 };
							RtlInitUnicodeString(&QueryModuleName, (PWCHAR)LdrDataEntry64->BaseDllName.Buffer);
							if (RtlEqualUnicodeString(&ModuleName, &QueryModuleName, TRUE))
							{
								ModulesBase = (ULONG64)LdrDataEntry64->DllBase;
								RtlCopyMemory(Map, &ModulesBase, sizeof(ModulesBase));
								break;
							}
							ListEntryStart64 = (PLIST_ENTRY64)ListEntryStart64->Flink;
						} while (ListEntryStart64 != ListEntryEnd64);
					}
					
					KeUnstackDetachProcess(&apc);
				
					MmUnmapLockedPages(Map, mdl);
					IoFreeMdl(mdl);
				}
				break;
			}
						  Status = STATUS_SUCCESS;
			default:
				break;
			}
		}
		break;
	}
	default:
		break;
	}
	return Status;
}



*/







//BOOL RegdOb = FALSE;

//驱动卸载
VOID DriverUnload(PDRIVER_OBJECT DriverObject) {
	UNREFERENCED_PARAMETER(DriverObject);
	
	StopObCallBack();
	
	//CmUnRegisterCallback(Cookie2);
	/*CmUnRegisterCallback(regcookie);
	for (ULONG i = 10; i > 0; i--)
	{
		LARGE_INTEGER integer;
		integer.QuadPart = -1000;
		integer.QuadPart *= 10000;
		KeDelayExecutionThread(KernelMode, FALSE, &integer);
	}*/
	//删除符号链接
	IoDeleteSymbolicLink(&LineName);
	//删除通讯对象设备
	IoDeleteDevice(DeviceObject);
}

VOID RemoveProcess(PLIST_ENTRY pList) {
	if (pList->Flink != pList && pList->Blink != pList) {
		pList->Flink->Blink = pList->Blink;
		pList->Blink->Flink = pList->Flink;
		pList->Flink = pList;
		pList->Blink = pList;
	}
}

/*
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
}*/

