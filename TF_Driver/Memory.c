#include "Tf.h"
/*定义系统偏移*/
ULONG GetDirectoryTableOffset() {
	RTL_OSVERSIONINFOW Version;
	RtlGetVersion(&Version);
	switch (Version.dwBuildNumber)
	{
	case 17763:		//1809
		return 0x0278;
		break;
	case 18362:   //1903
		return 0x280;
		break;
	case 18363:		//1909
		return 0x0280;
		break;
	case 19041:		//2004
		return 0x0388;
		break;
	case 19042: //20H2
		return 0x0388;
		break;
	case 19044: //21H2
		return 0x0388;
		break;
	case 19045: //22H2
		return 0x0388;
		break;
	case 19569:		//20H2
		return 0x0388;
		break;
	case 20180:		//21H1
		return 0x0388;
		break;
	case 26100:
		return 0x158;
	case 26200:
		return 0x158;
		break;
	}
	return 0x0388;
}
VOID GetKeServiceDescriptorTableAddrX64()
{
	PUCHAR StartSearchAddress = NULL;
	PUCHAR EndSearchAddress = NULL;
	PUCHAR i = NULL;
	UCHAR b1 = 0, b2 = 0, b3 = 0;
	LONG templong = 0;
	ULONGLONG addr = 0;
	RTL_OSVERSIONINFOW Version = { 0 };
	Version.dwOSVersionInfoSize = sizeof(Version);
	RtlGetVersion(&Version);
	if (Version.dwBuildNumber >= 17763)
	{
		StartSearchAddress = (PUCHAR)__readmsr(0xC0000082);
		for (i = StartSearchAddress; i < StartSearchAddress + 0x500; i++)
		{
			if (MmIsAddressValid(i) && MmIsAddressValid(i + 5))
			{
				b1 = *i;
				b2 = *(i + 5);
				if (b1 == 0xe9 && b2 == 0xc3)
				{
					memcpy(&templong, i + 1, 4);
					StartSearchAddress = i + 5 + templong;
					break;
				}
			}
		}
	}
	else {
		StartSearchAddress = (PUCHAR)__readmsr(0xC0000082);
	}
	EndSearchAddress = StartSearchAddress + 0x500;
	for (i = StartSearchAddress; i < EndSearchAddress; i++)
	{
		if (MmIsAddressValid(i) && MmIsAddressValid(i + 1) && MmIsAddressValid(i + 2))
		{
			b1 = *(i);
			b2 = *(i + 1);
			b3 = *(i + 2);
			if (b1 == 0x4c && b2 == 0x8d && b3 == 0x15)
			{
				memcpy(&templong, i + 3, 4);
				addr = (ULONGLONG)templong + (ULONGLONG)i + 7;
				break;
			}
		}
	}
	KeServiceDescriptorTable = (PSYSTEM_SERVICE_TABLE)addr;
}
VOID RtlZeroMemoryEx(PVOID pDst, SIZE_T Size) {

	for (SIZE_T i = 0; i < Size; i++) {

		((BYTE*)pDst)[i] = (BYTE)0;
	}
}
BOOL SDTInitialization()
{
	if (KeServiceDescriptorTable == NULL)
	{
		GetKeServiceDescriptorTableAddrX64();
		if (KeServiceDescriptorTable == NULL)
			return FALSE;
	}
	return TRUE;
}
VOID RtlCopyMemoryEx(PVOID pDst, PVOID pSrc, SIZE_T Size){

	for (SIZE_T i = 0; i < Size; i++) {

		((BYTE*)pDst)[i] = ((BYTE*)pSrc)[i];
	}
}
LPBYTE RtlAllocateMemory(SIZE_T Size) {

	LPBYTE Result = (LPBYTE)(ExAllocatePoolWithTag(NonPagedPool, Size, 'SG'));

	if (Result != NULL) {

		RtlZeroMemoryEx(Result, Size);
	}

	return Result;
}
VOID RtlFreeMemoryEx(LPVOID pDst){

	if (pDst != NULL) {

		ExFreePoolWithTag(pDst, 'SG');

		pDst = NULL;
	}
}

