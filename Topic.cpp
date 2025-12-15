#include "Topic.h"
#include <algorithm>
#include <cctype>
#include <sstream>

Topic::Topic() : DictionaryElement("") {}

Topic::Topic(const std::string& name) : DictionaryElement(name) {}

Topic::Topic(const std::string& name, std::initializer_list<WordPair> init)
        : DictionaryElement(name), words(init) {}

void Topic::addWord(const WordPair& word) {
    words.push_back(word);
}

void Topic::addWord(WordPair&& word) {
    words.push_back(std::move(word));
}

bool Topic::removeWord(const std::string& foreignWord) {
    auto it = std::find_if(words.begin(), words.end(),
                           [&](const WordPair& w) { return w.getName() == foreignWord; });

    if (it != words.end()) {
        words.erase(it);
        return true;
    }
    return false;
}

std::optional<std::reference_wrapper<WordPair>> Topic::findWord(
        const std::string& foreignWord) {

    auto it = std::find_if(words.begin(), words.end(),
                           [&](const WordPair& w) { return w.getName() == foreignWord; });

    return (it != words.end()) ? std::make_optional(std::ref(*it)) : std::nullopt;
}

std::optional<std::reference_wrapper<const WordPair>> Topic::findWord(
        const std::string& foreignWord) const {

    auto it = std::find_if(words.begin(), words.end(),
                           [&](const WordPair& w) { return w.getName() == foreignWord; });

    return (it != words.end()) ? std::make_optional(std::cref(*it)) : std::nullopt;
}

std::vector<std::string> Topic::t9Search(const std::string& prefix) const {
    return t9Search(prefix, 3);
}

std::vector<std::string> Topic::t9Search(const std::string& prefix,
                                         size_t maxResults) const {
    std::vector<std::string> results;

    for (const auto& word : words) {
        const std::string& wordName = word.getName();
        if (wordName.size() >= prefix.size() &&
            std::equal(prefix.begin(), prefix.end(), wordName.begin(),
                       [](char a, char b) { return std::tolower(a) == std::tolower(b); })) {
            results.push_back(wordName);

            if (results.size() >= maxResults) {
                break;
            }
        }
    }

    return results;
}

size_t Topic::wordCount() const {
    return words.size();
}

size_t Topic::totalAccessCount() const {
    size_t total = 0;
    for (const auto& word : words) {
        total += word.getAccessCount();
    }
    return total;
}

Topic::Iterator Topic::begin() {
    return words.begin();
}

Topic::Iterator Topic::end() {
    return words.end();
}

Topic::ConstIterator Topic::begin() const {
    return words.begin();
}

Topic::ConstIterator Topic::end() const {
    return words.end();
}

Topic::ConstIterator Topic::cbegin() const {
    return words.cbegin();
}

Topic::ConstIterator Topic::cend() const {
    return words.cend();
}

WordPair& Topic::operator[](size_t index) {
    if (index >= words.size()) {
        throw std::out_of_range("Topic::operator[]: индекс вне диапазона");
    }
    return words[index];
}

const WordPair& Topic::operator[](size_t index) const {
    if (index >= words.size()) {
        throw std::out_of_range("Topic::operator[]: индекс вне диапазона");
    }
    return words[index];
}

Topic Topic::operator+(const Topic& other) const {
    Topic result(*this);
    for (const auto& word : other.words) {
        result.addWord(word);
    }
    return result;
}

Topic& Topic::operator+=(const Topic& other) {
    for (const auto& word : other.words) {
        addWord(word);
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Topic& topic) {
    os << "Тема: " << topic.name << " (слов: " << topic.words.size()
       << ", обращений: " << topic.totalAccessCount() << ")\n";

    for (size_t i = 0; i < topic.words.size(); ++i) {
        os << "  " << i + 1 << ". " << topic.words[i] << "\n";
    }

    return os;
}

std::string Topic::serialize() const {
    return DictionaryElement::serialize() + "|" +
           std::to_string(words.size()) + "|" +
           serializeSpecific();
}

bool Topic::deserialize(const std::string& data) {
    return DictionaryElement::deserialize(data);
}

std::string Topic::serializeSpecific() const {
    std::string result;
    for (const auto& word : words) {
        result += word.serialize() + ";";
    }
    return result;
}

bool Topic::deserializeSpecific(const std::string& data) {
    std::istringstream iss(data);
    std::string sizeStr;

    if (!std::getline(iss, sizeStr, '|')) {
        return false;
    }

    size_t wordCount;
    try {
        wordCount = std::stoul(sizeStr);
    } catch (...) {
        return false;
    }

    words.clear();
    words.reserve(wordCount);

    std::string wordData;
    for (size_t i = 0; i < wordCount; ++i) {
        if (!std::getline(iss, wordData, ';')) {
            return false;
        }

        WordPair word;
        if (!word.deserialize(wordData)) {
            return false;
        }

        words.push_back(std::move(word));
    }

    return true;
}