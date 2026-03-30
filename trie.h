#pragma once
#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <map>

// Структура узла префиксного дерева
struct TrieNode {
    std::map<char, TrieNode*> children; // Ссылки на дочерние узлы (используем map для экономии памяти)
    bool isEndOfWord;                   // Флаг: является ли узел концом слова

    TrieNode() : isEndOfWord(false) {}
};

// Класс, реализующий функционал словаря
class Trie {
private:
    TrieNode* root;

    // Вспомогательная рекурсивная функция для сбора всех слов от текущего узла
    void collectWords(TrieNode* node, std::string currentPrefix, std::vector<std::string>& suggestions);

public:
    Trie();
    ~Trie();

    // Вставка слова в дерево
    void insert(const std::string& word);

    // Поиск всех слов, начинающихся с заданного префикса
    std::vector<std::string> getSuggestions(const std::string& prefix);

    // Очистка памяти (деструктор вызывает рекурсивное удаление)
    void destroyTree(TrieNode* node);
};

#endif // TRIE_H