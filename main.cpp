#include <cassert>
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "DictionaryElement.h"
#include "WordPair.h"
#include "Topic.h"
#include "SmartContainer.h"
#include "Vocabulary.h"
#include "T9Search.h"

#ifdef RUN_TESTS

void testDictionaryElement() {
    std::cout << "Тестирование DictionaryElement...\n";

    DictionaryElement elem1;
    assert(elem1.getName() == "");

    DictionaryElement elem2("test");
    assert(elem2.getName() == "test");

    DictionaryElement elem3 = elem2;
    assert(elem3.getName() == "test");

    DictionaryElement elem4(std::move(DictionaryElement("moved")));
    assert(elem4.getName() == "moved");

    elem1 = elem2;
    assert(elem1.getName() == "test");

    elem1 = std::move(elem4);
    assert(elem1.getName() == "moved");

    assert(elem1 == DictionaryElement("moved"));
    assert(elem1 != elem2);
    assert(elem2 < elem1);

    elem1.setName("new_name");
    assert(elem1.getName() == "new_name");

    std::string str = static_cast<std::string>(elem1);
    assert(str == "new_name");

    std::cout << "  ✓ DictionaryElement тесты пройдены\n";
}

void testWordPair() {
    std::cout << "Тестирование WordPair...\n";

    WordPair wp1;
    assert(wp1.getName() == "");
    assert(wp1.getNativeWord() == "");
    assert(wp1.getAccessCount() == 0);

    WordPair wp2("apple", "яблоко", "фрукт");
    assert(wp2.getName() == "apple");
    assert(wp2.getNativeWord() == "яблоко");
    assert(wp2.getDescription() == "фрукт");

    WordPair wp3 = wp2;
    assert(wp3 == wp2);
    assert(wp3.getAccessCount() == 0);

    WordPair wp4(std::move(WordPair("banana", "банан")));
    assert(wp4.getName() == "banana");

    wp1 = wp2;
    assert(wp1 == wp2);

    wp1 = std::move(wp4);
    assert(wp1.getName() == "banana");

    wp1.setNativeWord("новый перевод");
    assert(wp1.getNativeWord() == "новый перевод");

    wp1.setDescription("новое описание");
    assert(wp1.getDescription() == "новое описание");

    wp1.incrementAccess();
    assert(wp1.getAccessCount() == 1);

    WordPair wp5("word1", "перевод1", "описание1");
    WordPair wp6("word2", "перевод2", "описание2");
    WordPair result = wp5 + wp6;
    assert(result.getDescription() == "описание1; описание2");

    wp5 += wp6;
    assert(wp5.getDescription() == "описание1; описание2");

    std::stringstream ss;
    ss << wp2;
    std::string output = ss.str();
    assert(output.find("apple") != std::string::npos);
    assert(output.find("яблоко") != std::string::npos);

    wp2.incrementAccess();
    assert(wp2.getAccessCount() == 1);

    std::string serialized = wp2.serialize();
    WordPair wp7;
    assert(wp7.deserialize(serialized));
    assert(wp7.getName() == "apple");
    assert(wp7.getNativeWord() == "яблоко");
    assert(wp7.getDescription() == "фрукт");
    assert(wp7.getAccessCount() == 1);

    std::cout << "  ✓ WordPair тесты пройдены\n";
}

void testTopic() {
    std::cout << "Тестирование Topic...\n";

    Topic topic1;
    assert(topic1.getName() == "");
    assert(topic1.wordCount() == 0);

    Topic topic2("Еда");
    assert(topic2.getName() == "Еда");
    assert(topic2.wordCount() == 0);

    Topic topic3("Фрукты", {WordPair("apple", "яблоко"), WordPair("banana", "банан")});
    assert(topic3.getName() == "Фрукты");
    assert(topic3.wordCount() == 2);

    Topic topic4 = topic3;
    assert(topic4 == topic3);
    assert(topic4.wordCount() == 2);

    topic2.addWord(WordPair("apple", "яблоко"));
    assert(topic2.wordCount() == 1);

    topic2.addWord(WordPair("banana", "банан"));
    assert(topic2.wordCount() == 2);

    topic2.emplaceWord("orange", "апельсин", "цитрус");
    assert(topic2.wordCount() == 3);

    assert(topic2.removeWord("apple"));
    assert(topic2.wordCount() == 2);
    assert(!topic2.removeWord("apple"));

    auto wordOpt = topic2.findWord("banana");
    assert(wordOpt.has_value());
    assert(wordOpt->get().getName() == "banana");

    auto constWordOpt = static_cast<const Topic&>(topic2).findWord("banana");
    assert(constWordOpt.has_value());

    auto suggestions = topic2.t9Search("b");
    assert(suggestions.size() == 1);
    assert(suggestions[0] == "banana");

    auto suggestions2 = topic2.t9Search("o");
    assert(suggestions2.size() == 1);
    assert(suggestions2[0] == "orange");

    auto suggestions3 = topic2.t9Search("x");
    assert(suggestions3.empty());

    size_t count = 0;
    for (const auto& word : topic2) {
        ++count;
    }
    assert(count == 2);

    assert(topic2[0].getName() == "banana" || topic2[0].getName() == "orange");

    Topic topic5 = topic2 + topic3;
    assert(topic5.wordCount() == topic2.wordCount() + topic3.wordCount());

    topic2 += topic3;
    assert(topic2.wordCount() == 4);

    std::stringstream ss;
    ss << topic3;
    std::string output = ss.str();
    assert(output.find("Фрукты") != std::string::npos);
    assert(output.find("apple") != std::string::npos);

    std::string serialized = topic3.serialize();
    Topic topic6;
    assert(topic6.deserialize(serialized));
    assert(topic6.getName() == "Фрукты");
    assert(topic6.wordCount() == 2);

    std::cout << "  ✓ Topic тесты пройдены\n";
}

