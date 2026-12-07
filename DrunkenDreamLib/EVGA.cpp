#include <Windows.h>

#include "EVGA.h" 

BOOL WritePhysicalMemory( HANDLE hDevice, PVOID pPhysicalAddress, PBYTE pBuffer, DWORD dwSize, PDWORD pdwSize )
{
	EVGA_DRIVER_INFO_WRITE DriverInfo = {0}; 
	DriverInfo.PhysicalAddress = pPhysicalAddress; 

	memcpy( DriverInfo.Data, pBuffer, dwSize ); 

	return DeviceIoControl( hDevice, 0x80006418, (PVOID)&DriverInfo, sizeof(EVGA_DRIVER_INFO_WRITE), (PVOID)0, 0, pdwSize, 0 ); 
}

BOOL ReadPhysicalMemory( HANDLE hDevice, PVOID pPhysicalAddress, PBYTE pBuffer, DWORD dwSize, PDWORD pdwSize )
{
	EVGA_DRIVER_INFO_READ DriverInfo = {0}; 
	DriverInfo.u.PhysicalAddress = pPhysicalAddress; 

	BOOL bRet = DeviceIoControl( hDevice, 0x80006414, (PVOID)&DriverInfo, sizeof(EVGA_DRIVER_INFO_READ), &DriverInfo, sizeof(EVGA_DRIVER_INFO_READ), pdwSize, 0 ); 

	if(bRet && *pdwSize)
	{
		memcpy( pBuffer, DriverInfo.u.Data, *pdwSize ); 
	}

	return bRet; 
}