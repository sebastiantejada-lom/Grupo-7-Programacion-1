#ifndef REPORTES_H
#define REPORTES_H

// reportes.h - reportes y consultas (Persona D)

void menuReportes(int idPartida);       // SIN_ID si no hay partida cargada

void reporteRanking();                  // 1. burbuja
void reporteInventario(int idPartida);  // 2. mochila
void reporteBestiario();                // 3. por mas derrotados (burbuja)
void reporteBuscarItem();               // 4. busqueda secuencial
void reporteBuscarEnemigo();            // 5. busqueda binaria
void reporteEstadisticasCombate();      // 6. promedio turnos, danio, V vs D
void reporteBuscarPartida();            // 7. buscar partida por ID o nombre

#endif