void testSmartContainer() {
    std::cout << "Тестирование SmartContainer...\n";

    SmartContainer<int> container1;
    assert(container1.size() == 0);
    assert(container1.empty());

    SmartContainer<int> container2(5);
    assert(container2.size() == 5);

    SmartContainer<int> container3{1, 2, 3, 4, 5};
    assert(container3.size() == 5);
    assert(!container3.empty());

    container1.add(10);
    assert(container1.size() == 1);
    assert(container1[0] == 10);

    container1.add(20);
    assert(container1.size() == 2);
    assert(container1[1] == 20);

    container1.emplace(30);
    assert(container1.size() == 3);
    assert(container1[2] == 30);

    assert(container1.remove(20));
    assert(container1.size() == 2);
    assert(!container1.remove(40));

    assert(container1.removeIf([](int x) { return x > 25; }));
    assert(container1.size() == 1);

    auto result = container1.findIf([](int x) { return x == 10; });
    assert(result.has_value());
    assert(result.value() == 10);

    auto filtered = container3.filter([](int x) { return x % 2 == 0; });
    assert(filtered.size() == 2);

    auto transformed = container3.transform([](int x) { return x * 2; });
    assert(transformed.size() == 5);
    assert(transformed[0] == 2);

    container1.clear();
    assert(container1.empty());

    SmartContainer<int> container4{1, 2, 3};
    SmartContainer<int> container5{2, 3, 4};
    SmartContainer<int> intersection = container4 && container5;
    assert(intersection.size() == 2);

    SmartContainer<int> container6{1, 2, 3};
    SmartContainer<int> container7{3, 2, 1};
    assert(container6 == container7);

    SmartContainer<int> container8{1, 2};
    assert(container6 != container8);

    std::cout << "  ✓ SmartContainer тесты пройдены\n";
}

void testVocabulary() {
    std::cout << "Тестирование Vocabulary...\n";

    auto& vocab1 = Vocabulary::getInstance();
    auto& vocab2 = Vocabulary::getInstance();
    assert(&vocab1 == &vocab2);

    assert(vocab1.getName() == "Словарь Филолога Филиппа");

    vocab1.setName("Мой словарь");
    assert(vocab1.getName() == "Мой словарь");

    assert(vocab1.getTopicCount() == 0);
    assert(vocab1.getTotalWordCount() == 0);

    assert(vocab1.addTopic("Еда"));
    assert(vocab1.getTopicCount() == 1);
    assert(!vocab1.addTopic("Еда"));

    assert(vocab1.addWord("Еда", WordPair("apple", "яблоко")));
    assert(vocab1.getTotalWordCount() == 1);
    assert(!vocab1.addWord("Несуществующая", WordPair("test", "тест")));

    auto topicOpt = vocab1.getTopic("Еда");
    assert(topicOpt.has_value());
    assert(topicOpt->get().wordCount() == 1);

    auto constTopicOpt = static_cast<const Vocabulary&>(vocab1).getTopic("Еда");
    assert(constTopicOpt.has_value());

    auto wordOpt = vocab1.findWordGlobally("apple");
    assert(wordOpt.has_value());
    assert(wordOpt->getNativeWord() == "яблоко");

    auto notFoundOpt = vocab1.findWordGlobally("xyz");
    assert(!notFoundOpt.has_value());

    vocab1.addTopic("Транспорт");
    vocab1.addWord("Транспорт", WordPair("car", "машина"));
    vocab1.addWord("Транспорт", WordPair("bus", "автобус"));

    auto suggestions = vocab1.globalT9Search("c");
    assert(!suggestions.empty());

    assert(vocab1.removeTopic("Еда"));
    assert(vocab1.getTopicCount() == 1);

    vocab1.getTopics().clear();
    assert(vocab1.getTopicCount() == 0);

    std::cout << "  ✓ Vocabulary тесты пройдены\n";
}