PVOID KernelLoadLibrary(const wchar_t* full_dll_path)
{
	HANDLE hSection = NULL, hFile = NULL;
	UNICODE_STRING dllName = { 0 };
	PVOID BaseAddress = NULL;
	SIZE_T size = 0;
	NTSTATUS stat = 0;
	OBJECT_ATTRIBUTES oa = { sizeof(oa), 0, &dllName, OBJ_CASE_INSENSITIVE };
	IO_STATUS_BLOCK iosb = { 0 };
	RtlInitUnicodeString(&dllName, full_dll_path);
	stat = ZwOpenFile(&hFile, FILE_EXECUTE | SYNCHRONIZE, &oa, &iosb,
		FILE_SHARE_READ, FILE_SYNCHRONOUS_IO_NONALERT);

	if (!NT_SUCCESS(stat)) {
		return 0;
	}
	oa.ObjectName = 0;
	stat = ZwCreateSection(&hSection, SECTION_ALL_ACCESS, &oa, 0, PAGE_EXECUTE,
		0x1000000, hFile);
	if (!NT_SUCCESS(stat)) {
		return 0;
	}
	stat = ZwMapViewOfSection(hSection, NtCurrentProcess(), &BaseAddress, 0,
		1000, 0, &size, (SECTION_INHERIT)1, MEM_TOP_DOWN, PAGE_READWRITE);
	if (!NT_SUCCESS(stat)) {
		return 0;
	}
	ZwClose(hSection);
	ZwClose(hFile);
	return BaseAddress;
}
PVOID GeModuleExport(IN PVOID pBase, IN PCCHAR name_ord)
{
	PIMAGE_DOS_HEADER pDosHdr = (PIMAGE_DOS_HEADER)pBase;
	PIMAGE_NT_HEADERS32 pNtHdr32 = NULL;
	PIMAGE_NT_HEADERS64 pNtHdr64 = NULL;
	PIMAGE_EXPORT_DIRECTORY pExport = NULL;
	ULONG expSize = 0;
	ULONG_PTR pAddress = 0;
	PUSHORT pAddressOfOrds;
	PULONG  pAddressOfNames;
	PULONG  pAddressOfFuncs;
	ULONG i;
	ASSERT(pBase != NULL);
	if (pBase == NULL)
	{
		return NULL;
	}
	if (pDosHdr->e_magic != IMAGE_DOS_SIGNATURE)
	{
		return NULL;
	}
	pNtHdr32 = (PIMAGE_NT_HEADERS32)((PUCHAR)pBase + pDosHdr->e_lfanew);
	pNtHdr64 = (PIMAGE_NT_HEADERS64)((PUCHAR)pBase + pDosHdr->e_lfanew);
	if (pNtHdr32->Signature != IMAGE_NT_SIGNATURE)
	{
		return NULL;
	}
	if (pNtHdr32->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC)
	{
		pExport = (PIMAGE_EXPORT_DIRECTORY)(pNtHdr64->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress + (ULONG_PTR)pBase);
		expSize = pNtHdr64->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	}
	else
	{
		pExport = (PIMAGE_EXPORT_DIRECTORY)(pNtHdr32->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress + (ULONG_PTR)pBase);
		expSize = pNtHdr32->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	}
	pAddressOfOrds = (PUSHORT)(pExport->AddressOfNameOrdinals + (ULONG_PTR)pBase);
	pAddressOfNames = (PULONG)(pExport->AddressOfNames + (ULONG_PTR)pBase);
	pAddressOfFuncs = (PULONG)(pExport->AddressOfFunctions + (ULONG_PTR)pBase);
	for (i = 0; i < pExport->NumberOfFunctions; ++i)
	{
		USHORT OrdIndex = 0xFFFF;
		PCHAR  pName = NULL;
		if ((ULONG_PTR)name_ord <= 0xFFFF)
		{
			OrdIndex = (USHORT)i;
		}
		else if ((ULONG_PTR)name_ord > 0xFFFF && i < pExport->NumberOfNames)
		{
			pName = (PCHAR)(pAddressOfNames[i] + (ULONG_PTR)pBase);
			OrdIndex = pAddressOfOrds[i];
		}
		else
		{
			return NULL;
		}
		if (((ULONG_PTR)name_ord <= 0xFFFF && (USHORT)((ULONG_PTR)name_ord) == OrdIndex + pExport->Base) ||
			((ULONG_PTR)name_ord > 0xFFFF && strcmp(pName, name_ord) == 0))
		{
			pAddress = pAddressOfFuncs[OrdIndex] + (ULONG_PTR)pBase;
			if (pAddress >= (ULONG_PTR)pExport && pAddress <= (ULONG_PTR)pExport + expSize)
			{
				return NULL;
			}
			break;
		}
	}
	return (PVOID)pAddress;
}
ULONG64 GetSSDTFuncCurAddrByIndex(PCHAR funname)
{
	UNICODE_STRING  functionname = { 0 };
	PUCHAR zwcloseproc = NULL;
	PUCHAR zwreadfileproc = NULL;
	PUCHAR zwcreatefileproc = NULL;
	HANDLE ntdll = NULL;
	LONG scale = 0;
	ULONG funaddrid = 0;
	ULONG zwreadid = 0;
	ULONG zwcreateid = 0;
	ULONG_PTR uptret = 0;
	RtlInitUnicodeString(&functionname, L"ZwClose");
	zwcloseproc = (PUCHAR)MmGetSystemRoutineAddress(&functionname);
	if (!zwcloseproc)
	{
		return FALSE;
	}
	ntdll = KernelLoadLibrary(L"\\SystemRoot\\System32\\ntdll.dll");
	if (!ntdll)
	{
		return FALSE;
	}
	ULONG_PTR tempfunaddr = 0;
	ULONG_PTR pfnzwreadfile = 0;
	ULONG_PTR pfnzwcreatefile = 0;
	tempfunaddr = (ULONG_PTR)GeModuleExport(ntdll, funname);
	pfnzwreadfile = (ULONG_PTR)GeModuleExport(ntdll, "ZwReadFile");
	pfnzwcreatefile = (ULONG_PTR)GeModuleExport(ntdll, "ZwCreateFile");
	if (!tempfunaddr)
	{
		return 0;
	}
	funaddrid = *(PULONG)((PUCHAR)tempfunaddr + 4);
	zwreadid = *(PULONG)((PUCHAR)pfnzwreadfile + 4);
	zwcreateid = *(PULONG)((PUCHAR)pfnzwcreatefile + 4);
	RtlInitUnicodeString(&functionname, L"ZwReadFile");
	zwreadfileproc = (PUCHAR)MmGetSystemRoutineAddress(&functionname);
	RtlInitUnicodeString(&functionname, L"ZwCreateFile");
	zwcreatefileproc = (PUCHAR)MmGetSystemRoutineAddress(&functionname);
	if (!zwcreatefileproc || !zwreadfileproc)
	{
		return 0;
	}
	scale = (LONG)(((LONG)((DWORD_PTR)zwcreatefileproc - (DWORD_PTR)zwreadfileproc)) / (zwcreateid - zwreadid));
	if (!scale)
	{
		return 0;
	}
	uptret = (DWORD_PTR)((funaddrid - zwreadid) * scale + (DWORD_PTR)zwreadfileproc);
	return uptret;
}
LPBYTE RtlGetSystemFun(LPWSTR Name){

	UNICODE_STRING RoutineName;

	RtlInitUnicodeString(&RoutineName, Name);

	return (LPBYTE)(MmGetSystemRoutineAddress(&RoutineName));
}
NTSTATUS ZwCopyVirtualMemory(PEPROCESS FromProcess, LPVOID FromAddress, PEPROCESS ToProcess, LPVOID ToAddress, SIZE_T BufferSize, KPROCESSOR_MODE PreviousMode) {

	typedef NTSTATUS(NTAPI* fn_MmCopyVirtualMemory)(PEPROCESS, LPVOID, PEPROCESS, LPVOID, SIZE_T, KPROCESSOR_MODE, PSIZE_T);

	static fn_MmCopyVirtualMemory _MmCopyVirtualMemory = NULL;

	NTSTATUS Status = STATUS_UNSUCCESSFUL;

	if (_MmCopyVirtualMemory == NULL) {

		_MmCopyVirtualMemory = (fn_MmCopyVirtualMemory)(RtlGetSystemFun(L"MmCopyVirtualMemory"));
	}

	if (_MmCopyVirtualMemory != NULL) {

		SIZE_T NumberOfBytesCopied;

		Status = _MmCopyVirtualMemory(FromProcess, FromAddress, ToProcess, ToAddress, BufferSize, PreviousMode, &NumberOfBytesCopied);
	}

	return Status;
}
NTSTATUS OpenProcessEx(HANDLE hProcessId, PEPROCESS* pProcess, HANDLE* hProcess){
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	Status = PsLookupProcessByProcessId(hProcessId, pProcess);
	if (NT_SUCCESS(Status)) {
		if (hProcess != NULL) {
			Status = ObOpenObjectByPointer(*pProcess, OBJ_KERNEL_HANDLE, NULL, PROCESS_ALL_ACCESS, NULL, KernelMode, hProcess);
		}
		ObfDereferenceObject(*pProcess);
	}
	return Status;
}

NTSTATUS GetQueryVirtualMemory(HANDLE A, PVOID B, MEMORY_INFORMATION_CLASS C, PVOID D, ULONG E, PULONG F)
{
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	if (SDTInitialization())
	{
		if (!MmIsAddressValid(pNtQueryVirtualMemory))
			pNtQueryVirtualMemory = (NTSTATUS(__cdecl*)(HANDLE, PVOID, MEMORY_INFORMATION_CLASS, PVOID, ULONG, PULONG))GetSSDTFuncCurAddrByIndex("NtQueryVirtualMemory");
		if (MmIsAddressValid(pNtQueryVirtualMemory))
			Status = pNtQueryVirtualMemory(A, B, C, D, E, F);
	}
	return Status;
}
NTSTATUS ReadPhysicalAddress(PVOID address, PVOID buffer, SIZE_T size, SIZE_T* BytesTransferred)
{
	MM_COPY_ADDRESS Read = { 0 };
	Read.PhysicalAddress.QuadPart = (LONG64)address;
	return MmCopyMemory(buffer, Read, size, MM_COPY_MEMORY_PHYSICAL, BytesTransferred);
}
NTSTATUS WritePhysicalAddress(PVOID address, PVOID buffer, SIZE_T size, SIZE_T* BytesTransferred)
{
	if (!address) return STATUS_UNSUCCESSFUL;
	PHYSICAL_ADDRESS Write = { 0 };
	Write.QuadPart = (LONG64)address;
	PVOID map = MmMapIoSpaceEx(Write, size, PAGE_READWRITE);
	if (!map) return STATUS_UNSUCCESSFUL;
	RtlCopyMemory(map, buffer, size);
	*BytesTransferred = size;
	MmUnmapIoSpace(map, size);
	return STATUS_SUCCESS;
}
/*无附加CR3*/
ULONG64 TransformationCR3(ULONG64 cr3, ULONG64 VirtualAddress) {
	cr3 &= ~0xf;
	ULONG64 PAGE_OFFSET = VirtualAddress & ~(~0ul << 12);
	SIZE_T BytesTransferred = 0;
	ULONG64 a = 0, b = 0, c = 0;
	ReadPhysicalAddress((PVOID)(cr3 + 8 * ((VirtualAddress >> 39) & (0x1ffll))), &a, sizeof(a), &BytesTransferred);
	if (~a & 1) return 0;
	ReadPhysicalAddress((PVOID)((a & ((~0xfull << 8) & 0xfffffffffull)) + 8 * ((VirtualAddress >> 30) & (0x1ffll))), &b, sizeof(b), &BytesTransferred);
	if (~b & 1) return 0;
	if (b & 0x80) return (b & (~0ull << 42 >> 12)) + (VirtualAddress & ~(~0ull << 30));
	ReadPhysicalAddress((PVOID)((b & ((~0xfull << 8) & 0xfffffffffull)) + 8 * ((VirtualAddress >> 21) & (0x1ffll))), &c, sizeof(c), &BytesTransferred);
	if (~c & 1) return 0;
	if (c & 0x80) return (c & ((~0xfull << 8) & 0xfffffffffull)) + (VirtualAddress & ~(~0ull << 21));
	ULONG64 address = 0;
	ReadPhysicalAddress((PVOID)((c & ((~0xfull << 8) & 0xfffffffffull)) + 8 * ((VirtualAddress >> 12) & (0x1ffll))), &address, sizeof(address), &BytesTransferred);
	address &= ((~0xfull << 8) & 0xfffffffffull);
	if (!address) return 0;
	return address + PAGE_OFFSET;
}


