#include "MainWindow.h"
#include "./ui_MainWindow.h"
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QMessageBox>
#include <QFileDialog>
#include <QStatusBar>
#include <QInputDialog>
#include <QHeaderView>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
        : QMainWindow(parent)
        , ui(new Ui::MainWindow) {

    ui->setupUi(this);
    setWindowTitle("Словарь Филолога Филиппа");
    setMinimumSize(800, 600);

    setupUI();
    setupMenu();
    setupToolbar();
    setupStatusBar();

    updateStatus("Готово");
    loadTopics();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupUI() {
    tabWidget = new QTabWidget(this);

    dictionaryTab = new QWidget();
    QVBoxLayout* dictLayout = new QVBoxLayout(dictionaryTab);

    QHBoxLayout* topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Тема:", this));

    topicCombo = new QComboBox(this);
    topLayout->addWidget(topicCombo, 1);

    addWordButton = new QPushButton("Добавить слово", this);
    topLayout->addWidget(addWordButton);

    addTopicButton = new QPushButton("Добавить тему", this);
    topLayout->addWidget(addTopicButton);

    searchButton = new QPushButton("Поиск", this);
    topLayout->addWidget(searchButton);

    dictLayout->addLayout(topLayout);

    wordTree = new QTreeWidget(this);
    wordTree->setHeaderLabels({"Иностранное слово", "Перевод", "Описание", "Обращений"});
    wordTree->setAlternatingRowColors(true);
    wordTree->setSelectionMode(QAbstractItemView::SingleSelection);
    wordTree->header()->setSectionResizeMode(QHeaderView::Stretch);
    dictLayout->addWidget(wordTree, 1);

    QHBoxLayout* bottomLayout = new QHBoxLayout();
    deleteButton = new QPushButton("Удалить", this);
    bottomLayout->addWidget(deleteButton);

    statsButton = new QPushButton("Статистика", this);
    bottomLayout->addWidget(statsButton);

    exportButton = new QPushButton("Экспорт CSV", this);
    bottomLayout->addWidget(exportButton);

    bottomLayout->addStretch(1);

    dictStatusLabel = new QLabel("Готово", this);
    bottomLayout->addWidget(dictStatusLabel);

    dictLayout->addLayout(bottomLayout);

    connect(topicCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onTopicChanged);
    connect(addWordButton, &QPushButton::clicked,
            this, &MainWindow::onAddWord);
    connect(addTopicButton, &QPushButton::clicked,
            this, &MainWindow::onAddTopic);
    connect(searchButton, &QPushButton::clicked,
            this, &MainWindow::onSearchWord);
    connect(deleteButton, &QPushButton::clicked,
            this, &MainWindow::onDeleteWord);
    connect(exportButton, &QPushButton::clicked,
            this, &MainWindow::onExportToCSV);

    t9Tab = new QWidget();
    QVBoxLayout* t9Layout = new QVBoxLayout(t9Tab);

    QLabel* titleLabel = new QLabel("T9 Поиск", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    t9Layout->addWidget(titleLabel);

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Начните вводить слово...");
    searchEdit->setClearButtonEnabled(true);
    t9Layout->addWidget(searchEdit);

    suggestionsList = new QListWidget(this);
    suggestionsList->setMaximumHeight(150);
    suggestionsList->setAlternatingRowColors(true);
    t9Layout->addWidget(suggestionsList);

    t9StatusLabel = new QLabel("Введите начало слова для T9 поиска", this);
    t9Layout->addWidget(t9StatusLabel);

    connect(searchEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchTextChanged);
    connect(suggestionsList, &QListWidget::itemClicked,
            this, &MainWindow::onSuggestionClicked);

    tabWidget->addTab(dictionaryTab, "Словарь");
    tabWidget->addTab(t9Tab, "T9 Поиск");

    setCentralWidget(tabWidget);
}

void MainWindow::setupMenu() {
    QMenu* fileMenu = menuBar()->addMenu("&Файл");

    QAction* loadAction = fileMenu->addAction("&Загрузить словарь");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadDictionary);

    QAction* saveAction = fileMenu->addAction("&Сохранить словарь");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveDictionary);

    QAction* exportAction = fileMenu->addAction("Экспорт в &CSV");
    exportAction->setShortcut(Qt::CTRL | Qt::Key_E);
    connect(exportAction, &QAction::triggered, this, &MainWindow::onExportToCSV);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("&Выход");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    QMenu* editMenu = menuBar()->addMenu("&Правка");

    QAction* addWordAction = editMenu->addAction("&Добавить слово");
    addWordAction->setShortcut(Qt::CTRL | Qt::Key_N);
    connect(addWordAction, &QAction::triggered, this, &MainWindow::onAddWord);

    QAction* addTopicAction = editMenu->addAction("Добавить &тему");
    addTopicAction->setShortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_N);
    connect(addTopicAction, &QAction::triggered, this, &MainWindow::onAddTopic);

    QAction* searchAction = editMenu->addAction("&Поиск слова");
    searchAction->setShortcut(QKeySequence::Find);
    connect(searchAction, &QAction::triggered, this, &MainWindow::onSearchWord);

    QAction* t9SearchAction = editMenu->addAction("&T9 Поиск");
    t9SearchAction->setShortcut(Qt::CTRL | Qt::Key_T);
    connect(t9SearchAction, &QAction::triggered, this, &MainWindow::onT9Search);

    QMenu* viewMenu = menuBar()->addMenu("&Вид");

    QAction* statsAction = viewMenu->addAction("&Статистика");
    statsAction->setShortcut(Qt::CTRL | Qt::Key_S);
    connect(statsAction, &QAction::triggered, this, &MainWindow::onShowStatistics);

    QMenu* helpMenu = menuBar()->addMenu("&Справка");

    QAction* aboutAction = helpMenu->addAction("&О программе");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
}

