#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define DLL_QUERY_HMODULE		6

#ifndef ReflectiveLoaderName
   #define ReflectiveLoaderName ReflectiveLoader
#endif

// DEREF (Derefernce) - searching value by pointer

// 8 bytes (x64)
#define DEREF( name )*(UINT_PTR *)(name)
#define DEREF_64( name )*(DWORD64 *)(name)
#define DEREF_32( name )*(DWORD *)(name)
#define DEREF_16( name )*(WORD *)(name)
#define DEREF_8( name )*(BYTE *)(name)

#ifdef _WIN32

#ifdef RDI_EXPORTS
#define RDI_API __declspec(dllexport)
#else
#define RDI_API __declspec(dllimport)
#endif

#define RDI_CALL __cdecl

#else

#define RDI_API
#define RDI_CALL

#endif

#ifdef __cplusplus
extern "C"
{
#endif

typedef ULONG_PTR (WINAPI * REFLECTIVELOADER)( VOID );
typedef BOOL (WINAPI * DLLMAIN)( HINSTANCE, DWORD, LPVOID );

#ifdef __cplusplus
}
#endif