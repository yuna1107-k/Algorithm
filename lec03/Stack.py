# 逆ポーランド記法の式をスタックで計算する
# 例: "1 2 + 3 4 - *" は (1 + 2) * (3 - 4) = -3
# 数ならスタックに積み、演算子ならスタックから2つ取り出して計算し、結果を積む
def StackCalc(tokens):
    stack = []  # list の append(積む)と pop(最後に積んだものを取り出す)でスタックになる

    for token in tokens:
        if token == "+" or token == "-" or token == "*":
            # 後から積んだ方が演算子の右側の数なので、b、a の順に取り出す
            b = stack.pop()
            a = stack.pop()

            # 計算した結果を積む
            if token == "+":
                stack.append(a + b)
            elif token == "-":
                stack.append(a - b)
            else:
                stack.append(a * b)
        else:
            # 数はそのまま積む
            stack.append(int(token))

    # 最後にスタックに1つだけ残った値が答え
    return stack.pop()

# 入力: 逆ポーランド記法の式(数と演算子 +, -, * を空白区切りで1行)
tokens = input().split()

print(StackCalc(tokens))
