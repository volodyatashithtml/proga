#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "token.h"

typedef enum {
    NODE_BINARY,
    NODE_UNARY,
    NODE_NUMBER,
    NODE_VAR,
    NODE_FUNC,
    NODE_GROUP
} NodeType;

typedef enum {
    OP_SUM, OP_SUB, OP_MUL, OP_DIV, OP_POW,
    OP_POS, OP_NEG
} OpType;

typedef struct ASTNode {

    NodeType type;

    union {

        struct {
            OpType type;
            const char *op;
            struct ASTNode *left, *right;
        } binary; // NODE_BINARY

        struct {
            OpType type;
            const char *op;
            struct ASTNode *operand;
        } unary; // NODE_UNARY

        double number; // NODE_NUMBER

        const char *var; // NODE_VAR

        struct {
            const char *name;
            size_t count;
            struct ASTNode **args;
        } func; // NODE_FUNC

        struct ASTNode *group; // NODE_GROUP

    };


} ASTNode;

ASTNode *create_node(NodeType type) {
    ASTNode *node = (ASTNode*) malloc(sizeof(ASTNode));
    node->type = type;
    return node;
}

ASTNode *create_binary(TokenType type, const char *op, ASTNode *left, ASTNode *right) {
    ASTNode *node = create_node(NODE_BINARY);
    switch (type) {
        case TOKEN_PLUS:
            node->binary.type = OP_SUM; break;
        case TOKEN_MINUS:
            node->binary.type = OP_SUB; break;
        case TOKEN_STAR:
            node->binary.type = OP_MUL; break;
        case TOKEN_SLASH:
            node->binary.type = OP_DIV; break;
        case TOKEN_CARET:
            node->binary.type = OP_POW; break;
        default:
    }
    node->binary.op = op;
    node->binary.left = left;
    node->binary.right = right;
    return node;
}

ASTNode *create_unary(TokenType type, const char *op, ASTNode *operand) {
    ASTNode *node = create_node(NODE_UNARY);
    switch (type) {
        case TOKEN_PLUS:
            node->unary.type = OP_POS; break;
        case TOKEN_MINUS:
            node->unary.type = OP_NEG; break;
        default:
    }
    node->unary.op = op;
    node->unary.operand = operand;
    return node;
}

ASTNode *create_number(const char *number) {
    ASTNode *node = create_node(NODE_NUMBER);
    node->number = atof(number);                    //atof - str to num
    return node;
}

ASTNode *create_var(const char *var) {
    ASTNode *node = create_node(NODE_VAR);
    node->var = var;               
    return node;
}

ASTNode *create_group(ASTNode *group) {
    ASTNode *node = create_node(NODE_GROUP);
    node->group = group;              
    return node;  
}

ASTNode *create_func(const char *name, size_t count, ASTNode **args) {
    ASTNode *node = create_node(NODE_FUNC);
    node->func.name = name;
    node->func.count = count;
    node->func.args = args;
    return node;
}



ASTNode *copy_node(ASTNode *node) {
    if (!node) return NULL;

    ASTNode *new_node = create_node(node->type);
    switch (node->type) {
        case NODE_BINARY:
            new_node->binary = node->binary;
            new_node->binary.left = copy_node(node->binary.left);
            new_node->binary.right = copy_node(node->binary.right);
            break;
        case NODE_UNARY:
            new_node->unary = node->unary;
            new_node->unary.operand = copy_node(node->unary.operand);
            break;
        case NODE_NUMBER:
            new_node->number = node->number;
            break;
        case NODE_VAR:
            new_node->var = node->var;
            break;
        case NODE_FUNC:
            new_node->func.name = node->func.name;
            new_node->func.count = node->func.count;
            new_node->func.args = malloc(node->func.count * sizeof(ASTNode*));
            for (size_t i = 0; i < node->func.count; ++i) {
                new_node->func.args[i] = copy_node(node->func.args[i]);
            }
            break;
        case NODE_GROUP:
            new_node->group = copy_node(node->group);
            break;
    }
    return new_node;
}
