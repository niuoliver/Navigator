#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/*
Algoritmo que implementa estrutura de grafos para mapaear as estações do jogo Star Citzen e calcula 
os caminhos mínimos entre eles a partir de uma origem usando o algoritmo de Dijkstra e uma min-heap.
*/

#define INF INT_MAX
#define MAX_VERT 90


//----IMPLEMENTAÇÃO DAS ESTRUTURAS DO GRAFO-----------------//
typedef struct Nodo{ //estrutura de um nodo/aresta do grafo.
    int peso;
    int idx; //indice do vertice 
    char destino[64];
    struct Nodo *prox; //ponteiro que aponta para o próximo vértice.
}Nodo;

typedef struct Grafo{
    int numVertices;
    char nomes[90][64]; //nome das estações da coluna principal na lista de adjacência.
    struct Nodo **listaAdj;
}Grafo;

Nodo *criaNodo(int idx, int peso, char destino[]){
    Nodo *novo = (Nodo*)malloc(sizeof(Nodo));
    if(novo==NULL){
        printf("\nErro de alocação do nodo.\n");
        return NULL;
    }
    novo->idx = idx;
    novo->peso = peso;
    strcpy(novo->destino, destino);
    novo->prox = NULL;
    return novo;
}

Grafo *criaGrafo(int n){
    if(n<=0 || n>90){
        printf("Número de vértices inválido para esse grafo.\n");
        return NULL;
    }
    Grafo *novo = (Grafo*)malloc(sizeof(Grafo));
    if(novo==NULL){
        printf("\nErro de alocação do grafo.\n");
        return NULL;
    }

    novo->numVertices = n;
    novo->listaAdj = (Nodo**)malloc(n * sizeof(Nodo*));
    if(novo->listaAdj==NULL){
        printf("\nErro de alocação do vetor de ponteiros.\n");
        free(novo);
        return NULL;
    }

    for(int i=0; i<n; i++){
        novo->listaAdj[i] = NULL;
        strcpy(novo->nomes[i], "");
    }

    return novo;
}

void addVertice(Grafo *g, int origem, int destino, int peso, char nomeO[], char nomeD[]){
    
    //Armazena os nomes dos vértices na estrutura principal.
    strcpy(g->nomes[origem], nomeO);
    strcpy(g->nomes[destino], nomeD);

    //origem->destino.
    Nodo *novo1 = criaNodo(destino, peso, nomeD);
    novo1->prox = g->listaAdj[origem];
    g->listaAdj[origem] = novo1;
    //strcpy(g->nomes[destino], nomeD);

    //destino->origem.
    Nodo *novo2 = criaNodo(origem, peso, nomeO);
    novo2->prox = g->listaAdj[destino];
    g->listaAdj[destino] = novo2;
    //strcpy(g->nomes[origem], nomeO);
}

void mostraGrafo(Grafo *g){
    printf("\n---GRAFO COMPLETO---\n");
    for(int i=0; i<g->numVertices; i++){
        printf("Estacao [%d].%s: ", i, g->nomes[i]);
        Nodo *temp = g->listaAdj[i];

        if(temp==NULL){
            printf("sem conexão.");
        }else{
            while(temp!=NULL){
                printf("%s(%d)-> ", temp->destino, temp->peso);
                temp = temp->prox;
            }
        }
        printf("\n");
    }
    printf("-----------------------------------------\n\n");
}

void liberaLista(Nodo **lista){
    Nodo *temp;
    while(*lista!=NULL){
        temp = *lista;
        *lista = (*lista)->prox;
        free(temp);
    }
}
//passível de correção.
void liberaGrafo(Grafo **g){ 
    if(g==NULL || *g==NULL){
        printf("Grafo já está vazio.\n");
        return;
    }

    Grafo *temp = *g;

    if(temp->listaAdj != NULL){
        for(int i = 0; i< temp->numVertices; i++){
            liberaLista(&temp->listaAdj[i]);
            temp->listaAdj[i] = NULL;
        }

        free(temp->listaAdj);
        temp->listaAdj = NULL;
    }
    free(temp);
    *g = NULL;
}
//----IMPLEMENTAÇÃO DAS ESTRUTURAS DO GRAFO-----------------//

