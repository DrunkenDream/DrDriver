#include "Tf.h"
PVOID RegistrationHandle = NULL;
HANDLE ProtectProcessId = NULL;
OB_PREOP_CALLBACK_STATUS PobPreOperationCallback(PVOID RegistrationContext, POB_PRE_OPERATION_INFORMATION OperationInformation);
NTSTATUS StartObCallBack() {
	NTSTATUS Status;
	OB_CALLBACK_REGISTRATION ObReg = { 0 };
	OB_OPERATION_REGISTRATION OpReg = { 0 };
	ObReg.Version = OB_FLT_REGISTRATION_VERSION;
	ObReg.OperationRegistrationCount = 1;
	ObReg.RegistrationContext = NULL;
	RtlInitUnicodeString(&ObReg.Altitude, L"249754");
	OpReg.ObjectType = PsProcessType;
	OpReg.Operations = OB_OPERATION_HANDLE_CREATE | OB_OPERATION_HANDLE_DUPLICATE;
	OpReg.PreOperation = PobPreOperationCallback;
	ObReg.OperationRegistration = &OpReg;
	Status = ObRegisterCallbacks(&ObReg, &RegistrationHandle);
	return Status;
}
VOID StopObCallBack() {
	if (RegistrationHandle) {
		ObUnRegisterCallbacks(RegistrationHandle);
		RegistrationHandle = NULL;
	}
}
OB_PREOP_CALLBACK_STATUS PobPreOperationCallback(PVOID RegistrationContext, POB_PRE_OPERATION_INFORMATION OperationInformation)
{
	UNREFERENCED_PARAMETER(RegistrationContext);
	HANDLE ProcessId = PsGetProcessId((PEPROCESS)OperationInformation->Object);
	if (ProtectProcessId == ProcessId && OperationInformation->ObjectType == *PsProcessType)
	{
		//DbgPrint("Protect process is be open");
		if (OperationInformation->Operation == OB_OPERATION_HANDLE_CREATE)
		{
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_TERMINATE)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_TERMINATE);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_OPERATION)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_OPERATION);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_READ)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_READ);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_WRITE)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_WRITE);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_SUSPEND_RESUME)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_SUSPEND_RESUME);
		}
		if (OperationInformation->Operation == OB_OPERATION_HANDLE_DUPLICATE)
		{
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_TERMINATE)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_TERMINATE);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_OPERATION)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_OPERATION);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_READ)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_READ);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_VM_WRITE)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_VM_WRITE);
			if (OperationInformation->Parameters->CreateHandleInformation.DesiredAccess & PROCESS_SUSPEND_RESUME)
				OperationInformation->Parameters->CreateHandleInformation.DesiredAccess &= (~PROCESS_SUSPEND_RESUME);
		}
	}
	return OB_PREOP_SUCCESS;
}

NTSTATUS SetProtectProcessId(HANDLE ProcessId) {
	
	ProtectProcessId = ProcessId;
	//DbgPrint("Protect process id = %d", ProcessId);
	return STATUS_SUCCESS;
}


NTSTATUS PauseProcess(ULONG PID)
{
	PEPROCESS pCurrentEprocess = NULL;
	PsLookupProcessByProcessId((HANDLE)PID, &pCurrentEprocess);
	if (pCurrentEprocess != NULL)
	{
		PsSuspendProcess(pCurrentEprocess);

		ObDereferenceObject(pCurrentEprocess);
		return STATUS_SUCCESS;
	}
	return STATUS_UNSUCCESSFUL;
}

NTSTATUS ResumeProcess(ULONG PID)
{
	PEPROCESS pCurrentEprocess = NULL;
	PsLookupProcessByProcessId((HANDLE)PID, &pCurrentEprocess);
	if (pCurrentEprocess != NULL)
	{
		PsResumeProcess(pCurrentEprocess);

		ObDereferenceObject(pCurrentEprocess);
		return STATUS_SUCCESS;

	}
	return STATUS_UNSUCCESSFUL;
}

BOOLEAN DeleteRegEditEntry(PUNICODE_STRING RegPath)
{
	HANDLE hKey = NULL;
	HANDLE hKey1 = NULL;
	OBJECT_ATTRIBUTES obj = { 0 };
	OBJECT_ATTRIBUTES obj1 = { 0 };
	NTSTATUS ntstatus = NULL;
	PWCHAR szPanth[0x256] = { 0 };
	UNICODE_STRING uPath = { 0 };


	//删除子项
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"DisplayName");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"ErrorControl");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"ImagePath");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"Start");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"Type");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, RegPath->Buffer, L"WOW64");

	//寻找内层
	//RtlStringCbPrintfW(szPanth, 0x256, L"%ws\\Enum", RegPath->Buffer);
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, szPanth, L"Count");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, szPanth, L"INITSTARTFAILED");
	RtlDeleteRegistryValue(RTL_REGISTRY_ABSOLUTE, szPanth, L"NextInstance");

	//删除内层
	RtlInitUnicodeString(&uPath, szPanth);
	InitializeObjectAttributes(&obj1, &uPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
	ntstatus = ZwOpenKey(&hKey1, KEY_ALL_ACCESS, &obj1);
	if (!NT_SUCCESS(ntstatus))
	{
		return FALSE;
	}
	ZwDeleteKey(hKey1);
	ZwClose(hKey1);

	//删除表项
	InitializeObjectAttributes(&obj, RegPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
	ntstatus = ZwOpenKey(&hKey, KEY_ALL_ACCESS, &obj);
	if (!NT_SUCCESS(ntstatus))
	{
		return FALSE;
	}
	ZwDeleteKey(hKey);
	ZwClose(hKey);

	return TRUE;
}