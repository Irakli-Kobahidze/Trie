#include "trie.h"
#include <iostream>

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    destroyTree(root);
}

void Trie::destroyTree(TrieNode* node) {
    if (!node) return;
    for (auto& pair : node->children) {
        destroyTree(pair.second);
    }
    delete node;
}

void Trie::insert(const std::string& word) {
    TrieNode* current = root;
    for (char c : word) {
        // Если такого ребенка нет, создаем его
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new TrieNode();
        }
        current = current->children[c];
    }
    current->isEndOfWord = true;
}

// Публичный метод для получения подсказок
std::vector<std::string> Trie::getSuggestions(const std::string& prefix) {
    std::vector<std::string> suggestions;
    TrieNode* current = root;

    // 1. Спускаемся по дереву согласно префиксу
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            // Префикс не найден, возвращаем пустой список
            return suggestions;
        }
        current = current->children[c];
    }

    // 2. Если префикс найден, собираем все слова от этой точки
    collectWords(current, prefix, suggestions);
    return suggestions;
}

// Рекурсивный обход в глубину (DFS) для сбора слов
void Trie::collectWords(TrieNode* node, std::string currentPrefix, std::vector<std::string>& suggestions) {
    if (node->isEndOfWord) {
        suggestions.push_back(currentPrefix);
    }

    for (auto& pair : node->children) {
        char c = pair.first;
        TrieNode* child = pair.second;
        collectWords(child, currentPrefix + c, suggestions);
    }
}