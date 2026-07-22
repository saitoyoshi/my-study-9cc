#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node Node;
// tokenize.c
typedef enum {
  TK_IDENT,
  TK_PUNCT,//keywords or puncuators
  TK_KEYWORD,
  TK_NUM,
  TK_EOF,
} TokenKind;
typedef struct Token Token;
struct Token {
  TokenKind kind;
  Token *next;
  int val;
  char *loc;
  int len;
};

void error(char *fmt, ...);
void error_at(char *loc, char *fmt, ...);
void error_tok(Token *tok,char *fmt, ...);
//現在のトークンがopにマッチするかcomsumeする
bool equal(Token *tok,char *op);
Token *skip(Token *tok, char *op);
Token *tokenize(char *p);

//parse.c

// local variables
typedef struct Obj Obj;
struct Obj {
  Obj *next;
  char *name;
  int offset;
};
typedef struct Function Function;
struct Function {
  Node *body;
  Obj *locals;
  int stack_size;
};
// ast node
typedef enum {
    ND_ADD,
    ND_SUB,
    ND_MUL,
    ND_DIV,
    ND_NEG, // unary -
    ND_EQ,
    ND_NE,
    ND_LT,
    ND_LE,
    ND_ASSIGN,
    ND_ADDR,
    ND_DEREF,
    ND_RETURN,
    ND_IF,
    ND_FOR,
    ND_BLOCK,
    ND_EXPR_STMT,
    ND_VAR,
    ND_NUM,
} NodeKind;
struct Node {
    NodeKind kind;
    Node *next;
    Token *tok;
    Node *lhs;
    Node *rhs;
    Node *cond;
    Node *then;
    Node *els;
    Node *init;
    Node *inc;
    Node *body;
    Obj *var; // used if kind == nd_var
    int val;
};
Function *parse(Token *tok);
// codege.nc
void codegen(Function *prog);
