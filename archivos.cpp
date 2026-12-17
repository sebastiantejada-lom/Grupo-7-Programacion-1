#include "archivos.h"

#include <fstream>
#include <ctime>

using namespace std;

// Funciones que sirven para todas las structs.
// El registro numero pos empieza en el byte pos * tamano.
// dato es la struct vista como bytes, se llama con (char*)&miStruct

int contarRegistros(const char archivo[], int tamano) {
    int cantidad = 0;
    ifstream in(archivo, ios::binary | ios::ate);   // ate: empieza al final del archivo
    if (in) {
        int bytes = in.tellg();
        cantidad = bytes / tamano;
    }
    return cantidad;
}

void agregarRegistro(const char archivo[], char dato[], int tamano) {
    ofstream out(archivo, ios::binary | ios::app);  // app: escribe al final y crea el archivo si no existe
    out.write(dato, tamano);
}

bool leerRegistro(const char archivo[], int pos, char dato[], int tamano) {
    bool existe = pos >= 0 && pos < contarRegistros(archivo, tamano);
    if (existe) {
        ifstream in(archivo, ios::binary);
        in.seekg(pos * tamano);
        in.read(dato, tamano);
    }
    return existe;
}

bool escribirRegistro(const char archivo[], int pos, char dato[], int tamano) {
    bool existe = pos >= 0 && pos < contarRegistros(archivo, tamano);
    if (existe) {
        fstream f(archivo, ios::in | ios::out | ios::binary);   // sin trunc para no borrar el resto
        f.seekp(pos * tamano);
        f.write(dato, tamano);
    }
    return existe;
}

// Utilidades

void copiarTexto(char destino[], int tam, const char origen[]) {
    int i = 0;
    while (i < tam - 1 && origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }
    while (i < tam) {
        destino[i] = '\0';
        i++;
    }
}

Fecha fechaActual() {
    time_t t = time(0);
    tm* ahora = localtime(&t);

    Fecha f;
    f.dia = ahora->tm_mday;
    f.mes = ahora->tm_mon + 1;
    f.anio = ahora->tm_year + 1900;
    return f;
}

// Item
// Las demas structs funcionan igual, solo cambia el archivo y el tipo.

int crearItem(Item& it) {
    it.id = contarRegistros(ARCH_ITEMS, sizeof(Item)) + 1;
    it.activo = true;
    agregarRegistro(ARCH_ITEMS, (char*)&it, sizeof(Item));
    return it.id;
}

bool leerItem(int id, Item& it) {
    return leerRegistro(ARCH_ITEMS, id - 1, (char*)&it, sizeof(Item)) && it.activo;
}

bool actualizarItem(const Item& it) {
    return escribirRegistro(ARCH_ITEMS, it.id - 1, (char*)&it, sizeof(Item));
}

bool borrarItem(int id) {
    Item it;
    bool ok = leerItem(id, it);
    if (ok) {
        it.activo = false;
        ok = actualizarItem(it);
    }
    return ok;
}

int listarItems(Item lista[], int maximo) {
    int total = contarRegistros(ARCH_ITEMS, sizeof(Item));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Item it;
        leerRegistro(ARCH_ITEMS, i, (char*)&it, sizeof(Item));
        if (it.activo) {
            lista[cantidad] = it;
            cantidad++;
        }
    }
    return cantidad;
}

// Habilidad

int crearHabilidad(Habilidad& h) {
    h.id = contarRegistros(ARCH_HABILIDADES, sizeof(Habilidad)) + 1;
    h.activo = true;
    agregarRegistro(ARCH_HABILIDADES, (char*)&h, sizeof(Habilidad));
    return h.id;
}

bool leerHabilidad(int id, Habilidad& h) {
    return leerRegistro(ARCH_HABILIDADES, id - 1, (char*)&h, sizeof(Habilidad)) && h.activo;
}

bool actualizarHabilidad(const Habilidad& h) {
    return escribirRegistro(ARCH_HABILIDADES, h.id - 1, (char*)&h, sizeof(Habilidad));
}

bool borrarHabilidad(int id) {
    Habilidad h;
    bool ok = leerHabilidad(id, h);
    if (ok) {
        h.activo = false;
        ok = actualizarHabilidad(h);
    }
    return ok;
}

int listarHabilidades(Habilidad lista[], int maximo) {
    int total = contarRegistros(ARCH_HABILIDADES, sizeof(Habilidad));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Habilidad h;
        leerRegistro(ARCH_HABILIDADES, i, (char*)&h, sizeof(Habilidad));
        if (h.activo) {
            lista[cantidad] = h;
            cantidad++;
        }
    }
    return cantidad;
}

// Enemigo

int crearEnemigo(Enemigo& e) {
    e.id = contarRegistros(ARCH_ENEMIGOS, sizeof(Enemigo)) + 1;
    e.activo = true;
    agregarRegistro(ARCH_ENEMIGOS, (char*)&e, sizeof(Enemigo));
    return e.id;
}

