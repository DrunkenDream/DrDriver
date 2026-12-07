#include <Windows.h>
#include <iostream> 
#include <wbemidl.h>

#include "PhysMem.h" 

#pragma comment(lib, "wbemuuid.lib")

/*BOOL AddWin32DeviceRanges()
{
    HRESULT hResult = CoInitializeEx( 0, COINIT_MULTITHREADED );

    if(FAILED( hResult ) ) 
	{
		printf( "Failed to initialize COM library. Error code = 0x%x\n", hResult );
        return FALSE;
    }

    hResult = CoInitializeSecurity( NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL ); 

    if(FAILED( hResult ) ) 
	{
		printf( "Failed to initialize COM Security. Error code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

    IWbemLocator* pLocator = NULL;
    hResult = CoCreateInstance( CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID *)&pLocator );

    if(FAILED( hResult ) ) 
	{
        printf( "Failed to create IWbemLocator object. Err code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

	BSTR bCIMV2 = SysAllocString(L"ROOT\\CIMV2");

    IWbemServices* pServices = NULL;
    hResult = pLocator->ConnectServer( bCIMV2, NULL, NULL, 0, NULL, 0, 0, &pServices );

	SysFreeString( bCIMV2 ); 

    if(FAILED( hResult ) )
	{
		printf( "Could not connect to ROOT\\CIMV2. Error code = 0x%x\n", hResult ); 
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

    printf( "Connected to ROOT\\CIMV2 WMI namespace\n" ); 

    hResult = CoSetProxyBlanket( pServices, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE );

    if(FAILED(hResult)) 
	{
        printf( "Could not set proxy blanket. Error code = 0x%x", hResult );
        pServices->Release();
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

	BSTR bQueryLanguage = SysAllocString(L"WQL");
	BSTR bQuery = SysAllocString(L"SELECT * FROM Win32_DeviceMemoryAddress");

    IEnumWbemClassObject* pEnumerator = NULL;
    hResult = pServices->ExecQuery( bQueryLanguage, bQuery, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator );

	SysFreeString( bQueryLanguage ); 
	SysFreeString( bQuery ); 

    if(FAILED( hResult ) ) 
	{
       printf( "Query for Win32_DeviceMemoryAddress failed. Error code = 0x%x\n", hResult ); 
        pServices->Release();
        pLocator->Release();
        CoUninitialize();
        return FALSE;
    }

    while (pEnumerator)
	{
		ULONG uReturn = 0;
		IWbemClassObject* pclsObj = NULL;
		hResult = pEnumerator->Next( WBEM_INFINITE, 1, &pclsObj, &uReturn );

        if(uReturn == 0)
			break;

        VARIANT vtStart;
		VARIANT vtEnd;

        hResult = pclsObj->Get(L"StartingAddress", 0, &vtStart, 0, 0);
        hResult = pclsObj->Get(L"EndingAddress", 0, &vtEnd, 0, 0);

		DWORD64 dwStart = _wtoi64( vtStart.bstrVal ); 
		DWORD64 dwEnd = _wtoi64( vtEnd.bstrVal ); 

		if(dwEnd > dwStart) //sanitize dwStart + dwEnd?
			AddPhysicalRange( dwStart, dwEnd ); 

        VariantClear(&vtStart);
        VariantClear(&vtEnd);

        pclsObj->Release();
    }

    pEnumerator->Release();
    pServices->Release();
    pLocator->Release();

    CoUninitialize();

    return TRUE;
}*/ 

#include <Windows.h>
#include <iostream> 
#include <wbemidl.h>

#include "PhysMem.h" 

#pragma comment(lib, "wbemuuid.lib")

/*BOOL AddWin32DeviceRanges()
{
    HRESULT hResult = CoInitializeEx( 0, COINIT_MULTITHREADED );

    if(FAILED( hResult ) ) 
	{
		//printf( "Failed to initialize COM library. Error code = 0x%x\n", hResult );
        return FALSE;
    }

    hResult = CoInitializeSecurity( NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL ); 

    if(FAILED( hResult ) ) 
	{
		//printf( "Failed to initialize COM Security. Error code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

    IWbemLocator* pLocator = NULL;
    hResult = CoCreateInstance( CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID *)&pLocator );

    if(FAILED( hResult ) ) 
	{
       // printf( "Failed to create IWbemLocator object. Err code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

	BSTR bCIMV2 = SysAllocString(L"ROOT\\CIMV2");

    IWbemServices* pServices = NULL;
    hResult = pLocator->ConnectServer( bCIMV2, NULL, NULL, 0, NULL, 0, 0, &pServices );

	SysFreeString( bCIMV2 ); 

    if(FAILED( hResult ) )
	{
		//printf( "Could not connect to ROOT\\CIMV2. Error code = 0x%x\n", hResult ); 
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

  //  printf( "Connected to ROOT\\CIMV2 WMI namespace\n" ); 

    hResult = CoSetProxyBlanket( pServices, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE );

    if(FAILED(hResult)) 
	{
       // printf( "Could not set proxy blanket. Error code = 0x%x", hResult );
        pServices->Release();
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

	BSTR bQueryLanguage = SysAllocString(L"WQL");
	BSTR bQuery = SysAllocString(L"SELECT * FROM Win32_DeviceMemoryAddress");

    IEnumWbemClassObject* pEnumerator = NULL;
    hResult = pServices->ExecQuery( bQueryLanguage, bQuery, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator );

	SysFreeString( bQueryLanguage ); 
	SysFreeString( bQuery ); 

    if(FAILED( hResult ) ) 
	{
      // printf( "Query for Win32_DeviceMemoryAddress failed. Error code = 0x%x\n", hResult ); 
        pServices->Release();
        pLocator->Release();
        CoUninitialize();
        return FALSE;
    }

    while (pEnumerator)
	{
		ULONG uReturn = 0;
		IWbemClassObject* pclsObj = NULL;
		hResult = pEnumerator->Next( WBEM_INFINITE, 1, &pclsObj, &uReturn );

        if(uReturn == 0)
			break;

        VARIANT vtStart;
		VARIANT vtEnd;

        hResult = pclsObj->Get(L"StartingAddress", 0, &vtStart, 0, 0);
        hResult = pclsObj->Get(L"EndingAddress", 0, &vtEnd, 0, 0);

		DWORD64 dwStart = _wtoi64( vtStart.bstrVal ); 
		DWORD64 dwEnd = _wtoi64( vtEnd.bstrVal ); 

		if(dwEnd > dwStart) //sanitize dwStart + dwEnd?
			AddPhysicalRange( dwStart, dwEnd ); 

        VariantClear(&vtStart);
        VariantClear(&vtEnd);

        pclsObj->Release();
    }

    pEnumerator->Release();
    pServices->Release();
    pLocator->Release();

    CoUninitialize();

    return TRUE;
}*/ 

