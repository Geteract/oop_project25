#include "WordPair.h"
#include <sstream>
#include <iomanip>

WordPair::WordPair()
        : DictionaryElement("")
        , nativeWord("")
        , description("")
        , accessCount(0)
        , creationTime(std::chrono::system_clock::now()) {}

WordPair::WordPair(const std::string& foreign, const std::string& native,
                   const std::string& desc)
        : DictionaryElement(foreign)
        , nativeWord(native)
        , description(desc)
        , accessCount(0)
        , creationTime(std::chrono::system_clock::now()) {}

std::string WordPair::getNativeWord() const {
    return nativeWord;
}

std::string WordPair::getDescription() const {
    return description;
}

size_t WordPair::getAccessCount() const {
    return accessCount;
}

std::chrono::system_clock::time_point WordPair::getCreationTime() const {
    return creationTime;
}

void WordPair::setNativeWord(const std::string& native) {
    nativeWord = native;
}

void WordPair::setDescription(const std::string& desc) {
    description = desc;
}

void WordPair::incrementAccess() const {
    ++accessCount;
}

WordPair WordPair::operator+(const WordPair& other) const {
    WordPair result(*this);
    result.description += "; " + other.description;
    return result;
}

WordPair& WordPair::operator+=(const WordPair& other) {
    description += "; " + other.description;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const WordPair& word) {
    word.incrementAccess();
    os << std::setw(20) << std::left << word.name
       << " -> " << std::setw(20) << word.nativeWord;
    if (!word.description.empty()) {
        os << " (" << word.description << ")";
    }
    os << " [доступов: " << word.accessCount << "]";
    return os;
}

std::istream& operator>>(std::istream& is, WordPair& word) {
    std::string line;
    if (std::getline(is, line)) {
        std::istringstream iss(line);
        iss >> word.name >> word.nativeWord;
        std::getline(iss, word.description);
        word.description.erase(0, word.description.find_first_not_of(' '));
    }
    return is;
}

std::string WordPair::serialize() const {
    auto timeT = std::chrono::system_clock::to_time_t(creationTime);
    return DictionaryElement::serialize() + "|" +
           std::to_string(timeT) + "|" +
           std::to_string(accessCount);
}

bool WordPair::deserialize(const std::string& data) {
    return DictionaryElement::deserialize(data);
}

std::string WordPair::serializeSpecific() const {
    return nativeWord + "|" + description;
}

bool WordPair::deserializeSpecific(const std::string& data) {
    std::istringstream iss(data);
    std::string native, desc;
    std::string timeStr, counterStr;

    if (!std::getline(iss, native, '|') ||
        !std::getline(iss, desc, '|') ||
        !std::getline(iss, timeStr, '|') ||
        !std::getline(iss, counterStr)) {
        return false;
    }

    nativeWord = native;
    description = desc;

    try {
        auto timeT = std::stoll(timeStr);
        creationTime = std::chrono::system_clock::from_time_t(timeT);
        accessCount = std::stoul(counterStr);
    } catch (...) {
        return false;
    }

    return true;
}