NTSTATUS GetModuleBase(HANDLE ProcessId, UNICODE_STRING ModuleName, PVOID Buffer) {
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS Process = NULL;
	KAPC_STATE ApcState = { 0 };
	BOOLEAN IsWow64 = FALSE;
	ULONG64 MouduleAddress = 0;
	UNICODE_STRING CurrentName = { 0 };
	Status = PsLookupProcessByProcessId(ProcessId, &Process);
	if (!Process) {
		Status = STATUS_UNSUCCESSFUL;
		return Status;
	}
	IsWow64 = (PsGetProcessWow64Process(Process) != NULL) ? TRUE : FALSE;
	ObDereferenceObject(Process);
	KeStackAttachProcess(Process, &ApcState);
	if (IsWow64)
	{
		PPEB32 Peb = (PPEB32)PsGetProcessWow64Process(Process);
		for (PLIST_ENTRY32 ListEntry = (PLIST_ENTRY32)((PPEB_LDR_DATA32)Peb->Ldr)->InLoadOrderModuleList.Flink;
			ListEntry != &((PPEB_LDR_DATA32)Peb->Ldr)->InLoadOrderModuleList;
			ListEntry = (PLIST_ENTRY32)ListEntry->Flink)
		{
			PLDR_DATA_TABLE_ENTRY32 LdrEntry = CONTAINING_RECORD(ListEntry, LDR_DATA_TABLE_ENTRY32, InLoadOrderLinks);
			if (LdrEntry->BaseDllName.Buffer == 0) continue;
			RtlInitUnicodeString(&CurrentName, (PWCHAR)LdrEntry->BaseDllName.Buffer);
			if (RtlEqualUnicodeString(&ModuleName, &CurrentName, TRUE))
			{
				MouduleAddress = (ULONG64)LdrEntry->DllBase;
				break;
			}
		}
	}
	else
	{
		PPEB64 pPeb = (PPEB64)PsGetProcessPeb(Process);
		for (PLIST_ENTRY64 ListEntry = (PLIST_ENTRY64)((PPEB_LDR_DATA64)pPeb->Ldr)->InLoadOrderModuleList.Flink;
			ListEntry != &((PPEB_LDR_DATA64)pPeb->Ldr)->InLoadOrderModuleList;
			ListEntry = (PLIST_ENTRY64)ListEntry->Flink)
		{
			PLDR_DATA_TABLE_ENTRY64 LdrEntry = CONTAINING_RECORD(ListEntry, LDR_DATA_TABLE_ENTRY64, InLoadOrderLinks);
			if (LdrEntry->BaseDllName.Buffer == 0) continue;
			RtlInitUnicodeString(&CurrentName, (PWCHAR)LdrEntry->BaseDllName.Buffer);
			if (RtlEqualUnicodeString(&CurrentName, &ModuleName, TRUE))
			{
				MouduleAddress = LdrEntry->DllBase;
				break;
			}
		}
	}
	RtlCopyMemory(Buffer, &MouduleAddress, sizeof(ULONG64));
	KeUnstackDetachProcess(&ApcState);
	return Status;
}
NTSTATUS ReadMemory(IN ULONG ProcessID, IN  PVOID BaseAddress, IN ULONG Length, OUT PVOID Buffer)//MDL驱动读
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS ProcessEprocess = NULL;
	KAPC_STATE ApcState = { 0 };

	if (KeGetCurrentIrql() > PASSIVE_LEVEL)
	{
		return STATUS_UNSUCCESSFUL;
	}

	Status = PsLookupProcessByProcessId((HANDLE)ProcessID, &ProcessEprocess);
	if (!NT_SUCCESS(Status))
	{
		return STATUS_UNSUCCESSFUL;
	}

	//分配MDL内存 创建MDL来读取内存
	PMDL pMdl = IoAllocateMdl(Buffer, (ULONG)Length, 0, 0, NULL);
	if (!pMdl)
	{

		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);
		return STATUS_UNSUCCESSFUL;
	}


	//建立Mdl非分页池 构建的MDL映射到用户虚拟地址空间
	MmBuildMdlForNonPagedPool(pMdl);

	//映射并锁定MDL，返回映射页的起始地址
	PVOID Mapped = MmMapLockedPages(pMdl, KernelMode);
	if (!Mapped)
	{
		IoFreeMdl(pMdl);
		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);

		return STATUS_UNSUCCESSFUL;
	}
	//DbgPrint("map;\n,Buffer\n", Mapped, Buffer);
	//开始挂靠
	KAPC_STATE kApc;
	KeStackAttachProcess(ProcessEprocess, &kApc);


	//验证需要读取的目标内存地址是否有效
	if (MmIsAddressValid(BaseAddress))
	{
		//提升中断级
		KIRQL Kirql = KeRaiseIrqlToDpcLevel();
		//拷贝内存到我申请的内存池中
		RtlCopyMemory(Mapped, BaseAddress, Length);
		//恢复中断级
		KeLowerIrql(Kirql);
	}
	else
	{
		KeUnstackDetachProcess(&kApc);

		//解锁内存
		if (Mapped)
			MmUnmapLockedPages((PVOID)Mapped, pMdl);

		//释放MDL内存
		if (pMdl)
			IoFreeMdl(pMdl);

		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);

		return STATUS_UNSUCCESSFUL;
	}

	KeUnstackDetachProcess(&kApc);

	//解锁内存
	if (Mapped)
		MmUnmapLockedPages((PVOID)Mapped, pMdl);

	//释放MDL内存
	if (pMdl)
		IoFreeMdl(pMdl);

	if (ProcessEprocess)
		ObfDereferenceObject(ProcessEprocess);

	return STATUS_SUCCESS;

}
NTSTATUS WriteMemory(IN ULONG ProcessID, IN  PVOID BaseAddress, IN ULONG Length, IN PVOID Buffer)  
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS ProcessEprocess = NULL;
	KAPC_STATE ApcState = { 0 };


	if (KeGetCurrentIrql() > PASSIVE_LEVEL)
	{
		return STATUS_UNSUCCESSFUL;
	}

	Status = PsLookupProcessByProcessId((HANDLE)ProcessID, &ProcessEprocess);
	if (!NT_SUCCESS(Status))
	{
		return STATUS_UNSUCCESSFUL;
	}


	//分配MDL内存 创建MDL来读取内存
	PMDL pMdl = IoAllocateMdl(Buffer, (ULONG)Length, 0, 0, NULL);
	if (!pMdl)
	{
		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);
		return STATUS_UNSUCCESSFUL;
	}

	//建立Mdl非分页池 构建的MDL映射到用户虚拟地址空间
	MmBuildMdlForNonPagedPool(pMdl);

	//映射并锁定MDL，返回映射页的起始地址
	PVOID Mapped = MmMapLockedPages(pMdl, KernelMode);
	if (!Mapped)
	{
		IoFreeMdl(pMdl);

		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);

		return STATUS_UNSUCCESSFUL;
	}

	//开始挂靠
	KAPC_STATE kApc;
	KeStackAttachProcess(ProcessEprocess, &kApc);


	//验证需要读取的目标内存地址是否有效
	if (MmIsAddressValid(BaseAddress))
	{
		//提升中断级
		KIRQL Kirql = KeRaiseIrqlToDpcLevel();

		//修改Cr0寄存器 去除写保护（内存保护机制）
		ULONG64 Cr0 = __readcr0();
		Cr0 &= 0xfffffffffffeffff;
		__writecr0(Cr0);
		_disable();

		//拷贝我申请的内存到目标内存地址中
		RtlCopyMemory(BaseAddress, Mapped, Length);

		//复原Cr0寄存器
		Cr0 = __readcr0();
		Cr0 |= 0x10000;
		_enable();
		__writecr0(Cr0);

		//恢复中断级
		KeLowerIrql(Kirql);
	}
	else
	{
		KeUnstackDetachProcess(&kApc);

		//解锁内存
		if (Mapped)
			MmUnmapLockedPages((PVOID)Mapped, pMdl);

		//释放MDL内存
		if (pMdl)
			IoFreeMdl(pMdl);

		if (ProcessEprocess)
			ObfDereferenceObject(ProcessEprocess);

		return STATUS_UNSUCCESSFUL;
	}

	KeUnstackDetachProcess(&kApc);

	//解锁内存
	if (Mapped)
		MmUnmapLockedPages((PVOID)Mapped, pMdl);

	//释放MDL内存
	if (pMdl)
		IoFreeMdl(pMdl);

	if (ProcessEprocess)
		ObfDereferenceObject(ProcessEprocess);
	return STATUS_SUCCESS;

}
NTSTATUS ReadMemory_附加(IN ULONG ProcessPid, IN  PVOID BaseAddress, IN ULONG Length, OUT PVOID Buffer)
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS pEProcess = NULL;
	KAPC_STATE ApcState = { 0 };
	Status = PsLookupProcessByProcessId((HANDLE)ProcessPid, &pEProcess);
	if (!NT_SUCCESS(Status))
	{
		//DbgPrint("[+]PsLookupProcessByProcessId:Fail\n");
		return STATUS_UNSUCCESSFUL;
	}
	KeStackAttachProcess(pEProcess, &ApcState);
	__try
	{
		ProbeForRead(BaseAddress, Length, 1);//校验是否可读
		RtlCopyMemory(Buffer, BaseAddress, Length); //读取进程数据
		Status = STATUS_SUCCESS;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		Status = STATUS_UNSUCCESSFUL;

		RtlZeroMemory(Buffer, Length); //清零返回值
	}
	KeUnstackDetachProcess(&ApcState);
	ObDereferenceObject(pEProcess);
	return Status;
}
NTSTATUS WriteMemory_附加(IN ULONG ProcessPid, IN  PVOID BaseAddress, IN ULONG Length, IN PVOID Buffer)
{
	NTSTATUS Status = STATUS_SUCCESS;
	PEPROCESS pEProcess = NULL;
	KAPC_STATE ApcState = { 0 };


	PVOID temp_buff = ExAllocatePool(NonPagedPool, Length);  //申请内核地址
	if (temp_buff == NULL)
	{
		//DbgPrint("[+]ExAllocatePool:Fail\n");
		return STATUS_UNSUCCESSFUL;
	}
	RtlCopyMemory(temp_buff, Buffer, Length);//把要写入的数据存在内核地址里

	Status = PsLookupProcessByProcessId((HANDLE)ProcessPid, &pEProcess);
	if (!NT_SUCCESS(Status))
	{
		//DbgPrint("[+]PsLookupProcessByProcessId:Fail\n");
		ExFreePool(temp_buff); //释放内核地址
		return STATUS_UNSUCCESSFUL;
	}
	KeStackAttachProcess(pEProcess, &ApcState);
	__try
	{
		ProbeForWrite(BaseAddress, Length, 1);//校验是否可写
		RtlCopyMemory(BaseAddress, temp_buff, Length); //读取进程数据
		Status = STATUS_SUCCESS;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		Status = STATUS_UNSUCCESSFUL;
	}
	KeUnstackDetachProcess(&ApcState);
	ObDereferenceObject(pEProcess);
	ExFreePool(temp_buff); //释放内核地址
	return Status;
}
NTSTATUS MmCopy(PEPROCESS targetProcess, PVOID localBuffer, PVOID targetPointer, ULONG64 size, BOOLEAN write)
{
	if (!targetProcess || !localBuffer || !targetPointer || size == 0) {
		//KdPrint(("[-][%s]: 参数无效\n", __FUNCTION__));
		return STATUS_INVALID_PARAMETER;
	}
	PEPROCESS sourceProcess = NULL;
	PEPROCESS destinationProcess = NULL;
	PVOID sourceAddress = NULL;
	PVOID destinationAddress = NULL;
	SIZE_T bytesTransferred = 0;

	if (write) {
		sourceProcess = IoGetCurrentProcess();
		destinationProcess = targetProcess;
		sourceAddress = localBuffer;
		destinationAddress = targetPointer;
	}
	else {
		sourceProcess = targetProcess;
		destinationProcess = IoGetCurrentProcess();
		sourceAddress = targetPointer;
		destinationAddress = localBuffer;
	}

	NTSTATUS status = MmCopyVirtualMemory(
		sourceProcess,
		sourceAddress,
		destinationProcess,
		destinationAddress,
		size,
		KernelMode,
		&bytesTransferred
	);

	if (!NT_SUCCESS(status)) {
		/*KdPrint(("[-][%s]: Failed, status=0x%X, bytes=%llu, targetProcess=0x%p, write=%d, size=%llu, localBuffer=0x%p, targetPointer=0x%p\n",
			__FUNCTION__, status, bytesTransferred, targetProcess, write, size, localBuffer, targetPointer));*/
	}
	return status;
}
NTSTATUS MmCopyNew(HANDLE processId, PVOID localBuffer, PVOID targetPointer, ULONG64 size, BOOLEAN write)
{
	PEPROCESS pEprocess = NULL;
	NTSTATUS status = PsLookupProcessByProcessId(processId, &pEprocess);
	if (!NT_SUCCESS(status)) return status;
	status = MmCopy(pEprocess, localBuffer, targetPointer, size, write);
	if (!NT_SUCCESS(status)) return status;
	ObDereferenceObject(pEprocess);
	return STATUS_SUCCESS;
}
NTSTATUS MmRead(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID Buffer)
{
	return MmCopyNew(ProcessId, Buffer, Address, size, 0);
}
NTSTATUS MmWrite(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID Buffer)
{

	return MmCopyNew(ProcessId, Buffer, Address, size, 1);

}
NTSTATUS CR3_Read(HANDLE ProcessID, PVOID Address, ULONG64 size, PVOID Buffer)
{
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	if (ProcessID <= 0 || Address <= 0 || Address > 0x7FFFFFFFFFFF || size <= 0 || Buffer <= 0) return Status;
	PEPROCESS pEProcess = NULL;
	Status = PsLookupProcessByProcessId((HANDLE)ProcessID, &pEProcess);

	if (NT_SUCCESS(Status) && pEProcess != NULL)
	{
		ULONG64 TargetAddress = (ULONG64)Address;
		SIZE_T TargetSize = size;
		SIZE_T read = 0;
		//PUCHAR CurrentBuffer = (PUCHAR)Buffer; // 转换为字节指针以便算术运算

		PUCHAR Var = (PUCHAR)(pEProcess);
		ULONG64 CR3 = *(ULONG64*)(Var + 40);
		if (!CR3) CR3 = *(ULONG64*)(Var + GetDirectoryTableOffset());
		while (TargetSize)
		{			

			ULONG64 PhysicalAddress = TransformationCR3(CR3, TargetAddress + read);
			//DbgPrint("DrunkenDream_ReadMemory_CR3进入循环读取");
			if (!PhysicalAddress) break;

			
			ULONG64 ReadSize = min(PAGE_SIZE - (PhysicalAddress & 0xfff), TargetSize);
			SIZE_T BytesTransferred = 0;
			Status = ReadPhysicalAddress((PVOID)(PhysicalAddress), (PVOID)((ULONG64)Buffer + read), ReadSize, &BytesTransferred);//Buffer改动了
			
			//DbgPrint("Buffer:%d",Buffer);
			TargetSize -= BytesTransferred;
			read += BytesTransferred;
			
			if (!NT_SUCCESS(Status)) break;
			if (!BytesTransferred) break;
		}
		//DbgPrint("开始释放");

		ObDereferenceObject(pEProcess);
	}
	return Status;
}
NTSTATUS CR3_Write(HANDLE ProcessId, PVOID Address, ULONG64 size, PVOID *Buffer)
{
	DbgPrint("ProcessId:%lld , Address:%lld , Size:%lld ,Buffer1:%p Buffer2:%p", (HANDLE)ProcessId,Address, size, Buffer,*Buffer);
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	/*判断进程ID，内存地址，数据缓冲指针有无异常*/
	if (ProcessId <= 0 || Address <= 0 || Address > 0x7FFFFFFFFFFF || size <= 0 || Buffer <= 0) return Status;
	/*通过进程ID获取eprocess*/
	PEPROCESS pEProcess = NULL;
	Status = PsLookupProcessByProcessId((HANDLE)ProcessId, &pEProcess);
	/*判断pEProcess是否有效*/
	if (NT_SUCCESS(Status) && pEProcess != NULL)
	{
		ULONG64 TargetAddress = Address;
		SIZE_T TargetSize = size;
		SIZE_T read = 0;
		/*获取CR3用于转换*/
		PUCHAR Var = (PUCHAR)(pEProcess);
		ULONG64 CR3 = *(ULONG64*)(Var + 40);
		if (!CR3) CR3 = *(ULONG64*)(Var + GetDirectoryTableOffset());
		while (TargetSize)
		{
			/*开始循环切换到CR3*/
			ULONG64 PhysicalAddress = TransformationCR3(CR3, TargetAddress + read);
			if (!PhysicalAddress) break;
			/*写入物理内存*/
			ULONG64 WriteSize = min(PAGE_SIZE - (PhysicalAddress & 0xfff), TargetSize);
			SIZE_T BytesTransferred = 0;
			Status = WritePhysicalAddress((PVOID)(PhysicalAddress), (PVOID)(Buffer + read), WriteSize, &BytesTransferred);
			TargetSize -= BytesTransferred;
			read += BytesTransferred;
			if (!NT_SUCCESS(Status)) break;
			if (!BytesTransferred) break;
		}
		/*使用PsLookupProcessByProcessId会创建EProcess对象，增加对象引用次数，需要用到ObDereferenceObject删除EProcess对象指针*/
		ObDereferenceObject(pEProcess);
	}
	return Status;
}
NTSTATUS SearchSignCode(ULONG64 ProcessId, PVOID64 SignCode,ULONG32 SignCodeSize, ULONG32 Protect,PVOID64 Address,PVOID64 OutBuffer)
{
	NTSTATUS Status = STATUS_SUCCESS;
	if (OutBuffer == NULL) {
		return STATUS_UNSUCCESSFUL;
	}
	if (OutBuffer != NULL) {
		PEPROCESS pProcess = NULL;;
		HANDLE hProcess = NULL;
		Status = OpenProcessEx((HANDLE)(ProcessId), &pProcess, &hProcess);
		if (NT_SUCCESS(Status) != TRUE) {
			return Status;
		}
		if (NT_SUCCESS(Status) == TRUE) {
			PBYTE StartAddress = (PBYTE)(Address);
			PBYTE RelustAddress = NULL;
			MEMORY_BASIC_INFORMATION Mbi;
			RtlZeroMemoryEx(&Mbi, sizeof(Mbi));
			do
			{
				Status = GetQueryVirtualMemory(hProcess, StartAddress, MemoryBasicInformation, &Mbi, sizeof(Mbi), NULL);
				if (NT_SUCCESS(Status) != TRUE) {
					return Status;
				}
				if (NT_SUCCESS(Status) == TRUE) {
					if (Mbi.State == MEM_COMMIT && Mbi.Protect == Protect && Mbi.RegionSize) {
						PBYTE pMemBuffer = RtlAllocateMemory(Mbi.RegionSize);
						if (pMemBuffer != NULL) {
							if (NT_SUCCESS(ZwCopyVirtualMemory(pProcess, Mbi.BaseAddress, PsGetCurrentProcess(), pMemBuffer, Mbi.RegionSize, KernelMode))) {
								for (SIZE_T i = 0, r = NULL; i < (SIZE_T)(Mbi.RegionSize - SignCodeSize) && !RelustAddress; i++, r++) {
									for (SIZE_T j = NULL; j < SignCodeSize; j++) {
										if (((PCUCHAR)SignCode)[j] != 0xCC && ((PCUCHAR)SignCode)[j] != ((PCUCHAR)pMemBuffer)[i + j]) {
											r = NULL;
											break;
										}
									}
									if (r) {
										RelustAddress = (PBYTE)((PBYTE)Mbi.BaseAddress + i);
										break;
									}
								}
							}
							RtlFreeMemoryEx(pMemBuffer);
						}
					}
					StartAddress = (PBYTE)((ULONG64)Mbi.BaseAddress + (ULONG64)(Mbi.RegionSize ? Mbi.RegionSize : PAGE_SIZE));
				}
			} while (!RelustAddress);
			ObCloseHandle(hProcess, KernelMode);
			RtlCopyMemoryEx(OutBuffer, &RelustAddress, sizeof(RelustAddress));
			Status = STATUS_SUCCESS;
		}
	}
	return Status;
}





