#ifndef PROTOTIPO_H_INCLUDED
#define PROTOTIPO_H_INCLUDED

#include <stdbool.h>

typedef struct meugrafo grafo;

grafo *criar_grafo(int numnos);
void destruir_grafo(grafo* g);
void printar_grafo(grafo* g);
bool adicionar_aresta(grafo *g, unsigned int de_no, unsigned int para_no);
bool tem_aresta(grafo *g, unsigned int de_no, unsigned int para_no);


#endif // PROTOTIPO_H_INCLUDED
