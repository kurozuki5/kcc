#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// トークンの種類
typedef enum
{
  TK_RESERVED, // 記号
  TK_NUM,      // 整数トークン
  TK_EOF       // 入力の終わりを示すトークン
} TOkenKind;

typedef struct Token Token;

// トークン型
struct Token
{
  TOkenKind kind; // トークンの型
  Token *next;    // 次の入力トークン
  int val;        // kinfdがTKNUMの場合、その数値
  char *str;      // トークン文字列
  int len;        // トークンの長さ
};

// 抽象構文木のノード種類
typedef enum
{
  ND_ADD, //+
  ND_SUB, //-
  ND_MUL, //*
  ND_DIV, // /
  ND_EQ,  //==(Equal)
  ND_NE,  //!=(Not Equal)
  ND_LT,  //<(Less Than)
  ND_LTE, //<=(Less Than or Equal)
  ND_NUM, // 正数
} NodeKind;

typedef struct Node Node;

// 抽象構文木のノードの型
struct Node
{
  NodeKind kind; // ノードの型
  Node *lhs;     // 左辺
  Node *rhs;     // 右辺
  int val;       // kindが整数の場合のみ使う
};

void error(char *fmt, ...);
void error_at(char *loc, char *fmt, ...);
bool consume(char *op);
void expect(char *op);
int expect_number();
bool at_eof();
Token *tokenize();
Node *expr();

// 入力プログラム
extern char *user_input;

// 現在着目しているトークン
extern Token *token;

void codegen(Node *node);