#ifndef MUNDO_H
#define MUNDO_H

#include "estructuras.h"


const int JUEGO_SIGUE  = 0;
const int JUEGO_GANO   = 1;   
const int JUEGO_PERDIO = 2;   
const int JUEGO_SALIR  = 3;   


const int MAX_LUGARES = 20;


struct Mapa {
    bool ady[MAX_LUGARES][MAX_LUGARES];
};

void cargarMapa(Mapa& m);
void guardarMapa(const Mapa& m);

void conectarLugares(Mapa& m, int a, int b, bool conectar);
bool estanConectados(const Mapa& m, int a, int b);

int listarVecinos(const Mapa& m, int idLugar, int vecinos[]);

int elegirDestino(const Mapa& m, int idActual);

void agregarItem(int idPartida, int idItem, int cantidad);

bool guardarJuego(Partida& p, Personaje grupo[], int cantidad);

int explorar(Partida& p, Personaje grupo[], int cantidad);

int viajar(const Mapa& m, Partida& p, Personaje grupo[], int cantidad);

#endif
