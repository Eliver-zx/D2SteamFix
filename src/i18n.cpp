#include "steamfix/i18n.hpp"

#include <windows.h>

#include <array>
#include <cstddef>

namespace steamfix::i18n {
namespace {

struct Entry {
    const wchar_t* en;
    const wchar_t* zh;
};

// Indexed by Msg; keep this table in the same order as the enumeration.
constexpr std::array entries{
    Entry{L"D2SteamFix was not started by Steam with a Destiny 2 command.\n\n"
          L"This program must be run from Steam using launch options:\n"
          L"\"C:\\path\\to\\steamfix.exe\" %command%\n\nDestiny 2 was not started.",
          L"D2SteamFix 不是由 Steam 以 Destiny 2 的启动命令调起的。\n\n"
          L"请在 Steam 的启动选项中按以下格式使用本程序：\n"
          L"\"C:\\路径\\steamfix.exe\" %command%\n\nDestiny 2 未启动。"},
    Entry{L"D2SteamFix restored renderer permissions left by an interrupted session.\n\n",
          L"D2SteamFix 已恢复上次中断的会话遗留的渲染器权限。\n\n"},
    Entry{L"D2SteamFix could not determine its executable path: ",
          L"D2SteamFix 无法确定自身的可执行文件路径："},
    Entry{L"D2SteamFix could not determine the current working directory for its log and "
          L"recovery files.\n\n",
          L"D2SteamFix 无法确定用于存放日志与恢复文件的当前工作目录。\n\n"},
    Entry{L"D2SteamFix could not open steamfix.log in the current working directory. "
          L"Ensure the working directory is writable.\n\n",
          L"D2SteamFix 无法在当前工作目录中打开 steamfix.log。请确认该目录可写。\n\n"},
    Entry{L"D2SteamFix found interrupted permission recovery state.\n\n"
          L"Close Destiny 2 before continuing. After you select OK, D2SteamFix will "
          L"require 30 seconds with no Destiny process before restoring permissions.",
          L"D2SteamFix 发现上次中断留下的权限恢复状态。\n\n"
          L"请先关闭 Destiny 2 再继续。点击「确定」后，D2SteamFix 需要连续 30 秒"
          L"没有任何 Destiny 进程才会恢复权限。"},
    Entry{L"D2SteamFix encountered an unexpected internal failure.",
          L"D2SteamFix 遇到意外的内部错误。"},
    Entry{L"D2SteamFix failed during ", L"D2SteamFix 在「"},
    Entry{L":\n\n", L"」阶段失败：\n\n"},
    Entry{L"\n\nSee steamfix.log in the current working directory.\n\n",
          L"\n\n详见当前工作目录下的 steamfix.log。\n\n"},
    Entry{L"The Destiny 2 launcher was started.", L"Destiny 2 启动器已启动。"},
    Entry{L"Destiny 2 was not started.", L"Destiny 2 未启动。"},
    Entry{L"D2SteamFix could not format this message.", L"D2SteamFix 无法显示此消息。"},
};

static_assert(entries.size() == static_cast<std::size_t>(Msg::count));

// ponytail: a single Chinese variant selected on the primary language id. Add SUBLANGID
// handling if traditional-Chinese wording is ever asked for.
bool prefer_chinese() noexcept {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE;
}

} // namespace

const wchar_t* literal(const Msg id) noexcept {
    const auto index = static_cast<std::size_t>(id);
    if (index >= entries.size()) return L"";
    return prefer_chinese() ? entries[index].zh : entries[index].en;
}

std::wstring text(const Msg id) { return literal(id); }

} // namespace steamfix::i18n
