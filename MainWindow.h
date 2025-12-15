#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTreeWidget>
#include <QLineEdit>
#include <QListWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "Vocabulary.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
            void onAddWord();
    void onAddTopic();
    void onSearchWord();
    void onT9Search();
    void onSaveDictionary();
    void onLoadDictionary();
    void onShowStatistics();
    void onExportToCSV();
    void onAbout();

    void onTopicChanged(int index);
    void onDeleteWord();
    void onSearchTextChanged(const QString& text);
    void onSuggestionClicked(QListWidgetItem* item);

private:
    void setupUI();
    void setupMenu();
    void setupToolbar();
    void setupStatusBar();
    void updateStatus(const QString& message);

    void loadTopics();
    void loadWords(const QString& topic);
    void updateSuggestions(const QString& prefix);

    void showAddWordDialog();
    void showAddTopicDialog();
    void showSearchDialog();
    void showStatisticsDialog();

    Ui::MainWindow* ui;

    QTabWidget* tabWidget;

    QWidget* dictionaryTab;
    QTreeWidget* wordTree;
    QComboBox* topicCombo;
    QPushButton* addWordButton;
    QPushButton* addTopicButton;
    QPushButton* searchButton;
    QPushButton* deleteButton;
    QPushButton* statsButton;
    QPushButton* exportButton;
    QLabel* dictStatusLabel;

    QWidget* t9Tab;
    QLineEdit* searchEdit;
    QListWidget* suggestionsList;
    QLabel* t9StatusLabel;
};

#endif