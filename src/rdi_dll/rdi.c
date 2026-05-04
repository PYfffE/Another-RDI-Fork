#include "ReflectiveLoader.h"

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD dwReason, LPVOID lpReserved){
  BOOL bReturnValue = TRUE;

  MessageBoxA( NULL, "Hello from DllMain!", "Reflective Dll Injection", MB_OK );
	switch( dwReason ) 
    { 
		case DLL_METASPLOIT_ATTACH:
			MessageBoxW( NULL, L"DLL_METASPLOIT_ATTACH!", L"Reflective Dll Injection", MB_OK );
			MessageBoxW( NULL, (wchar_t *)(lpReserved) + 24, L"Transport Config", MB_OK );
			break;
		case DLL_QUERY_HMODULE:
			MessageBoxA( NULL, "DLL_QUERY_HMODULE!", "Reflective Dll Injection", MB_OK );
			break;
		case DLL_PROCESS_ATTACH:
			MessageBoxA( NULL, "DLL_PROCESS_ATTACH!", "Reflective Dll Injection", MB_OK );
			break;
		case DLL_PROCESS_DETACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
            break;
    }
	return bReturnValue;
}