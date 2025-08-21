#pragma once

#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_SIZE 16

typedef int key_t;
typedef int value_t;

typedef struct Node {
    key_t key;
    value_t value;
    struct Node *next;
} Node;

typedef struct {
    Node *head, *tail;
    size_t size;
} List;

typedef struct {
    List *buckets;
    size_t bucketCount;
} HashTable;

Node *createNode(key_t, value_t);
void initList(List*);
List* createList();

Node *pushBack(List*, key_t, value_t);
Node *searchNode(List*, key_t);
Node *searchBeforeNode(List*, key_t);
int deleteNode(List*, key_t);
void deleteList(List*);

void printList(List*);

size_t hash(key_t, size_t);

void initTable(HashTable*);
int isValidTable(HashTable*);
HashTable *createTable();
int addValue(HashTable*, key_t, value_t);
Node* searchValue(HashTable*, key_t);
int deleteValue(HashTable*, key_t);
void deleteTable(HashTable*);

void printTable(HashTable*);

/////////////////////////////////////////////////

Node *createNode(key_t key, value_t value) {
    Node *tmp = (Node*) malloc(sizeof(Node));
    if (tmp == NULL) {
        perror("createNode: malloc:");
        return NULL;
    }

    tmp->key = key;
    tmp->value = value;
    tmp->next = NULL;
    return tmp;
}

void initList(List* l) {
    if (l) {
        l->head = l->tail = NULL;
        l->size = 0;
    }
}


List* createList() {
    List *l = (List*) malloc(sizeof(List));
    if (l == NULL) {
        perror("createList: malloc: ");
        return NULL;
    }
    initList(l);
    return l;
}

Node *pushBack(List* l, key_t key, value_t value) {
    if (l == NULL) {
        fprintf(stderr, "pushBack: Invalid arguments\n");
        return NULL;
    }

    Node *tmp = createNode(key, value);
    if (tmp == NULL) return NULL;
    ++l->size;

    if (l->head == NULL) {
        l->head = l->tail = tmp;
    } else {
        l->tail->next = tmp;
        l->tail = l->tail->next;
    }
    return tmp;
}

Node *searchNode(List* l, key_t key) {
    if (l == NULL) {
        fprintf(stderr, "searchNode: Invalid arguments\n");
        return NULL;
    }

    Node *cur = l->head;
    while (cur) {
        if (cur->key == key) break;

        cur = cur->next;
    }
    return cur;
}

Node *searchBeforeNode(List* l, key_t key) {
    if (l == NULL) {
        fprintf(stderr, "searchNode: Invalid arguments\n");
        return NULL;
    }

    Node *cur = l->head;

    if (!cur || !cur->next) return NULL;

    while (cur->next) {
        if (cur->next->key == key) {
            return cur;
        }

        cur = cur->next;
    }
    return NULL;
}

int deleteNode(List* l, key_t key) {
    if (l == NULL) {
        fprintf(stderr, "deleteNode: Invalid arguments\n");
        return -1;
    }

    if (l->size == 1 && l->head->key == key) {
        deleteList(l);
        return 0;
    }

    Node *tmp = searchBeforeNode(l, key);
    if (!tmp) {
        fprintf(stderr, "deleteNode: Not found\n");
        return -1;
    }

    Node *toDelete = tmp->next;
    tmp->next = tmp->next->next;
    free(toDelete);
    --l->size;
    return 0;
}

void deleteList(List* l) {
    if (l) {
        while (l->head) {
            Node *tmp = l->head;
            l->head = l->head->next;
            free(tmp);
        }
        initList(l);
    }
}

void printList(List* l) {
    if (l) {
        Node *cur = l->head;
        if (!cur) return;
        while (cur) {
            fprintf(stdout, "(%d : %d)", cur->key, cur->value);
            if (cur->next) {
                fputc(' ', stdout);
            }
            cur = cur->next;
        }
        fputc('\n', stdout);
    }
}

/////////////////////////////////////////////////

size_t hash(key_t key, size_t bucketCount) {
    return (key > 0 ? key : -key) % bucketCount;
}

void initTable(HashTable *t) {
    if (t) {
        t->buckets = NULL;
        t->bucketCount = 0;
    }
}

int isValidTable(HashTable *t) {
    return t && t->buckets && t->bucketCount > 0;
}



HashTable *createTable() {
    HashTable *t = (HashTable*) malloc(sizeof(HashTable));
    if (!t) {
        perror("createTable: malloc:");
        return NULL;
    }

    t->bucketCount = DEFAULT_SIZE;
    t->buckets = (List*) calloc(t->bucketCount, sizeof(List));
    if (!t->buckets) {
        perror("createTable: calloc:");
        free(t);
        return NULL;
    }

    return t;
}

int addValue(HashTable *t, key_t key, value_t value) {
    if (!isValidTable(t)) {
        fprintf(stderr, "addValue: Invalid arguments\n");
        return -1;
    }

    Node *tmp = searchValue(t, key);
    if (tmp) {
        tmp->value = value;
        return 1;
    } else {
        size_t index = hash(key, t->bucketCount);
        if (!pushBack(&t->buckets[index], key, value)) {
            return -1;
        }
        return 0;
    }
}

Node* searchValue(HashTable* t, key_t key) {
    if (!isValidTable(t)) {
        fprintf(stderr, "searchValue: Invalid arguments\n");
        return NULL;
    }
    size_t index = hash(key, t->bucketCount);
    return searchNode(&t->buckets[index], key);
}

int deleteValue(HashTable* t, key_t key) {
    if (!isValidTable(t)) {
        fprintf(stderr, "deleteValue: Invalid arguments\n");
        return -1;
    }

    size_t index = hash(key, t->bucketCount);
    return deleteNode(&t->buckets[index], key);
}

void deleteTable(HashTable* t) {
    if (t) {
        free(t->buckets);
        initTable(t);
    }
}

void printTable(HashTable* t) {
    if (t) {
        if (t->buckets) {
            for (size_t i = 0; i < t->bucketCount; ++i) {
                printList(&t->buckets[i]);
            }
            fputc('\n', stdout);
        }
    }
}
