#ifndef WORDPAIR_H
#define WORDPAIR_H

#include "DictionaryElement.h"
#include <string>
#include <chrono>
#include <iostream>

class WordPair final : public DictionaryElement {
private:
    std::string nativeWord;
    std::string description;
    mutable size_t accessCount;
    std::chrono::system_clock::time_point creationTime;

public:
    WordPair();
    WordPair(const std::string& foreign, const std::string& native,
             const std::string& desc = "");

    WordPair(const WordPair&) = default;
    WordPair(WordPair&&) noexcept = default;
    WordPair& operator=(const WordPair&) = default;
    WordPair& operator=(WordPair&&) noexcept = default;
    ~WordPair() override = default;

    std::string getNativeWord() const;
    std::string getDescription() const;
    size_t getAccessCount() const;
    std::chrono::system_clock::time_point getCreationTime() const;

    void setNativeWord(const std::string& native);
    void setDescription(const std::string& desc);

    void incrementAccess() const;

    WordPair operator+(const WordPair& other) const;
    WordPair& operator+=(const WordPair& other);

    friend std::ostream& operator<<(std::ostream& os, const WordPair& word);
    friend std::istream& operator>>(std::istream& is, WordPair& word);

    std::string serialize() const override;
    bool deserialize(const std::string& data) override;

protected:
    std::string serializeSpecific() const override;
    bool deserializeSpecific(const std::string& data) override;
};

#endif