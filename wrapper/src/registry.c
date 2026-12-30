/* The game's settings, HKLM\Software\<company>\<game>\<version>\Settings (difficulty, controls, sound, video mode),
   kept in our ini, section [game], instead of the registry. The game opens its keys one level at a time with write
   access, which Windows refuses to a normal user below HKLM: nothing could be read or kept. Only EAF.EXE's imports
   are hooked and it opens no other keys, so every key it opens is ours; the values have different names, so one
   section is enough.

   TurboMode is always 0: with it the game copies the film of the level from the CD to the Windows folder and deletes
   the copy afterwards; when the copy did not succeed it deletes the original instead (see files.c). */
#include "dd.h"
#include <stdlib.h>

#define OUR_KEY ((HKEY)(ULONG_PTR)0x45414600)

static char g_ini[MAX_PATH];

static LSTATUS WINAPI my_RegOpenKeyExA(HKEY root, LPCSTR sub, DWORD opt, REGSAM sam, PHKEY out)
{
    log_debug("RegOpenKeyEx %s", sub ? sub : "");
    *out = OUR_KEY;
    return ERROR_SUCCESS;
}

static LSTATUS WINAPI my_RegCreateKeyExA(HKEY root, LPCSTR sub, DWORD res, LPSTR cls, DWORD opt, REGSAM sam,
                                         LPSECURITY_ATTRIBUTES sa, PHKEY out, LPDWORD disp)
{
    if (disp) *disp = REG_OPENED_EXISTING_KEY;
    *out = OUR_KEY;
    return ERROR_SUCCESS;
}

static LSTATUS WINAPI my_RegQueryValueExA(HKEY key, LPCSTR name, LPDWORD res, LPDWORD type, LPBYTE data, LPDWORD size)
{
    char v[32];
    if (!GetPrivateProfileStringA("game", name, "", v, sizeof v, g_ini)) return ERROR_FILE_NOT_FOUND;
    if (type) *type = REG_DWORD;
    if (data) {
        if (!size || *size < 4) return ERROR_MORE_DATA;
        *(DWORD *)data = lstrcmpiA(name, "TurboMode") ? strtoul(v, NULL, 10) : 0;
    }
    if (size) *size = 4;
    log_debug("setting %s = %s", name, v);
    return ERROR_SUCCESS;
}

static LSTATUS WINAPI my_RegSetValueExA(HKEY key, LPCSTR name, DWORD res, DWORD type, const BYTE *data, DWORD size)
{
    if (type != REG_DWORD || size != 4) return ERROR_INVALID_PARAMETER;
    DWORD v = lstrcmpiA(name, "TurboMode") ? *(const DWORD *)data : 0;
    log_debug("setting %s := %lu", name, v);
    return WritePrivateProfileStringA("game", name, fmt("%lu", v), g_ini) ? ERROR_SUCCESS : GetLastError();
}

static LSTATUS WINAPI my_RegCloseKey(HKEY key) { return ERROR_SUCCESS; }

void registry_install_hooks(HMODULE mod, const char *ini)
{
    void *unused = NULL;
    lstrcpynA(g_ini, ini, sizeof g_ini);
#define HOOK(fn) unused = NULL, hook_iat(mod, "advapi32.dll", #fn, my_##fn, &unused)
    HOOK(RegOpenKeyExA);
    HOOK(RegCreateKeyExA);
    HOOK(RegQueryValueExA);
    HOOK(RegSetValueExA);
    HOOK(RegCloseKey);
#undef HOOK
}
