#pragma once
//#include <ntddk.h>
#include <ntifs.h>
#include <windef.h>
#define DEVICE_NAME				L"\\Device\\TF_Drive"
#define DEVICE_LINK_NAME	L"\\DosDevices\\TF_Drive"

#define IOCTL_IO_SetPROTECT		 CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2021, METHOD_BUFFERED, FILE_ANY_ACCESS)	
#define IOCTL_IO_ReSetPROTECT    CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2022, METHOD_BUFFERED, FILE_ANY_ACCESS)	

//定义结构
typedef struct _DataStruct {
	HANDLE	ProcessPid_定义;
	HANDLE	SetLongPid_定义;
} DataStruct, *PDataStruct;

NTKERNELAPI	NTSTATUS	PsLookupProcessByProcessId(_In_ HANDLE ProcessId, _Outptr_ PEPROCESS* Process);