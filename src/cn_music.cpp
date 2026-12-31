// cn_music.cpp -- Native integration for NetEase Cloud Music, QQ Music, and KuGou Music.
#include "cn_music.hpp"

#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <winreg.h>

#include <algorithm>
#include <cwctype>

namespace fm {
namespace {

std::wstring lower_copy(std::wstring s)
{
    for (auto& c : s) c = static_cast<wchar_t>(towlower(c));
    return s;
}

void trim_ws(std::wstring& s)
{
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && iswspace(s.back())) s.pop_back();
}

void strip_suffix_ci(std::wstring& s, const wchar_t* suffix)
{
    const std::wstring suf(suffix);
    if (s.size() <= suf.size()) return;
    const std::wstring tail = lower_copy(s.substr(s.size() - suf.size()));
    if (tail == lower_copy(suf)) {
        s.resize(s.size() - suf.size());
        trim_ws(s);
    }
}

bool file_exists(const std::wstring& path)
{
    if (path.empty()) return false;
    const DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

// Extract an executable path from a Windows command line or DisplayIcon string such as:
//   "D:\software\CloudMusic\cloudmusic.exe"--webcmd="%1"
//   "C:\Program Files (x86)\Tencent\QQMusic\QQMusic.exe",0
//   D:\software\KGMusic\KuGou.exe "%1"
std::wstring extract_exe_path(std::wstring raw)
{
    trim_ws(raw);
    if (raw.empty()) return {};

    // Expand any %ENV% variables if present.
    if (raw.find(L'%') != std::wstring::npos) {
        wchar_t expanded[MAX_PATH * 4]{};
        const DWORD n = ExpandEnvironmentStringsW(raw.c_str(), expanded, static_cast<DWORD>(std::size(expanded)));
        if (n > 0 && n < std::size(expanded)) raw.assign(expanded);
    }

    if (raw.front() == L'"') {
        const size_t close = raw.find(L'"', 1);
        if (close != std::wstring::npos) {
            std::wstring candidate = raw.substr(1, close - 1);
            if (file_exists(candidate)) return candidate;
        }
    }

    // Strip icon index suffix (",0", ",-101").
    const size_t comma = raw.rfind(L',');
    if (comma != std::wstring::npos && comma > 3) {
        std::wstring before = raw.substr(0, comma);
        trim_ws(before);
        if (!before.empty() && before.front() == L'"' && before.back() == L'"' && before.size() >= 2)
            before = before.substr(1, before.size() - 2);
        if (file_exists(before)) return before;
    }

    if (file_exists(raw)) return raw;

    // Look for ".exe" case-insensitively to separate path from arguments.
    const std::wstring low = lower_copy(raw);
    size_t pos = low.find(L".exe");
    while (pos != std::wstring::npos) {
        std::wstring candidate = raw.substr(0, pos + 4);
        trim_ws(candidate);
        if (!candidate.empty() && candidate.front() == L'"') candidate.erase(candidate.begin());
        if (file_exists(candidate)) return candidate;
        pos = low.find(L".exe", pos + 4);
    }
    return {};
}

bool read_reg_string(HKEY root, const wchar_t* subkey, const wchar_t* value_name, std::wstring& out)
{
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_READ, &key) != ERROR_SUCCESS) return false;
    DWORD type = 0, bytes = 0;
    const LONG q = RegQueryValueExW(key, value_name, nullptr, &type, nullptr, &bytes);
    if (q != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ) || bytes < sizeof(wchar_t)) {
        RegCloseKey(key);
        return false;
    }
    std::wstring buf(bytes / sizeof(wchar_t), L'\0');
    const LONG r = RegQueryValueExW(key, value_name, nullptr, &type, reinterpret_cast<LPBYTE>(buf.data()), &bytes);
    RegCloseKey(key);
    if (r != ERROR_SUCCESS) return false;
    while (!buf.empty() && buf.back() == L'\0') buf.pop_back();
    out = std::move(buf);
    return !out.empty();
}

std::wstring exe_from_protocol(const wchar_t* protocol)
{
    std::wstring cmd;
    const std::wstring path = std::wstring(protocol) + L"\\shell\\open\\command";
    if (!read_reg_string(HKEY_CLASSES_ROOT, path.c_str(), nullptr, cmd)) return {};
    return extract_exe_path(cmd);
}

