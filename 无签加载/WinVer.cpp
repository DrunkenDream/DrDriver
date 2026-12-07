#include <Windows.h> 
#include "WinVer.h" 

CPEB* GetPEB()
{
	return (CPEB*)__readgsqword( 0x60 ); 
}

INT IsWindows11()
{
	CPEB* pPEB = GetPEB();

	if(!pPEB)
		return FALSE; 

	__int32 iMajorVersion = pPEB->GetMajorVersion(); 

	if(iMajorVersion == 10)
	{
		if(pPEB->GetBuildNumber() >= 22000)
			return TRUE; 

		return FALSE; 
	}

	return FALSE; 
}