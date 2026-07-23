#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct NoABP {
    char palavra[50];
    int ocorrencias;
    struct NoABP *esq;
    struct NoABP *dir;
} NoABP;

typedef struct NoIndice {
    char letra;
    NoABP *raizDaABP;
    struct NoIndice *prox;
} NoIndice;

NoABP *criarNoABP(char *palavra) {
    NoABP *novoNo = (NoABP *) malloc(sizeof(NoABP));
    strcpy(novoNo->palavra, palavra);
    novoNo->ocorrencias = 1;
    novoNo->esq = NULL;
    novoNo->dir = NULL;
    return novoNo;
}

NoABP *inserirNaABP(NoABP *raiz, char *palavra) {
    if (raiz == NULL) return criarNoABP(palavra);

    int resultado = strcmp(palavra, raiz->palavra);

    if (resultado == 0) {
        raiz->ocorrencias++;
    } else if (resultado < 0) {
        raiz->esq = inserirNaABP(raiz->esq, palavra);
    } else {
        raiz->dir = inserirNaABP(raiz->dir, palavra);
    }
    return raiz;
}

NoABP *encontrarMenorNoDaDireita(NoABP *raiz) {
    while (raiz->esq != NULL) raiz = raiz->esq;
    return raiz;
}

NoABP *removerDaABP(NoABP *raiz, char *palavra) {
    if (raiz == NULL) return NULL;

    int resultado = strcmp(palavra, raiz->palavra);

    if (resultado < 0) {
        raiz->esq = removerDaABP(raiz->esq, palavra);
    } else if (resultado > 0) {
        raiz->dir = removerDaABP(raiz->dir, palavra);
    } else {
        if (raiz->esq == NULL) {
            NoABP *substituto = raiz->dir;
            free(raiz);
            return substituto;
        } else if (raiz->dir == NULL) {
            NoABP *substituto = raiz->esq;
            free(raiz);
            return substituto;
        }

        NoABP *sucessor = encontrarMenorNoDaDireita(raiz->dir);
        strcpy(raiz->palavra, sucessor->palavra);
        raiz->ocorrencias = sucessor->ocorrencias;
        raiz->dir = removerDaABP(raiz->dir, sucessor->palavra);
    }
    return raiz;
}

NoABP *consultarNaABP(NoABP *raiz, char *palavra) {
    if (raiz == NULL) return NULL;

    int resultado = strcmp(palavra, raiz->palavra);

    if (resultado == 0) return raiz;
    if (resultado < 0) return consultarNaABP(raiz->esq, palavra);
    return consultarNaABP(raiz->dir, palavra);
}

void exibirEmOrdem(NoABP *raiz) {
    if (raiz != NULL) {
        exibirEmOrdem(raiz->esq);
        printf("    %-20s (ocorrencias: %d)\n", raiz->palavra, raiz->ocorrencias);
        exibirEmOrdem(raiz->dir);
    }
}

void exibirPreFixado(NoABP *raiz) {
    if (raiz != NULL) {
        printf("    %-20s (ocorrencias: %d)\n", raiz->palavra, raiz->ocorrencias);
        exibirPreFixado(raiz->esq);
        exibirPreFixado(raiz->dir);
    }
}

int contarNosABP(NoABP *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNosABP(raiz->esq) + contarNosABP(raiz->dir);
}

int somarOcorrenciasABP(NoABP *raiz) {
    if (raiz == NULL) return 0;
    return raiz->ocorrencias + somarOcorrenciasABP(raiz->esq) + somarOcorrenciasABP(raiz->dir);
}

void buscarMaiorOcorrenciaABP(NoABP *raiz, int *maiorContador) {
    if (raiz == NULL) return;
    if (raiz->ocorrencias > *maiorContador) *maiorContador = raiz->ocorrencias;
    buscarMaiorOcorrenciaABP(raiz->esq, maiorContador);
    buscarMaiorOcorrenciaABP(raiz->dir, maiorContador);
}

