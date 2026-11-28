// #################################################
//  Instituto Federal da Bahia
//  Salvador - BA
//  Curso de Análise e Desenvolvimento de Sistemas http://ads.ifba.edu.br
//  Disciplina: INF029 - Laboratório de Programação
//  Professor: Renato Novais - renato@ifba.edu.br
//
//  ----- Orientações gerais -----
//  Descrição: esse arquivo deve conter as questões do trabalho do aluno.
//  O aluno deve preencher seus dados abaixo, e implementar as questões do trabalho
//
//  ----- Dados do Aluno -----
//  Nome: Isaque Santos Escorêdo Fernades Pessoa
//  email: 20261160024@ifba.edu.br
//  Matrícula: 20261160024
//  Semestre: 2°
//
//  Copyright © 2016 Renato Novais. All rights reserved.
// Última atualização: 07/05/2021 - 19/08/2016 - 17/10/2025
// #################################################

#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "trabalho1.h"

DataQuebrada quebraData(char data[]);

// =================================================
// Funções auxiliares
// =================================================

int somar(int x, int y) {
    return x + y;
}

int fatorial(int x) {
    int fat = 1;
    for (int i = 2; i <= x; i++) {
        fat *= i;
    }
    return fat;
}

int ehBissexto(int ano) {
    return (ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0));
}

int diasNoMes(int mes, int ano) {
    int dias[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && ehBissexto(ano)) {
        return 29;
    }
    return dias[mes];
}

DataQuebrada quebraData(char data[]) {
    DataQuebrada dq;
    char sDia[3], sMes[3], sAno[5];
    int i = 0, j = 0;

    dq.valido = 0;

    // Extrai o dia
    while (data[i] != '/' && data[i] != '\0') {
        if (data[i] < '0' || data[i] > '9' || j >= 2) return dq;
        sDia[j++] = data[i++];
    }
    if ((j != 1 && j != 2) || data[i] != '/') return dq;
    sDia[j] = '\0';

    // Extrai o mês
    i++; // pula a primeira '/'
    j = 0;
    while (data[i] != '/' && data[i] != '\0') {
        if (data[i] < '0' || data[i] > '9' || j >= 2) return dq;
        sMes[j++] = data[i++];
    }
    if ((j != 1 && j != 2) || data[i] != '/') return dq;
    sMes[j] = '\0';

    // Extrai o ano
    i++; // pula a segunda '/'
    j = 0;
    while (data[i] != '\0') {
        if (data[i] < '0' || data[i] > '9' || j >= 4) return dq;
        sAno[j++] = data[i++];
    }
    if (j != 2 && j != 4) return dq;
    sAno[j] = '\0';

    dq.iDia = atoi(sDia);
    dq.iMes = atoi(sMes);
    dq.iAno = atoi(sAno);

    // Converte anos com 2 dígitos (ex: 15 -> 2015)
    if (j == 2) {
        dq.iAno += 2000;
    }

    dq.valido = 1;
    return dq;
}

// =================================================
// Questões do Trabalho 1
// =================================================

int q1(char data[]) {
    DataQuebrada dq = quebraData(data);
    if (dq.valido == 0) return 0;

    int d = dq.iDia;
    int m = dq.iMes;
    int a = dq.iAno;

    if (a < 1 || m < 1 || m > 12 || d < 1 || d > diasNoMes(m, a)) {
        return 0;
    }

    return 1;
}