bool leerEnemigo(int id, Enemigo& e) {
    return leerRegistro(ARCH_ENEMIGOS, id - 1, (char*)&e, sizeof(Enemigo)) && e.activo;
}

bool actualizarEnemigo(const Enemigo& e) {
    return escribirRegistro(ARCH_ENEMIGOS, e.id - 1, (char*)&e, sizeof(Enemigo));
}

bool borrarEnemigo(int id) {
    Enemigo e;
    bool ok = leerEnemigo(id, e);
    if (ok) {
        e.activo = false;
        ok = actualizarEnemigo(e);
    }
    return ok;
}

int listarEnemigos(Enemigo lista[], int maximo) {
    int total = contarRegistros(ARCH_ENEMIGOS, sizeof(Enemigo));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Enemigo e;
        leerRegistro(ARCH_ENEMIGOS, i, (char*)&e, sizeof(Enemigo));
        if (e.activo) {
            lista[cantidad] = e;
            cantidad++;
        }
    }
    return cantidad;
}

// Lugar

int crearLugar(Lugar& l) {
    l.id = contarRegistros(ARCH_LUGARES, sizeof(Lugar)) + 1;
    l.activo = true;
    agregarRegistro(ARCH_LUGARES, (char*)&l, sizeof(Lugar));
    return l.id;
}

bool leerLugar(int id, Lugar& l) {
    return leerRegistro(ARCH_LUGARES, id - 1, (char*)&l, sizeof(Lugar)) && l.activo;
}

bool actualizarLugar(const Lugar& l) {
    return escribirRegistro(ARCH_LUGARES, l.id - 1, (char*)&l, sizeof(Lugar));
}

bool borrarLugar(int id) {
    Lugar l;
    bool ok = leerLugar(id, l);
    if (ok) {
        l.activo = false;
        ok = actualizarLugar(l);
    }
    return ok;
}

int listarLugares(Lugar lista[], int maximo) {
    int total = contarRegistros(ARCH_LUGARES, sizeof(Lugar));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Lugar l;
        leerRegistro(ARCH_LUGARES, i, (char*)&l, sizeof(Lugar));
        if (l.activo) {
            lista[cantidad] = l;
            cantidad++;
        }
    }
    return cantidad;
}

// NPC

int crearNPC(NPC& n) {
    n.id = contarRegistros(ARCH_NPCS, sizeof(NPC)) + 1;
    n.activo = true;
    agregarRegistro(ARCH_NPCS, (char*)&n, sizeof(NPC));
    return n.id;
}

bool leerNPC(int id, NPC& n) {
    return leerRegistro(ARCH_NPCS, id - 1, (char*)&n, sizeof(NPC)) && n.activo;
}

bool actualizarNPC(const NPC& n) {
    return escribirRegistro(ARCH_NPCS, n.id - 1, (char*)&n, sizeof(NPC));
}

bool borrarNPC(int id) {
    NPC n;
    bool ok = leerNPC(id, n);
    if (ok) {
        n.activo = false;
        ok = actualizarNPC(n);
    }
    return ok;
}

int listarNPCs(NPC lista[], int maximo) {
    int total = contarRegistros(ARCH_NPCS, sizeof(NPC));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        NPC n;
        leerRegistro(ARCH_NPCS, i, (char*)&n, sizeof(NPC));
        if (n.activo) {
            lista[cantidad] = n;
            cantidad++;
        }
    }
    return cantidad;
}

int listarNPCsDeLugar(int idLugar, NPC lista[], int maximo) {
    int total = contarRegistros(ARCH_NPCS, sizeof(NPC));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        NPC n;
        leerRegistro(ARCH_NPCS, i, (char*)&n, sizeof(NPC));
        if (n.activo && n.idLugar == idLugar) {
            lista[cantidad] = n;
            cantidad++;
        }
    }
    return cantidad;
}

// Personaje

int crearPersonaje(Personaje& p) {
    p.id = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje)) + 1;
    p.activo = true;
    agregarRegistro(ARCH_PERSONAJES, (char*)&p, sizeof(Personaje));
    return p.id;
}

bool leerPersonaje(int id, Personaje& p) {
    return leerRegistro(ARCH_PERSONAJES, id - 1, (char*)&p, sizeof(Personaje)) && p.activo;
}

bool actualizarPersonaje(const Personaje& p) {
    return escribirRegistro(ARCH_PERSONAJES, p.id - 1, (char*)&p, sizeof(Personaje));
}

bool borrarPersonaje(int id) {
    Personaje p;
    bool ok = leerPersonaje(id, p);
    if (ok) {
        p.activo = false;
        ok = actualizarPersonaje(p);
    }
    return ok;
}

int listarPersonajes(Personaje lista[], int maximo) {
    int total = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Personaje p;
        leerRegistro(ARCH_PERSONAJES, i, (char*)&p, sizeof(Personaje));
        if (p.activo) {
            lista[cantidad] = p;
            cantidad++;
        }
    }
    return cantidad;
}

