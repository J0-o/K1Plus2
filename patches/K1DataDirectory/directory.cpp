#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cwchar>
#include <string>

static bool isFile(const std::wstring& path)
{
    const DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

static BOOL switchDataDirectory()
{
    wchar_t executable[32768];
    const DWORD length = GetModuleFileNameW(nullptr, executable, _countof(executable));
    if (length == 0 || length >= _countof(executable))
        return FALSE;

    const wchar_t* separator = std::wcsrchr(executable, L'\\');
    if (!separator)
        return FALSE;

    std::wstring directory(executable, separator - executable + 1);
    directory += L"swkotor";
    if (!isFile(directory + L"\\chitin.key") || !isFile(directory + L"\\dialog.tlk")) {
        OutputDebugStringW(L"[K1DataDirectory] Missing swkotor\\chitin.key or swkotor\\dialog.tlk.\n");
        return FALSE;
    }
    if (!SetCurrentDirectoryW(directory.c_str())) {
        OutputDebugStringW(L"[K1DataDirectory] Could not enter the swkotor directory.\n");
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID)
{
    return reason == DLL_PROCESS_ATTACH ? switchDataDirectory() : TRUE;
}
