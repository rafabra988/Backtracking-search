#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

typedef struct grafo{
    int numno;
    bool **arestas;
} grafo;

grafo *criar_grafo(int numnos){
    grafo *g = malloc(sizeof(*g));
    if(g == NULL){
        return NULL;
    }

    g->numno = numnos;

    g->arestas = calloc(sizeof(bool*), g->numno);
    if(g->arestas == NULL){
        free(g);
        return NULL;
    }

    for(int i=0; i < g->numno; i++){
        g->arestas[i] = calloc(sizeof(bool),g->numno);
        if(g->arestas[i] == NULL){
            destruir_grafo(g);
            return NULL;
        }
    }

    return g;
}

void destruir_grafo(grafo* g){
    if(g->arestas == NULL){
        return;
    }

    for (int i=0; i < g->numno; i++){
        if(g->arestas[i] != NULL){
            free(g->arestas[i]);
        }
    }

    free(g->arestas);
    free(g);
}

void printar_grafo(grafo *g){
    printf("grafo \n");

    for (int de=0; de < g->numno; de++){
        for(int para=0; para < g->numno; para++){
            if(g->arestas[de][para]){
                printf("%d -> %d\n", de, para);
            }
        }
    }
    printf("\n");
}

bool tem_aresta(grafo *g, unsigned int de_no, unsigned int para_no){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    return g->arestas[de_no][para_no];
}

bool adicionar_aresta(grafo *g, unsigned int de_no, unsigned int para_no){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    if(tem_aresta(g, de_no, para_no)){
        return false;
    }

    g->arestas[de_no][para_no] = true;
    g->arestas[para_no][de_no] = true;
    return true;
}


bool buscaBacktracking(grafo *gr, int ini, int cont,  int *caminho, int *visitado, int fim){
    bool achou = false;
    for(int i=65; i < gr->numno;i++){
        //verificando se ja foi visitado
        if(visitado[i] == 0){
            //verificando os nos
            if(gr->arestas[ini][i]){
                //marcando como visitado
                visitado[ini]=1;
                //verificando se é o resultado
                if(fim==i){
                    caminho[cont+1]=i;
                    return true;
                }else{
                    //caso n seja, vai pro proximo no
                    achou = buscaBacktracking(gr, i,cont+1, caminho, visitado, fim);
                }
            }
            if(achou == true){
                caminho[cont]=i;
                return true;
            }
        }
    }

    return false;
}

void buscaBacktracking_prep(grafo *gr, int ini,int fim){
    int i, caminho[90] = {0}, visitado[90]= {0}, cont=3;

    caminho[1]=ini;

    buscaBacktracking(gr,ini, cont,caminho, visitado, fim);

    printf("o caminho do labirinto e \n");
    for(i=0; i < gr->numno; i++){
        if(caminho[i]!=0)
            printf(" %c ",caminho[i]);
    }
}


int main()
{
    grafo *g1 = criar_grafo(90);


    /*codigo ansi usado para representar as letras
    A=65 , B=66, C=67, etc.*/

    adicionar_aresta(g1, 65, 66);
    adicionar_aresta(g1, 66, 67);
    adicionar_aresta(g1, 66, 70);
    adicionar_aresta(g1, 70, 71);
    adicionar_aresta(g1, 71, 72);
    adicionar_aresta(g1, 72, 68);
    adicionar_aresta(g1, 71, 76);
    adicionar_aresta(g1, 77, 81);
    adicionar_aresta(g1, 80, 83);
    adicionar_aresta(g1, 80, 79);
    adicionar_aresta(g1, 79, 82);
    adicionar_aresta(g1, 79, 74);
    adicionar_aresta(g1, 74, 73);
    adicionar_aresta(g1, 73, 78);
    adicionar_aresta(g1, 73, 69);
    adicionar_aresta(g1, 69, 65);
    adicionar_aresta(g1, 76, 77);
    adicionar_aresta(g1, 80, 81);

    buscaBacktracking_prep(g1,65,83);


    destruir_grafo(g1);

}