void MainWindow::setupToolbar() {
    QToolBar* toolbar = addToolBar("Основные");
    toolbar->setMovable(false);

    QAction* addWordAction = toolbar->addAction("Добавить слово");
    addWordAction->setIcon(QIcon::fromTheme("document-new"));
    connect(addWordAction, &QAction::triggered, this, &MainWindow::onAddWord);

    QAction* addTopicAction = toolbar->addAction("Добавить тему");
    addTopicAction->setIcon(QIcon::fromTheme("folder-new"));
    connect(addTopicAction, &QAction::triggered, this, &MainWindow::onAddTopic);

    toolbar->addSeparator();

    QAction* searchAction = toolbar->addAction("Поиск");
    searchAction->setIcon(QIcon::fromTheme("edit-find"));
    connect(searchAction, &QAction::triggered, this, &MainWindow::onSearchWord);

    QAction* t9Action = toolbar->addAction("T9");
    t9Action->setIcon(QIcon::fromTheme("edit-find-replace"));
    connect(t9Action, &QAction::triggered, this, &MainWindow::onT9Search);

    toolbar->addSeparator();

    QAction* saveAction = toolbar->addAction("Сохранить");
    saveAction->setIcon(QIcon::fromTheme("document-save"));
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveDictionary);

    QAction* loadAction = toolbar->addAction("Загрузить");
    loadAction->setIcon(QIcon::fromTheme("document-open"));
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadDictionary);
}

void MainWindow::setupStatusBar() {
    statusBar()->showMessage("Готово");
}

void MainWindow::updateStatus(const QString& message) {
    statusBar()->showMessage(message, 3000);
}

void MainWindow::loadTopics() {
    topicCombo->clear();

    auto& vocab = Vocabulary::getInstance();
    auto& topics = vocab.getTopics();

    topicCombo->addItem("Все темы");
    for (const auto& topic : topics) {
        topicCombo->addItem(QString::fromStdString(topic.getName()));
    }
}

void MainWindow::loadWords(const QString& topic) {
    wordTree->clear();

    auto& vocab = Vocabulary::getInstance();

    if (topic == "Все темы") {
        auto& topics = vocab.getTopics();
        for (const auto& t : topics) {
            for (const auto& word : t) {
                QTreeWidgetItem* item = new QTreeWidgetItem(wordTree);
                item->setText(0, QString::fromStdString(word.getName()));
                item->setText(1, QString::fromStdString(word.getNativeWord()));
                item->setText(2, QString::fromStdString(word.getDescription()));
                item->setText(3, QString::number(word.getAccessCount()));
            }
        }
    } else {
        auto topicOpt = vocab.getTopic(topic.toStdString());
        if (topicOpt) {
            for (const auto& word : topicOpt->get()) {
                QTreeWidgetItem* item = new QTreeWidgetItem(wordTree);
                item->setText(0, QString::fromStdString(word.getName()));
                item->setText(1, QString::fromStdString(word.getNativeWord()));
                item->setText(2, QString::fromStdString(word.getDescription()));
                item->setText(3, QString::number(word.getAccessCount()));
            }
        }
    }

    dictStatusLabel->setText(QString("Слов: %1").arg(wordTree->topLevelItemCount()));
}

