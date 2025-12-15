#include "Vocabulary.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <set>

Vocabulary::Vocabulary() : dictionaryName("Словарь Филолога Филиппа") {
    // Загрузка демо данных при создании
    loadDemoData();
}

// Вспомогательный метод для загрузки демо данных
void Vocabulary::loadDemoData() {
    // Проверяем, не загружены ли уже данные
    if (topics.size() > 0) return;

    // Базовые темы
    addTopic("Еда");
    addTopic("Транспорт");
    addTopic("Технологии");

    // Слова для темы "Еда"
    addWord("Еда", WordPair("apple", "яблоко", "фрукт"));
    addWord("Еда", WordPair("banana", "банан", "тропический фрукт"));
    addWord("Еда", WordPair("bread", "хлеб", "выпечка"));
    addWord("Еда", WordPair("cheese", "сыр", "молочный продукт"));
    addWord("Еда", WordPair("water", "вода", "напиток"));

    // Слова для темы "Транспорт"
    addWord("Транспорт", WordPair("car", "автомобиль", "легковой транспорт"));
    addWord("Транспорт", WordPair("bus", "автобус", "общественный транспорт"));
    addWord("Транспорт", WordPair("bicycle", "велосипед", "двухколесный транспорт"));
    addWord("Транспорт", WordPair("train", "поезд", "железнодорожный транспорт"));
    addWord("Транспорт", WordPair("airplane", "самолет", "воздушный транспорт"));

    // Слова для темы "Технологии"
    addWord("Технологии", WordPair("computer", "компьютер", "электронное устройство"));
    addWord("Технологии", WordPair("smartphone", "смартфон", "мобильный телефон"));
    addWord("Технологии", WordPair("internet", "интернет", "глобальная сеть"));
    addWord("Технологии", WordPair("program", "программа", "набор инструкций"));
    addWord("Технологии", WordPair("algorithm", "алгоритм", "последовательность шагов"));
}

Vocabulary& Vocabulary::getInstance() {
    static Vocabulary instance;
    return instance;
}

// Вспомогательный метод без блокировки (для внутреннего использования)
std::optional<std::reference_wrapper<Topic>> Vocabulary::getTopicNoLock(const std::string& topicName) {
    return topics.findIf(
            [&](const Topic& t) { return t.getName() == topicName; });
}

std::string Vocabulary::getName() const {
    std::lock_guard<std::mutex> lock(accessMutex);
    return dictionaryName;
}

void Vocabulary::setName(const std::string& name) {
    std::lock_guard<std::mutex> lock(accessMutex);
    dictionaryName = name;
}

size_t Vocabulary::getTopicCount() const {
    std::lock_guard<std::mutex> lock(accessMutex);
    return topics.size();
}

size_t Vocabulary::getTotalWordCount() const {
    std::lock_guard<std::mutex> lock(accessMutex);
    size_t total = 0;
    for (const auto& topic : topics) {
        total += topic.wordCount();
    }
    return total;
}

bool Vocabulary::addTopic(const std::string& topicName) {
    std::lock_guard<std::mutex> lock(accessMutex);

    if (getTopicNoLock(topicName).has_value()) {
        return false;
    }

    topics.add(Topic(topicName));
    return true;
}

bool Vocabulary::removeTopic(const std::string& topicName) {
    std::lock_guard<std::mutex> lock(accessMutex);
    return topics.removeIf(
            [&](const Topic& t) { return t.getName() == topicName; });
}

std::optional<std::reference_wrapper<Topic>> Vocabulary::getTopic(
        const std::string& topicName) {

    std::lock_guard<std::mutex> lock(accessMutex);
    return getTopicNoLock(topicName);
}

std::optional<std::reference_wrapper<const Topic>> Vocabulary::getTopic(
        const std::string& topicName) const {

    std::lock_guard<std::mutex> lock(accessMutex);
    return topics.findIf(
            [&](const Topic& t) { return t.getName() == topicName; });
}

bool Vocabulary::addWord(const std::string& topicName, const WordPair& word) {
    std::lock_guard<std::mutex> lock(accessMutex);

    auto topicOpt = getTopicNoLock(topicName);
    if (!topicOpt) {
        // Если темы нет, создаем ее
        topics.add(Topic(topicName));
        topicOpt = getTopicNoLock(topicName);
    }

    if (topicOpt) {
        topicOpt->get().addWord(word);
        return true;
    }
    return false;
}