//----IMPLEMENTAÇÃO DAS ESTRUTURAS NECESSÁRIAS PARA A CRIAÇÃO DE UMA MIN-HEAP----//
typedef struct nodoHeap{     //a heap será usada como algoritmo de ordenação da fila de prioridade do algoritmo de dijkstra.
    int vertex;
    int distancia;
}nodoHeap;

typedef struct minHeap{
    struct nodoHeap *array;
    int size;
    int capacidade;
}minHeap;

minHeap *criaHeap(int capacidade){
    minHeap *heap = (minHeap*)malloc(sizeof(minHeap));
    if(heap==NULL){
        printf("\nErro de alocação da heap.\n");
        return NULL;
    }
    heap->array = (nodoHeap*)malloc(capacidade * sizeof(nodoHeap));
    heap->size = 0;
    heap->capacidade = capacidade;

    return heap;
}

void liberaMinHeap(minHeap *heap){
    if(heap){
        free(heap->array);
        free(heap);
    }
}

void swap(nodoHeap *a, nodoHeap *b){
    nodoHeap temp = *a;
    *a = *b;
    *b = temp;
}

int vaziaHeap(minHeap *heap){
    return (heap->size == 0);
}

void heapfyUp(minHeap *heap, int idx){
    while(idx > 0){
        int pai = (idx-1)/2;
        if(heap->array[pai].distancia <= heap->array[idx].distancia){break;}
        swap(&heap->array[pai], &heap->array[idx]);
        idx = pai;
    }
}

void heapfyDown(minHeap *heap, int idx){
    int esq, dir, menor;
    while(1){
        esq = 2*idx + 1;
        dir = 2*idx + 2;
        menor = idx;

        if(esq < heap->size && heap->array[esq].distancia < heap->array[menor].distancia){menor = esq;}
        if(dir < heap->size && heap->array[dir].distancia < heap->array[menor].distancia){menor = dir;}
        if(menor == idx){break;}

        swap(&heap->array[idx], &heap->array[menor]);
        idx = menor;
    }
}

void addHeap(minHeap *heap, int v, int dist){
    if(heap->size == heap->capacidade){
        heap->capacidade *= 2;
        heap->array = (nodoHeap*)realloc(heap->array, heap->capacidade * sizeof(nodoHeap));
    }

    heap->array[heap->size].vertex = v;
    heap->array[heap->size].distancia = dist;
    heapfyUp(heap, heap->size);
    heap->size++;
}

nodoHeap removeHeap(minHeap *heap){
    nodoHeap raiz = heap->array[0];
    heap->size--;
    if(heap->size > 0){
        heap->array[0] = heap->array[heap->size];
        heapfyDown(heap, 0);
    }

    return raiz;
}
//----IMPLEMENTAÇÃO DAS ESTRUTURAS NECESSÁRIAS PARA A CRIAÇÃO DE UMA MIN-HEAP----//

//----IMPLEMENTAÇÃO DO ALGORITMO DE DIJKSTRA----//
void dijkstra(Grafo *g, int fonte, int *dist, int *pai){
    int v = g->numVertices;
    int *visitados = (int*)calloc(v, sizeof(int));

    //inicializa vetores auxiliares com valores default.
    for(int i=0; i<v; i++){
        dist[i] = INF;
        pai[i] = -1;
    }
    //distancia da fonte para ela mesma é 0.
    dist[fonte] = 0;

    minHeap *filaPrioridade = criaHeap(128);
    addHeap(filaPrioridade, fonte, 0);

    while(!vaziaHeap(filaPrioridade)){
        nodoHeap nodo = removeHeap(filaPrioridade);
        int u = nodo.vertex;
        //*int d = nodo.distancia;

        //continua caso não haja distância setada para u.
        //*if(d != dist[u]){continue;}
        //continua caso u não esteja "visitado" (valor 1 salvo no indicie u).
        if(visitados[u]){continue;}

        visitados[u] = 1;

        Nodo *n = g->listaAdj[u];
        while(n!=NULL){
            int v = n->idx;
            int p = n->peso;
            if(!visitados[v] && dist[u] != INF && dist[u] + p < dist[v]){
                dist[v] = dist[u] + p;
                pai[v] = u;
                addHeap(filaPrioridade, v, dist[v]);
            }
            n = n->prox;
        }
    }

    free(visitados);
    liberaMinHeap(filaPrioridade);
}
//----IMPLEMENTAÇÃO DO ALGORITMO DE DIJKSTRA----//

