/*
 * steamwebhelper wrapper for running Windows Steam under Wine on macOS.
 *
 * Steam's built-in browser (CEF) renders a black window under Wine 11 when it
 * uses the GPU, and Steam does not pass -cef-disable-gpu on to it. This tiny
 * program takes the place of steamwebhelper.exe, starts the real one
 * (steamwebhelper_real.exe, same folder) with software-rendering flags added,
 * and exits with its exit code. The child is tied to this process with a job
 * object, so when Steam stops the "webhelper" the real one stops too.
 *
 * Build: zig cc -target x86_64-windows-gnu -Os -s -municode -mwindows steamwebhelper.c -o steamwebhelper.exe
 */
#include <windows.h>
#include <wchar.h>

static const wchar_t *skip_argv0(const wchar_t *cl)
{
    if (*cl == L'"') {
        cl++;
        while (*cl && *cl != L'"') cl++;
        if (*cl) cl++;
    } else {
        while (*cl && *cl != L' ' && *cl != L'\t') cl++;
    }
    while (*cl == L' ' || *cl == L'\t') cl++;
    return cl;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR args, int show)
{
    (void)inst; (void)prev; (void)args; (void)show;

    wchar_t real[MAX_PATH * 2];
    DWORD len = GetModuleFileNameW(NULL, real, MAX_PATH * 2 - 32);
    if (len == 0) return 1;
    wchar_t *slash = wcsrchr(real, L'\\');
    if (!slash) return 1;
    wcscpy(slash + 1, L"steamwebhelper_real.exe");

    const wchar_t *rest = skip_argv0(GetCommandLineW());

    /* Only the main browser process gets the flags; CEF child processes
       (--type=...) are passed through unchanged. */
    const wchar_t *extra = wcsstr(rest, L"--type=") ? L"" :
        L" --disable-gpu --disable-gpu-compositing --single-process --no-sandbox";

    size_t n = wcslen(real) + wcslen(extra) + wcslen(rest) + 8;
    wchar_t *cmd = (wchar_t *)HeapAlloc(GetProcessHeap(), 0, n * sizeof(wchar_t));
    if (!cmd) return 1;
    wcscpy(cmd, L"\"");
    wcscat(cmd, real);
    wcscat(cmd, L"\"");
    wcscat(cmd, extra);
    if (*rest) { wcscat(cmd, L" "); wcscat(cmd, rest); }

    HANDLE job = CreateJobObjectW(NULL, NULL);
    if (job) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION li;
        ZeroMemory(&li, sizeof li);
        li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li);
    }

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessW(real, cmd, NULL, NULL, TRUE, CREATE_SUSPENDED, NULL, NULL, &si, &pi))
        return 1;
    if (job) AssignProcessToJobObject(job, pi.hProcess);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    return (int)code;
}
