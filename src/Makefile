BUILDPATH := ../build

# Must not be an empty, Not a string (witjout quotes)
# Example: ReflectiveLoaderName := ReflectiveLoader
ReflectiveLoaderName := ReflectiveLoader

default: clean rdi_dll-windows injector-windows

all: clean rdi_dll-windows injector-windows

injector-windows:
	x86_64-w64-mingw32-gcc injector/*.c -o "${BUILDPATH}/injector.exe" -D ReflectiveLoaderNameStr=\"${ReflectiveLoaderName}\" -D W64 -D DEBUG -I./rdi_dll

rdi_dll-windows:
	x86_64-w64-mingw32-gcc rdi_dll/*.c  -o "${BUILDPATH}/rdi.dll" -D W64 -s -shared -D RDI_EXPORTS -D ReflectiveLoaderName=${ReflectiveLoaderName} -D REFLECTIVEDLLINJECTION_VIA_LOADREMOTELIBRARYR -Wl,--subsystem,windows

clean:
	rm -f "${BUILDPATH}/injector.exe"
	rm -f "${BUILDPATH}/rdi.dll"