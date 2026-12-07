#pragma once
#include "全局引用.h"
#ifndef EVGA_H
#define EVGA_H

typedef struct
{
	PVOID PhysicalAddress; 
	
	CHAR Data[8]; 

}EVGA_DRIVER_INFO_WRITE, *PEVGA_DRIVER_INFO_WRITE; 

typedef struct
{
	union
	{
		PVOID PhysicalAddress; 
		
		CHAR Data[8]; 
	}u; 

}EVGA_DRIVER_INFO_READ, *PEVGA_DRIVER_INFO_READ; 

BOOL WritePhysicalMemory( HANDLE hDevice, PVOID pPhysicalAddress, PBYTE pBuffer, DWORD dwSize, PDWORD pdwSize );
BOOL ReadPhysicalMemory( HANDLE hDevice, PVOID pPhysicalAddress, PBYTE pBuffer, DWORD dwSize, PDWORD pdwSize );

#endif //EVA_H
