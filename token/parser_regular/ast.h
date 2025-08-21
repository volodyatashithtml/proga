#pragma once

#include <stdlib.h>
#include <string.h>

#include "token.h"

typedef enum {
    NODE_CHAR,
    NODE_CLASS,
    NODE_GROUP,
    NODE_ANCHOR,
    NODE_REPEAT,
    NODE_ALTER,
    NODE_CONCAT
} NodeType;

typedef struct {
    char l, r;
} range;

typedef struct ASTNode {

    NodeType type;

    union {

        char c; // NODE_CHAR

        struct {
            int negation;
            size_t size;
            range *ranges;
        } charclass;

        struct ASTNode *group; // NODE_GROUP

        struct {
            int l, r;
            int inf;
            struct ASTNode *operand;
        } unary; // NODE_REPEAT

        struct {
            // TBD
        } anchor; // NODE_ANCHOR

        struct {
            struct ASTNode *left, *right;
        } binary; // NODE_CONCAT, NODE_ALTER
    };


} ASTNode;

ASTNode *create_node(NodeType type) {
    ASTNode *node = (ASTNode*) malloc(sizeof(ASTNode));
    node->type = type;
    return node;
}

ASTNode *create_node(int negation, size_t size, range *ranges) {
    ASTNode *node = create_node(NODE_CLASS);
    node->charclass.negation = negation;
    node->charclass.size = size;
    node->charclass.ranges = ranges;
    return node;
}

ASTNode *create_char(char c) {
    ASTNode *node = create_node(NODE_CHAR);
    node->c = c;
    return node;
}

ASTNode *create_group(ASTNode *group) {
    ASTNode *node = create_node(NODE_GROUP);
    node->group = group;              
    return node;  
}

ASTNode *create_binary(int alter, ASTNode *left, ASTNode *right) {
    ASTNode *node = create_node(alter ? NODE_ALTER : NODE_CONCAT);
    node->binary.left = left;
    node->binary.right = right;
    return node;
}

ASTNode *create_quantifier(int l, int r, int inf, ASTNode *operand) {
    ASTNode *node = create_node(NODE_REPEAT);
    node->unary.l = l;
    node->unary.r = r;
    node->unary.inf = inf;
    node->unary.operand = operand;
    return node;
}

ASTNode *create_unary(int negation, range *ranges) {
    ASTNode *node = create_node(NODE_CLASS);
    node->charclass.negation = negation;
    node->charclass.ranges = ranges;
    return node;
}