void imprimirComOcorrencia(NoABP *raiz, int alvo) {
    if (raiz == NULL) return;
    if (raiz->ocorrencias == alvo) {
        printf("    \"%s\" (%d ocorrencias)\n", raiz->palavra, raiz->ocorrencias);
    }
    imprimirComOcorrencia(raiz->esq, alvo);
    imprimirComOcorrencia(raiz->dir, alvo);
}

NoIndice *criarNoIndice(char letra) {
    NoIndice *novoNo = (NoIndice *) malloc(sizeof(NoIndice));
    novoNo->letra = letra;
    novoNo->raizDaABP = NULL;
    novoNo->prox = NULL;
    return novoNo;
}

NoIndice *obterOuCriarIndiceDaLetra(NoIndice **lista, char letra) {
    NoIndice *atual = *lista;
    NoIndice *anterior = NULL;

    while (atual != NULL && atual->letra < letra) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual != NULL && atual->letra == letra) return atual;

    NoIndice *novoNo = criarNoIndice(letra);
    novoNo->prox = atual;

    if (anterior == NULL) {
        *lista = novoNo;
    } else {
        anterior->prox = novoNo;
    }
    return novoNo;
}

NoIndice *buscarIndiceDaLetra(NoIndice *lista, char letra) {
    while (lista != NULL) {
        if (lista->letra == letra) return lista;
        if (lista->letra > letra) return NULL;
        lista = lista->prox;
    }
    return NULL;
}

void inserirPalavra(NoIndice **lista, char *palavra) {
    char palavraMin[50];
    int i;
    for (i = 0; palavra[i]; i++) palavraMin[i] = tolower(palavra[i]);
    palavraMin[i] = '\0';

    NoIndice *indiceDaLetra = obterOuCriarIndiceDaLetra(lista, palavraMin[0]);
    indiceDaLetra->raizDaABP = inserirNaABP(indiceDaLetra->raizDaABP, palavraMin);
}

void inicializarComTexto(NoIndice **lista) {
    char texto[] = "o menino viu o gato no muro o gato pulo o muro e foi para a rua a rua estava deserta e o gato correu rapido o menino correu atras do gato mas o gato sumiu na noite a noite estava escura e o menino sentiu medo o medo fez o menino voltar para a casa a casa estava quente e o pai do menino estava na sala o pai perguntou do gato e o menino disse que o gato fugiu para a rua entao o pai e o menino foram procurar o gato de novo no muro";

    char *token = strtok(texto, " ");
    while (token != NULL) {
        inserirPalavra(lista, token);
        token = strtok(NULL, " ");
    }
    printf("Texto inicial carregado com sucesso!\n");
}

void consultarPalavra(NoIndice *lista, char *palavra) {
    char palavraMin[50];
    int i;
    for (i = 0; palavra[i]; i++) palavraMin[i] = tolower(palavra[i]);
    palavraMin[i] = '\0';

    NoIndice *indice = buscarIndiceDaLetra(lista, palavraMin[0]);
    if (indice == NULL) {
        printf("  Palavra nao encontrada.\n");
        return;
    }

    NoABP *no = consultarNaABP(indice->raizDaABP, palavraMin);
    if (no != NULL) printf("  Encontrada! Ocorrencias: %d\n", no->ocorrencias);
    else printf("  Palavra nao encontrada.\n");
}

void removerPalavra(NoIndice *lista, char *palavra) {
    char palavraMin[50];
    int i;
    for (i = 0; palavra[i]; i++) palavraMin[i] = tolower(palavra[i]);
    palavraMin[i] = '\0';

    NoIndice *indice = buscarIndiceDaLetra(lista, palavraMin[0]);
    if (indice != NULL) {
        indice->raizDaABP = removerDaABP(indice->raizDaABP, palavraMin);
        printf("  Comando de remocao executado.\n");
    }
}

