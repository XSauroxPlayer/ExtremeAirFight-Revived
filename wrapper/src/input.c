/* Tests (EAF_TEST_INPUT=1): the keyboard the game reads is scripted, never the real one, so a test running on a hidden
   desktop sends nothing anywhere and the user's typing does not reach it:
   EAF_TEST_KEYS="4:Esc 6:Return 8:Right+2000 9:Left~Space 12:'sun" (seconds since start : key names, ~ joins keys
   pressed together, +ms holds them, default 150 ms; 'text types it; one after the other). The game reads keys both from its message queue
   (WM_CHAR and WM_KEYDOWN: the messages are posted to its window) and with GetAsyncKeyState (input_test_key). */
#include "dd.h"
#include <stdlib.h>
#include <string.h>

static const struct { const char *name; BYTE vk; } key_names[] = {
    { "Esc", VK_ESCAPE }, { "Return", VK_RETURN }, { "Enter", VK_RETURN }, { "Space", VK_SPACE }, { "Tab", VK_TAB },
    { "Back", VK_BACK }, { "Shift", VK_SHIFT }, { "Ctrl", VK_CONTROL }, { "Left", VK_LEFT }, { "Right", VK_RIGHT },
    { "Up", VK_UP }, { "Down", VK_DOWN }, { "F1", VK_F1 }, { "F2", VK_F2 }, { "F3", VK_F3 }, { "F4", VK_F4 },
    { "F5", VK_F5 }, { "F6", VK_F6 }, { "F7", VK_F7 }, { "F8", VK_F8 }, { "F9", VK_F9 }, { "F10", VK_F10 },
    { "F11", VK_F11 }, { "F12", VK_F12 },
};

static BYTE key_code(const char *n)
{
    if (n[0] && !n[1]) return (BYTE)(ULONG_PTR)CharUpperA((LPSTR)(ULONG_PTR)(BYTE)n[0]);
    for (int i = 0; i < ARRAYSIZE(key_names); i++)
        if (!lstrcmpiA(n, key_names[i].name)) return key_names[i].vk;
    log_line("keys: unknown key name \"%s\"", n);
    return 0;
}

typedef struct { DWORD at, until; BYTE keys[4]; const char *text; } TestKey;
static TestKey g_test[256];
static int g_ntest;

static void load_test_keys(void)
{
    static char buf[4096];
    char *ctx = NULL;
    if (!GetEnvironmentVariableA("EAF_TEST_KEYS", buf, sizeof buf)) return;
    for (char *tok = strtok_s(buf, " ", &ctx); tok && g_ntest < ARRAYSIZE(g_test); tok = strtok_s(NULL, " ", &ctx)) {
        char *colon = strchr(tok, ':');
        if (!colon) continue;
        *colon = 0;
        TestKey *t = &g_test[g_ntest];
        t->at = (DWORD)(atof(tok) * 1000);
        char *what = colon + 1;
        if (*what == '\'') {
            t->text = what + 1;
            t->until = t->at;
            g_ntest++;
            continue;
        }
        char *plus = strchr(what, '+');
        t->until = t->at + (plus ? (DWORD)atoi(plus + 1) : 150);
        if (plus) *plus = 0;
        int n = 0;
        char *kctx = NULL;
        for (char *k = strtok_s(what, "~", &kctx); k && n < 4; k = strtok_s(NULL, "~", &kctx))
            if ((t->keys[n] = key_code(k)) != 0) n++;
        if (n) g_ntest++;
    }
    log_line("tests: %d scripted keys", g_ntest);
}

BOOL input_test_key(int vk)
{
    DWORD now = log_ms();
    for (int i = 0; i < g_ntest; i++)
        if (now >= g_test[i].at && now < g_test[i].until)
            for (int k = 0; k < 4 && g_test[i].keys[k]; k++)
                if (g_test[i].keys[k] == vk) return TRUE;
    return FALSE;
}

/* The game translates its messages itself: WM_KEYDOWN becomes WM_CHAR in its loop. */
static void post_key(BYTE vk, BOOL down)
{
    LPARAM lp = 1 | MapVirtualKeyA(vk, MAPVK_VK_TO_VSC) << 16;
    PostMessageA(present_window(), down ? WM_KEYDOWN : WM_KEYUP, vk, down ? lp : lp | 0xC0000000);
}

static DWORD WINAPI key_thread(void *arg)
{
    for (int i = 0; i < g_ntest; i++) {
        const TestKey *t = &g_test[i];
        while (log_ms() < t->at) Sleep(5);
        if (t->text) {
            log_line("tests: typing \"%s\"", t->text);
            for (const char *c = t->text; *c; c++) {
                BYTE vk = key_code((char[]){ *c, 0 });
                post_key(vk, TRUE);
                Sleep(60);
                post_key(vk, FALSE);
                Sleep(60);
            }
        } else {
            log_line("tests: key 0x%02x", t->keys[0]);
            for (int k = 0; k < 4 && t->keys[k]; k++) post_key(t->keys[k], TRUE);
            while (log_ms() < t->until) Sleep(5);
            for (int k = 0; k < 4 && t->keys[k]; k++) post_key(t->keys[k], FALSE);
        }
    }
    return 0;
}

void input_start_tests(void)
{
    if (!test_input()) return;
    load_test_keys();
    if (g_ntest) CloseHandle(CreateThread(NULL, 0, key_thread, NULL, 0, NULL));
}
