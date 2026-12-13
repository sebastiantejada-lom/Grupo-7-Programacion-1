#ifndef DATOS_INICIALES_H
#define DATOS_INICIALES_H

// ============================================================
//  datos_iniciales.h  (Persona A)
//  El mundo por defecto y la creacion de partidas nuevas.
//
//  Los ids se asignan solos en el orden en que se crean (1, 2, 3...),
//  asi que en el mundo por defecto siempre son estos. Usenlos en el
//  codigo en vez de escribir numeros (ej: ITEM_SALTENA, ENEMIGO_EXAMEN_FINAL).
// ============================================================

// Habilidades
const int HAB_GRITO_CHOLITA = 1;
const int HAB_CHALLA        = 2;
const int HAB_SOROCHE       = 3;
const int HAB_BOCINAZO      = 4;

// Items
const int ITEM_SALTENA           = 1;
const int ITEM_API_CON_PASTEL    = 2;
const int ITEM_MATE_DE_COCA      = 3;
const int ITEM_SANDWICH_DE_CHOLA = 4;

// Enemigos
const int ENEMIGO_PERRO        = 1;
const int ENEMIGO_MINIBUSERO   = 2;
const int ENEMIGO_COBRADOR     = 3;
const int ENEMIGO_BLOQUEO      = 4;
const int ENEMIGO_KHARISIRI    = 5;     // jefe intermedio
const int ENEMIGO_EXAMEN_FINAL = 6;     // jefe final

// Lugares
const int LUGAR_PLAZA_MURILLO = 1;      // aqui empieza toda partida nueva
const int LUGAR_MERCADO_LANZA = 2;
const int LUGAR_TELEFERICO    = 3;
const int LUGAR_VALLE_LUNA    = 4;
const int LUGAR_MINA_TIO      = 5;
const int LUGAR_UCB           = 6;      // destino final

// Carga habilidades, items, enemigos, lugares y NPCs por defecto.
// Si ya estan cargados no hace nada, asi que se puede llamar siempre al iniciar el programa.
// (Para volver a empezar de cero: borrar los .dat.)
void cargarDatosIniciales();

// Crea un slot nuevo: la partida en la Plaza Murillo con 20 monedas, los 3 heroes
// y un inventario inicial. Devuelve el id de la partida (-1 si fallo).
int crearNuevaPartida(const char nombreJugador[]);

#endif
