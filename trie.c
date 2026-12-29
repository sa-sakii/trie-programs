#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26

struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool isEndOfWord;
};

struct TrieNode* createNode() {
    struct TrieNode *node = (struct TrieNode *)malloc(sizeof(struct TrieNode));
    node->isEndOfWord = false;
    
    for (int i=0; i < ALPHABET_SIZE; i++){
        node->children[i] = NULL;
    }
    return node;
}

void insert(struct TrieNode *root, const char *word){
    struct TrieNode* current = root;
    
    for (int i=0; word[i] != '\0'; i++){
        int index = word[i] - 'a';
        
        if (current->children[index] == NULL) {
            current->children[index] = createNode();
        }
        current = current->children[index];
    }
    current->isEndOfWord = true;
}

bool search(struct TrieNode *root, const char *word){
    struct TrieNode *current = root;
    
    for (int i=0; word[i] != '\0'; i++){
        int index = word[i] - 'a';
        
        if (current->children[index] == NULL){
            return false;
        }
        current = current->children[index];
    }
    
    return (current != NULL && current->isEndOfWord);
}

int main()
{
    struct TrieNode *root = createNode();
    
    insert(root, "cat");
    insert(root, "car");
    insert(root, "dog");
    
    printf("Search 'cat': %s\n", search(root, "cat") ? "Found" : "Not Found");
    printf("Search 'can': %s\n", search(root, "can") ? "Found" : "Not Found");
    printf("Search 'ca': %s\n", search(root, "ca") ? "Found" : "Not Found");
    printf("Search 'dog': %s\n", search(root, "dog") ? "Found" : "Not Found");

    return 0;
}