void testT9Search() {
    std::cout << "Тестирование T9Search...\n";

    std::vector<std::string> dictionary = {
        "apple", "application", "apply", "banana", "band", "bandwidth"
    };

    auto results = T9Search::findMatches(dictionary, "app");
    assert(results.size() == 3);
    assert(std::find(results.begin(), results.end(), "apple") != results.end());

    results = T9Search::findMatches(dictionary, "ban");
    assert(results.size() == 3);

    results = T9Search::findMatches(dictionary, "band");
    assert(results.size() == 2);

    results = T9Search::findMatches(dictionary, "xyz");
    assert(results.empty());

    results = T9Search::findMatches(dictionary, "a", 2);
    assert(results.size() <= 2);

    auto customResults = T9Search::findMatchesWithCustomPredicate(
        dictionary,
        [](const std::string& word) { return word.length() > 5; },
        2
    );
    assert(customResults.size() <= 2);

    assert(T9Search::startsWithIgnoreCase("Apple", "app"));
    assert(T9Search::startsWithIgnoreCase("APPLE", "app"));
    assert(!T9Search::startsWithIgnoreCase("apple", "xyz"));
    assert(!T9Search::startsWithIgnoreCase("app", "apple"));

    std::cout << "  ✓ T9Search тесты пройдены\n";
}

void testFileOperations() {
    std::cout << "Тестирование файловых операций...\n";

    auto& vocab = Vocabulary::getInstance();
    vocab.getTopics().clear();

    vocab.addTopic("Тест");
    vocab.addWord("Тест", WordPair("test1", "тест1", "описание1"));
    vocab.addWord("Тест", WordPair("test2", "тест2", "описание2"));

    const std::string testFile = "test_dictionary.voc";
    assert(vocab.saveToFile(testFile));

    Vocabulary& newVocab = Vocabulary::getInstance();
    newVocab.getTopics().clear();
    assert(newVocab.loadFromFile(testFile));
    assert(newVocab.getTopicCount() == 1);
    assert(newVocab.getTotalWordCount() == 2);

    std::remove(testFile.c_str());

    std::cout << "  ✓ Файловые операции тесты пройдены\n";
}

void testOperators() {
    std::cout << "Тестирование операторов...\n";

    WordPair wp1("test1", "тест1");
    WordPair wp2("test2", "тест2");
    WordPair wp3("test1", "тест1");

    assert(wp1 == wp3);
    assert(wp1 != wp2);
    assert(wp1 < wp2);

    Topic t1("Topic1");
    Topic t2("Topic2");
    Topic t3("Topic1");

    assert(t1 == t3);
    assert(t1 != t2);
    assert(t1 < t2);

    SmartContainer<int> sc1{1, 2, 3};
    SmartContainer<int> sc2{3, 2, 1};
    SmartContainer<int> sc3{1, 2};

    assert(sc1 == sc2);
    assert(sc1 != sc3);

    SmartContainer<int> sc4{1, 2, 3, 4};
    SmartContainer<int> sc5{3, 4, 5};
    SmartContainer<int> intersection = sc4 && sc5;
    assert(intersection.size() == 2);

    std::cout << "  ✓ Операторы тесты пройдены\n";
}

void runAllTests() {
    std::cout << "========================================\n";
    std::cout << "ЗАПУСК ВСЕХ ТЕСТОВ\n";
    std::cout << "========================================\n\n";

    testDictionaryElement();
    std::cout << "\n";

    testWordPair();
    std::cout << "\n";

    testTopic();
    std::cout << "\n";

    testSmartContainer();
    std::cout << "\n";

    testVocabulary();
    std::cout << "\n";

    testT9Search();
    std::cout << "\n";

    testFileOperations();
    std::cout << "\n";

    testOperators();

    std::cout << "\n========================================\n";
    std::cout << "ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!\n";
    std::cout << "========================================\n";
}

#endif

#ifndef RUN_TESTS

#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    MainWindow mainWindow;
    mainWindow.show();
    return app.exec();
}

#else

int main() {
    runAllTests();
    return 0;
}

#endif