void MainWindow::updateSuggestions(const QString& prefix) {
    suggestionsList->clear();

    if (prefix.isEmpty()) {
        t9StatusLabel->setText("Введите начало слова для T9 поиска");
        return;
    }

    auto& vocab = Vocabulary::getInstance();
    auto suggestions = vocab.globalT9Search(prefix.toStdString());

    if (!suggestions.empty()) {
        for (const auto& suggestion : suggestions) {
            suggestionsList->addItem(QString::fromStdString(suggestion));
        }
        t9StatusLabel->setText(QString("Найдено %1 совпадение(й)").arg(suggestions.size()));
    } else {
        t9StatusLabel->setText("Совпадений не найдено");
    }
}

void MainWindow::onTopicChanged(int index) {
    if (index >= 0) {
        loadWords(topicCombo->itemText(index));
    }
}

void MainWindow::onDeleteWord() {
    QTreeWidgetItem* selected = wordTree->currentItem();
    if (!selected) {
        QMessageBox::warning(this, "Предупреждение", "Выберите слово для удаления.");
        return;
    }

    QString wordName = selected->text(0);
    QString topicName = topicCombo->currentText();

    if (QMessageBox::question(this, "Подтверждение",
                              QString("Удалить слово '%1'?").arg(wordName)) == QMessageBox::Yes) {

        auto& vocab = Vocabulary::getInstance();

        if (topicName == "Все темы") {
            for (auto& topic : vocab.getTopics()) {
                if (topic.removeWord(wordName.toStdString())) {
                    break;
                }
            }
        } else {
            auto topicOpt = vocab.getTopic(topicName.toStdString());
            if (topicOpt) {
                topicOpt->get().removeWord(wordName.toStdString());
            }
        }

        loadTopics();
        loadWords(topicName);
        updateStatus("Слово удалено: " + wordName);
    }
}

void MainWindow::onSearchTextChanged(const QString& text) {
    updateSuggestions(text);
}

void MainWindow::onSuggestionClicked(QListWidgetItem* item) {
    QString word = item->text();
    searchEdit->setText(word);

    auto& vocab = Vocabulary::getInstance();
    auto wordOpt = vocab.findWordGlobally(word.toStdString());

    if (wordOpt) {
        QMessageBox::information(this, "Информация о слове",
                                 QString("Слово: %1\n"
                                         "Перевод: %2\n"
                                         "Описание: %3\n"
                                         "Обращений: %4")
                                         .arg(QString::fromStdString(wordOpt->getName()))
                                         .arg(QString::fromStdString(wordOpt->getNativeWord()))
                                         .arg(QString::fromStdString(wordOpt->getDescription()))
                                         .arg(wordOpt->getAccessCount()));
    }
}

void MainWindow::showAddWordDialog() {
    bool ok;
    QString foreign = QInputDialog::getText(this, "Добавить слово",
                                            "Иностранное слово:", QLineEdit::Normal, "", &ok);
    if (!ok || foreign.isEmpty()) return;

    QString native = QInputDialog::getText(this, "Добавить слово",
                                           "Перевод:", QLineEdit::Normal, "", &ok);
    if (!ok || native.isEmpty()) return;

    QString topic = QInputDialog::getText(this, "Добавить слово",
                                          "Тематика:", QLineEdit::Normal, "", &ok);
    if (!ok || topic.isEmpty()) return;

    QString desc = QInputDialog::getText(this, "Добавить слово",
                                         "Описание (необязательно):", QLineEdit::Normal, "", &ok);

    auto& vocab = Vocabulary::getInstance();
    WordPair word(foreign.toStdString(), native.toStdString(), desc.toStdString());

    if (vocab.addWord(topic.toStdString(), std::move(word))) {
        loadTopics();
        loadWords(topic);
        updateStatus("Добавлено слово: " + foreign);
        QMessageBox::information(this, "Успех", "Слово успешно добавлено.");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось добавить слово. Возможно, тема не существует.");
    }
}

void MainWindow::showAddTopicDialog() {
    bool ok;
    QString topic = QInputDialog::getText(this, "Добавить тему",
                                          "Название темы:", QLineEdit::Normal, "", &ok);

    if (ok && !topic.isEmpty()) {
        auto& vocab = Vocabulary::getInstance();
        if (vocab.addTopic(topic.toStdString())) {
            loadTopics();
            updateStatus("Добавлена тема: " + topic);
            QMessageBox::information(this, "Успех", "Тема успешно добавлена.");
        } else {
            QMessageBox::critical(this, "Ошибка", "Тема уже существует.");
        }
    }
}