DiasMesesAnos q2(char datainicial[], char datafinal[]) {
    DiasMesesAnos dma = {0, 0, 0, 0};

    if (q1(datainicial) == 0) {
        dma.retorno = 2;
        return dma;
    }
    if (q1(datafinal) == 0) {
        dma.retorno = 3;
        return dma;
    }

    DataQuebrada di = quebraData(datainicial);
    DataQuebrada df = quebraData(datafinal);

    // Verifica se a data inicial é maior que a final
    if (di.iAno > df.iAno ||
       (di.iAno == df.iAno && di.iMes > df.iMes) ||
       (di.iAno == df.iAno && di.iMes == df.iMes && di.iDia > df.iDia)) {
        dma.retorno = 4;
        return dma;
    }

    dma.qtdAnos = df.iAno - di.iAno;
    dma.qtdMeses = df.iMes - di.iMes;
    dma.qtdDias = df.iDia - di.iDia;

    if (dma.qtdDias < 0) {
        dma.qtdMeses--;
        int mesAnterior = df.iMes - 1;
        int anoAnterior = df.iAno;
        if (mesAnterior == 0) {
            mesAnterior = 12;
            anoAnterior--;
        }
        dma.qtdDias += diasNoMes(mesAnterior, anoAnterior);
    }

    if (dma.qtdMeses < 0) {
        dma.qtdAnos--;
        dma.qtdMeses += 12;
    }

    dma.retorno = 1;
    return dma;
}

int q3(char *texto, char c, int isCaseSensitive) {
    int qtdOcorrencias = 0;
    char charBusca = c;

    if (!isCaseSensitive) {
        if (c >= 'A' && c <= 'Z') charBusca += 32;
        else if (c >= 'a' && c <= 'z') charBusca -= 32;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        if (isCaseSensitive) {
            if (texto[i] == c) qtdOcorrencias++;
        } else {
            if (texto[i] == c || texto[i] == charBusca) qtdOcorrencias++;
        }
    }

    return qtdOcorrencias;
}

int q4(char *strTexto, char *strBusca, int posicoes[30]) {
    int intTexto[250];
    int intBusca[50];
    int tamTexto = 0, tamBusca = 0;

    // Remove o byte -61 do UTF-8 para alinhar os índices de caracteres acentuados
    for (int i = 0; strTexto[i] != '\0'; i++) {
        if (strTexto[i] != -61) {
            intTexto[tamTexto++] = strTexto[i];
        }
    }
    for (int i = 0; strBusca[i] != '\0'; i++) {
        if (strBusca[i] != -61) {
            intBusca[tamBusca++] = strBusca[i];
        }
    }

    int qtdOcorrencias = 0;
    int posIdx = 0;
    int i = 0;

    while (i <= tamTexto - tamBusca) {
        int j = 0;
        while (j < tamBusca && intTexto[i + j] == intBusca[j]) {
            j++;
        }
        if (j == tamBusca) {
            posicoes[posIdx++] = i + 1;        // posição inicial (base 1)
            posicoes[posIdx++] = i + tamBusca; // posição final (base 1)
            qtdOcorrencias++;
            i += tamBusca; // avança para evitar sobreposição
        } else {
            i++;
        }
    }

    return qtdOcorrencias;
}

int q5(int num) {
    int invertido = 0;
    while (num > 0) {
        invertido = invertido * 10 + (num % 10);
        num /= 10;
    }
    return invertido;
}

int q6(int numerobase, int numerobusca) {
    int qtdOcorrencias = 0;
    int tempBusca = numerobusca;
    int mult = 1;

    if (numerobusca == 0) {
        mult = 10;
        if (numerobase == 0) return 1;
    } else {
        while (tempBusca > 0) {
            mult *= 10;
            tempBusca /= 10;
        }
    }

    while (numerobase > 0) {
        if (numerobase % mult == numerobusca) {
            qtdOcorrencias++;
            numerobase /= mult;
        } else {
            numerobase /= 10;
        }
    }

    return qtdOcorrencias;
}

int q7(char matriz[8][10], char palavra[5]) {
    int tam = strlen(palavra);
    int dirL[] = {-1, -1, -1,  0, 0,  1, 1, 1};
    int dirC[] = {-1,  0,  1, -1, 1, -1, 0, 1};

    for (int l = 0; l < 8; l++) {
        for (int c = 0; c < 10; c++) {
            if (matriz[l][c] == palavra[0]) {
                for (int d = 0; d < 8; d++) {
                    int k = 1;
                    int nl = l + dirL[d];
                    int nc = c + dirC[d];

                    while (k < tam && nl >= 0 && nl < 8 && nc >= 0 && nc < 10 && matriz[nl][nc] == palavra[k]) {
                        nl += dirL[d];
                        nc += dirC[d];
                        k++;
                    }

                    if (k == tam) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
