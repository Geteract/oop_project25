#include "T9Search.h"
#include <algorithm>
#include <cctype>

std::vector<std::string> T9Search::findMatches(
        const std::vector<std::string>& dictionary,
        const std::string& prefix,
        size_t maxResults) {

    return findMatchesWithCustomPredicate(dictionary,
                                          [&prefix](const std::string& word) {
                                              return startsWithIgnoreCase(word, prefix);
                                          },
                                          maxResults);
}

std::vector<std::string> T9Search::findMatchesWithCustomPredicate(
        const std::vector<std::string>& dictionary,
        const SearchPredicate& predicate,
        size_t maxResults) {

    std::vector<std::string> matches;

    for (const auto& word : dictionary) {
        if (predicate(word)) {
            matches.push_back(word);
            if (matches.size() >= maxResults) {
                break;
            }
        }
    }

    return matches;
}

bool T9Search::startsWithIgnoreCase(const std::string& str,
                                    const std::string& prefix) {
    if (prefix.size() > str.size()) return false;

    return std::equal(prefix.begin(), prefix.end(), str.begin(),
                      [](char a, char b) {
                          return std::tolower(static_cast<unsigned char>(a)) ==
                                 std::tolower(static_cast<unsigned char>(b));
                      });
}

std::string T9Search::toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}