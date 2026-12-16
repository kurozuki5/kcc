#ifndef KCC_H
#define KCC_H

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//
// トークナイザ (tokenize.c)
//
typedef enum
{
  TK_RESERVED, // 記号
  TK_IDENT,    // 識別子
  TK_NUM,      // 整数トークン
  TK_RETURN,   // return
  TK_EOF,      // 入力の終わり
} TokenKind;

typedef struct Token Token;
struct Token
{
  TokenKind kind; // トークンの型
  Token *next;    // 次の入力トークン
  int val;        // kindがTK_NUMの場合、その数値
  char *str;      // トークン文字列
  int len;        // トークンの長さ
};

void error(char *fmt, ...);
void error_at(char *loc, char *fmt, ...);
bool consume(char *op);
Token *consume_ident(void);
void expect(char *op);
int expect_number(void);
bool at_eof(void);
void tokenize(void);
static bool keyword(char **p, char *word, int len, Token **tok);

extern char *user_input;
extern Token *token;

//
// パーサ (parse.c)
//
typedef enum
{
  ND_ADD,    // +
  ND_SUB,    // -
  ND_MUL,    // *
  ND_DIV,    // /
  ND_EQ,     // ==
  ND_NE,     // !=
  ND_LT,     // <
  ND_LTE,    // <=
  ND_ASSIGN, // =
  ND_LVAR,   // ローカル変数
  ND_RETURN, // return
  ND_IF,     // if
  ND_FOR,    // for
  ND_WHILE,  // while
  ND_BLOCK,  //{}
  ND_NUM,    // 整数
} NodeKind;

typedef struct Node Node;
struct Node
{
  NodeKind kind; // ノードの型
  Node *lhs;     // 左辺
  Node *rhs;     // 右辺
  Node *next;    //ブロック内の次の文 
  //"if","while","for"用
  Node *init;
  Node *inc;
  Node *cond;
  Node *then;
  Node *els;
  int val;    // kindがND_NUMの場合のみ使う
  int offset; // kindがND_LVARの場合のみ使う
};

typedef struct LVar LVar;
struct LVar
{
  LVar *next; // 次の変数かNULL
  char *name; // 変数の名前
  int len;    // 名前の長さ
  int offset; // RBPからのオフセット
};

void program(void);

extern Node *code[100];
extern LVar *locals;

//
// コードジェネレータ (codegen.c)
//
void gen(Node *node);

#endif