bool Vocabulary::addWord(const std::string& topicName, WordPair&& word) {
    std::lock_guard<std::mutex> lock(accessMutex);

    auto topicOpt = getTopicNoLock(topicName);
    if (!topicOpt) {
        // Если темы нет, создаем ее
        topics.add(Topic(topicName));
        topicOpt = getTopicNoLock(topicName);
    }

    if (topicOpt) {
        topicOpt->get().addWord(std::move(word));
        return true;
    }
    return false;
}

std::vector<std::string> Vocabulary::globalT9Search(
        const std::string& prefix,
        size_t maxResults) const {

    std::lock_guard<std::mutex> lock(accessMutex);
    std::set<std::string> uniqueResults;

    for (const auto& topic : topics) {
        auto results = topic.t9Search(prefix, maxResults);
        uniqueResults.insert(results.begin(), results.end());

        if (uniqueResults.size() >= maxResults) {
            break;
        }
    }

    std::vector<std::string> result(uniqueResults.begin(), uniqueResults.end());
    if (result.size() > maxResults) {
        result.resize(maxResults);
    }

    return result;
}

std::optional<WordPair> Vocabulary::findWordGlobally(
        const std::string& foreignWord) const {

    std::lock_guard<std::mutex> lock(accessMutex);

    for (const auto& topic : topics) {
        auto wordOpt = topic.findWord(foreignWord);
        if (wordOpt) {
            return wordOpt->get();
        }
    }

    return std::nullopt;
}

void Vocabulary::printStatistics(std::ostream& os) const {
    std::lock_guard<std::mutex> lock(accessMutex);

    os << "=== Статистика словаря ===\n";
    os << "Название: " << dictionaryName << "\n";
    os << "Темы: " << getTopicCount() << "\n";
    os << "Всего слов: " << getTotalWordCount() << "\n\n";

    os << "Детальная статистика по темам:\n";
    for (const auto& topic : topics) {
        os << "  " << topic.getName() << ": "
           << topic.wordCount() << " слов, "
           << topic.totalAccessCount() << " обращений\n";
    }
}

bool Vocabulary::saveToFile(const std::string& filename) const {
    std::lock_guard<std::mutex> lock(accessMutex);

    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    file << serialize() << "\n";
    return true;
}

bool Vocabulary::loadFromFile(const std::string& filename) {
    std::lock_guard<std::mutex> lock(accessMutex);

    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::string data;
    if (!std::getline(file, data)) {
        return false;
    }

    return deserialize(data);
}

bool Vocabulary::exportToCSV(const std::string& filename) const {
    std::lock_guard<std::mutex> lock(accessMutex);

    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    file << "Тема,Иностранное слово,Перевод,Описание,Количество обращений\n";

    for (const auto& topic : topics) {
        for (const auto& word : topic) {
            file << topic.getName() << ","
                 << word.getName() << ","
                 << word.getNativeWord() << ","
                 << word.getDescription() << ","
                 << word.getAccessCount() << "\n";
        }
    }

    return true;
}

SmartContainer<Topic>& Vocabulary::getTopics() {
    std::lock_guard<std::mutex> lock(accessMutex);
    return topics;
}

const SmartContainer<Topic>& Vocabulary::getTopics() const {
    std::lock_guard<std::mutex> lock(accessMutex);
    return topics;
}

std::ostream& operator<<(std::ostream& os, const Vocabulary& vocab) {
    std::lock_guard<std::mutex> lock(vocab.accessMutex);

    os << "=== " << vocab.dictionaryName << " ===\n\n";

    for (const auto& topic : vocab.topics) {
        os << topic << "\n";
    }

    return os;
}

std::string Vocabulary::serialize() const {
    std::ostringstream oss;
    oss << dictionaryName << "|" << topics.size() << "|";

    for (const auto& topic : topics) {
        oss << topic.serialize() << "||";
    }

    return oss.str();
}

bool Vocabulary::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string name;

    if (!std::getline(iss, name, '|')) {
        return false;
    }

    dictionaryName = name;

    std::string sizeStr;
    if (!std::getline(iss, sizeStr, '|')) {
        return false;
    }

    size_t topicCount;
    try {
        topicCount = std::stoul(sizeStr);
    } catch (...) {
        return false;
    }

    topics.clear();

    std::string topicData;
    for (size_t i = 0; i < topicCount; ++i) {
        if (!std::getline(iss, topicData, '|')) {
            return false;
        }

        std::getline(iss, topicData, '|');

        Topic topic;
        if (!topic.deserialize(topicData)) {
            return false;
        }

        topics.add(std::move(topic));
    }

    return true;
}