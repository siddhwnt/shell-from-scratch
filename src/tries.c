#include <stdbool.h> 
#include <stdlib.h>   
#include <string.h>
#include "tries.h"

typedef struct Node {
    struct Node* children[26];
    bool isEnd;
} Node;

static bool containKey(Node* node, char ch)
{
    return node->children[ch - 'a'] != NULL;
}

static Node* createNode(void)
{
    return (Node*)calloc(1, sizeof(Node));
}

static Node* getChar(char letter, Node* node)
{
    return node->children[letter - 'a'];
}

static void putChar(char letter, Node* root, Node* child)
{
    root->children[letter - 'a'] = child;

}

typedef struct Trie {
    Node* root;
} Trie;


Trie* trieCreate() {
    Trie* trie = (Trie*)malloc(sizeof(Trie));
    if (!trie) return NULL;
    trie->root = createNode();
    return trie;
}

void trieInsert(Trie* obj, char* word) {
    Node* node = obj->root;
    for (int i = 0; word[i] != '\0'; i++) {
        char letter = word[i];
        if (!containKey(node, letter)) {
            putChar(letter, node, createNode());
        }
        node = getChar(letter, node);
    }
    node->isEnd = true;
}

bool trieSearch(Trie* obj, char* word) {
    Node* node = obj->root;
    if (node == NULL) return false;

    for (int i = 0; word[i] != '\0'; i++) {
        if (!containKey(node, word[i]))
            return false;
        node = getChar(word[i], node);
    }
    return node->isEnd;
}

bool trieStartsWith(Trie* obj, char* prefix) {
    Node* node = obj->root;
    if (node == NULL) return false;

    for (int i = 0; prefix[i] != '\0'; i++) {
        if (!containKey(node, prefix[i]))
            return false;
        node = getChar(prefix[i], node);
    }
    return true;
}

static void nodeFree(Node* node)
{
    if (node == NULL) return;

    for (int i = 0; i < 26; i++)
        nodeFree(node->children[i]);

    free(node);
}

void trieFree(Trie* obj)
{
    if (obj == NULL) return;

    nodeFree(obj->root);
    free(obj);
}