std::wstring exe_from_app_paths(const wchar_t* exe_name)
{
    const std::wstring sub = std::wstring(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\") + exe_name;
    for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
        std::wstring val;
        if (read_reg_string(root, sub.c_str(), nullptr, val)) {
            const std::wstring exe = extract_exe_path(val);
            if (!exe.empty()) return exe;
        }
    }
    return {};
}

bool ends_with_exe(const std::wstring& path, const wchar_t* expected_exe)
{
    const std::wstring low = lower_copy(path);
    const std::wstring want = lower_copy(expected_exe);
    const size_t slash = low.find_last_of(L"\\/");
    const std::wstring leaf = slash == std::wstring::npos ? low : low.substr(slash + 1);
    return leaf == want;
}

std::wstring exe_from_uninstall(const wchar_t* expected_exe)
{
    struct RootKey { HKEY root; const wchar_t* path; };
    static const RootKey roots[] = {
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall"},
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall"},
        {HKEY_CURRENT_USER,  L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall"},
    };
    for (const auto& rk : roots) {
        HKEY parent = nullptr;
        if (RegOpenKeyExW(rk.root, rk.path, 0, KEY_READ, &parent) != ERROR_SUCCESS) continue;
        wchar_t name[256]{};
        for (DWORD idx = 0;; ++idx) {
            DWORD len = static_cast<DWORD>(std::size(name));
            const LONG res = RegEnumKeyExW(parent, idx, name, &len, nullptr, nullptr, nullptr, nullptr);
            if (res == ERROR_NO_MORE_ITEMS) break;
            if (res != ERROR_SUCCESS) continue;
            const std::wstring child = std::wstring(rk.path) + L"\\" + std::wstring(name, len);
            std::wstring val;
            if (read_reg_string(rk.root, child.c_str(), L"DisplayIcon", val)) {
                const std::wstring exe = extract_exe_path(val);
                if (!exe.empty() && ends_with_exe(exe, expected_exe)) {
                    RegCloseKey(parent);
                    return exe;
                }
            }
            if (read_reg_string(rk.root, child.c_str(), L"InstallLocation", val)) {
                trim_ws(val);
                if (!val.empty()) {
                    if (val.front() == L'"' && val.back() == L'"' && val.size() >= 2)
                        val = val.substr(1, val.size() - 2);
                    if (!val.empty() && val.back() != L'\\' && val.back() != L'/') val += L'\\';
                    const std::wstring candidate = val + expected_exe;
                    if (file_exists(candidate)) {
                        RegCloseKey(parent);
                        return candidate;
                    }
                }
            }
        }
        RegCloseKey(parent);
    }
    return {};
}

std::wstring exe_from_env(const wchar_t* env_var, const wchar_t* relative)
{
    wchar_t base[MAX_PATH]{};
    if (!GetEnvironmentVariableW(env_var, base, MAX_PATH)) return {};
    const std::wstring full = std::wstring(base) + L"\\" + relative;
    return file_exists(full) ? full : std::wstring();
}

bool store_package_exists(const wchar_t* family_prefix)
{
    wchar_t base[MAX_PATH]{};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", base, MAX_PATH)) return false;
    WIN32_FIND_DATAW fd{};
    const HANDLE h = FindFirstFileW((std::wstring(base) + L"\\Packages\\" + family_prefix + L"*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    do found = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0; while (!found && FindNextFileW(h, &fd));
    FindClose(h);
    return found;
}

bool target_process_running(int target)
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W pe{sizeof pe};
    bool running = false;
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
        if (cn_is_capture_exe(target, pe.szExeFile)) {
            running = true;
            break;
        }
    }
    CloseHandle(snap);
    return running;
}

} // namespace

bool cn_is_netease_app(const std::wstring& aumid)
{
    const std::wstring a = lower_copy(aumid);
    return a.find(L"cloudmusic") != std::wstring::npos ||
           a.find(L"neteasemusic") != std::wstring::npos ||
           a.find(L"neteasecloudmusic") != std::wstring::npos ||
           a.find(L"netease.cloudmusic") != std::wstring::npos ||
           a.find(L"orpheus") != std::wstring::npos;
}