NTSTATUS PsLookupProcessByProcessIdEX(HANDLE ProcessId, PEPROCESS* Process, HANDLE* Handle) {
	NTSTATUS Status = STATUS_UNSUCCESSFUL;
	Status = PsLookupProcessByProcessId(ProcessId, Process);

	if (NT_SUCCESS(Status)) {
		if (Handle != NULL) Status = ObOpenObjectByPointer(*Process, OBJ_KERNEL_HANDLE, NULL, PROCESS_ALL_ACCESS, NULL, KernelMode, Handle);
		ObfDereferenceObject(*Process);
	}
	return Status;
}

LPBYTE ExAllocatePoolWithTagEX(SIZE_T Size) {
	LPBYTE Result = (LPBYTE)ExAllocatePoolWithTag(NonPagedPool, Size, 'KKDD');
	if (Result != NULL) for (SIZE_T i = 0; i < Size; i++) ((BYTE*)Result)[i] = (BYTE)0;
	return Result;
}

VOID ExFreePoolWithTagEX(LPVOID P) {
	if (P != NULL) {
		ExFreePoolWithTag(P, 'KKDD');
		P = NULL;
	}
}






// 申请内存
PVOID NewMem(HANDLE processId, ULONG size)
{
	// 检查进程ID是否为系统进程
	if (processId == 0 || processId == (HANDLE)4)
		return NULL;
	PEPROCESS tProcess = NULL;
	BOOLEAN isDereferenceObject = FALSE;
	BOOLEAN isAttachProcess = FALSE;
	KAPC_STATE apcState = { 0 };
	__try
	{
		// 获取进程信息
		if (!NT_SUCCESS(PsLookupProcessByProcessId(processId, &tProcess)))
			return NULL;
		isDereferenceObject = TRUE;
		ObDereferenceObject(tProcess);
		isDereferenceObject = FALSE;
		KeStackAttachProcess(tProcess, &apcState);
		isAttachProcess = TRUE;
		PVOID address = 0;
		SIZE_T allocSize = size;
		ZwAllocateVirtualMemory(NtCurrentProcess(), &address, 0, &allocSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		KeUnstackDetachProcess(&apcState);
		isAttachProcess = FALSE;
		if (address == 0)
			return NULL;
		else
			return address;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		if (isAttachProcess)
			KeUnstackDetachProcess(&apcState);
		if (isDereferenceObject)
			ObDereferenceObject(tProcess);
		return NULL;
	}
}

// 释放内存
BOOL DelMem(HANDLE processId, PVOID address)
{
	// 检查进程ID是否为系统进程
	if (processId == 0 || processId == (HANDLE)4)
		return FALSE;
	// 检查地址
	if ((ULONG64)address < 0x10000 || (ULONG64)address > 0x7FFFFFFFFFFF)
		return FALSE;
	PEPROCESS tProcess = NULL;
	BOOLEAN isDereferenceObject = FALSE;
	BOOLEAN isAttachProcess = FALSE;
	KAPC_STATE apcState = { 0 };
	__try
	{
		// 获取进程信息
		if (!NT_SUCCESS(PsLookupProcessByProcessId(processId, &tProcess)))
			return FALSE;
		isDereferenceObject = TRUE;
		ObDereferenceObject(tProcess);
		isDereferenceObject = FALSE;
		KeStackAttachProcess(tProcess, &apcState);
		isAttachProcess = TRUE;
		SIZE_T freeSize = 0;
		NTSTATUS status = ZwFreeVirtualMemory(NtCurrentProcess(), &address, &freeSize, MEM_RELEASE);
		KeUnstackDetachProcess(&apcState);
		isAttachProcess = FALSE;
		if (!NT_SUCCESS(status))
			return FALSE;
		else
			return TRUE;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		if (isAttachProcess)
			KeUnstackDetachProcess(&apcState);
		if (isDereferenceObject)
			ObDereferenceObject(tProcess);
		return FALSE;
	}
}

// 创建远程线程
BOOL CreateThread(HANDLE processId, PVOID startAddress, PVOID parmaAddress)
{
	// 检查进程ID是否为系统进程
	if (processId == 0 || processId == (HANDLE)4)
		return FALSE;
	// 检查地址
	if ((ULONG64)startAddress < 0x10000 || (ULONG64)startAddress > 0x7FFFFFFFFFFF)
		return FALSE;
	if ((ULONG64)parmaAddress > 0x7FFFFFFFFFFF)   // 参数地址可以为NULL
		return FALSE;
	// 获取进程信息
	PEPROCESS tProcess = NULL;
	KAPC_STATE apcState = { 0 };
	NTSTATUS status = STATUS_UNSUCCESSFUL;
	HANDLE threadHandle = NULL;
	BOOLEAN isDereferenceObject = FALSE;
	BOOLEAN isAttachProcess = FALSE;
	BOOLEAN isCloseHandle = FALSE;
	__try
	{
		if (!NT_SUCCESS(PsLookupProcessByProcessId(processId, &tProcess)))
			return FALSE;
		ObDereferenceObject(tProcess);
		isDereferenceObject = TRUE;
		KeStackAttachProcess(tProcess, &apcState);
		isAttachProcess = TRUE;
		status = RtlCreateUserThread(NtCurrentProcess(), NULL, FALSE, 0, 0, 0, startAddress, parmaAddress, &threadHandle, NULL);
		if (NT_SUCCESS(status))
		{
			LARGE_INTEGER time = { 0 };
			time.QuadPart = -(60ll * 10 * 1000 * 100);
			ZwWaitForSingleObject(threadHandle, TRUE, &time);
			// 关闭线程句柄
			isCloseHandle = TRUE;
			ZwClose(threadHandle);
			isCloseHandle = FALSE;
		}
		KeUnstackDetachProcess(&apcState);
		isAttachProcess = FALSE;
		ObDereferenceObject(tProcess);
		isDereferenceObject = FALSE;
		if (!NT_SUCCESS(status))
			return FALSE;
		else
			return TRUE;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		if (isCloseHandle)
			ZwClose(threadHandle);
		if (isAttachProcess)
			KeUnstackDetachProcess(&apcState);
		if (isDereferenceObject)
			ObDereferenceObject(tProcess);
		return FALSE;
	}
}

// DLL远程线程注入
static PVOID GetModuleExportAddress(IN PVOID moduleBase, IN PCCHAR functionName, IN PEPROCESS eProcess)
{
	PIMAGE_DOS_HEADER imageDosHeader = (PIMAGE_DOS_HEADER)moduleBase;
	PIMAGE_NT_HEADERS32 imageNtHeaders32 = NULL;
	PIMAGE_NT_HEADERS64 imageNtHeaders64 = NULL;
	PIMAGE_EXPORT_DIRECTORY imageExportDirectory = NULL;
	ULONG exportDirectorySize = 0;
	ULONG_PTR functionAddress = 0;

	if (moduleBase == NULL)
	{
		return NULL;
	}

	if (imageDosHeader->e_magic != IMAGE_DOS_SIGNATURE)
	{
		return NULL;
	}

	imageNtHeaders32 = (PIMAGE_NT_HEADERS32)((PUCHAR)moduleBase + imageDosHeader->e_lfanew);
	imageNtHeaders64 = (PIMAGE_NT_HEADERS64)((PUCHAR)moduleBase + imageDosHeader->e_lfanew);

	// 判断PE结构位数
	if (imageNtHeaders64->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC)
	{
		imageExportDirectory = (PIMAGE_EXPORT_DIRECTORY)(imageNtHeaders64->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress + (ULONG_PTR)moduleBase);
		exportDirectorySize = imageNtHeaders64->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	}
	else
	{
		imageExportDirectory = (PIMAGE_EXPORT_DIRECTORY)(imageNtHeaders32->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress + (ULONG_PTR)moduleBase);
		exportDirectorySize = imageNtHeaders32->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	}

	// 解析内存导出表
	PUSHORT pAddressOfOrds = (PUSHORT)(imageExportDirectory->AddressOfNameOrdinals + (ULONG_PTR)moduleBase);
	PULONG  pAddressOfNames = (PULONG)(imageExportDirectory->AddressOfNames + (ULONG_PTR)moduleBase);
	PULONG  pAddressOfFuncs = (PULONG)(imageExportDirectory->AddressOfFunctions + (ULONG_PTR)moduleBase);

	for (ULONG i = 0; i < imageExportDirectory->NumberOfFunctions; ++i)
	{
		USHORT ordIndex = 0xFFFF;
		PCHAR  pName = NULL;

		// 如果函数名小于等于0xFFFF 则说明是序号导出
		if ((ULONG_PTR)functionName <= 0xFFFF)
		{
			ordIndex = (USHORT)i;
		}

		// 否则则说明是名字导出
		else if ((ULONG_PTR)functionName > 0xFFFF && i < imageExportDirectory->NumberOfNames)
		{
			pName = (PCHAR)(pAddressOfNames[i] + (ULONG_PTR)moduleBase);
			ordIndex = pAddressOfOrds[i];
		}

		// 未知导出函数
		else
		{
			return NULL;
		}

		// 对比模块名是否是我们所需要的
		if (((ULONG_PTR)functionName <= 0xFFFF && (USHORT)((ULONG_PTR)functionName) == ordIndex + imageExportDirectory->Base) || ((ULONG_PTR)functionName > 0xFFFF && strcmp(pName, functionName) == 0))
		{
			// 是则保存下来
			functionAddress = pAddressOfFuncs[ordIndex] + (ULONG_PTR)moduleBase;
			break;
		}
	}
	return (PVOID)functionAddress;
}
static PVOID GetUserModuleAddress(IN PEPROCESS eProcess, IN PUNICODE_STRING moduleName, IN BOOLEAN isWow64)
{
	if (eProcess == NULL)
	{
		return NULL;
	}

	__try
	{
		// 定时250ms毫秒
		LARGE_INTEGER time = { 0 };
		time.QuadPart = -250ll * 10 * 1000;

		// 32位执行
		if (isWow64)
		{
			// 得到进程PEB进程环境块
			PPEB32 peb32 = (PPEB32)PsGetProcessWow64Process(eProcess);
			if (peb32 == NULL)
			{
				return NULL;
			}

			// 等待 250ms * 10
			for (INT i = 0; !peb32->Ldr && i < 10; i++)
			{
				// 等待一会在执行
				KeDelayExecutionThread(KernelMode, TRUE, &time);
			}

			// 没有找到返回空
			if (!peb32->Ldr)
			{
				return NULL;
			}

			// 搜索 InLoadOrderModuleList
			for (PLIST_ENTRY32 listEntry = (PLIST_ENTRY32)((PPEB_LDR_DATA32)peb32->Ldr)->InLoadOrderModuleList.Flink; listEntry != &((PPEB_LDR_DATA32)peb32->Ldr)->InLoadOrderModuleList; listEntry = (PLIST_ENTRY32)listEntry->Flink)
			{
				UNICODE_STRING unicodeString;
				PLDR_DATA_TABLE_ENTRY32 ldrDataTableEntry32 = CONTAINING_RECORD(listEntry, LDR_DATA_TABLE_ENTRY32, InLoadOrderLinks);
				RtlInitUnicodeString(&unicodeString, (PWCH)ldrDataTableEntry32->BaseDllName.Buffer);

				// 判断模块名是否符合要求
				if (RtlCompareUnicodeString(&unicodeString, moduleName, TRUE) == 0)
				{
					// 符合则返回模块基址
					return (PVOID)ldrDataTableEntry32->DllBase;
				}
			}
		}

		// 64位执行
		else
		{
			// 得到进程PEB进程环境块
			DDPPEB64 peb = (DDPPEB64)PsGetProcessPeb(eProcess);
			if (!peb)
			{
				return NULL;
			}

			// 等待
			for (INT i = 0; !peb->Ldr && i < 10; i++)
			{
				// 将当前线程置于指定间隔的可警报或不可操作的等待状态
				KeDelayExecutionThread(KernelMode, TRUE, &time);
			}
			if (!peb->Ldr)
			{
				return NULL;
			}

			// 遍历链表
			for (PLIST_ENTRY listEntry = peb->Ldr->InLoadOrderModuleList.Flink; listEntry != &peb->Ldr->InLoadOrderModuleList; listEntry = listEntry->Flink)
			{
				PLDR_DATA_TABLE_ENTRY ldrDataTableEntry = CONTAINING_RECORD(listEntry, LDR_DATA_TABLE_ENTRY, InLoadOrderLinks);

				// 判断模块名是否符合要求
				if (RtlCompareUnicodeString(&ldrDataTableEntry->BaseDllName, moduleName, TRUE) == 0)
				{
					// 返回模块基址
					return ldrDataTableEntry->DllBase;
				}
			}
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		return NULL;
	}

	return NULL;
}
static PVOID GetProcessAddress(HANDLE processId, PWCHAR dllName, PCCHAR functionName)
{
	PEPROCESS eProcess = NULL;
	NTSTATUS status = STATUS_SUCCESS;
	KAPC_STATE apcState;
	PVOID refAddress = 0;

	// 根据PID得到进程eProcess结构
	status = PsLookupProcessByProcessId(processId, &eProcess);
	if (status != STATUS_SUCCESS)
	{
		return 0;
	}

	// 判断目标进程是32位还是64位
	BOOLEAN isWow64 = (PsGetProcessWow64Process(eProcess) != NULL) ? TRUE : FALSE;

	// 验证地址是否可读
	if (!MmIsAddressValid(eProcess))
	{
		return NULL;
	}

	// 将当前线程连接到目标进程的地址空间(附加进程)
	KeStackAttachProcess((PRKPROCESS)eProcess, &apcState);

	__try
	{
		UNICODE_STRING dllUnicodeString = { 0 };
		PVOID baseAddress = NULL;

		// 得到进程内模块基地址
		RtlInitUnicodeString(&dllUnicodeString, dllName);

		baseAddress = GetUserModuleAddress(eProcess, &dllUnicodeString, isWow64);

		if (!baseAddress)
		{
			return NULL;
		}

		// 得到该函数地址
		refAddress = GetModuleExportAddress(baseAddress, functionName, eProcess);
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		return NULL;
	}

	// 取消附加
	KeUnstackDetachProcess(&apcState);
	return refAddress;
}
static BOOL RaWMemEx(HANDLE processId, PVOID address, ULONG size, PVOID buffer, UCHAR type)
{
	// 检查进程ID是否为系统进程
	if (processId == 0 || processId == (HANDLE)4)
		return FALSE;
	// 检查地址
	if ((ULONG64)address < 0x10000 || (ULONG64)address > 0x7FFFFFFFFFFF)
		return FALSE;
	// 定义变量
	PEPROCESS tProcess = NULL;
	PMDL mdl = NULL;
	KAPC_STATE apcState = { 0 };
	PVOID newMemory = NULL;
	// 记录状态
	BOOLEAN isDereferenceObject = FALSE;
	BOOLEAN isAttachProcess = FALSE;
	BOOLEAN isAllocareMdl = FALSE;
	BOOLEAN isMapLockedPages = FALSE;
	BOOLEAN isUnmapLockedPages = FALSE;
	__try
	{
		// 获取进程信息
		if (!NT_SUCCESS(PsLookupProcessByProcessId(processId, &tProcess)))
			return FALSE;
		isDereferenceObject = TRUE;
		ObDereferenceObject(tProcess);
		isDereferenceObject = FALSE;
		KeStackAttachProcess(tProcess, &apcState);
		isAttachProcess = TRUE;
		// 创建MDL
		mdl = IoAllocateMdl(address, size, FALSE, FALSE, NULL);
		if (!mdl)
		{
			KeUnstackDetachProcess(&apcState);
			return FALSE;
		}
		isAllocareMdl = TRUE;
		// 锁定MDL
		MmProbeAndLockPages(mdl, KernelMode, IoReadAccess);
		isMapLockedPages = TRUE;
		KeUnstackDetachProcess(&apcState);
		isAttachProcess = FALSE;
		// 映射MDL
		newMemory = MmMapLockedPagesSpecifyCache(mdl, KernelMode, MmNonCached, NULL, FALSE, NormalPagePriority);
		if (!newMemory)
		{
			MmUnlockPages(mdl);
			IoFreeMdl(mdl);
			return FALSE;
		}
		isUnmapLockedPages = TRUE;
		// 读写内存
		if (type == 0)
			RtlCopyMemory(buffer, newMemory, size);
		else
			RtlCopyMemory(newMemory, buffer, size);
		// 释放内存
		MmUnmapLockedPages(newMemory, mdl);
		isUnmapLockedPages = FALSE;
		// 解锁MDL
		MmUnlockPages(mdl);
		isMapLockedPages = FALSE;
		// 销毁MDL
		IoFreeMdl(mdl);
		isAllocareMdl = FALSE;
		return TRUE;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		if (isUnmapLockedPages)
			MmUnmapLockedPages(newMemory, mdl);
		if (isMapLockedPages)
			MmUnlockPages(mdl);
		if (isAllocareMdl)
			IoFreeMdl(mdl);
		if (isAttachProcess)
			KeUnstackDetachProcess(&apcState);
		if (isDereferenceObject)
			ObDereferenceObject(tProcess);
		return FALSE;
	}
}
BOOL InjectDll(HANDLE processId, UNICODE_STRING dllPath)
{
	// 检查进程ID是否为系统进程
	if (processId == 0 || processId == (HANDLE)4)
		return FALSE;
	// 判断dll路径大小
	BOOL status = FALSE;
	ULONG size = wcslen(dllPath.Buffer) * sizeof(WCHAR);
	// 申请一块内存用来存放DLL路径
	PVOID newMemory = NewMem(processId, size);
	if (newMemory == NULL)
		return FALSE;
	// 写入DLL路径
	//status = Utils::MDLWriteMemory((DWORD)processId, newMemory, size, (BYTE*)dllPath.buffer);
	status = RaWMemEx(processId, newMemory, size, dllPath.Buffer, 1);
	if (status == FALSE)
	{
		DelMem(processId, newMemory);
		return status;
	}
	//// 获取LoadLibraryW地址
	PVOID loadLibraryAddress = GetProcessAddress(processId, L"kernel32.dll", "LoadLibraryW");
	if (loadLibraryAddress == 0)
	{
		DelMem(processId, newMemory);
		return FALSE;
	}
	// 创建线程
	status = CreateThread(processId, loadLibraryAddress, newMemory);
	return status;
	//return TRUE;
}
NTSTATUS FeatureCodeSearch(ULONG64 ProcessId, ULONG64 Address, ULONG64 Code, ULONG64 CodeSize, ULONG64 Attribute, ULONG64 Buffer) {
	NTSTATUS Status = STATUS_UNSUCCESSFUL;

	if (Buffer == NULL) return Status;
	if (CodeSize == 0 || Code == NULL) return Status;
	if (!MmIsAddressValid((PVOID)Code)) return Status;

	PEPROCESS pProcess = NULL;
	HANDLE hProcess = NULL;
	Status = PsLookupProcessByProcessIdEX((HANDLE)ProcessId, &pProcess, &hProcess);
	if (!NT_SUCCESS(Status)) return Status;

	PBYTE StartSearchAddress = (PBYTE)Address;
	PBYTE ResultAddress = NULL;
	MEMORY_BASIC_INFORMATION Mbi = { 0 };
	BOOLEAN bContinueSearch = TRUE;

	while (bContinueSearch) {
		RtlZeroMemory(&Mbi, sizeof(Mbi));
		Status = ZwQueryVirtualMemory(hProcess, StartSearchAddress, MemoryBasicInformation, &Mbi, sizeof(Mbi), NULL);

		if (!NT_SUCCESS(Status) || Mbi.RegionSize == 0) break;

		PBYTE RegionStart = (PBYTE)Mbi.BaseAddress;
		PBYTE RegionEnd = RegionStart + Mbi.RegionSize;
		PBYTE SearchStartInRegion = (StartSearchAddress > RegionStart) ? StartSearchAddress : RegionStart;

		if (SearchStartInRegion >= RegionEnd) {
			StartSearchAddress = RegionEnd;
			continue;
		}

		if (Mbi.State == MEM_COMMIT) {
			BOOLEAN bIsReadable = (Mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY));
			BOOLEAN bIsInaccessible = (Mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD));

			if (bIsReadable && !bIsInaccessible) {
				BOOLEAN bAttributeMatch = TRUE;

				if (Attribute != 0) {
					bAttributeMatch = FALSE;

					if ((Attribute & PAGE_READONLY) && (Mbi.Protect & PAGE_READONLY)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_READWRITE) && (Mbi.Protect & PAGE_READWRITE)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_EXECUTE_READ) && (Mbi.Protect & PAGE_EXECUTE_READ)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_EXECUTE_READWRITE) && (Mbi.Protect & PAGE_EXECUTE_READWRITE)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_WRITECOPY) && (Mbi.Protect & PAGE_WRITECOPY)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_EXECUTE_WRITECOPY) && (Mbi.Protect & PAGE_EXECUTE_WRITECOPY)) bAttributeMatch = TRUE;
					if ((Attribute & PAGE_EXECUTE) && (Mbi.Protect & PAGE_EXECUTE)) bAttributeMatch = TRUE;
					if ((Attribute & 0x40) && (Mbi.Protect & 0x40)) bAttributeMatch = TRUE;
				}

				if (bAttributeMatch) {
					PBYTE pMemBuffer = ExAllocatePoolWithTagEX(Mbi.RegionSize);
					if (pMemBuffer != NULL) {
						SIZE_T BytesRead = 0;
						Status = MmCopyVirtualMemory(pProcess, RegionStart, IoGetCurrentProcess(), pMemBuffer, Mbi.RegionSize, KernelMode, &BytesRead);

						if (NT_SUCCESS(Status) && BytesRead >= CodeSize) {
							SIZE_T StartOffset = (SIZE_T)(SearchStartInRegion - RegionStart);

							for (SIZE_T i = StartOffset; i <= (BytesRead - CodeSize); i++) {
								BOOLEAN bMatch = TRUE;

								for (SIZE_T j = 0; j < CodeSize; j++) {
									UCHAR TargetByte = ((PCUCHAR)pMemBuffer)[i + j];
									UCHAR CodeByte = 0;

									if (MmIsAddressValid((PVOID)(Code + j))) CodeByte = ((PUCHAR)Code)[j];
									else {
										bMatch = FALSE;
										break;
									}

									if (CodeByte != 0xCC && CodeByte != TargetByte) {
										bMatch = FALSE;
										break;
									}
								}

								if (bMatch) {
									ResultAddress = RegionStart + i;

									if (ResultAddress != (PBYTE)Address) {
										bContinueSearch = FALSE;
										break;
									}
								}
							}
						}

						ExFreePoolWithTagEX(pMemBuffer);
					}
				}
			}
		}

		StartSearchAddress = RegionEnd;
		if ((ULONG64)StartSearchAddress > 0x7FFFFFFFFFFF) break;
	}

	if (hProcess != NULL) ObCloseHandle(hProcess, KernelMode);

	if (ResultAddress != NULL && ResultAddress != (PBYTE)Address) {
		if (MmIsAddressValid((PVOID)Buffer)) {
			*(PULONG64)Buffer = (ULONG64)ResultAddress;
			Status = STATUS_SUCCESS;
		}
		else {
			Status = STATUS_UNSUCCESSFUL;
		}
	}
	else {
		Status = STATUS_UNSUCCESSFUL;
	}
	return Status;
}