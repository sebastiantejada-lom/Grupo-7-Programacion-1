#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "estructuras.h"

// inventario.h - la mochila de una partida (Persona D)

struct LineaInventario {        // un item y cuantos hay
    Item item;
    int cantidad;
};

void agregarItem(int idPartida, int idItem, int cantidad);

// Llena 'lista' ordenada por nombre y devuelve cuantas lineas puso
int cargarInventario(int idPartida, LineaInventario lista[]);

void mostrarInventario(int idPartida);

#endif
