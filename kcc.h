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
  TK_IDENT,    // 識別子
  TK_NUM,      // 整数トークン
  TK_EOF,      // 入力の終わりを示すトークン
  TK_RETURN,   // リターントークン
} TokenKind;

typedef struct Token Token;

// トークン型
struct Token
{
  TokenKind kind; // トークンの型
  Token *next;    // 次の入力トークン
  int val;        // kindがTK_NUMの場合、その数値
  char *str;      // トークン文字列
  int len;        // トークンの長さ
};

// 抽象構文木のノード種類
typedef enum
{
  ND_ADD,    //+
  ND_SUB,    //-
  ND_MUL,    //*
  ND_DIV,    // /
  ND_EQ,     //==(Equal)
  ND_NE,     //!=(Not Equal)
  ND_LT,     //<(Less Than)
  ND_LTE,    //<=(Less Than or Equal)
  ND_ASSIGN, //=
  ND_LVAR,   // ローカル変数
  ND_NUM,    // 正数
  ND_RETURN, // リターン
} NodeKind;

typedef struct Node Node;

// 抽象構文木のノードの型
struct Node
{
  NodeKind kind; // ノードの型
  Node *lhs;     // 左辺
  Node *rhs;     // 右辺
  int val;       // kindがND_NUMの場合のみ使う
  int offset;    // kindがND_LVARの場合のみ使う
};

typedef struct LVar LVar;
struct LVar
{
  LVar *next;
  char *name;
  int len;
  int offset;
};

extern LVar *locals;

void error(char *fmt, ...);
void error_at(char *loc, char *fmt, ...);
bool consume(char *op);
void expect(char *op);
int expect_number();
bool at_eof();
void tokenize();
void program();
void gen(Node *node);
extern Node *code[100];

// 入力プログラム
extern char *user_input;

// 現在着目しているトークン
extern Token *token;

void codegen(Node *node);