# Seno e cosseno em C

Programa em C que calcula seno, cosseno e raiz quadrada sem usar a biblioteca `math.h`, só com somas, multiplicações e divisões, e imprime uma tabela de senos e cossenos de 0° a 89° desenhada com caracteres de caixa.

Primeiro trabalho que fiz na UFSM: Trabalho 1 da disciplina **ELC1065 – Laboratório de Programação I**, semestre 2026/1, ministrada pelo prof. Benhur Stein.

## Sobre o trabalho

A proposta, descrita no [enunciado do professor](https://github.com/BenhurUFSM/l126a/blob/main/Trabalhos/t1.md), era implementar um conjunto de funções matemáticas, cada uma usando as anteriores, e com elas montar uma tabela de senos e cossenos. A tabela valia pontos extras se fosse desenhada num quadro, e mais ainda se o quadro usasse os caracteres Unicode de desenho de linhas, que é o que este programa faz.

## Saída

```
┌─────┬─────────────────┬─────────────────┬─────────────────┬─────────────────┬─────────────────┐
│ ang │  seno   cosseno │  seno   cosseno │  seno   cosseno │  seno   cosseno │  seno   cosseno │
├─────┼─────────────────┼─────────────────┼─────────────────┼─────────────────┼─────────────────┤
│   0 │  0.0000  1.0000 │  0.0175  0.9998 │  0.0349  0.9994 │  0.0523  0.9986 │  0.0698  0.9976 │
│   5 │  0.0872  0.9962 │  0.1045  0.9945 │  0.1219  0.9925 │  0.1392  0.9903 │  0.1564  0.9877 │
│  10 │  0.1736  0.9848 │  0.1908  0.9816 │  0.2079  0.9781 │  0.2250  0.9744 │  0.2419  0.9703 │
...
│  85 │  0.9962  0.0872 │  0.9976  0.0698 │  0.9986  0.0523 │  0.9994  0.0349 │  0.9998  0.0175 │
└─────┴─────────────────┴─────────────────┴─────────────────┴─────────────────┴─────────────────┘
```

Cada linha começa num múltiplo de 5 graus e mostra esse ângulo e os quatro seguintes.

## Como os valores são calculados

| Função | Método |
| ------ | ------ |
| `calcularPotencia` | Multiplicações repetidas; expoente negativo vira o inverso da potência positiva |
| `calcularFatorial` | Recursão: $n! = n \cdot (n-1)!$ |
| `calcularSeno` | Série de Taylor, $\sin x = x - \frac{x^3}{3!} + \frac{x^5}{5!} - \frac{x^7}{7!} + \dots$, somando termos até um deles ficar menor que $10^{-10}$. Antes, o ângulo é trazido para o intervalo $[-\pi, \pi]$, onde a série converge rápido |
| `calcularRaiz` | Método de Heron: a partir de um chute $c$, o próximo chute é a média entre $c$ e $x/c$, até a diferença entre dois chutes ficar menor que $10^{-10}$ |
| `calcularCosseno` | Pela relação $\sin^2 x + \cos^2 x = 1$, com o sinal ajustado conforme o quadrante |

Comparando com as funções da `math.h`, a diferença fica abaixo de $10^{-11}$ em todos os ângulos da tabela.

## Como compilar e executar

Requisitos: compilador C (`cc`, `gcc` ou `clang`) e `make`. Para ver o quadro corretamente, o terminal precisa exibir UTF-8, o que é o padrão no macOS e no Linux.

```sh
make          # compila e gera o executável seno-cosseno
make run      # compila e executa
make debug    # compila com AddressSanitizer e UndefinedBehaviorSanitizer
make clean    # apaga o executável
```

## Estrutura do repositório

```
.
├── seno-cosseno.c      # funções matemáticas e impressão da tabela
└── Makefile
```

## Autor

Caetano Facco da Rosa
