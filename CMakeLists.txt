cmake_minimum_required(VERSION 3.16)
project(untitled12 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Widgets REQUIRED)

set(SOURCES
        main.cpp
        DictionaryElement.cpp
        WordPair.cpp
        Topic.cpp
        T9Search.cpp
        Vocabulary.cpp
        MainWindow.cpp
)

set(HEADERS
        DictionaryElement.h
        WordPair.h
        Topic.h
        T9Search.h
        SmartContainer.h
        Vocabulary.h
        MainWindow.h
)

set(FORMS
        MainWindow.ui
)

add_executable(vocabulary_main ${SOURCES} ${HEADERS} ${FORMS})

target_link_libraries(vocabulary_main
        PRIVATE Qt6::Core Qt6::Widgets
)

if(MSVC)
    target_compile_options(vocabulary_main PRIVATE /W4 /WX)
else()
    target_compile_options(vocabulary_main PRIVATE -Wall -Wextra -Werror -pedantic)
endif()

add_executable(vocabulary_tests ${SOURCES} ${HEADERS} ${FORMS})
target_compile_definitions(vocabulary_tests PRIVATE RUN_TESTS)
target_link_libraries(vocabulary_tests PRIVATE Qt6::Core Qt6::Widgets)

add_custom_target(run-tests
        COMMAND vocabulary_tests
        DEPENDS vocabulary_tests
        COMMENT "Запуск всех тестов"
)