bool cn_is_qqmusic_app(const std::wstring& aumid)
{
    const std::wstring a = lower_copy(aumid);
    return a.find(L"qqmusic") != std::wstring::npos;
}

bool cn_is_kugou_app(const std::wstring& aumid)
{
    const std::wstring a = lower_copy(aumid);
    return a.find(L"kugou") != std::wstring::npos ||
           a.find(L"kgmusic") != std::wstring::npos;
}

bool cn_is_app(int target, const std::wstring& aumid)
{
    if (target == kTargetNetease) return cn_is_netease_app(aumid);
    if (target == kTargetQQMusic) return cn_is_qqmusic_app(aumid);
    if (target == kTargetKuGou) return cn_is_kugou_app(aumid);
    return false;
}

bool cn_is_any_app(const std::wstring& aumid)
{
    return cn_is_netease_app(aumid) || cn_is_qqmusic_app(aumid) || cn_is_kugou_app(aumid);
}

const char* cn_target_name(int target)
{
    if (target == kTargetNetease) return "NetEase Cloud Music";
    if (target == kTargetQQMusic) return "QQ Music";
    if (target == kTargetKuGou) return "KuGou Music";
    return "";
}

const char* cn_target_tag(int target)
{
    if (target == kTargetNetease) return "netease";
    if (target == kTargetQQMusic) return "qqmusic";
    if (target == kTargetKuGou) return "kugou";
    return "";
}

std::vector<std::wstring> cn_mixer_names(int target)
{
    if (target == kTargetNetease) return {L"cloudmusic.exe"};
    if (target == kTargetQQMusic) return {L"qqmusic.exe", L"qqmusicexternal.exe"};
    if (target == kTargetKuGou) return {L"kugou.exe", L"kugou_1.exe", L"kugoumusic.exe"};
    return {};
}

std::vector<std::wstring> cn_mixer_names_for_aumid(const std::wstring& aumid)
{
    if (cn_is_netease_app(aumid)) return cn_mixer_names(kTargetNetease);
    if (cn_is_qqmusic_app(aumid)) return cn_mixer_names(kTargetQQMusic);
    if (cn_is_kugou_app(aumid)) return cn_mixer_names(kTargetKuGou);
    return {};
}

int cn_capture_exe_rank(int target, const wchar_t* exe)
{
    if (!exe) return 0;
    if (target == kTargetNetease) {
        if (!_wcsicmp(exe, L"cloudmusic.exe")) return 3;
        return 0;
    }
    if (target == kTargetQQMusic) {
        if (!_wcsicmp(exe, L"QQMusic.exe")) return 3;
        if (!_wcsicmp(exe, L"QQMusicExternal.exe")) return 2;
        return 0;
    }
    if (target == kTargetKuGou) {
        if (!_wcsicmp(exe, L"KuGou.exe")) return 3;
        if (!_wcsicmp(exe, L"KuGou_1.exe")) return 2;
        if (!_wcsicmp(exe, L"KuGouMusic.exe")) return 1;
        return 0;
    }
    return 0;
}

bool cn_is_capture_exe(int target, const wchar_t* exe)
{
    return cn_capture_exe_rank(target, exe) > 0;
}

void cn_clean_metadata(int target, std::wstring& title, std::wstring& artist)
{
    trim_ws(title);
    trim_ws(artist);
    if (target == kTargetNetease) {
        strip_suffix_ci(title, L" - \u7F51\u6613\u4E91\u97F3\u4E50");
        strip_suffix_ci(title, L" - NetEase Cloud Music");
    } else if (target == kTargetQQMusic) {
        strip_suffix_ci(title, L" - QQ\u97F3\u4E50");
        strip_suffix_ci(title, L" - QQ Music");
    } else if (target == kTargetKuGou) {
        strip_suffix_ci(title, L" - \u9177\u72D7\u97F3\u4E50");
        strip_suffix_ci(title, L" - KuGou Music");
    }
    // Some KuGou / QQ Music builds emit "Artist - Title" in Title with an empty Artist field.
    if (artist.empty()) {
        const size_t sep = title.find(L" - ");
        if (sep != std::wstring::npos && sep > 0 && sep + 3 < title.size() &&
            title.find(L" - ", sep + 3) == std::wstring::npos) {
            artist = title.substr(0, sep);
            title = title.substr(sep + 3);
            trim_ws(artist);
            trim_ws(title);
        }
    }
}

