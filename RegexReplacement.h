#pragma once

#include <regex>
#include <string>
#ifdef _WIN32
#include <windows.h>
#else
#include <cwctype>
#endif

namespace PCC {
    inline std::wstring LowercaseCapture(std::wstring value)
    {
#ifdef _WIN32
        if (!value.empty()) {
            const int length = static_cast<int>(value.size());
            const int count = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                value.data(), length, nullptr, 0, nullptr, nullptr, 0);
            if (count > 0) {
                std::wstring mapped(static_cast<size_t>(count), L'\0');
                if (LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                    value.data(), length, &mapped[0], count, nullptr, nullptr, 0) == count) {
                    return mapped;
                }
            }
        }
#else
        for (auto& ch : value) {
            ch = static_cast<wchar_t>(std::towlower(ch));
        }
#endif
        return value;
    }

    inline std::wstring ReplaceRegex(const std::wstring& input, const std::wregex& re,
                                     const std::wstring& format)
    {
        // Recognize only \L followed by a numbered reference. Leave path
        // components such as \Logs and ordinary dollar escapes untouched.
        const auto nextDirective = [&format](size_t from) {
            auto pos = format.find(L"\\L$", from);
            while (pos != std::wstring::npos &&
                   (pos + 3 == format.size() || format[pos + 3] < L'0' || format[pos + 3] > L'9')) {
                pos = format.find(L"\\L$", pos + 3);
            }
            return pos;
        };
        const auto first = nextDirective(0);
        if (first == std::wstring::npos) {
            return std::regex_replace(input, re, format);
        }

        std::wstring output;
        auto tail = input.cbegin();
        for (std::wsregex_iterator it(input.cbegin(), input.cend(), re), end; it != end; ++it) {
            const auto& match = *it;
            output.append(tail, match[0].first);
            size_t start = 0;
            for (auto pos = first; pos != std::wstring::npos; pos = nextDirective(start)) {
                output += match.format(format.substr(start, pos - start));
                // Delegate $n and $nn interpretation to the native formatter.
                start = pos + 4;
                if (start < format.size() && format[start] >= L'0' && format[start] <= L'9') {
                    ++start;
                }
                output += LowercaseCapture(match.format(format.substr(pos + 2, start - pos - 2)));
                if (format.compare(start, 2, L"\\E") == 0) {
                    start += 2;
                }
            }
            output += match.format(format.substr(start));
            tail = match[0].second;
        }
        output.append(tail, input.cend());
        return output;
    }
}
