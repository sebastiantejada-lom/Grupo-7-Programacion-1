#ifndef TIENDA_H
#define TIENDA_H

#include "estructuras.h"

// tienda.h - la tienda de Dona Remedios (Persona D)
//
// Tipos de item:
//   CURA_HP, CURA_PP, BUFF -> van a la mochila y se usan en combate
//   ARMA, ARMADURA         -> se equipan al comprar y suben ataque o defensa

// Agrega los productos bolivianos a items.dat (solo la primera vez)
void cargarItemsTienda();

void abrirTienda(Partida& p, Personaje grupo[], int cantidadGrupo);

#endif
