#ifndef T9SEARCH_H
#define T9SEARCH_H

#include <string>
#include <vector>
#include <functional>

class T9Search {
public:
    using SearchPredicate = std::function<bool(const std::string&)>;

    static std::vector<std::string> findMatches(
            const std::vector<std::string>& dictionary,
            const std::string& prefix,
            size_t maxResults = 3);

    static std::vector<std::string> findMatchesWithCustomPredicate(
            const std::vector<std::string>& dictionary,
            const SearchPredicate& predicate,
            size_t maxResults = 3);

    static bool startsWithIgnoreCase(const std::string& str,
                                     const std::string& prefix);

private:
    T9Search() = delete;
    ~T9Search() = delete;

    static std::string toLower(const std::string& str);
};

#endif