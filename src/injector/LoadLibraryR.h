#ifdef DEBUG
    #define LOGGING(...) printf(__VA_ARGS__)
    #define BREAK_WITH_ERROR( e ) { printf( "[-] %s. Error=%d\r\n", e, GetLastError() ); }

#else
    #define LOGGING(...) do{}while(0);
    #define BREAK_WITH_ERROR(...) do{}while(0);
#endif

#ifndef ReflectiveLoaderNameStr
    #define ReflectiveLoaderNameStr "ReflectiveLoader"
#endif

#ifndef _REFLECTIVEDLLINJECTION_LOADLIBRARYR_H
#define _REFLECTIVEDLLINJECTION_LOADLIBRARYR_H

#include "rdi.h"

DWORD GetReflectiveLoaderOffset( VOID * lpReflectiveDllBuffer );
HMODULE WINAPI LoadLibraryR( LPVOID lpBuffer, DWORD dwLength );
HANDLE WINAPI LoadRemoteLibraryR( HANDLE hProcess, LPVOID lpBuffer, DWORD dwLength, LPVOID lpParameter );

#endif