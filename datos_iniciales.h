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

enum IdHabilidad {
    HAB_GRITO_CHOLITA = 1,
    HAB_CHALLA,
    HAB_SOROCHE,
    HAB_BOCINAZO
};

enum IdItem {
    ITEM_SALTENA = 1,
    ITEM_API_CON_PASTEL,
    ITEM_MATE_DE_COCA,
    ITEM_SANDWICH_DE_CHOLA
};

enum IdEnemigo {
    ENEMIGO_PERRO = 1,
    ENEMIGO_MINIBUSERO,
    ENEMIGO_COBRADOR,
    ENEMIGO_BLOQUEO,
    ENEMIGO_KHARISIRI,          // jefe intermedio
    ENEMIGO_EXAMEN_FINAL        // jefe final
};

enum IdLugar {
    LUGAR_PLAZA_MURILLO = 1,    // aqui empieza toda partida nueva
    LUGAR_MERCADO_LANZA,
    LUGAR_TELEFERICO,
    LUGAR_VALLE_LUNA,
    LUGAR_MINA_TIO,
    LUGAR_UCB                   // destino final
};

// Carga habilidades, items, enemigos, lugares y NPCs por defecto.
// Si ya estan cargados no hace nada, asi que se puede llamar siempre al iniciar el programa.
// (Para volver a empezar de cero: borrar los .dat.)
void cargarDatosIniciales();

// Crea un slot nuevo: la partida en la Plaza Murillo con 20 monedas, los 3 heroes
// y un inventario inicial. Devuelve el id de la partida (-1 si fallo).
int crearNuevaPartida(const char* nombreJugador);

#endif