//---Função que imprime os caminhos mínimos gerados pelo algoritmo de Dijkstra(recursiva).
void mostraCaminho(Grafo *g, int *pai, int j){
    if(j == -1){return;}
    mostraCaminho(g, pai, pai[j]);

    printf("%s(%d)->", g->nomes[j], j);
}

void imprimirCaminhoCompleto(Grafo *g, int *pai, int origem, int destino){
    printf("Caminho de %s até %s:\n", g->nomes[origem], g->nomes[destino]);
    mostraCaminho(g, pai, destino);
    printf("\n");
}

//------------------------------------------------------------------------
int main(){
    //craição do grafo.
    Grafo *g = criaGrafo(90);

    // Adicionando arestas (origem, destino, peso, nomeOrigem, nomeDestino)

    // Volt - Veritas
    addVertice(g, 0, 1, 1, "Volt", "Veritas");

    // Veritas - Vermilion
    addVertice(g, 1, 2, 1, "Veritas", "Vermilion");

    // Vermilion - Virgo
    addVertice(g, 2, 3, 1, "Vermilion", "Virgo");

    // Virgo - Vulture
    addVertice(g, 3, 4, 1, "Virgo", "Vulture");

    // Vulture - Vagabond
    addVertice(g, 4, 5, 1, "Vulture", "Vagabond");

    // Vagabond - Vanguard
    addVertice(g, 5, 6, 1, "Vagabond", "Vanguard");

    // Vanguard - Elysium
    addVertice(g, 6, 7, 1, "Vanguard", "Elysium");
    // Vanguard - Voodoo
    addVertice(g, 6, 8, 1, "Vanguard", "Voodoo");
    // Vanguard - Leir
    addVertice(g, 6, 9, 6, "Vanguard", "Leir");

    // Voodoo - Vendetta
    addVertice(g, 8, 10, 1, "Voodoo", "Vendetta");

    // Vendetta - Vesper
    addVertice(g, 10, 11, 1, "Vendetta", "Vesper");

    // Elysium - Leir
    addVertice(g, 7, 9, 6, "Elysium", "Leir");
    // Elysium - Centauri
    addVertice(g, 7, 12, 1, "Elysium", "Centauri");
    // Elysium - Idris
    addVertice(g, 7, 13, 1, "Elysium", "Idris");

    // Nul - Caliban
    addVertice(g, 14, 15, 6, "Nul", "Caliban");
    // Nul - Croshaw
    addVertice(g, 14, 16, 6, "Nul", "Croshaw");
    // Nul - Vega
    addVertice(g, 14, 17, 3, "Nul", "Vega");
    // Nul - Centauri
    addVertice(g, 14, 12, 1, "Nul", "Centauri");

    // Caliban - Viking
    addVertice(g, 15, 18, 3, "Caliban", "Viking");
    // Caliban - Orion
    addVertice(g, 15, 19, 3, "Caliban", "Orion");
    // Caliban - Oberon
    addVertice(g, 15, 20, 3, "Caliban", "Oberon");

    // Viking - Orion
    addVertice(g, 18, 19, 1, "Viking", "Orion");

    // Orion - Tiber
    addVertice(g, 19, 21, 1, "Orion", "Tiber");

    // Tiber - Vector
    addVertice(g, 21, 22, 1, "Tiber", "Vector");
    // Tiber - Virgil
    addVertice(g, 21, 23, 1, "Tiber", "Virgil");
    // Tiber - Oberon
    addVertice(g, 21, 20, 3, "Tiber", "Oberon");

    // Vector - Kellog
    addVertice(g, 22, 24, 3, "Vector", "Kellog");

    // Oberon - Virgil
    addVertice(g, 20, 23, 1, "Oberon", "Virgil");
    // Oberon - Vega
    addVertice(g, 20, 17, 1, "Oberon", "Vega");

    // Vega - Virgil
    addVertice(g, 17, 23, 3, "Vega", "Virgil");
    // Vega - Bremen
    addVertice(g, 17, 25, 1, "Vega", "Bremen");

    // Bremen - Kallis
    addVertice(g, 25, 26, 1, "Bremen", "Kallis");
    // Bremen - Tanga
    addVertice(g, 25, 27, 3, "Bremen", "Tanga");
    // Bremen - Nyx
    addVertice(g, 25, 28, 1, "Bremen", "Nyx");

    // Kallis - Oso
    addVertice(g, 26, 29, 1, "Kallis", "Oso");

    // Oso - Pyro
    addVertice(g, 29, 30, 6, "Oso", "Pyro");
    // Oso - Castra
    addVertice(g, 29, 31, 6, "Oso", "Castra");

    // Kellog - Chronos
    addVertice(g, 24, 32, 1, "Kellog", "Chronos");
    // Kellog - Virgil
    addVertice(g, 24, 23, 3, "Kellog", "Virgil");
    // Kellog - Odin
    addVertice(g, 24, 33, 1, "Kellog", "Odin");

    // Chronos - Branaugh
    addVertice(g, 32, 34, 3, "Chronos", "Branaugh");

    // Virgil - Nyx
    addVertice(g, 23, 28, 3, "Virgil", "Nyx");

    // Odin - Nyx
    addVertice(g, 33, 28, 1, "Odin", "Nyx");
    // Odin - Tanga
    addVertice(g, 33, 27, 3, "Odin", "Tanga");

    // Nyx - Castra
    addVertice(g, 28, 31, 1, "Nyx", "Castra");
    // Nyx - Tohil
    addVertice(g, 28, 35, 1, "Nyx", "Tohil");
    // Nyx - Pyro
    addVertice(g, 28, 30, 3, "Nyx", "Pyro");

    // Tohil - Virtus
    addVertice(g, 35, 36, 1, "Tohil", "Virtus");
    // Tohil - Oya
    addVertice(g, 35, 37, 3, "Tohil", "Oya");

    // Pyro - Castra
    addVertice(g, 30, 31, 1, "Pyro", "Castra");
    // Pyro - Stanton
    addVertice(g, 30, 38, 3, "Pyro", "Stanton");
    // Pyro - Oslo
    addVertice(g, 30, 39, 6, "Pyro", "Oslo");
    // Pyro - Cano
    addVertice(g, 30, 40, 6, "Pyro", "Cano");
    // Pyro - Terra
    addVertice(g, 30, 41, 6, "Pyro", "Terra");
    // Pyro - Hadrian
    addVertice(g, 30, 42, 6, "Pyro", "Hadrian");

    // Cano - Davien
    addVertice(g, 40, 43, 3, "Cano", "Davien");

    // Castra - Oya
    addVertice(g, 31, 37, 1, "Castra", "Oya");

    // Virtus - Trise
    addVertice(g, 36, 44, 1, "Virtus", "Trise");
    // Virtus - Eealus
    addVertice(g, 36, 45, 1, "Virtus", "Eealus");

    // Trise - Eealus
    addVertice(g, 44, 45, 3, "Trise", "Eealus");

    // Eealus - Oya
    addVertice(g, 45, 37, 6, "Eealus", "Oya");
    // Eealus - Rihlah
    addVertice(g, 45, 46, 1, "Eealus", "Rihlah");

    // Oya - Hadrian
    addVertice(g, 37, 42, 1, "Oya", "Hadrian");
    // Oya - Gurzil
    addVertice(g, 37, 47, 6, "Oya", "Gurzil");

    // Rihlah - Kayfa
    addVertice(g, 46, 48, 1, "Rihlah", "Kayfa");
    // Rihlah - Gurzil
    addVertice(g, 46, 47, 3, "Rihlah", "Gurzil");
    // Rihlah - Horus
    addVertice(g, 46, 49, 6, "Rihlah", "Horus");

    // Kayfa - Horus
    addVertice(g, 48, 49, 3, "Kayfa", "Horus");

    // Gurzil - Hadrian
    addVertice(g, 47, 42, 1, "Gurzil", "Hadrian");

    // Horus - Kiel
    addVertice(g, 49, 50, 1, "Horus", "Kiel");

    // Tal - Pallas
    addVertice(g, 51, 52, 1, "Tal", "Pallas");

    // Pallas - Baker
    addVertice(g, 52, 53, 1, "Pallas", "Baker");
    // Pallas - Hadur
    addVertice(g, 52, 54, 3, "Pallas", "Hadur");

    // Kiel - Hadrian
    addVertice(g, 50, 42, 1, "Kiel", "Hadrian");
    // Kiel - Baker
    addVertice(g, 50, 53, 1, "Kiel", "Baker");

    // Hadrian - Terra
    addVertice(g, 42, 41, 1, "Hadrian", "Terra");

    // Baker - Hadur
    addVertice(g, 53, 54, 1, "Baker", "Hadur");
    // Baker - Osiris
    addVertice(g, 53, 55, 1, "Baker", "Osiris");
    // Baker - Tayac
    addVertice(g, 53, 56, 3, "Baker", "Tayac");

    // Hadur - Ayr'ka
    addVertice(g, 54, 57, 1, "Hadur", "Ayr'ka");

    // Ayr'ka - Indra
    addVertice(g, 57, 58, 1, "Ayr'ka", "Indra");

    // Osiris - Goss
    addVertice(g, 55, 59, 1, "Osiris", "Goss");
    // Osiris - Indra
    addVertice(g, 55, 58, 1, "Osiris", "Indra");

    // Indra - Kins
    addVertice(g, 58, 60, 1, "Indra", "Kins");

    // Kins - Charon
    addVertice(g, 60, 61, 6, "Kins", "Charon");

    // Goss - Tayac
    addVertice(g, 59, 56, 1, "Goss", "Tayac");
    // Goss - Tyrol
    addVertice(g, 59, 62, 3, "Goss", "Tyrol");
    // Goss - Terra
    addVertice(g, 59, 41, 3, "Goss", "Terra");
    // Goss - Helios
    addVertice(g, 59, 63, 3, "Goss", "Helios");

    // Tyrol - Charon
    addVertice(g, 62, 61, 1, "Tyrol", "Charon");
    // Tyrol - Helios
    addVertice(g, 62, 63, 6, "Tyrol", "Helios");

    // Charon - Helios
    addVertice(g, 61, 63, 3, "Charon", "Helios");
    // Charon - Genesis
    addVertice(g, 61, 64, 1, "Charon", "Genesis");

    // Helios - Taranis
    addVertice(g, 63, 65, 3, "Helios", "Taranis");

    // Tayac - Terra
    addVertice(g, 56, 41, 1, "Tayac", "Terra");

    // Terra - Stanton
    addVertice(g, 41, 38, 1, "Terra", "Stanton");
    // Terra - Magnus
    addVertice(g, 41, 66, 3, "Terra", "Magnus");
    // Terra - Taranis
    addVertice(g, 41, 65, 6, "Terra", "Taranis");

    // Stanton - Magnus
    addVertice(g, 38, 66, 1, "Stanton", "Magnus");

    // Taranis - Ellis
    addVertice(g, 65, 67, 3, "Taranis", "Ellis");
    // Taranis - Genesis
    addVertice(g, 65, 64, 3, "Taranis", "Genesis");

    // Magnus - Ellis
    addVertice(g, 66, 67, 1, "Magnus", "Ellis");

    // Ellis - Kilian
    addVertice(g, 67, 68, 1, "Ellis", "Kilian");
    // Ellis - Nexus
    addVertice(g, 67, 69, 1, "Ellis", "Nexus");
    // Ellis - Min
    addVertice(g, 67, 70, 6, "Ellis", "Min");

    // Min - Nexus
    addVertice(g, 70, 69, 1, "Min", "Nexus");

    // Nexus - Hades
    addVertice(g, 69, 71, 1, "Nexus", "Hades");
    // Nexus - Cathcart
    addVertice(g, 69, 72, 1, "Nexus", "Cathcart");

    // Kilian - Davien
    addVertice(g, 68, 43, 1, "Kilian", "Davien");
    // Kilian - Cathcart
    addVertice(g, 68, 72, 6, "Kilian", "Cathcart");

    // Cathcart - Davien
    addVertice(g, 72, 43, 3, "Cathcart", "Davien");
    // Cathcart - Hades
    addVertice(g, 72, 71, 3, "Cathcart", "Hades");

    // Hades - Nemo
    addVertice(g, 71, 73, 1, "Hades", "Nemo");

    // Nemo - Corel
    addVertice(g, 73, 74, 1, "Nemo", "Corel");
    // Nemo - Fora
    addVertice(g, 73, 75, 1, "Nemo", "Fora");

    // Genesis - Corel
    addVertice(g, 64, 74, 1, "Genesis", "Corel");

    // Corel - Geddon
    addVertice(g, 74, 76, 1, "Corel", "Geddon");

    // Geddon - Bacchus
    addVertice(g, 76, 77, 1, "Geddon", "Bacchus");
    // Geddon - Gliese
    addVertice(g, 76, 78, 1, "Geddon", "Gliese");

    // Fora - Banshee
    addVertice(g, 75, 79, 1, "Fora", "Banshee");
    // Fora - Rhetor
    addVertice(g, 75, 80, 3, "Fora", "Rhetor");

    // Davien - Ferron
    addVertice(g, 43, 81, 1, "Davien", "Ferron");
    // Davien - Sol
    addVertice(g, 43, 82, 1, "Davien", "Sol");

    // Ferron - Croshaw
    addVertice(g, 81, 16, 1, "Ferron", "Croshaw");
    // Ferron - Idris
    addVertice(g, 81, 13, 3, "Ferron", "Idris");

    // Sol - Croshaw
    addVertice(g, 82, 16, 1, "Sol", "Croshaw");

    // Croshaw - Rhetor
    addVertice(g, 16, 80, 1, "Croshaw", "Rhetor");

    // Rhetor - Idris
    addVertice(g, 80, 13, 1, "Rhetor", "Idris");

    // Banshee - Garron
    addVertice(g, 79, 83, 1, "Banshee", "Garron");
    // Banshee - Leir
    addVertice(g, 79, 9, 1, "Banshee", "Leir");
    // Banshee - Tamsa
    addVertice(g, 79, 84, 1, "Banshee", "Tamsa");
    // Banshee - Yulin
    addVertice(g, 79, 85, 6, "Banshee", "Yulin");

    // Leir - Yulin
    addVertice(g, 9, 85, 3, "Leir", "Yulin");
    // Leir - Kabal
    addVertice(g, 9, 86, 3, "Leir", "Kabal");
    // Leir - Garron
    addVertice(g, 9, 83, 6, "Leir", "Garron");

    // Garron - Idris
    addVertice(g, 83, 13, 1, "Garron", "Idris");

    // Idris - Elysium
    addVertice(g, 13, 7, 1, "Idris", "Elysium");

    // Centauri - Elysium
    addVertice(g, 12, 7, 1, "Centauri", "Elysium");

    //cálculo das rotas.
    int n = g->numVertices;
    int *dist = (int*)malloc(n * sizeof(int));
    int *pai  = (int*)malloc(n * sizeof(int));

    int origem = 12; // Centauri

    //execução do algoritmo de dijkstra.
    dijkstra(g, origem, dist, pai);

    //meunu do usuário.
    int op;
    while(1){
        printf("\n-----SISTEMA DE NAVEGAÇÃO STAR CITIZEN-----\n");
        printf("Escolha uma das opções:\n[1]. Mostrar grafo completo\n[2]. Mostrar todos os caminhos mínimos de Centauri\n[3]. Calcular rota: Centauri -> Terra\n[0]. Encerrar\n");
        printf("Sua opcao: ");
        scanf("%d", &op);

        switch (op){
        case 1:
            mostraGrafo(g);
            break;
        case 2:
            printf("-------Caminhos mínimos a partir de centauri-------");
            for(int i=0; i<n; i++){
                printf("\nDestino: %s\n", g->nomes[i]);
                printf("Distancia: %d\n", dist[i]);

                printf("Caminho: ");
                mostraCaminho(g, pai, i);
                printf("\n");
            }
            break;
        case 3:
            printf("-------Rota: Centauri -> Terra-------\n");
            //indicie da Terra = 41.
            printf("\nDestino: %s\n", g->nomes[41]);
            printf("Distância: %d\n", dist[41]);
            printf("Caminho: ");
            mostraCaminho(g, pai, 41);
            printf("\n");
            break;
        case 0:
            free(dist);
            free(pai);
            liberaGrafo(g);
            printf("Sistema encerrado. Boa Viagem!\n");
            return 0;
        default:
            printf("Opcao invalida. Tente novamente.\n");
            break;
        }
    }
}