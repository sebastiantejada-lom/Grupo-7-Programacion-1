#include "datos_iniciales.h"
#include "archivos.h"

// ============================================================
//  Ayudantes: cada uno crea UN registro y lo guarda.
//  Como los ids se asignan solos, el ORDEN en que se crean importa:
//  tiene que coincidir con las constantes de datos_iniciales.h.
// ============================================================

void agregarHabilidadInicial(const char nombre[], int costoPP, int poder, const char tipo[]) {
    Habilidad h;
    copiarTexto(h.nombre, sizeof(h.nombre), nombre);
    h.costoPP = costoPP;
    h.poder = poder;
    copiarTexto(h.tipo, sizeof(h.tipo), tipo);
    crearHabilidad(h);
}

void agregarItemInicial(const char nombre[], const char efecto[], int valor, int precio) {
    Item it;
    copiarTexto(it.nombre, sizeof(it.nombre), nombre);
    copiarTexto(it.efecto, sizeof(it.efecto), efecto);
    it.valor = valor;
    it.precio = precio;
    crearItem(it);
}

void agregarEnemigoInicial(const char nombre[], int hp, int ataque, int defensa,
                           int expDa, int monedasDa, int idItemDrop) {
    Enemigo e;
    copiarTexto(e.nombre, sizeof(e.nombre), nombre);
    e.hp = hp;
    e.ataque = ataque;
    e.defensa = defensa;
    e.expDa = expDa;
    e.monedasDa = monedasDa;
    e.idItemDrop = idItemDrop;
    crearEnemigo(e);
}

void agregarLugarInicial(const char nombre[], int peligro, int enemigo1, int enemigo2, int enemigo3, bool tienda) {
    Lugar l;
    copiarTexto(l.nombre, sizeof(l.nombre), nombre);
    l.nivelPeligro = peligro;
    l.idEnemigos[0] = enemigo1;
    l.idEnemigos[1] = enemigo2;
    l.idEnemigos[2] = enemigo3;
    l.tieneTienda = tienda;
    crearLugar(l);
}

void agregarNPCInicial(int idLugar, const char nombre[], const char dialogo[], int idItemRegalo) {
    NPC n;
    n.idLugar = idLugar;
    copiarTexto(n.nombre, sizeof(n.nombre), nombre);
    copiarTexto(n.dialogo, sizeof(n.dialogo), dialogo);
    n.idItemRegalo = idItemRegalo;
    crearNPC(n);
}

// ============================================================
//  El mundo por defecto
// ============================================================

