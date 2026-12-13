#include "kcc.h"

// 入力プログラム
char *user_input;

// 現在着目しているトークン
Token *token;

int main(int argc, char **argv)
{
  if (argc != 2)
  {
    error("引数の個数が正しくありません");
    return 1;
  }

  // 入力をuser_inputに保存
  // トークナイズする
  user_input = argv[1];
  token = tokenize();
  Node *node = expr();
  
  codegen(node);

  return 0;
}