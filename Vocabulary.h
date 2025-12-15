#ifndef VOCABULARY_H
#define VOCABULARY_H

#include "Topic.h"
#include "SmartContainer.h"
#include <string>
#include <functional>
#include <optional>
#include <mutex>
#include <iostream>
#include <fstream>

class Vocabulary final {
private:
    SmartContainer<Topic> topics;
    std::string dictionaryName;
    mutable std::mutex accessMutex;

    Vocabulary();

    // Вспомогательные методы (приватные)
    void loadDemoData();
    std::optional<std::reference_wrapper<Topic>> getTopicNoLock(const std::string& topicName);

public:
    static Vocabulary& getInstance();

    Vocabulary(const Vocabulary&) = delete;
    Vocabulary& operator=(const Vocabulary&) = delete;
    Vocabulary(Vocabulary&&) = delete;
    Vocabulary& operator=(Vocabulary&&) = delete;

    ~Vocabulary() = default;

    std::string getName() const;
    void setName(const std::string& name);

    size_t getTopicCount() const;
    size_t getTotalWordCount() const;

    bool addTopic(const std::string& topicName);
    bool removeTopic(const std::string& topicName);

    std::optional<std::reference_wrapper<Topic>> getTopic(
            const std::string& topicName);
    std::optional<std::reference_wrapper<const Topic>> getTopic(
            const std::string& topicName) const;

    bool addWord(const std::string& topicName, const WordPair& word);
    bool addWord(const std::string& topicName, WordPair&& word);

    std::vector<std::string> globalT9Search(
            const std::string& prefix,
            size_t maxResults = 3) const;

    std::optional<WordPair> findWordGlobally(
            const std::string& foreignWord) const;

    void printStatistics(std::ostream& os = std::cout) const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    bool exportToCSV(const std::string& filename) const;

    SmartContainer<Topic>& getTopics();
    const SmartContainer<Topic>& getTopics() const;

    friend std::ostream& operator<<(std::ostream& os, const Vocabulary& vocab);

private:
    std::string serialize() const;
    bool deserialize(const std::string& data);
};

#endif