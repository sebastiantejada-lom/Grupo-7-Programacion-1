#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

// ============================================================
//  estructuras.h  -  EL CONTRATO DEL PROYECTO
//  Las 9 estructuras de "Rumbo a la U". Todos los modulos incluyen
//  este archivo, asi que NO se modifica sin avisar al grupo.
//
//  Se usan arreglos char[] para los textos porque estas structs
//  se guardan tal cual (bytes crudos) en los archivos binarios.
//  Si cambias un campo, los .dat viejos quedan incompatibles:
//  hay que borrarlos y volver a generarlos.
// ============================================================

// Valor para "no apunta a nada": ranuras de habilidad vacias,
// enemigo sin drop, NPC que no regala nada, hueco en idEnemigos[].
const int SIN_ID = -1;

struct Fecha {
    int dia, mes, anio;
};

struct Habilidad {              // el "PSI" del juego
    int id;
    char nombre[25];            // "Grito de Cholita", "Ch'alla", "Soroche"
    int costoPP;
    int poder;
    char tipo[12];              // DANIO, CURA, ESTADO
    bool activo;
};

struct Item {
    int id;
    char nombre[25];            // "Salteña", "Api con pastel", "Mate de coca"
    char efecto[12];            // CURA_HP, CURA_PP, BUFF
    int valor;
    int precio;
    bool activo;
};

struct Personaje {              // miembro del grupo
    int id;
    int idPartida;              // -> Partida
    char nombre[20];
    int nivel, exp;
    int hp, hpMax, pp, ppMax;
    int ataque, defensa, velocidad;
    int idHabilidades[4];       // -> Habilidad (SIN_ID si la ranura esta vacia)
    bool activo;
};

struct Enemigo {
    int id;
    char nombre[25];            // "Perro callejero", "Minibusero enojado", "Kharisiri"
    int hp, ataque, defensa;
    int expDa, monedasDa;
    int idItemDrop;             // -> Item (SIN_ID si no suelta nada)
    bool activo;
};

struct Lugar {
    int id;
    char nombre[30];            // "Plaza Murillo", "Mercado Lanza", "Mina del Tío"
    int nivelPeligro;
    int idEnemigos[3];          // -> Enemigo (SIN_ID si el hueco esta libre)
    bool tieneTienda;
    bool activo;
};

struct NPC {
    int id;
    int idLugar;                // -> Lugar
    char nombre[25];
    char dialogo[120];
    int idItemRegalo;           // -> Item (SIN_ID si no da nada)
    bool activo;
};

struct Partida {                // slot de guardado
    int id;
    char nombreJugador[25];
    int idLugarActual;          // -> Lugar
    int monedas;
    int pasos;                  // para el ranking
    int combatesGanados;
    Fecha ultimoGuardado;       // struct dentro de struct
    bool activo;
};

struct Inventario {             // relacion Partida <-> Item (sin id ni activo)
    int idPartida;              // -> Partida
    int idItem;                 // -> Item
    int cantidad;
};

#endif
