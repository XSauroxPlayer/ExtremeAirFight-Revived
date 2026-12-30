/* Where the game finds and writes its files: everything stays in the game folder.

   - Command line. Started without --usemodulname, EAF.EXE copies itself to C:\Windows\APPlayer, starts the copy and
     ends (it had to survive the change of CD). With that option it stays where it is and takes its folder from it;
     --nocd skips the search for the drive with the CD "EAF1". Both are options of the game itself. The folder is
     given as ".\", so its length does not matter (the game keeps each argument in 50 bytes).
   - Windows folder: the high scores (xxH.DAT) go there; the game gets "." instead.
   - "Turbo mode" copies the film of a level to the Windows folder, plays the copy and deletes it at the end. If the
     copy could not be made it deletes the film it played, i.e. the original (harmless from a CD, not from a folder).
     No copy is ever made and nothing is ever deleted here: the films are read from the disk anyway. */
#include "dd.h"

static LPSTR WINAPI my_GetCommandLineA(void)
{
    static char line[] = "EAF.EXE --usemodulname .\\EAF.EXE --nocd";
    return line;
}

static UINT WINAPI my_GetWindowsDirectoryA(LPSTR buf, UINT size)
{
    if (size < 2) return 2;
    lstrcpyA(buf, ".");
    return 1;
}

static BOOL WINAPI my_CopyFileA(LPCSTR from, LPCSTR to, BOOL fail)
{
    log_line("CopyFile %s -> %s: not done", from, to);
    SetLastError(ERROR_ACCESS_DENIED);
    return FALSE;
}

static BOOL WINAPI my_DeleteFileA(LPCSTR path)
{
    log_line("DeleteFile %s: not done", path);
    return TRUE;
}

static BOOL WINAPI my_SetFileAttributesA(LPCSTR path, DWORD attr)
{
    log_debug("SetFileAttributes %s: not done", path);
    return TRUE;
}

static HANDLE (WINAPI *real_CreateFileA)(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
static HANDLE WINAPI my_CreateFileA(LPCSTR path, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa, DWORD how, DWORD attr, HANDLE t)
{
    HANDLE h = real_CreateFileA(path, access, share, sa, how, attr, t);
    DWORD err = GetLastError();
    log_debug("CreateFile %s%s: %s", path, access & GENERIC_WRITE ? " (write)" : "", h == INVALID_HANDLE_VALUE ? fmt("error %lu", err) : "ok");
    SetLastError(err);
    return h;
}

static HFILE (WINAPI *real_OpenFile)(LPCSTR, LPOFSTRUCT, UINT);
static HFILE WINAPI my_OpenFile(LPCSTR path, LPOFSTRUCT of, UINT style)
{
    HFILE h = real_OpenFile(path, of, style);
    DWORD err = GetLastError();
    log_debug("OpenFile %s: %s", path, h == HFILE_ERROR ? fmt("error %lu", err) : "ok");
    SetLastError(err);
    return h;
}

typedef HRESULT (WINAPI *AVIFileOpenA_t)(void **, LPCSTR, UINT, void *);
static AVIFileOpenA_t real_AVIFileOpenA;
static HRESULT WINAPI my_AVIFileOpenA(void **out, LPCSTR path, UINT mode, void *handler)
{
    present_new_screen(); /* every film is a new screen */
    HRESULT hr = real_AVIFileOpenA(out, path, mode, handler);
    if (FAILED(hr)) log_line("film %s: error 0x%08lx", path, (unsigned long)hr);
    else log_debug("film %s", path);
    return hr;
}

void files_install_hooks(HMODULE mod)
{
    void *unused = NULL;
#define HOOK(fn) unused = NULL, hook_iat(mod, "kernel32.dll", #fn, my_##fn, &unused)
    HOOK(GetCommandLineA);
    HOOK(GetWindowsDirectoryA);
    HOOK(CopyFileA);
    HOOK(DeleteFileA);
    HOOK(SetFileAttributesA);
#undef HOOK
    hook_iat(mod, "kernel32.dll", "CreateFileA", my_CreateFileA, (void **)&real_CreateFileA);
    hook_iat(mod, "kernel32.dll", "OpenFile", my_OpenFile, (void **)&real_OpenFile);
    hook_iat(mod, "avifil32.dll", "AVIFileOpenA", my_AVIFileOpenA, (void **)&real_AVIFileOpenA);
}
