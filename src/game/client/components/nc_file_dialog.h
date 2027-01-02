#ifndef GAME_CLIENT_COMPONENTS_NC_FILE_DIALOG_H
#define GAME_CLIENT_COMPONENTS_NC_FILE_DIALOG_H

#include <string>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#else
#include <cstdio>
#endif

// Открывает системный диалог выбора PNG. Блокирует поток до закрытия окна.
// Возвращает путь в UTF-8 или пустую строку, если выбор отменён.
inline std::string NcOpenPngDialog()
{
#if defined(_WIN32)
	wchar_t aFile[4096] = L"";
	OPENFILENAMEW Ofn = {};
	Ofn.lStructSize = sizeof(Ofn);
	Ofn.lpstrFilter = L"PNG (*.png)\0*.png\0";
	Ofn.lpstrFile = aFile;
	Ofn.nMaxFile = sizeof(aFile) / sizeof(aFile[0]);
	Ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
	if(!GetOpenFileNameW(&Ofn))
		return "";

	const int Size = WideCharToMultiByte(CP_UTF8, 0, aFile, -1, nullptr, 0, nullptr, nullptr);
	if(Size <= 1)
		return "";
	std::string Result(Size, '\0');
	WideCharToMultiByte(CP_UTF8, 0, aFile, -1, &Result[0], Size, nullptr, nullptr);
	Result.resize(Size - 1);
	return Result;
#else
#if defined(__APPLE__)
	const char *pCommand = "osascript -e 'POSIX path of (choose file of type {\"public.png\"})' 2>/dev/null";
#else
	const char *pCommand =
		"if command -v zenity >/dev/null 2>&1; then "
		"zenity --file-selection --file-filter='PNG | *.png *.PNG' 2>/dev/null; "
		"else kdialog --getopenfilename \"$HOME\" '*.png *.PNG|PNG' 2>/dev/null; fi";
#endif
	FILE *pPipe = popen(pCommand, "r");
	if(!pPipe)
		return "";
	std::string Result;
	char aBuf[512];
	while(fgets(aBuf, sizeof(aBuf), pPipe))
		Result += aBuf;
	pclose(pPipe);
	while(!Result.empty() && (Result.back() == '\n' || Result.back() == '\r'))
		Result.pop_back();
	return Result;
#endif
}

#endif