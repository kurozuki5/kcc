#include "kcc.h"

// エラー報告
void error(char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  fprintf(stderr, "\n");
  exit(1);
}

void error_at(char *loc, char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);

  int pos = loc - user_input;
  fprintf(stderr, "%s\n", user_input);
  fprintf(stderr, "%*s", pos, "");
  fprintf(stderr, "^ ");
  vfprintf(stderr, fmt, ap);
  fprintf(stderr, "\n");
  exit(1);
}

// 文字列判定ヘルパー
static bool startswith(char *p, char *q)
{
  return memcmp(p, q, strlen(q)) == 0;
}

static bool is_ident1(char c)
{
  return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z') || c == '_';
}

static bool is_ident2(char c)
{
  return is_ident1(c) || ('0' <= c && c <= '9');
}

// トークン操作ヘルパー
static bool at_reserved(char *op)
{
  return token->kind == TK_RESERVED &&
         strlen(op) == token->len &&
         memcmp(token->str, op, token->len) == 0;
}

bool consume(char *op)
{
  if (!at_reserved(op))
    return false;
  token = token->next;
  return true;
}

Token *consume_ident(void)
{
  if (token->kind != TK_IDENT)
    return NULL;
  Token *tok = token;
  token = token->next;
  return tok;
}

void expect(char *op)
{
  if (!at_reserved(op))
    error_at(token->str, "'%s'ではありません", op);
  token = token->next;
}

int expect_number(void)
{
  if (token->kind != TK_NUM)
    error_at(token->str, "数ではありません");
  int val = token->val;
  token = token->next;
  return val;
}

bool at_eof(void)
{
  return token->kind == TK_EOF;
}

static Token *new_token(TokenKind kind, Token *cur, char *str, int len)
{
  Token *tok = calloc(1, sizeof(Token));
  tok->kind = kind;
  tok->str = str;
  tok->len = len;
  cur->next = tok;
  return tok;
}

// キーワード
static bool keyword(char **p, char *word, int len, Token **cur)
{
  if (startswith(*p, word) && !is_ident2((*p)[len]))
  {
    *cur = new_token(TK_RESERVED, *cur, *p, len);
    *p += len;
    return true;
  }
  return false;
}

// トークナイザ
void tokenize(void)
{
  char *p = user_input;
  Token head = {};
  Token *cur = &head;

  while (*p)
  {
    if (isspace(*p))
    {
      p++;
      continue;
    }

    // キーワード
     if (startswith(p, "return") && !is_ident2(p[6]))
    {
      cur = new_token(TK_RETURN, cur, p, 6);
      p += 6;
      continue;
    }
    if(keyword(&p,"if",2,&cur))continue;
    if(keyword(&p,"else",4,&cur))continue;
    if(keyword(&p,"while",5,&cur))continue;
    if(keyword(&p,"for",3,&cur))continue;

    // 識別子
    if (is_ident1(*p))
    {
      char *q = p++;
      while (is_ident2(*p))
        p++;
      cur = new_token(TK_IDENT, cur, q, p - q);
      continue;
    }

    // 2文字の記号
    if (startswith(p, "==") || startswith(p, "!=") ||
        startswith(p, "<=") || startswith(p, ">="))
    {
      cur = new_token(TK_RESERVED, cur, p, 2);
      p += 2;
      continue;
    }

    // 1文字の記号
    if (strchr("{}+-*/()<>=;", *p))
    {
      cur = new_token(TK_RESERVED, cur, p++, 1);
      continue;
    }

    // 数値
    if (isdigit(*p))
    {
      cur = new_token(TK_NUM, cur, p, 0);
      char *q = p;
      cur->val = strtol(p, &p, 10);
      cur->len = p - q;
      continue;
    }

    error_at(p, "トークナイズできません");
  }

  new_token(TK_EOF, cur, p, 0);
  token = head.next;
}