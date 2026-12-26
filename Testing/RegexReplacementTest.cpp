#include "../RegexReplacement.h"
#include <cassert>
int main()
{
    using PCC::ReplaceRegex;
    const std::wregex word(L"([A-Z]+)");
    assert(ReplaceRegex(L"C:\\ABC\\XYZ.txt", word, L"\\L$1") == L"c:\\abc\\xyz.txt");
    assert(ReplaceRegex(L"ABC.XLS", std::wregex(L"(.*)(\\.XLS)"), L"\\L$1\\E$2") == L"abc.XLS");
    assert(ReplaceRegex(L"ABC", word, L"\\L$1-$1-\\L$1-$$-$&") == L"abc-ABC-abc-$-ABC");
    assert(ReplaceRegex(L"ABC", word, L"C:\\Logs\\$1") == L"C:\\Logs\\ABC");
    assert(ReplaceRegex(L"abc", word, L"\\L$1") == L"abc");
    assert(ReplaceRegex(L"B", std::wregex(L"(A)?B"), L"[\\L$1]") == L"[]");
    assert(ReplaceRegex(L"AB", std::wregex(L"(?=([A-Z]))"), L"\\L$1") == L"aAbB");
    assert(ReplaceRegex(L"ABCDEFGHIJ", std::wregex(L"(.)(.)(.)(.)(.)(.)(.)(.)(.)(.)"), L"\\L$10") == L"j");
#ifdef _WIN32
    assert(ReplaceRegex(L"\u00C9", std::wregex(L"(.)"), L"\\L$1") == L"\u00E9");
#endif
}
