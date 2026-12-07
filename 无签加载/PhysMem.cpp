#include <Windows.h> 
#include <iostream> 

#include "WinVer.h" 
#include "PhysMem.h" 
#include "WMI.h" 

PHYSRANGE PhysRanges[MAX_PHYS_RANGES] = {0};
INT iNumOfPhysRanges = 0; 

BOOL IsInUnavailablePhysicalRange( DWORD_PTR dwPhysMemory )
{
	for(int i = 0; i < iNumOfPhysRanges; i++)
	{
		PPHYSRANGE pPhysRange = &PhysRanges[i]; 

		if( (dwPhysMemory >= pPhysRange->Start) && (dwPhysMemory < pPhysRange->End) )
			return TRUE; 
	}

	return FALSE; 
}

BOOL AddPhysicalRange( DWORD_PTR dwStart, DWORD_PTR dwEnd )
{
	PPHYSRANGE pPhysRange = &PhysRanges[iNumOfPhysRanges]; 

	pPhysRange->Start = dwStart;
	pPhysRange->End = dwEnd; 

	iNumOfPhysRanges++;

	if(iNumOfPhysRanges >= MAX_PHYS_RANGES)
	{
		//printf( "Exceeded Max Phys Ranges: %d\n", MAX_PHYS_RANGES );
		//getchar(); 
		return FALSE;
	}

	return TRUE; 
}

BOOL AddACPIRanges()
{
	DWORD dwProvider = 'ACPI'; 

	UINT uiTables = EnumSystemFirmwareTables( dwProvider, NULL, NULL ); 

	//printf( "uiTables: %d\n", uiTables ); 

	PDWORD pdwTables = (PDWORD)malloc( uiTables * sizeof(DWORD) ); 

	if(!pdwTables)
	{
		//printf( "Cannot allocate memory: %x", uiTables * sizeof(DWORD) ); 
		//getchar();
		return FALSE; 
	}

	if(!EnumSystemFirmwareTables( dwProvider, (PVOID)pdwTables, uiTables * sizeof(DWORD) ) )
	{
		//printf( "EnumSystemFirmwareTables FAILED!\n" ); 
		free( (void*)pdwTables ); 
		//getchar();
		return FALSE; 
	}

	for(UINT i = 0; i < uiTables; i++)
	{
		UINT uiFirmwareSize = GetSystemFirmwareTable( dwProvider, pdwTables[i], 0, 0 ); 

		//printf( "ACPI Table[%d]: %x\n", i, uiSize ); 

		if(!uiFirmwareSize)
			continue; 

		PBYTE pFirmware = (PBYTE)malloc( uiFirmwareSize ); 

		if(!pFirmware)
		{
			//printf( "FW Alloc Failed!\n" ); 
			continue; 
		}

		if(!GetSystemFirmwareTable( dwProvider, pdwTables[i], pFirmware, uiFirmwareSize ) )
		{
			//printf( "FW Alloc Failed!\n" ); 
			free( (void*)pFirmware ); 
			continue; 
		}

		ACPI_HDR* pHeader = (ACPI_HDR*)pFirmware; 

		if(!strncmp( pHeader->Signature, "MCFG", 4 ) )
		{
			//printf( "MCFG FOUND!\n" ); 

			UINT uiTableSize = (pHeader->Length - sizeof(ACPI_HDR) - 0x8) / sizeof(MCFG_ALLOCATION);

			//printf( "MCFG Size: %d\n", uiTableSize ); 

			MCFG_ALLOCATION* pMCFG = MAKEPTR( MCFG_ALLOCATION*, pFirmware, sizeof(ACPI_HDR) + 0x8 ); 

			for(UINT j = 0; j < uiTableSize; j++)
			{
				DWORD64 dwBase = pMCFG[j].BaseAddress; 
				DWORD64 dwBusSize = (DWORD64)(pMCFG[j].EndBusNumber - pMCFG[j].StartBusNumber);

				if(dwBusSize < 255)
					dwBusSize += 1; 

				DWORD64 dwSize = 256 * 1024 * 1024 * dwBusSize; //thanks google lmfao

				//printf("StartBus: %u, EndBus: %u\n", pMCFG[j].EndBusNumber,  pMCFG[j].StartBusNumber );

				//printf( "MCFG[%d]: %p :: %p\n", j, dwBase, dwSize ); 
			}
		}
		else if(!strncmp( pHeader->Signature, "HPET", 4 ) )
		{
			//printf( "HPET FOUND\n" ); 

			HPET_TABLE* pHPET = (HPET_TABLE*)pHeader; 

			//printf( "pHPET->BaseAddress.Address: %p\n", pHPET->BaseAddress.Address ); 

			AddPhysicalRange( pHPET->BaseAddress.Address, pHPET->BaseAddress.Address + 0x400 ); //usually 1024 bytes????
		}

		free( (void*)pFirmware ); 
	}

	free( (void*)pdwTables ); 

	return TRUE; 
}

BOOL CollectUnavailablePhysicalRanges()
{
	if( !AddPhysicalRange( 0xA0000, 0xBFFFF ) || //bios
		!AddPhysicalRange( 0xC0000, 0xFFFFF ) || //bios

		!AddPhysicalRange( 0x80000000, 0xFFFFFFFF ) || //mm io
		
		!AddACPIRanges() || 

		!AddWin32DeviceRanges() 
		)

		return FALSE; 	

	return TRUE; 
}