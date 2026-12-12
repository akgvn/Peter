#pragma once

#include "BootstrapTypes.h"

// The following types exist because there's a LOT of globals laying around in the Peter
// source code. The idea for these is... we collect all the globals in these context
// structures & we'll have only one global singleton for everything that was scattered
// around before.

// This will contain things that get manually initialised before `InitTerm`.
// Probably to be moved into `GlobalContext` once I confirm behaviour correctness.
struct BootstrapGlobals
{
	DWORD DefCharSet; // default system font character set
	JAZYKINFO JazykInfo[JAZYKNUM]; // language definitions and program text tables
	DWORD CharSet; // active font character set
	int JazykDef; // default language
	int Jazyk; // active language
	DWORD LangID; // active language ID
	DWORD CodePage; // active text code page
	char Carka; // decimal separator
	MODUL Modul[12]; // allocation size classes
	ICONDATA EmptyIconData; // shared empty icon and default arrow cursor
	PICTUREDATA EmptyPictureData; // shared empty picture

	// Remaining fields start at zero.
	int VerzeOS; // system version
	OSVERSIONINFO OSVersionInfo; // detailed Windows version information
	HINSTANCE hInstance; // executable instance
	int JazykDefImp; // fallback language for imports
	HINSTANCE KernLibrary; // KERNEL32.DLL module handle
	GETDISKFREESPACEEX pGetDiskFreeSpaceEx; // NULL if unavailable
	HWND PrevWindow; // previously active window
	int ScreenWidth; // display client width, including DirectDraw mode
	int ScreenHeight; // display client height, including DirectDraw mode
	int ScreenWidth0; // display mode width
	int ScreenHeight0; // display mode height
	int ScreenBits; // bits per pixel
	int MainFrameX; // horizontal centre of the main window
	int MainFrameY; // vertical centre of the main window
#ifdef _MT
	CRITICAL_SECTION ExitCriticalSection; // serialises shutdown
	CRITICAL_SECTION MemoryCriticalSection; // protects the allocator
#endif
	HANDLE hHeap; // private heap
	char* UsedRegion; // region usage flags
	int NextRegion; // next region index to try
	REGION_* ResRegion; // spare region, or NULL
	PAGE_* FreePage; // head of the unassigned page list
	bool MemoryOK; // memory manager is ready
	int TimerConst; // window timer interval in milliseconds
	unsigned RandomSeed; // random number generator state
	SPRITEDATA_* EmptySpriteData; // shared empty sprite
	MAPDATA_* EmptyMapData; // shared empty map
};

extern BootstrapGlobals gBootstrapGlobals;

// This will eventually probably own all mutable state, and we'll be passing this
// around as `GlobalContext& ctx` to all functions.
struct GlobalContext
{
};
