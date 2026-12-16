#include "kcc.h"

static int labelseq = 1; // ラベル名が重複しないための連番カウンタ

static void gen_lval(Node *node)
{
    if (node->kind != ND_LVAR)
    {
        error("代入の左辺値が変数ではありません");
    }
    printf("  mov rax, rbp\n");
    printf("  sub rax, %d\n", node->offset);
    printf("  push rax\n");
}

void gen(Node *node)
{
    switch (node->kind)
    {
    case ND_NUM:
        printf("  push %d\n", node->val);
        return;
    case ND_LVAR:
        gen_lval(node);
        printf("  pop rax\n");
        printf("  mov rax, [rax]\n");
        printf("  push rax\n");
        return;
    case ND_ASSIGN:
        gen_lval(node->lhs);
        gen(node->rhs);
        printf("  pop rdi\n");
        printf("  pop rax\n");
        printf("  mov [rax], rdi\n");
        printf("  push rdi\n");
        return;
    case ND_RETURN:
        gen(node->lhs);
        printf("  pop rax\n");
        printf("  mov rsp, rbp\n");
        printf("  pop rbp\n");
        printf("  ret\n");
        return;
    case ND_IF:
    {
        int seq = labelseq++;
        gen(node->cond);
        printf("  pop rax\n");
        printf("  cmp rax, 0\n");
        if (node->els)
        {
            printf("  je  .Lelse%d\n", seq);
            gen(node->then);
            printf("  pop rax\n"); // thenの文が積んだ値を掃除
            printf("  jmp .Lend%d\n", seq);
            printf(".Lelse%d:\n", seq);
            gen(node->els);
            printf("  pop rax\n"); // elsの文が積んだ値を掃除
        }
        else
        {
            printf("  je  .Lend%d\n", seq);
            gen(node->then);
            printf("  pop rax\n"); // thenの文が積んだ値を掃除
        }
        printf(".Lend%d:\n", seq);
        printf("  push 0\n"); // mainループの pop rax と帳尻を合わせるダミー値
        return;
    }
    case ND_WHILE:
    {
        int seq = labelseq++;
        printf(".Lbegin%d:\n", seq);
        gen(node->cond);
        printf("  pop rax\n");
        printf("  cmp rax, 0\n");
        printf("  je  .Lend%d\n", seq);
        gen(node->then);
        printf("  pop rax\n"); // thenの文が積んだ値を掃除
        printf("  jmp .Lbegin%d\n", seq);
        printf(".Lend%d:\n", seq);
        printf("  push 0\n"); // mainループの pop rax と帳尻を合わせるダミー値
        return;
    }
    case ND_FOR:
    {
        int seq = labelseq++;
        if (node->init)
        {
            gen(node->init);
            printf("  pop rax\n"); // initの式が積んだ値を掃除
        }
        printf(".Lbegin%d:\n", seq);
        if (node->cond)
        {
            gen(node->cond);
            printf("  pop rax\n");
            printf("  cmp rax, 0\n");
            printf("  je  .Lend%d\n", seq);
        }
        gen(node->then);
        printf("  pop rax\n"); // thenの文が積んだ値を掃除
        if (node->inc)
        {
            gen(node->inc);
            printf("  pop rax\n"); // incの式が積んだ値を掃除
        }
        printf("  jmp .Lbegin%d\n", seq);
        printf(".Lend%d:\n", seq);
        printf("  push 0\n"); // mainループの pop rax と帳尻を合わせるダミー値
        return;
    }
    case ND_BLOCK:
    {
        for(Node *n=node->lhs;n;n=n->next)
        {
            gen(n);
            printf("pop rax\n");
        }
        printf("push 0\n");
        return;
    }
    default:
        break;
    }

    gen(node->lhs);
    gen(node->rhs);

    printf("  pop rdi\n");
    printf("  pop rax\n");

    switch (node->kind)
    {
    case ND_ADD:
        printf("  add rax, rdi\n");
        break;
    case ND_SUB:
        printf("  sub rax, rdi\n");
        break;
    case ND_MUL:
        printf("  imul rax, rdi\n");
        break;
    case ND_DIV:
        printf("  cqo\n");
        printf("  idiv rdi\n");
        break;
    case ND_EQ:
        printf("  cmp rax, rdi\n");
        printf("  sete al\n");
        printf("  movzb rax, al\n");
        break;
    case ND_NE:
        printf("  cmp rax, rdi\n");
        printf("  setne al\n");
        printf("  movzb rax, al\n");
        break;
    case ND_LT:
        printf("  cmp rax, rdi\n");
        printf("  setl al\n");
        printf("  movzb rax, al\n");
        break;
    case ND_LTE:
        printf("  cmp rax, rdi\n");
        printf("  setle al\n");
        printf("  movzb rax, al\n");
        break;
    default:
        break;
    }

    printf("  push rax\n");
}