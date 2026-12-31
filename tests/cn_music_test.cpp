#include "../src/cn_music.hpp"
#include "../src/spotify_selection.hpp"

#include <iostream>
#include <string>

#define CHECK(x)                                                                                                       \
    do {                                                                                                               \
        if (!(x)) {                                                                                                    \
            std::cerr << "FAIL line " << __LINE__ << ": " << #x << "\n";                                               \
            return 1;                                                                                                  \
        }                                                                                                              \
    } while (0)

int main()
{
    using namespace fm;

    // AUMID detection for NetEase Cloud Music, QQ Music, and KuGou Music.
    CHECK(cn_is_netease_app(L"D:\\software\\CloudMusic\\cloudmusic.exe"));
    CHECK(cn_is_netease_app(L"cloudmusic.exe"));
    CHECK(cn_is_netease_app(L"163.NetEaseCloudMusic_abc!App"));
    CHECK(!cn_is_netease_app(L"D:\\NetEaseDD\\Start.exe"));
    CHECK(!cn_is_netease_app(L"MailMaster"));

    CHECK(cn_is_qqmusic_app(L"{7C5A40EF-A0FB-4BFC-874A-C0F2E0B9FA8E}\\Tencent\\QQMusic\\QQMusic.exe"));
    CHECK(cn_is_qqmusic_app(L"QQMusic.exe"));
    CHECK(cn_is_qqmusic_app(L"Tencent.QQMusic_12345!App"));
    CHECK(!cn_is_qqmusic_app(L"QQ"));
    CHECK(!cn_is_qqmusic_app(L"Spotify.exe"));

    CHECK(cn_is_kugou_app(L"kugou"));
    CHECK(cn_is_kugou_app(L"D:\\software\\KGMusic\\KuGou.exe"));
    CHECK(cn_is_kugou_app(L"KuGouMusic.exe"));
    CHECK(!cn_is_kugou_app(L"chrome.exe"));

    CHECK(cn_is_app(kTargetNetease, L"cloudmusic.exe"));
    CHECK(!cn_is_app(kTargetNetease, L"QQMusic.exe"));
    CHECK(cn_is_app(kTargetQQMusic, L"QQMusic.exe"));
    CHECK(!cn_is_app(kTargetQQMusic, L"kugou"));
    CHECK(cn_is_app(kTargetKuGou, L"kugou"));
    CHECK(cn_is_any_app(L"cloudmusic.exe") && cn_is_any_app(L"QQMusic.exe") && cn_is_any_app(L"kugou"));
    CHECK(!cn_is_any_app(L"Spotify.exe") && !cn_is_any_app(L"msedge.exe"));

    // Capture executable matching and ranking.
    CHECK(cn_is_capture_exe(kTargetNetease, L"cloudmusic.exe"));
    CHECK(!cn_is_capture_exe(kTargetNetease, L"QQMusic.exe"));
    CHECK(cn_capture_exe_rank(kTargetQQMusic, L"QQMusic.exe") > cn_capture_exe_rank(kTargetQQMusic, L"QQMusicExternal.exe"));
    CHECK(cn_capture_exe_rank(kTargetKuGou, L"KuGou.exe") > cn_capture_exe_rank(kTargetKuGou, L"KuGou_1.exe"));
    CHECK(!cn_mixer_names_for_aumid(L"D:\\software\\CloudMusic\\cloudmusic.exe").empty());
    CHECK(!cn_mixer_names_for_aumid(L"QQMusic.exe").empty());
    CHECK(!cn_mixer_names_for_aumid(L"kugou").empty());

    // Metadata cleanup: app suffixes and "Artist - Title" fallback when Artist is empty.
    {
        std::wstring t = L"  \u6674\u5929 - QQ\u97F3\u4E50  ", a = L" \u5468\u6770\u4F26 ";
        cn_clean_metadata(kTargetQQMusic, t, a);
        CHECK(t == L"\u6674\u5929" && a == L"\u5468\u6770\u4F26");
    }
    {
        std::wstring t = L"\u5468\u6770\u4F26 - \u4E03\u91CC\u9999 - \u9177\u72D7\u97F3\u4E50", a;
        cn_clean_metadata(kTargetKuGou, t, a);
        CHECK(a == L"\u5468\u6770\u4F26" && t == L"\u4E03\u91CC\u9999");
    }
    {
        std::wstring t = L"Nightcall - \u7F51\u6613\u4E91\u97F3\u4E50", a = L"Kavinsky";
        cn_clean_metadata(kTargetNetease, t, a);
        CHECK(t == L"Nightcall" && a == L"Kavinsky");
    }

    // SpotifySelection bit packing preserves targets 5, 6, 7 and launch flags cleanly.
    SpotifySelection sel;
    sel.netease_preferences("app", true);
    sel.qqmusic_preferences("app", false);
    sel.kugou_preferences("app", true);
    const auto w5 = sel.select(kTargetNetease);
    CHECK(SpotifySelection::target(w5) == 5 && SpotifySelection::player(w5) == "app" && SpotifySelection::launch(w5));
    CHECK(SpotifySelection::should_launch(w5, true, false));
    const auto w6 = sel.select(kTargetQQMusic);
    CHECK(SpotifySelection::target(w6) == 6 && SpotifySelection::player(w6) == "app" && !SpotifySelection::launch(w6));
    CHECK(!SpotifySelection::should_launch(w6, true, false));
    const auto w7 = sel.select(kTargetKuGou);
    CHECK(SpotifySelection::target(w7) == 7 && SpotifySelection::player(w7) == "app" && SpotifySelection::launch(w7));

    std::cout << "CN music integration tests passed\n";
    return 0;
}
