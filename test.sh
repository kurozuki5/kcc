#!/bin/bash
assert(){
    expected="$1"
    input="$2"

    ./kcc "$input" > tmp.s
    cc  -z noexecstack -o tmp tmp.s 
    ./tmp
    actual="$?"

    if [ "$actual" = "$expected" ]; then
        echo "$input => $actual"
    else
        echo "$input => $expected expected, but got $actual"
        exit 1
    fi
}

assert 0 '0;'
assert 42 '42;'
assert 21 '5+20-4;'
assert 41 ' 12 + 34 - 5; '
assert 47 '5+6*7;'
assert 15 '5*(9-6);'
assert 4 '(3+5)/2;'
assert 10 '-10+20;'
assert 10 '- -10;'
assert 10 '- - +10;'

assert 0 '0==1;'
assert 1 '42==42;'
assert 1 '0!=1;'
assert 0 '42!=42;'

assert 1 '0<1;'
assert 0 '1<1;'
assert 0 '2<1;'
assert 1 '0<=1;'
assert 1 '1<=1;'
assert 0 '2<=1;'
assert 1 '1>0;'
assert 0 '1>1;'
assert 0 '1>2;'
assert 1 '1>=0;'
assert 1 '1>=1;'
assert 0 '1>=2;'


assert 1 '1;'
assert 42 '42;'
assert 4 'a=b=2;a+b;'
assert 3 'foo=3; foo;'
assert 8 'foo=3; bar=5; foo+bar;'
assert 14 'a1=3; b2=5; a1+b2*2+1;'
assert 10 '_foo=4; bar_1=6; _foo+bar_1;'
assert 6 'foo=1; foo=foo+2; bar=foo*2; bar;'
assert 1 'foo=3; foobar=5; foo<foobar;'

assert 1 'return 1;'
assert 3 'return 1 + 2;'
assert 5 'foo = 2; bar = 3; return foo + bar;'
assert 3 'return 3; return 5;'
assert 8 'a = 3; b = 5; return a + b; a = 10; return a;'

assert 3 'if (1) return 3; return 5;'
assert 5 'if (0) return 3; return 5;'
assert 3 'if (1) return 3; else return 5;'
assert 5 'if (0) return 3; else return 5;'
assert 10 'i = 0; while (i < 10) i = i + 1; return i;'
assert 55 'j = 0; for (i = 0; i <= 10; i = i + 1) j = j + i; return j;'
assert 3 'for (;;) return 3; return 5;'

# ネストした if-else（else は内側の if (0) に結びつくはず）
assert 2 'if (1) if (0) return 1; else return 2; return 3;'
assert 3 'if (0) if (1) return 1; else return 2; return 3;'

# else if の連鎖（3段階分岐）
assert 1 'a = 1; if (a == 1) return 1; else if (a == 2) return 2; else return 3;'
assert 2 'a = 2; if (a == 1) return 1; else if (a == 2) return 2; else return 3;'
assert 3 'a = 9; if (a == 1) return 1; else if (a == 2) return 2; else return 3;'

# 条件式に複雑な計算や比較を入れる
assert 10 'a = 3; b = 4; if (a * 2 + 1 == b + 3) return 10; return 20;'

# init 省略
assert 10 'i = 0; for (; i < 10; i = i + 1) i = i; return i;'

# inc 省略（本体側でカウントアップ）
assert 10 'for (i = 0; i < 10;) i = i + 1; return i;'

# init と inc を両方省略（実質 while と同じ）
assert 5 'i = 0; for (; i < 5;) i = i + 1; return i;'

# cond 省略（無限ループを return で脱出）
assert 7 'for (i = 0;; i = i + 1) if (i == 7) return i;'

# すべて省略
assert 42 'i = 0; for (;;) if (i == 42) return i; else i = i + 1;'

# while の中に if-else（1〜10の偶数の合計: 2+4+6+8+10 = 30）
assert 30 'i = 0; sum = 0; while (i <= 10) if (i / 2 * 2 == i) sum = sum + (i = i + 1) - 1; else i = i + 1; return sum;'

# 二重 for ループ（掛け算の合計: 3 x 4 = 12回加算）
assert 12 'cnt = 0; for (i = 0; i < 3; i = i + 1) for (j = 0; j < 4; j = j + 1) cnt = cnt + 1; return cnt;'

# 二重ループから特定の条件で早期 return（スタックがズレていないか確認）
assert 12 'for (i = 1; i <= 5; i = i + 1) for (j = 1; j <= 5; j = j + 1) if (i * j == 12) return i * j; return 0;'

assert 15 'if1 = 5; else2 = 10; return if1 + else2;'
assert 20 'while_x = 12; for_y = 8; return while_x + for_y;'
assert 99 'return_val = 99; return return_val;'

# フィボナッチ数の10番目（0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55）
assert 55 'a = 0; b = 1; for (i = 0; i < 10; i = i + 1) b = (a = (t = a) + b) - b; return a;'

# 基本的なブロック文と空ブロック
assert 3 '{ 1; { 2; } return 3; }'

# if-else と組み合わせた複数文
assert 10 'a = 0; b = 0; if (1) { a = 3; b = 7; } else { a = 1; b = 2; } return a + b;'

# for ループの中で複数文（さっきのフィボナッチが普通に書ける！）
assert 55 'a = 0; b = 1; for (i = 0; i < 10; i = i + 1) { t = a; a = a + b; b = t; } return a;'
echo OK