int listarPersonajesDePartida(int idPartida, Personaje grupo[], int maximo) {
    int total = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Personaje p;
        leerRegistro(ARCH_PERSONAJES, i, (char*)&p, sizeof(Personaje));
        if (p.activo && p.idPartida == idPartida) {
            grupo[cantidad] = p;
            cantidad++;
        }
    }
    return cantidad;
}

// Partida

int crearPartida(Partida& p) {
    p.id = contarRegistros(ARCH_PARTIDAS, sizeof(Partida)) + 1;
    p.activo = true;
    agregarRegistro(ARCH_PARTIDAS, (char*)&p, sizeof(Partida));
    return p.id;
}

bool leerPartida(int id, Partida& p) {
    return leerRegistro(ARCH_PARTIDAS, id - 1, (char*)&p, sizeof(Partida)) && p.activo;
}

bool actualizarPartida(const Partida& p) {
    return escribirRegistro(ARCH_PARTIDAS, p.id - 1, (char*)&p, sizeof(Partida));
}

bool borrarPartida(int id) {
    Partida p;
    bool ok = leerPartida(id, p);
    if (ok) {
        p.activo = false;
        actualizarPartida(p);

        // tambien se borran los personajes de esta partida y su inventario
        int total = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje));
        for (int i = 0; i < total; i++) {
            Personaje h;
            leerRegistro(ARCH_PERSONAJES, i, (char*)&h, sizeof(Personaje));
            if (h.activo && h.idPartida == id) {
                h.activo = false;
                escribirRegistro(ARCH_PERSONAJES, i, (char*)&h, sizeof(Personaje));
            }
        }
        borrarInventarioDePartida(id);
    }
    return ok;
}

int listarPartidas(Partida lista[], int maximo) {
    int total = contarRegistros(ARCH_PARTIDAS, sizeof(Partida));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Partida p;
        leerRegistro(ARCH_PARTIDAS, i, (char*)&p, sizeof(Partida));
        if (p.activo) {
            lista[cantidad] = p;
            cantidad++;
        }
    }
    return cantidad;
}

// Inventario
// No tiene id, asi que se busca recorriendo el archivo.
// Para "borrar" un item se deja la cantidad en 0.

// devuelve la posicion del registro (idPartida, idItem) o -1 si no esta
int posicionInventarioEnArchivo(int idPartida, int idItem) {
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    int pos = -1;
    int i = 0;
    while (i < total && pos == -1) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, (char*)&inv, sizeof(Inventario));
        if (inv.idPartida == idPartida && inv.idItem == idItem) {
            pos = i;
        }
        i++;
    }
    return pos;
}

bool leerInventario(int idPartida, int idItem, Inventario& inv) {
    bool tiene = false;
    int pos = posicionInventarioEnArchivo(idPartida, idItem);
    if (pos != -1) {
        leerRegistro(ARCH_INVENTARIO, pos, (char*)&inv, sizeof(Inventario));
        tiene = inv.cantidad > 0;
    }
    return tiene;
}

bool guardarInventario(const Inventario& inv) {
    bool ok;
    int pos = posicionInventarioEnArchivo(inv.idPartida, inv.idItem);
    if (pos == -1) {
        agregarRegistro(ARCH_INVENTARIO, (char*)&inv, sizeof(Inventario));
        ok = true;
    } else {
        ok = escribirRegistro(ARCH_INVENTARIO, pos, (char*)&inv, sizeof(Inventario));
    }
    return ok;
}

int listarInventarioDePartida(int idPartida, Inventario lista[], int maximo) {
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    int cantidad = 0;
    for (int i = 0; i < total && cantidad < maximo; i++) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, (char*)&inv, sizeof(Inventario));
        if (inv.idPartida == idPartida && inv.cantidad > 0) {
            lista[cantidad] = inv;
            cantidad++;
        }
    }
    return cantidad;
}

void borrarInventarioDePartida(int idPartida) {
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    for (int i = 0; i < total; i++) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, (char*)&inv, sizeof(Inventario));
        if (inv.idPartida == idPartida) {
            inv.cantidad = 0;
            escribirRegistro(ARCH_INVENTARIO, i, (char*)&inv, sizeof(Inventario));
        }
    }
}

// Guardar y cargar una partida completa

bool guardarProgreso(Partida& p, Personaje grupo[], int cantidad) {
    p.ultimoGuardado = fechaActual();
    bool ok = actualizarPartida(p);
    for (int i = 0; i < cantidad; i++) {
        if (!actualizarPersonaje(grupo[i])) {
            ok = false;
        }
    }
    return ok;
}

int cargarProgreso(int idPartida, Partida& p, Personaje grupo[], int maximo) {
    int cantidad = 0;
    if (leerPartida(idPartida, p)) {
        cantidad = listarPersonajesDePartida(idPartida, grupo, maximo);
    }
    return cantidad;
}