void exibirTodasPalavras(NoIndice *lista) {
    printf("\n  Listagem de palavras (A -> Z):\n");
    NoIndice *atual = lista;
    while (atual != NULL) {
        if (atual->raizDaABP != NULL) {
            printf("\n  [ Letra '%c' ]\n", atual->letra);
            exibirEmOrdem(atual->raizDaABP);
        }
        atual = atual->prox;
    }
}

void exibirMaiorOcorrencia(NoIndice *lista) {
    int maior = 0;
    NoIndice *atual = lista;

    while (atual != NULL) {
        buscarMaiorOcorrenciaABP(atual->raizDaABP, &maior);
        atual = atual->prox;
    }

    if (maior > 0) {
        printf("  Palavra(s) com maior ocorrencia (%d vezes):\n", maior);
        atual = lista;
        while (atual != NULL) {
            imprimirComOcorrencia(atual->raizDaABP, maior);
            atual = atual->prox;
        }
    }
}

void exibirRelatorioResumido(NoIndice *lista) {
    printf("\n  %-8s %-15s %-20s\n", "Letra", "Palavras unicas", "Total ocorrencias");
    printf("  %-8s %-15s %-20s\n", "------", "---------------", "------------------");
    NoIndice *atual = lista;
    while (atual != NULL) {
        if (atual->raizDaABP != NULL) {
            printf("  %-8c %-15d %-20d\n", atual->letra, contarNosABP(atual->raizDaABP), somarOcorrenciasABP(atual->raizDaABP));
        }
        atual = atual->prox;
    }
}

int main() {
    NoIndice *dicionario = NULL;
    inicializarComTexto(&dicionario);
    int opcao;
    char buffer[50], letra;

    do {
        printf("\n=== REFERENCIA CRUZADA ===\n");
        printf(" 1. Inserir palavra\n");
        printf(" 2. Remover palavra\n");
        printf(" 3. Consulta palavra\n");
        printf(" 4. Conta palavras unicas\n");
        printf(" 5. Conta total de palavras\n");
        printf(" 6. Exibe palavras \n");
        printf(" 7. Exibe palavras por letra \n");
        printf(" 8. Palavra com maior número de aparições\n");
        printf(" 9. Exibe pre-fixado \n");
        printf(" 10. Relatorio Estatistico \n");
        printf(" 0. Sair\n");
        printf(" Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf(" Palavra a inserir: ");
                scanf("%49s", buffer);
                inserirPalavra(&dicionario, buffer);
                break;
            case 2:
                printf(" Palavra a remover: ");
                scanf("%49s", buffer);
                removerPalavra(dicionario, buffer);
                break;
            case 3:
                printf(" Palavra a consultar: ");
                scanf("%49s", buffer);
                consultarPalavra(dicionario, buffer);
                break;
            case 4: {
                int tot = 0;
                for(NoIndice *a = dicionario; a != NULL; a = a->prox) tot += contarNosABP(a->raizDaABP);
                printf(" Total unicas: %d\n", tot);
                break;
            }
            case 5: {
                int tot = 0;
                for(NoIndice *a = dicionario; a != NULL; a = a->prox) tot += somarOcorrenciasABP(a->raizDaABP);
                printf(" Total ocorrencias: %d\n", tot);
                break;
            }
            case 6:
                exibirTodasPalavras(dicionario);
                break;
            case 7:
                printf(" Letra: ");
                scanf(" %c", &letra);
                letra = tolower(letra);
                NoIndice *ind = buscarIndiceDaLetra(dicionario, letra);
                if (ind != NULL) exibirEmOrdem(ind->raizDaABP);
                else printf(" Nenhuma palavra.\n");
                break;
            case 8:
                exibirMaiorOcorrencia(dicionario);
                break;
            case 9:
                printf(" Letra (Pre-ordem): ");
                scanf(" %c", &letra);
                letra = tolower(letra);
                NoIndice *indPre = buscarIndiceDaLetra(dicionario, letra);
                if (indPre != NULL) exibirPreFixado(indPre->raizDaABP);
                break;
            case 10:
                exibirRelatorioResumido(dicionario);
                break;
            case 0:
                break;
            default:
                printf(" Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
