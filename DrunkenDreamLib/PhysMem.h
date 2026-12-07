#pragma once
#include "全局引用.h"
#ifndef PHYSMEM_H
#define PHYSMEM_H

#define MAX_PHYS_RANGES 1024

#pragma pack(push,1)

struct ACPI_HDR 
{
    char Signature[4];
    DWORD Length;
    BYTE Revision;
    BYTE Checksum;
    char OemId[6];
    char OemTableId[8];
    DWORD OemRevision;
    DWORD CreatorId;
    DWORD CreatorRevision;
};

struct MCFG_ALLOCATION
{
    DWORD64 BaseAddress;
    WORD PciSegmentGroupNumber;
    BYTE StartBusNumber;
    BYTE EndBusNumber;
    DWORD Reserved;
};

struct HPET_TABLE 
{
    ACPI_HDR Header;
    DWORD EventTimerBlockId;
    struct 
	{
        BYTE AddressSpaceId;
        BYTE RegisterBitWidth;
        BYTE RegisterBitOffset;
        BYTE AccessSize;
        DWORD64 Address;
    } BaseAddress;
    BYTE HpETNumber;
    WORD MinimumClockTick;
    BYTE PageProtection;
};

#pragma pack(pop)

typedef struct
{
	DWORD64 Start;
	DWORD64 End; 

}PHYSRANGE, *PPHYSRANGE; 

extern PHYSRANGE PhysRanges[MAX_PHYS_RANGES]; //just assuming this won't exceed 1024 entries
extern INT iNumOfPhysRanges; 

BOOL IsInUnavailablePhysicalRange( DWORD_PTR dwPhysMemory );
BOOL AddPhysicalRange( DWORD_PTR dwStart, DWORD_PTR dwEnd ); 
BOOL CollectUnavailablePhysicalRanges(); 

#endif //PHYSMEM_H