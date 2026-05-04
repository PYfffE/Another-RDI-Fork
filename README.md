# My RDI implementation

## Goal

Create a compatible implementation of [this technique](https://github.com/stephenfewer/ReflectiveDLLInjection) using it as a dependency for process injection (e.g., with Meterpreter). Consider bypassing EDR if it blocks.

## Tasks

* Describe how the technique works
* I've described most of it. There are several topics that need to be studied (PEB, Relocation Directory/Table, Import Directory/Table)

* ~~Implementation of a basic working model. To learn cross-compilation, I'll do everything in mingw (in C)~~
* Implemented. Rewritten, removed x86 support. Added a few features, and have a few more in mind.

* Test the working model with Meterpreter (change the Rapid7 RDI fork to my own)
* Tried running Meterpreter with an http config, but it didn't work. But there's a chance something's wrong with the methpreter itself, since even without RDI, no session is created.

* If necessary, change the memory allocation technique.
* The final DLL image is ultimately created in VirtualAlloc with RWX permissions. I'm considering at least changing to RW+RX, but it might not be that easy.

* I see rdi.dll being copied several times in the injector. Is this redundancy really necessary?
* The second time, memory is allocated with execute permissions (RWX) via the CreateRemoteThread winapi. If the DLL is loaded into the injector process, CreateThread can also be used. You can try the RW-RX technique.

* Study the difference between the mingw toolset and Visual C (different default base addresses).
* Some strange problem.

* The original RDI implementation loads the injected DLL without its PE header, or it loads everything in one section. Should I load it if it's not loaded? If it is, should I add it to a separate section?
* I haven't figured out a quick fix yet.
* Add my own hashing algorithm or modify the existing one.

* Add argument passing to DllMain

* ~~Remove or rename the default `ReflectiveLoader` export name~~
* Added the ability to specify a custom export name in `Makefile`

# RDI Operation

## Brief

Reflected DLL Injection (RDI) is a technique that loads a dynamic library into a process (pardon the tautology) without using the WinAPI LoadLibrary system call.

> Actually, this isn't entirely true. It calls several WinAPI functions, including LoadLibrary, but it performs the main action (adding the DLL module to the process) itself.

There's a loader (injector) and a DLL with the main payload (meterpreter, mimikatz, etc.) and an exported function, ReflectiveLoader. A series of actions are performed with it: the injector allocates memory in the injected process (an existing, current, or new process), loads the DLL into it, searches for and launches ReflectiveLoader via RemoteThread. The latter looks up its base address, finds the addresses of the NTDLL and KERNEL32 modules, searches them for the necessary exports, and uses them to create new RWX memory, autoloads its image into it, and transfers control to the entrypoint (DllMain).

### How does it work?

**Rewrite**

1. The injector calls CreateRemoteThread (should I change it to a different code injection method?), allocates memory, loads the DLL file into it, and transfers control to the exported function, ReflectiveLoader.

2. First, ReflectiveLoader calculates the address of the loaded file in process memory before the DLL starts (since the DLL doesn't know where it is).

3. Next, it parses the parent image headers and searches for the kernel32.dll export table, finding the addresses for LoadLibraryA, GetProcAddress, and VirtualAlloc.

4. Allocates memory for the DLL image.

5. Loads the DLL headers and sections into this memory.

6. Works with the import table.

7. Works with the relocation table.

8. The DLL is loaded, the entrypoint function is called (the main load begins next??)

9. Exits ReflectiveLoader.