#include <stdio.h>

#define PI 3.141592653589793

double calcularValorAbsoluto(double numero) {
    if (numero < 0) {
        return -numero;
    }

    return numero;
}

double calcularPotencia(double base, int expoente) {
    if (expoente == 0) {
        return 1.0;
    }
    
    if (base == 0 && expoente < 0) {
        printf("\nERRO! Impossivel divisao por 0!\n");
        return 0.0; 
    }

    int exp_positivo;
    if (expoente < 0) {
        exp_positivo = -expoente;
    } else {
        exp_positivo = expoente;
    }
    
    double resultado = 1.0;
    
    for (int j = 0; j < exp_positivo; j++) {
        resultado = resultado * base;
    }
    
    if (expoente < 0) {
        return 1.0 / resultado;
    }
    
    return resultado;
}

long calcularFatorial(long numero) {
    if (numero == 0) {
        return 1;
    } else if (numero < 0) {
        printf("\nERRO! Não existe fatorial de um número negativo!\n");
        return -1;
    } else {
        return numero * calcularFatorial(numero - 1);
    }
}

double calcularSeno(double angulo) {
    while (angulo > PI) {
        angulo = angulo - 2.0 * PI;
    }

    while (angulo < -PI) {
        angulo = angulo + 2.0 * PI;
    }

    double soma = 0.0;
    double termo;
    int i = 1;
    int sinal = 1;

    while (1) {
        double numerador = calcularPotencia(angulo, i);
        long denominador = calcularFatorial((long)i);

        if (denominador <= 0) {
            break;
        }

        termo = numerador / (double)denominador;

        double valorAbsoluto = calcularValorAbsoluto(termo);

        soma = soma + (sinal * termo);

        if (valorAbsoluto < 1e-10) {
            break;
        }

        sinal = sinal * -1;
        i = i + 2;
    }

    return soma;
}

double calcularRaiz(double numero) {
    if (numero < 0) {
        printf("\nERRO! Não existe raiz quadrada de números negativos!");
        return -1.0;
    }
    if (numero == 0) {
        return 0.0;
    }

    double chute_atual = numero / 2.0;
    double chute_proximo;
    double diferenca;

    do {
        chute_proximo = (chute_atual + numero / chute_atual) / 2.0;
        diferenca = calcularValorAbsoluto(chute_atual - chute_proximo);

        chute_atual = chute_proximo;
    } while (diferenca >= 1e-10);

    return chute_atual;
}

double calcularCosseno(double rad) {
    double radNormalizado = rad;
    
    while (radNormalizado >= 2 * PI) {
        radNormalizado = radNormalizado - 2 * PI;
    }

    while (radNormalizado < 0) {
        radNormalizado = radNormalizado + 2 * PI;
    }

    double senoAoQuadrado = calcularPotencia(calcularSeno(radNormalizado), 2);
    double cossenoAoQuadrado = 1.0 - senoAoQuadrado;
    
    if (cossenoAoQuadrado < 0) {
        cossenoAoQuadrado = 0;
    }

    double cosseno = calcularRaiz(cossenoAoQuadrado);
    
    if (radNormalizado > PI / 2.0 && radNormalizado < 3.0 * PI / 2.0) {
        cosseno = cosseno * -1.0;
    }
    
    return cosseno; 
}

int main() {
    printf("┌─────┬─────────────────┬─────────────────┬─────────────────┬─────────────────┬─────────────────┐\n");
    printf("│ ang │  seno   cosseno │  seno   cosseno │  seno   cosseno │  seno   cosseno │  seno   cosseno │\n");
    printf("├─────┼─────────────────┼─────────────────┼─────────────────┼─────────────────┼─────────────────┤\n");

    for (int base = 0; base <= 89; base += 5) {
        
        printf("│ %3d │", base);
        
        for (int j = 0; j < 5; j++) {
            int anguloGraus = base + j;
            
            double radianos = anguloGraus * PI / 180.0;
            
            double seno = calcularSeno(radianos);
            double cosseno = calcularCosseno(radianos);
            
            printf(" %7.4lf %7.4lf │", seno, cosseno);
        }
        
        printf("\n");
    }
    
    printf("└─────┴─────────────────┴─────────────────┴─────────────────┴─────────────────┴─────────────────┘\n");

    return 0;
}