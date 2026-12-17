#ifndef DATOS_INICIALES_H
#define DATOS_INICIALES_H

// Datos del mundo por defecto y creacion de partidas nuevas.
// Los ids se asignan en el orden en que se crean (1, 2, 3...),
// por eso estas constantes siempre valen lo mismo. Usarlas en vez de numeros.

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
// Si ya estan cargados no hace nada.
void cargarDatosIniciales();

// Crea una partida nueva con sus 3 heroes y su inventario inicial.
// Devuelve el id de la partida (-1 si fallo).
int crearNuevaPartida(const char nombreJugador[]);

#endif
