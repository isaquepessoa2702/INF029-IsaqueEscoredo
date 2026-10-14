int q1(char data[]) {
    DataQuebrada dq = quebraData(data);
    if (dq.valido == 0) return 0;

    int d = dq.iDia;
    int m = dq.iMes;
    int a = dq.iAno;

    if (a < 1 || m < 1 || m > 12 || d < 1 || d > 31) return 0;

    int bissexto = (a % 4 == 0 && (a % 100 != 0 || a % 400 == 0));
    int diasNoMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (bissexto) diasNoMes[2] = 29;
    if (d > diasNoMes[m]) return 0;

    return 1;
}

DiasMesesAnos q2(char datainicial[], char datafinal[]) {
    DiasMesesAnos dma;
    if (q1(datainicial) == 0) { dma.retorno = 2; return dma; }
    if (q1(datafinal) == 0) { dma.retorno = 3; return dma; }

    DataQuebrada di = quebraData(datainicial);
    DataQuebrada df = quebraData(datafinal);

    long diasI = di.iAno * 365 + di.iMes * 30 + di.iDia;
    long diasF = df.iAno * 365 + df.iMes * 30 + df.iDia;

    if (diasI > diasF) {
        dma.retorno = 4;
        return dma;
    }

    dma.qtdAnos = df.iAno - di.iAno;
    dma.qtdMeses = df.iMes - di.iMes;
    dma.qtdDias = df.iDia - di.iDia;

    if (dma.qtdDias < 0) {
        dma.qtdMeses--;
        dma.qtdDias += 30;  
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
    int i = 0;
    char charBusca = c;
    
    if (!isCaseSensitive && c >= 'A' && c <= 'Z') charBusca += 32;
    if (!isCaseSensitive && c >= 'a' && c <= 'z') charBusca -= 32;

    while (texto[i] != '\0') {
        char atual = texto[i];
        if (isCaseSensitive) {
            if (atual == c) qtdOcorrencias++;
        } else {
            if (atual == c || atual == charBusca) qtdOcorrencias++;
        }
        i++;
    }
    return qtdOcorrencias;
}

int q4(char *strTexto, char *strBusca, int posicoes[30]) {
    int qtdOcorrencias = 0;
    int i = 0, j, k, posIdx = 0;

    while (strTexto[i] != '\0') {
        j = 0;
        k = i;
        while (strTexto[k] == strBusca[j] && strBusca[j] != '\0') {
            k++;
            j++;
        }
        if (strBusca[j] == '\0') {
            posicoes[posIdx++] = i + 1; 
            posicoes[posIdx++] = k;     
            qtdOcorrencias++;
        }
        i++;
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

    while (tempBusca > 0) {
        mult *= 10;
        tempBusca /= 10;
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
    return 1; 
}