#ifndef MENU_H
#define MENU_H

#include "estructuras.h"


void menuPrincipal();


int pedirOpcion(int minimo, int maximo, int alCerrar);

void leerTexto(const char mensaje[], char destino[], int tam);


void pausar();

void mostrarGrupo(Partida& p, Personaje grupo[], int cantidad);

#endif
