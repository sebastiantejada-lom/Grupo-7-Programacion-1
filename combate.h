#ifndef COMBATE_H
#define COMBATE_H

#include "estructuras.h"

const int COMBATE_PERDIO = 0;
const int COMBATE_GANO   = 1;
const int COMBATE_HUYO   = 2;

// Pelea contra un enemigo. Modifica la partida (monedas, combates),
// el grupo (hp, pp, exp) y el inventario.
// Despues hay que llamar a guardarProgreso. Si devuelve PERDIO, es game over.
int combatir(Partida& p, Personaje grupo[], int cantidad, int idEnemigo);
// Agrega una linea: "quien -> accion (numero)"
void escribirLogAccion(const char quien[], const char accion[], int numero);

#endif