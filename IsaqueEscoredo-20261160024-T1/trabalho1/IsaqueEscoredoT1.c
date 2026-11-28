// #################################################
//  Instituto Federal da Bahia
//  Salvador - BA
//  Curso de Análise e Desenvolvimento de Sistemas http://ads.ifba.edu.br
//  Disciplina: INF029 - Laboratório de Programação
//  Professor: Renato Novais - renato@ifba.edu.br
//
//  ----- Dados do Aluno -----
//  Nome: Isaque Escoredo
//  Matrícula: 20261160024
// #################################################

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trabalho1.h"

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

    
    while (data[i] != '/' && data[i] != '\0') {
        if (data[i] < '0' || data[i] > '9' || j >= 2) return dq;
        sDia[j++] = data[i++];
    }
    if ((j != 1 && j != 2) || data[i] != '/') return dq;
    sDia[j] = '\0';

   
    i++; 
    j = 0;
    while (data[i] != '/' && data[i] != '\0') {
        if (data[i] < '0' || data[i] > '9' || j >= 2) return dq;
        sMes[j++] = data[i++];
    }
    if ((j != 1 && j != 2) || data[i] != '/') return dq;
    sMes[j] = '\0';

   
    i++; 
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

  
    if (j == 2) {
        dq.iAno += 2000;
    }

    dq.valido = 1;
    return dq;
}

//Qt do Trabalho 1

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

    if (dma.qtdMes
}