std::wstring cn_find_installed_exe(int target)
{
    std::wstring exe;
    if (target == kTargetNetease) {
        for (const wchar_t* proto : {L"orpheus", L"cloudmusic"})
            if (exe = exe_from_protocol(proto); !exe.empty()) return exe;
        if (exe = exe_from_app_paths(L"cloudmusic.exe"); !exe.empty()) return exe;
        if (exe = exe_from_uninstall(L"cloudmusic.exe"); !exe.empty()) return exe;
        for (const wchar_t* env : {L"ProgramFiles(x86)", L"ProgramFiles", L"LOCALAPPDATA"})
            if (exe = exe_from_env(env, L"Netease\\CloudMusic\\cloudmusic.exe"); !exe.empty()) return exe;
        return {};
    }
    if (target == kTargetQQMusic) {
        for (const wchar_t* proto : {L"qqmusic", L"QQMusic.mp3", L"QQMusic.flac", L"QQMusic.qmcflac"})
            if (exe = exe_from_protocol(proto); !exe.empty()) return exe;
        if (exe = exe_from_app_paths(L"QQMusic.exe"); !exe.empty()) return exe;
        if (exe = exe_from_uninstall(L"QQMusic.exe"); !exe.empty()) return exe;
        for (const wchar_t* env : {L"ProgramFiles(x86)", L"ProgramFiles", L"LOCALAPPDATA"})
            if (exe = exe_from_env(env, L"Tencent\\QQMusic\\QQMusic.exe"); !exe.empty()) return exe;
        return {};
    }
    if (target == kTargetKuGou) {
        for (const wchar_t* proto : {L"kugou", L"kugouurl", L"KuGou.mp3"})
            if (exe = exe_from_protocol(proto); !exe.empty()) return exe;
        if (exe = exe_from_app_paths(L"KuGou.exe"); !exe.empty()) return exe;
        if (exe = exe_from_uninstall(L"KuGou.exe"); !exe.empty()) return exe;
        for (const wchar_t* env : {L"ProgramFiles(x86)", L"ProgramFiles", L"LOCALAPPDATA"}) {
            if (exe = exe_from_env(env, L"KuGou\\KGMusic\\KuGou.exe"); !exe.empty()) return exe;
            if (exe = exe_from_env(env, L"KGMusic\\KuGou.exe"); !exe.empty()) return exe;
        }
        return {};
    }
    return {};
}

bool cn_app_installed(int target)
{
    if (!cn_is_target(target)) return false;
    if (!cn_find_installed_exe(target).empty()) return true;
    if (target_process_running(target)) return true;
    if (target == kTargetNetease)
        return store_package_exists(L"163.NetEaseCloudMusic") || store_package_exists(L"NetEaseCloudMusic");
    if (target == kTargetQQMusic)
        return store_package_exists(L"Tencent.QQMusic") || store_package_exists(L"903DB504.QQMusic") ||
               store_package_exists(L"TencentQQMusic");
    if (target == kTargetKuGou)
        return store_package_exists(L"KuGou") || store_package_exists(L"GuangzhouKuGou");
    return false;
}

bool cn_launch_app(int target)
{
    if (!cn_is_target(target)) return false;
    const std::wstring exe = cn_find_installed_exe(target);
    if (!exe.empty()) {
        const size_t slash = exe.find_last_of(L"\\/");
        const std::wstring dir = slash == std::wstring::npos ? std::wstring() : exe.substr(0, slash);
        const auto res = reinterpret_cast<INT_PTR>(ShellExecuteW(
            nullptr, L"open", exe.c_str(), nullptr, dir.empty() ? nullptr : dir.c_str(), SW_SHOWMINNOACTIVE));
        return res > 32;
    }
    const wchar_t* proto = target == kTargetNetease ? L"orpheus:"
                         : target == kTargetQQMusic ? L"qqmusic:"
                         : L"kugou:";
    const auto res = reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", proto, nullptr, nullptr, SW_SHOWMINNOACTIVE));
    return res > 32;
}

} // namespace fm