void cargarDatosIniciales() {
    if (contarRegistros(ARCH_LUGARES, sizeof(Lugar)) > 0) return;   // ya esta cargado

    // Habilidades          nombre             PP  poder  tipo
    agregarHabilidadInicial("Grito de Cholita", 6, 25, "DANIO");
    agregarHabilidadInicial("Ch'alla",          8, 20, "CURA");
    agregarHabilidadInicial("Soroche",          7,  3, "ESTADO");     // poder = turnos que dura
    agregarHabilidadInicial("Bocinazo",         5, 15, "DANIO");

    // Items                nombre               efecto     valor precio
    agregarItemInicial("Salteña",           "CURA_HP", 30, 10);
    agregarItemInicial("Api con pastel",    "CURA_PP", 15,  6);
    agregarItemInicial("Mate de coca",      "BUFF",     3,  4);
    agregarItemInicial("Sándwich de chola", "CURA_HP", 60, 20);

    // Enemigos             nombre                  hp  atq def exp mon  drop
    agregarEnemigoInicial("Perro callejero",      30,  8,  2, 10,  3, SIN_ID);
    agregarEnemigoInicial("Minibusero enojado",   45, 11,  4, 18,  8, ITEM_MATE_DE_COCA);
    agregarEnemigoInicial("Cobrador ¡hay sitio!", 40, 10,  3, 15, 10, ITEM_API_CON_PASTEL);
    agregarEnemigoInicial("Bloqueo humano",       60,  9,  8, 22,  6, SIN_ID);
    agregarEnemigoInicial("Kharisiri",           120, 18,  8, 80, 40, ITEM_SANDWICH_DE_CHOLA);
    agregarEnemigoInicial("El Examen Final",     300, 25, 12,  0,  0, SIN_ID);

    // Lugares              nombre                     peligro  enemigo1              enemigo2            enemigo3            tienda
    agregarLugarInicial("Plaza Murillo",            1, ENEMIGO_PERRO,        ENEMIGO_BLOQUEO,    SIN_ID,             true);
    agregarLugarInicial("Mercado Lanza",            2, ENEMIGO_PERRO,        ENEMIGO_COBRADOR,   ENEMIGO_MINIBUSERO, true);
    agregarLugarInicial("Estación del Teleférico",  2, ENEMIGO_MINIBUSERO,   ENEMIGO_COBRADOR,   ENEMIGO_BLOQUEO,    true);
    agregarLugarInicial("Valle de la Luna",         3, ENEMIGO_PERRO,        ENEMIGO_MINIBUSERO, ENEMIGO_BLOQUEO,    true);
    agregarLugarInicial("Mina del Tío",             4, ENEMIGO_KHARISIRI,    ENEMIGO_BLOQUEO,    SIN_ID,             false);
    agregarLugarInicial("UCB",                      5, ENEMIGO_EXAMEN_FINAL, SIN_ID,             SIN_ID,             false);

    // NPCs                 lugar                  nombre                dialogo                                                                       regalo
    agregarNPCInicial(LUGAR_MERCADO_LANZA, "Doña Remedios",
                      "¡Caserito! Lleve una salteñita, que con la panza vacía no se rinde un examen.", ITEM_SALTENA);
    agregarNPCInicial(LUGAR_TELEFERICO, "Guía del teleférico",
                      "Dicen que en la Mina del Tío anda el Kharisiri. Yo de ahí no paso, joven.", SIN_ID);
    agregarNPCInicial(LUGAR_VALLE_LUNA, "Yatiri del Valle",
                      "El Tío cobra con una ch'alla, joven. Llévese este mate para el soroche.", ITEM_MATE_DE_COCA);
    agregarNPCInicial(LUGAR_UCB, "Guardia de la UCB",
                      "El examen ya empezó... pero para ti todavía hay tiempo. ¡Suerte!", SIN_ID);
}

// ============================================================
//  Partida nueva
// ============================================================

void agregarHeroeInicial(int idPartida, const char nombre[], int hp, int pp,
                         int ataque, int defensa, int velocidad, int habilidad1, int habilidad2) {
    Personaje h;
    h.idPartida = idPartida;
    copiarTexto(h.nombre, sizeof(h.nombre), nombre);
    h.nivel = 1;
    h.exp = 0;
    h.hp = hp;
    h.hpMax = hp;
    h.pp = pp;
    h.ppMax = pp;
    h.ataque = ataque;
    h.defensa = defensa;
    h.velocidad = velocidad;
    h.idHabilidades[0] = habilidad1;
    h.idHabilidades[1] = habilidad2;
    h.idHabilidades[2] = SIN_ID;
    h.idHabilidades[3] = SIN_ID;
    crearPersonaje(h);
}

void darItemInicial(int idPartida, int idItem, int cantidad) {
    Inventario inv;
    inv.idPartida = idPartida;
    inv.idItem = idItem;
    inv.cantidad = cantidad;
    guardarInventario(inv);
}

int crearNuevaPartida(const char nombreJugador[]) {
    Partida p;
    copiarTexto(p.nombreJugador, sizeof(p.nombreJugador), nombreJugador);
    p.idLugarActual = LUGAR_PLAZA_MURILLO;
    p.monedas = 20;
    p.pasos = 0;
    p.combatesGanados = 0;
    p.ultimoGuardado = fechaActual();

    int idPartida = crearPartida(p);
    if (idPartida == -1) return -1;

    // Los 3 heroes          nombre              hp  pp  atq def vel  habilidad1          habilidad2
    agregarHeroeInicial(idPartida, "Estudiante",        60, 25, 10, 6,  8, HAB_BOCINAZO,      HAB_SOROCHE);
    agregarHeroeInicial(idPartida, "Cholita Luchadora", 75, 15, 16, 7,  6, HAB_GRITO_CHOLITA, HAB_BOCINAZO);
    agregarHeroeInicial(idPartida, "Ekeko",             55, 35,  7, 5, 10, HAB_CHALLA,        HAB_SOROCHE);

    // Inventario inicial
    darItemInicial(idPartida, ITEM_SALTENA, 2);
    darItemInicial(idPartida, ITEM_MATE_DE_COCA, 1);

    return idPartida;
}
