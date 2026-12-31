// cn_music.hpp -- Native integration for Chinese desktop music players:
// NetEase Cloud Music (target 5), QQ Music (target 6), and KuGou Music (target 7).
// Uses Windows System Media Transport Controls (SMTC), per-app volume mixer,
// WASAPI process loopback capture, and Windows registry/install-path discovery.
#pragma once

#include <string>
#include <vector>

namespace fm {

constexpr int kTargetNetease = 5;
constexpr int kTargetQQMusic = 6;
constexpr int kTargetKuGou = 7;

inline bool cn_is_target(int target) { return target >= kTargetNetease && target <= kTargetKuGou; }

bool cn_is_netease_app(const std::wstring& aumid);
bool cn_is_qqmusic_app(const std::wstring& aumid);
bool cn_is_kugou_app(const std::wstring& aumid);
bool cn_is_app(int target, const std::wstring& aumid);
bool cn_is_any_app(const std::wstring& aumid);

const char* cn_target_name(int target);
const char* cn_target_tag(int target);

std::vector<std::wstring> cn_mixer_names(int target);
std::vector<std::wstring> cn_mixer_names_for_aumid(const std::wstring& aumid);
int cn_capture_exe_rank(int target, const wchar_t* exe);
bool cn_is_capture_exe(int target, const wchar_t* exe);

// Clean common whitespace and trailing app-name suffixes reported by some client builds.
void cn_clean_metadata(int target, std::wstring& title, std::wstring& artist);

// Locate the installed desktop executable via URL protocols, App Paths, Uninstall registry, or standard folders.
std::wstring cn_find_installed_exe(int target);
bool cn_app_installed(int target);
bool cn_launch_app(int target);

} // namespace fm
