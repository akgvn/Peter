#pragma once

#include <windows.h>

// Language indices in the same order as the language table in Main.cpp.
enum JAZYKID
{
	JAZYKARA, // Arabic (0x401)
	JAZYKBUL, // Bulgarian (0x402)
	JAZYKCZ,  // Czech (0x405)
	JAZYKDAN, // Danish (0x406)
	JAZYKGER, // German (0x407)
	JAZYKREC, // Greek (0x408)
	JAZYKENG, // English (0x409)
	JAZYKSPA, // Spanish (0x40a)
	JAZYKFIN, // Finnish (0x40b)
	JAZYKFRA, // French (0x40c)
	JAZYKHEB, // Hebrew (0x40d)
	JAZYKMAD, // Hungarian (0x40e)
	JAZYKISL, // Icelandic (0x40f)
	JAZYKITA, // Italian (0x410)
	JAZYKHOL, // Dutch (0x413)
	JAZYKNOR, // Norwegian (0x414)
	JAZYKPOL, // Polish (0x415)
	JAZYKPOR, // Portuguese (0x816)
	JAZYKRUM, // Romanian (0x418)
	JAZYKRUS, // Russian (0x419)
	JAZYKSRB, // Serbo-Croatian (0x41a)
	JAZYKSLO, // Slovak (0x41b)
	JAZYKALB, // Albanian (0x41c)
	JAZYKSWE, // Swedish (0x41d)
	JAZYKTUR, // Turkish (0x41f)
	JAZYKVIE, // Vietnamese (0x42a)
	JAZYKNUM
};

typedef struct JAZYKINFO_
{
	int LangID;         // language ID
	int CodePage;       // text code page
	int CharSet;        // font character set
	char* TextTab;      // start of program text, or NULL
	LPCTSTR CancelTxt;  // Cancel label
	LPCTSTR AllFilesTxt;// All files label
	LPCTSTR MemErrNadp; // out-of-memory dialog title
	LPCTSTR MemErrText; // out-of-memory message
} JAZYKINFO;

#ifdef _UNICODE
typedef BOOL (WINAPI *GETDISKFREESPACEEX) (LPCWSTR, __int64*, __int64*, __int64*);
#else
typedef BOOL (WINAPI *GETDISKFREESPACEEX) (LPCSTR, __int64*, __int64*, __int64*);
#endif

struct REGION_;
struct PAGE_;
struct ITEM_;

// One size class in the small-block allocator.
typedef struct MODUL_
{
	ITEM_* FreeItem; // first free item
	PAGE_* ResPage; // spare page, or NULL
	long Size; // bytes per item
} MODUL;

typedef struct ICONDATA_
{
	long Refer; // reference count
	long Param; // transparency flags
	HICON HIcon; // Windows icon, or NULL
	HCURSOR Cursor; // mouse cursor, or NULL
	long res; // alignment padding
	BYTE* Data; // icon pixels
} ICONDATA;

typedef struct PICTUREDATA_
{
	long Refer; // reference count
	long Param; // transparency and compression flags
	long Width; // width in pixels
	long Height; // height in pixels
	BYTE* Data; // Width * Height pixels

#ifndef _MINI
	long TextInx; // texture index, or -1
	long TextWidth; // texture width when TextData is present
	long TextHeight; // texture height when TextData is present
	long TextIsMip; // generated with mipmaps
	long TextMipMaps; // levels stored consecutively down to 1 x 1
	long TextDevType; // D3DIntAkt * 100 + D3DDevAkt
	BOOL TextTrans; // texture contains a transparent colour

	BYTE* TextData; // 32-bit A8R8G8B8 texture data
	BYTE* TextDataRGBA; // 32-bit RGBA data for OpenGL
	BYTE* TextDataR8G8B8; // 24-bit R8G8B8 data
	BYTE* TextDataR5G6B5; // 16-bit R5G6B5 data
	BYTE* TextDataA1R5G5B5; // 16-bit A1R5G5B5 data
	BYTE* TextDataA4R4G4B4; // 16-bit A4R4G4B4 data
	double TextSmooth; // smoothing at first use as a texture; zero means file-owned data
#else
	long res; // alignment padding
#endif
} PICTUREDATA;

struct SPRITEDATA_;
struct MAPDATA_;
