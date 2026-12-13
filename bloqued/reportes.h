#ifndef REPORTES_H
#define REPORTES_H

// reportes.h - los 5 reportes (Persona D)

void menuReportes(int idPartida);       // SIN_ID si no hay partida cargada

void reporteRanking();                  // 1. burbuja
void reporteInventario(int idPartida);  // 2. seleccion
void reporteBestiario();                // 3. burbuja
void reporteBuscarItem();               // 4. busqueda secuencial
void reporteBuscarEnemigo();            // 5. busqueda binaria

#endif
