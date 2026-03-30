#include <iostream>
#include <string>
#include <vector>
#include "trie.h"

int main() {

    setlocale(LC_ALL, "ru");

    // Инициализация словаря
    Trie dictionary;

    // Добавляем начальный набор слов 
    std::vector<std::string> initialWords = {
        "apple", "application", "apply", "apricot",
        "banana", "bandana", "band", "bank",
        "cat", "car", "card", "care", "career",
        "dog", "door", "dolphin", "doctor"
    };

    std::cout << "Загрузка словаря..." << std::endl;
    for (const auto& word : initialWords) {
        dictionary.insert(word);
    }
    std::cout << "Словарь готов! Введите часть слова для автодополнения." << std::endl;
    std::cout << "Для выхода введите 'exit'." << std::endl;
    std::cout << "-----------------------------------" << std::endl;

    std::string input;

    // Бесконечный цикл работы программы
    while (true) {
        std::cout << "\nВведите префикс: ";
        std::cin >> input;

        if (input == "exit") {
            std::cout << "Программа завершена." << std::endl;
            break;
        }

        // Получаем подсказки
        std::vector<std::string> results = dictionary.getSuggestions(input);

        if (results.empty()) {
            std::cout << "Нет слов, начинающихся с \"" << input << "\"" << std::endl;
        }
        else {
            std::cout << "Найдено вариантов: " << results.size() << std::endl;
            std::cout << "Варианты: ";
            for (size_t i = 0; i < results.size(); ++i) {
                std::cout << results[i];
                if (i < results.size() - 1) std::cout << ", ";
            }
            std::cout << std::endl;
        }
    }

    return 0;
}