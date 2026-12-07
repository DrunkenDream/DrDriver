#pragma once
#include "全局引用.h"
#ifndef WINVER_H
#define WINVER_H

#define MAKEPTR( cast, ptr, add )					(cast)( (DWORD_PTR)(ptr) + (DWORD_PTR)(add) )

class CPEB
{
public:

	__int32 GetMajorVersion()
	{
		return *MAKEPTR( __int32*, this, 0x118 ); 
	}

	__int32 GetBuildNumber()
	{
		return *MAKEPTR( __int32*, this, 0x120 ); 
	}
}; 

CPEB* GetPEB(); 

INT IsWindows11();

#endif //WINVER_H