void MainWindow::showSearchDialog() {
    bool ok;
    QString word = QInputDialog::getText(this, "Поиск слова",
                                         "Введите слово для поиска:", QLineEdit::Normal, "", &ok);

    if (ok && !word.isEmpty()) {
        auto& vocab = Vocabulary::getInstance();
        auto wordOpt = vocab.findWordGlobally(word.toStdString());

        if (wordOpt) {
            QMessageBox::information(this, "Результат поиска",
                                     QString("Найдено:\n\n"
                                             "Иностранное: %1\n"
                                             "Перевод: %2\n"
                                             "Описание: %3\n"
                                             "Обращений: %4")
                                             .arg(QString::fromStdString(wordOpt->getName()))
                                             .arg(QString::fromStdString(wordOpt->getNativeWord()))
                                             .arg(QString::fromStdString(wordOpt->getDescription()))
                                             .arg(wordOpt->getAccessCount()));

            updateStatus("Найдено: " + word);
        } else {
            QMessageBox::information(this, "Результат поиска", "Слово не найдено.");
            updateStatus("Слово не найдено: " + word);
        }
    }
}

void MainWindow::showStatisticsDialog() {
    auto& vocab = Vocabulary::getInstance();

    std::stringstream ss;
    vocab.printStatistics(ss);

    QMessageBox::information(this, "Статистика",
                             QString::fromStdString(ss.str()));

    updateStatus("Показана статистика");
}

void MainWindow::onAddWord() {
    showAddWordDialog();
}

void MainWindow::onAddTopic() {
    showAddTopicDialog();
}

void MainWindow::onSearchWord() {
    showSearchDialog();
}

void MainWindow::onT9Search() {
    tabWidget->setCurrentIndex(1);
    searchEdit->setFocus();
    searchEdit->selectAll();
    updateStatus("T9 поиск");
}

void MainWindow::onSaveDictionary() {
    QString filename = QFileDialog::getSaveFileName(
            this,
            "Сохранить словарь",
            "",
            "Словарь (*.voc);;Все файлы (*.*)"
    );

    if (!filename.isEmpty()) {
        auto& vocab = Vocabulary::getInstance();
        if (vocab.saveToFile(filename.toStdString())) {
            updateStatus("Словарь сохранен: " + filename);
            QMessageBox::information(this, "Успех", "Словарь успешно сохранен.");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось сохранить словарь.");
        }
    }
}

void MainWindow::onLoadDictionary() {
    QString filename = QFileDialog::getOpenFileName(
            this,
            "Загрузить словарь",
            "",
            "Словарь (*.voc);;Все файлы (*.*)"
    );

    if (!filename.isEmpty()) {
        auto& vocab = Vocabulary::getInstance();
        if (vocab.loadFromFile(filename.toStdString())) {
            loadTopics();
            loadWords("Все темы");
            searchEdit->clear();
            suggestionsList->clear();
            t9StatusLabel->setText("Введите начало слова для T9 поиска");
            updateStatus("Словарь загружен: " + filename);
            QMessageBox::information(this, "Успех", "Словарь успешно загружен.");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось загрузить словарь.");
        }
    }
}

void MainWindow::onShowStatistics() {
    showStatisticsDialog();
}

void MainWindow::onExportToCSV() {
    QString filename = QFileDialog::getSaveFileName(
            this,
            "Экспорт в CSV",
            "",
            "CSV файлы (*.csv);;Все файлы (*.*)"
    );

    if (!filename.isEmpty()) {
        auto& vocab = Vocabulary::getInstance();
        if (vocab.exportToCSV(filename.toStdString())) {
            updateStatus("Экспортировано в CSV: " + filename);
            QMessageBox::information(this, "Успех", "Экспорт в CSV выполнен успешно.");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось выполнить экспорт в CSV.");
        }
    }
}

void MainWindow::onAbout() {
    QMessageBox::about(this,
                       "О программе",
                       "<h3>Словарь Филолога Филиппа</h3>"
                       "<p>Версия 1.0.0</p>"
                       "<p>Программа для хранения словарных пар с T9-поиском.</p>"
                       "<p>Разработано в рамках итогового проекта по ООП.</p>"
                       "<p>© 2025</p>"
    );
}