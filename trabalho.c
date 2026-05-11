#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct video {
    char nome[50];
    struct video *prox; 
} Video;

typedef struct categoria {
    char nome[50];
    struct video *videos; 
    struct categoria *prox;
} Categoria;

typedef struct itemFila {
    Video *videoOriginal; 
    struct itemFila *prox;
} ItemFila;

typedef struct fila {
    ItemFila *inicio; 
    ItemFila *fim;    
} Fila;

Categoria *listaCategorias = NULL;
Fila filaSessao1 = {NULL, NULL};
Fila filaSessao2 = {NULL, NULL};

void inserirCategoria();
void inserirVideo();
void removerCategoria();
void removerVideo();
void removerVideoDasFilas(Video *vidAlvo);
void enfileirarSessao1();
void enfileirarSessao2();
void desenfileirarSessao1();
void desenfileirarSessao2();
void exibirCategorias();
void exibirVideos();
void exibirFila1();
void exibirFila2();
void consultarVideo();
Video* buscarVideoGlobal(char nome[]); 

int main() {
    int opcao;

    do {
        printf("\n--- SISTEMA DE VÍDEOS ---\n");
        printf("1. Inserir categoria\n");
        printf("2. Inserir vídeo\n");
        printf("3. Remover categoria\n");
        printf("4. Remover vídeo\n");
        printf("5. Enfileirar na sessão 1\n");
        printf("6. Desenfileirar na sessão 1\n");
        printf("7. Enfileirar na sessão 2\n");
        printf("8. Desenfileirar na sessão 2\n");
        printf("9. Exibir categorias\n");
        printf("10. Exibir todos os vídeos\n");
        printf("11. Exibir fila da sessão 1\n");
        printf("12. Exibir fila da sessão 2\n");
        printf("13. Consultar vídeo\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); 

        switch(opcao) {
            case 1: inserirCategoria(); break;
            case 2: inserirVideo(); break;
            case 3: removerCategoria(); break;
            case 4: removerVideo(); break;
            case 5: enfileirarSessao1(); break;
            case 6: desenfileirarSessao1(); break;
            case 7: enfileirarSessao2(); break;
            case 8: desenfileirarSessao2(); break;
            case 9: exibirCategorias(); break;
            case 10: exibirVideos(); break;
            case 11: exibirFila1(); break;
            case 12: exibirFila2(); break;
            case 13: consultarVideo(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while(opcao != 0);

    return 0;
}

void inserirCategoria() {
    char nomeTemp[50];
    
    printf("Digite o nome da categoria: ");
    fgets(nomeTemp, 50, stdin);
    nomeTemp[strcspn(nomeTemp, "\n")] = 0; 
    
    Categoria *auxBusca = listaCategorias;
    while (auxBusca != NULL) {
        if (strcmp(auxBusca->nome, nomeTemp) == 0) {
            printf("Erro: A categoria '%s' já está cadastrada.\n", nomeTemp);
            return; 
        }
        auxBusca = auxBusca->prox;
    }

    Categoria *novaCategoria = (Categoria *) malloc(sizeof(Categoria));
    strcpy(novaCategoria->nome, nomeTemp); 
    novaCategoria->videos = NULL;
    novaCategoria->prox = NULL;

    if (listaCategorias == NULL) {
        listaCategorias = novaCategoria;
    } else {
        Categoria *aux = listaCategorias;
        while (aux->prox != NULL) { 
            aux = aux->prox;
        }
        aux->prox = novaCategoria;
    }
    printf("Categoria inserida!\n");
}

void inserirVideo() {
    if (listaCategorias == NULL) {
        printf("Erro: Cadastre uma categoria primeiro.\n");
        return;
    }

    char nomeCat[50];
    printf("Digite a categoria onde o vídeo vai entrar: ");
    fgets(nomeCat, 50, stdin);
    nomeCat[strcspn(nomeCat, "\n")] = 0;

    Categoria *auxCat = listaCategorias;
    int achou = 0;
    
    while (auxCat != NULL) {
        if (strcmp(auxCat->nome, nomeCat) == 0) {
            achou = 1;
            break;
        }
        auxCat = auxCat->prox;
    }

    if (achou == 0) {
        printf("Categoria não existe.\n");
        return;
    }

    char nomeVidTemp[50];
    printf("Digite o nome do vídeo: ");
    fgets(nomeVidTemp, 50, stdin);
    nomeVidTemp[strcspn(nomeVidTemp, "\n")] = 0;

    if (buscarVideoGlobal(nomeVidTemp) != NULL) {
        printf("Erro: O vídeo '%s' já está cadastrado no sistema.\n", nomeVidTemp);
        return; 
    }

    Video *novoVideo = (Video *) malloc(sizeof(Video));
    strcpy(novoVideo->nome, nomeVidTemp);
    novoVideo->prox = NULL;

    if (auxCat->videos == NULL) {
        auxCat->videos = novoVideo;
    } else {
        Video *auxVid = auxCat->videos;
        while (auxVid->prox != NULL) {
            auxVid = auxVid->prox;
        }
        auxVid->prox = novoVideo;
    }
    printf("Vídeo cadastrado com sucesso!\n");
}

void removerVideoDasFilas(Video *vidAlvo) {
    ItemFila *atual = filaSessao1.inicio;
    ItemFila *anterior = NULL;
    
    while (atual != NULL) {
        if (atual->videoOriginal == vidAlvo) {
            if (anterior == NULL) {
                filaSessao1.inicio = atual->prox;
                if (filaSessao1.inicio == NULL) {
                    filaSessao1.fim = NULL;
                }
            } else {
                anterior->prox = atual->prox;
                if (atual->prox == NULL) {
                    filaSessao1.fim = anterior; 
                }
            }
            ItemFila *temp = atual;
            atual = atual->prox; 
            free(temp); 
        } else {
            anterior = atual;
            atual = atual->prox;
        }
    }

    atual = filaSessao2.inicio;
    anterior = NULL;
    
    while (atual != NULL) {
        if (atual->videoOriginal == vidAlvo) {
            if (anterior == NULL) {
                filaSessao2.inicio = atual->prox;
                if (filaSessao2.inicio == NULL) {
                    filaSessao2.fim = NULL;
                }
            } else {
                anterior->prox = atual->prox;
                if (atual->prox == NULL) {
                    filaSessao2.fim = anterior;
                }
            }
            ItemFila *temp = atual;
            atual = atual->prox;
            free(temp);
        } else {
            anterior = atual;
            atual = atual->prox;
        }
    }
}

void removerVideo() {
    if (listaCategorias == NULL) {
        printf("Não há categorias ou vídeos cadastrados.\n");
        return;
    }

    char nomeVid[50];
    printf("Digite o nome do vídeo que deseja remover: ");
    fgets(nomeVid, 50, stdin);
    nomeVid[strcspn(nomeVid, "\n")] = 0;

    Categoria *catAtual = listaCategorias;

    while (catAtual != NULL) {
        Video *vidAtual = catAtual->videos;
        Video *vidAnterior = NULL;

        while (vidAtual != NULL) {
            if (strcmp(vidAtual->nome, nomeVid) == 0) {
                
                if (vidAnterior == NULL) {
                    catAtual->videos = vidAtual->prox;
                } else {
                    vidAnterior->prox = vidAtual->prox;
                }
                
                removerVideoDasFilas(vidAtual);
                
                free(vidAtual);
                printf("Vídeo '%s' removido.\n", nomeVid);
                return; 
            }
            vidAnterior = vidAtual;
            vidAtual = vidAtual->prox;
        }
        catAtual = catAtual->prox;
    }
    printf("Vídeo não encontrado.\n");
}

void removerCategoria() {
    if (listaCategorias == NULL) {
        printf("Lista de categorias já está vazia.\n");
        return;
    }

    char nomeCat[50];
    printf("Digite o nome da categoria que deseja remover: ");
    fgets(nomeCat, 50, stdin);
    nomeCat[strcspn(nomeCat, "\n")] = 0;

    Categoria *catAtual = listaCategorias;
    Categoria *catAnterior = NULL;

    while (catAtual != NULL) {
        if (strcmp(catAtual->nome, nomeCat) == 0) {
            
            Video *vidAtual = catAtual->videos;
            while (vidAtual != NULL) {
                Video *vidAuxiliar = vidAtual->prox;
                removerVideoDasFilas(vidAtual);
                free(vidAtual);
                vidAtual = vidAuxiliar;
            }

            if (catAnterior == NULL) {
                listaCategorias = catAtual->prox; 
            } else {
                catAnterior->prox = catAtual->prox; 
            }

            free(catAtual);
            printf("Categoria removida.\n");
            return;
        }
        
        catAnterior = catAtual;
        catAtual = catAtual->prox;
    }
    printf("Categoria não encontrada.\n");
}

Video* buscarVideoGlobal(char nome[]) {
    Categoria *cat = listaCategorias;
    while (cat != NULL) {
        Video *vid = cat->videos;
        while (vid != NULL) {
            if (strcmp(vid->nome, nome) == 0) {
                return vid; 
            }
            vid = vid->prox;
        }
        cat = cat->prox;
    }
    return NULL; 
}

void enfileirarSessao1() {
    char nomeVideo[50];
    printf("Qual vídeo deseja colocar na Sessão 1? ");
    fgets(nomeVideo, 50, stdin);
    nomeVideo[strcspn(nomeVideo, "\n")] = 0;

    Video *videoEncontrado = buscarVideoGlobal(nomeVideo);
    
    if (videoEncontrado == NULL) {
        printf("Vídeo não está cadastrado.\n");
        return;
    }

    ItemFila *novoItem = (ItemFila *) malloc(sizeof(ItemFila));
    novoItem->videoOriginal = videoEncontrado;
    novoItem->prox = NULL;

    if (filaSessao1.inicio == NULL) {
        filaSessao1.inicio = novoItem;
        filaSessao1.fim = novoItem;
    } else {
        filaSessao1.fim->prox = novoItem;
        filaSessao1.fim = novoItem;
    }
    printf("Enfileirado na Sessão 1.\n");
}

void desenfileirarSessao1() {
    if (filaSessao1.inicio == NULL) {
        printf("A fila 1 já está vazia.\n");
        return;
    }

    ItemFila *itemRemovido = filaSessao1.inicio;
    printf("Exibindo: %s\n", itemRemovido->videoOriginal->nome);

    filaSessao1.inicio = filaSessao1.inicio->prox;
    
    if (filaSessao1.inicio == NULL) {
        filaSessao1.fim = NULL;
    }
    free(itemRemovido); 
}

void enfileirarSessao2() {
    char nomeVideo[50];
    printf("Qual vídeo deseja colocar na Sessão 2? ");
    fgets(nomeVideo, 50, stdin);
    nomeVideo[strcspn(nomeVideo, "\n")] = 0;

    Video *videoEncontrado = buscarVideoGlobal(nomeVideo);
    
    if (videoEncontrado == NULL) {
        printf("Vídeo não está cadastrado.\n");
        return;
    }

    ItemFila *novoItem = (ItemFila *) malloc(sizeof(ItemFila));
    novoItem->videoOriginal = videoEncontrado;
    novoItem->prox = NULL;

    if (filaSessao2.inicio == NULL) {
        filaSessao2.inicio = novoItem;
        filaSessao2.fim = novoItem;
    } else {
        filaSessao2.fim->prox = novoItem;
        filaSessao2.fim = novoItem;
    }
    printf("Enfileirado na Sessão 2.\n");
}

void desenfileirarSessao2() {
    if (filaSessao2.inicio == NULL) {
        printf("A fila 2 já está vazia.\n");
        return;
    }

    ItemFila *itemRemovido = filaSessao2.inicio;
    printf("Exibindo: %s\n", itemRemovido->videoOriginal->nome);

    filaSessao2.inicio = filaSessao2.inicio->prox;
    
    if (filaSessao2.inicio == NULL) {
        filaSessao2.fim = NULL;
    }
    free(itemRemovido); 
}

void exibirCategorias() {
    Categoria *aux = listaCategorias;
    printf("\n- Categorias -\n");
    while (aux != NULL) {
        printf("> %s\n", aux->nome);
        aux = aux->prox;
    }
}

void exibirVideos() {
    Categoria *auxCat = listaCategorias;
    printf("\n- Catalogo Completo -\n");
    while (auxCat != NULL) {
        printf("[%s]\n", auxCat->nome);
        
        Video *auxVid = auxCat->videos;
        while (auxVid != NULL) {
            printf("  - %s\n", auxVid->nome);
            auxVid = auxVid->prox;
        }
        auxCat = auxCat->prox;
    }
}

void exibirFila1() {
    ItemFila *aux = filaSessao1.inicio;
    printf("\n- Fila da Sessão 1 -\n");
    while (aux != NULL) {
        printf(" -> %s\n", aux->videoOriginal->nome);
        aux = aux->prox;
    }
}

void exibirFila2() {
    ItemFila *aux = filaSessao2.inicio;
    printf("\n- Fila da Sessão 2 -\n");
    while (aux != NULL) {
        printf(" -> %s\n", aux->videoOriginal->nome);
        aux = aux->prox;
    }
}

void consultarVideo() {
    char nome[50];
    printf("Digite o nome do vídeo que procura: ");
    fgets(nome, 50, stdin);
    nome[strcspn(nome, "\n")] = 0;

    Video *v = buscarVideoGlobal(nome);
    if (v != NULL) {
        printf("O vídeo '%s' existe no catálogo.\n", v->nome);
    } else {
        printf("Vídeo não encontrado.\n");
    }
}