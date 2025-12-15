#ifndef TOPIC_H
#define TOPIC_H

#include "WordPair.h"
#include <vector>
#include <string>
#include <optional>
#include <functional>

class Topic final : public DictionaryElement {
private:
    std::vector<WordPair> words;

public:
    using Iterator = std::vector<WordPair>::iterator;
    using ConstIterator = std::vector<WordPair>::const_iterator;

    Topic();
    explicit Topic(const std::string& name);
    Topic(const std::string& name, std::initializer_list<WordPair> init);

    Topic(const Topic&) = default;
    Topic(Topic&&) noexcept = default;
    Topic& operator=(const Topic&) = default;
    Topic& operator=(Topic&&) noexcept = default;
    ~Topic() override = default;

    void addWord(const WordPair& word);
    void addWord(WordPair&& word);

    template<typename... Args>
    void emplaceWord(Args&&... args);

    bool removeWord(const std::string& foreignWord);

    std::optional<std::reference_wrapper<WordPair>> findWord(
            const std::string& foreignWord);
    std::optional<std::reference_wrapper<const WordPair>> findWord(
            const std::string& foreignWord) const;

    std::vector<std::string> t9Search(const std::string& prefix) const;
    std::vector<std::string> t9Search(const std::string& prefix,
                                      size_t maxResults) const;

    size_t wordCount() const;
    size_t totalAccessCount() const;

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
    ConstIterator cbegin() const;
    ConstIterator cend() const;

    WordPair& operator[](size_t index);
    const WordPair& operator[](size_t index) const;

    Topic operator+(const Topic& other) const;
    Topic& operator+=(const Topic& other);

    friend std::ostream& operator<<(std::ostream& os, const Topic& topic);

    std::string serialize() const override;
    bool deserialize(const std::string& data) override;

protected:
    std::string serializeSpecific() const override;
    bool deserializeSpecific(const std::string& data) override;
};

template<typename... Args>
void Topic::emplaceWord(Args&&... args) {
    words.emplace_back(std::forward<Args>(args)...);
}

#endif