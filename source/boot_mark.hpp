#pragma once
#include <3ds.h>
#include <cstdio>

// DEBUG: append one line to sdmc:/3ds/3dstube/boot2.log using the FS service directly.
// It does not depend on the app's own initialization, so it also works in global constructors.
static inline void boot_mark(const char *msg) {
	fsInit(); // reference counted, safe to call repeatedly
	Handle file;
	Result res = FSUSER_OpenFileDirectly(&file, ARCHIVE_SDMC, fsMakePath(PATH_EMPTY, ""),
	                                     fsMakePath(PATH_ASCII, "/3ds/3dstube/boot2.log"),
	                                     FS_OPEN_WRITE | FS_OPEN_CREATE, 0);
	if (R_FAILED(res)) {
		return;
	}
	u64 size = 0;
	FSFILE_GetSize(file, &size);
	char buf[160];
	int n = snprintf(buf, sizeof(buf), "%s\n", msg);
	u32 written = 0;
	FSFILE_Write(file, &written, size, buf, (u32)n, FS_WRITE_FLUSH);
	FSFILE_Close(file);
}