#include <cwchar>
#include <errno.h>
#include <iostream>
#include <string>

BOOL AddWin32DeviceRanges()
{
    HRESULT hResult = CoInitializeEx( 0, COINIT_MULTITHREADED );

    if(FAILED( hResult ) ) 
	{
		//printf( "Failed to initialize COM library. Error code = 0x%x\n", hResult );
        return FALSE;
    }

    hResult = CoInitializeSecurity( NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL ); 

    if(FAILED( hResult ) ) 
	{
		//printf( "Failed to initialize COM Security. Error code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

    IWbemLocator* pLocator = NULL;
    hResult = CoCreateInstance( CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID *)&pLocator );

    if(FAILED( hResult ) ) 
	{
        //printf( "Failed to create IWbemLocator object. Err code = 0x%x\n", hResult );
        CoUninitialize();
        return FALSE;
    }

	BSTR bCIMV2 = SysAllocString(L"ROOT\\CIMV2");

    IWbemServices* pServices = NULL;
    hResult = pLocator->ConnectServer( bCIMV2, NULL, NULL, 0, NULL, 0, 0, &pServices );

	SysFreeString( bCIMV2 ); 

    if(FAILED( hResult ) )
	{
		//printf( "Could not connect to ROOT\\CIMV2. Error code = 0x%x\n", hResult ); 
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

    //printf( "Connected to ROOT\\CIMV2 WMI namespace\n" ); 

    hResult = CoSetProxyBlanket( pServices, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE );

    if(FAILED(hResult)) 
	{
        //printf( "Could not set proxy blanket. Error code = 0x%x", hResult );
        pServices->Release();
        pLocator->Release();     
        CoUninitialize();
        return FALSE;
    }

	BSTR bQueryLanguage = SysAllocString(L"WQL");
	BSTR bQuery = SysAllocString(L"SELECT * FROM Win32_DeviceMemoryAddress");

    IEnumWbemClassObject* pEnumerator = NULL;
    hResult = pServices->ExecQuery( bQueryLanguage, bQuery, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator );

	SysFreeString( bQueryLanguage ); 
	SysFreeString( bQuery ); 

    if(FAILED( hResult ) ) 
	{
		//printf( "Query for Win32_DeviceMemoryAddress failed. Error code = 0x%x\n", hResult ); 
        pServices->Release();
        pLocator->Release();
        CoUninitialize();
        return FALSE;
    }

   // Enumerate WMI results
    IWbemClassObject* pObj = nullptr;
    ULONG ret = 0;
    while (pEnumerator->Next(WBEM_INFINITE, 1, &pObj, &ret) == S_OK && ret > 0)
    {
		 //printf( "pEnumerator 1\n" ); 

        VARIANT vtStart, vtEnd;
        VariantInit(&vtStart);
        VariantInit(&vtEnd);

		//printf( "Start: %ws :: End: %ws\n", vtStart.bstrVal, vtEnd.bstrVal ); 

        if (SUCCEEDED(pObj->Get(L"StartingAddress", 0, &vtStart, 0, 0)) &&
            SUCCEEDED(pObj->Get(L"EndingAddress", 0, &vtEnd, 0, 0)))
        {
            auto VarToUInt64 = [](VARIANT* v, ULONGLONG& out) -> bool {
                if (!v) return false;
                VARIANT tmp;
                VariantInit(&tmp);

                // Try convert to 64-bit unsigned
                if (SUCCEEDED(VariantChangeType(&tmp, v, 0, VT_UI8))) {
                    out = tmp.ullVal;
                    VariantClear(&tmp);
                    return true;
                }

                if (v->vt == VT_BSTR && v->bstrVal) {
                    wchar_t* endptr = nullptr;
                    ULONGLONG val = _wcstoui64(v->bstrVal, &endptr, 10);
                    if (endptr != v->bstrVal) {
                        out = val;
                        return true;
                    }
                }

                VariantClear(&tmp);
                return false;
            };

            ULONGLONG start = 0, end = 0;
            if (VarToUInt64(&vtStart, start) && VarToUInt64(&vtEnd, end))
            {
                if (end > start && end - start < (1ULL << 48)) // sanity check
                {
                    // 👇 Add your range here
                    AddPhysicalRange(start, end);

                    // Optionally log it
                     //printf("Added device range: 0x%llX - 0x%llX\n", start, end);
                }
            }
        }

        VariantClear(&vtStart);
        VariantClear(&vtEnd);
        pObj->Release();
    }

    pEnumerator->Release();
    pServices->Release();
    pLocator->Release();

    CoUninitialize();

    return TRUE;
}