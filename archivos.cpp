#include "archivos.h"

#include <fstream>
#include <cstring>
#include <ctime>

using namespace std;

// ============================================================
//  PARTE 1: cuatro funciones de apoyo (sirven para TODAS las structs)
//  El registro numero 'pos' empieza en el byte  pos * tamano.
// ============================================================

// Cuantos registros hay = bytes del archivo / bytes de cada registro
int contarRegistros(const char* archivo, int tamano) {
    ifstream in(archivo, ios::binary | ios::ate);   // ate = empezar al final
    if (!in) return 0;                              // el archivo no existe
    return (int)in.tellg() / tamano;
}

// Agrega un registro al final del archivo (ios::app lo crea si no existe)
static void agregarRegistro(const char* archivo, const void* dato, int tamano) {
    ofstream out(archivo, ios::binary | ios::app);
    out.write((const char*)dato, tamano);
}

// Lee el registro que esta en la posicion 'pos'
static bool leerRegistro(const char* archivo, int pos, void* dato, int tamano) {
    if (pos < 0 || pos >= contarRegistros(archivo, tamano)) return false;
    ifstream in(archivo, ios::binary);
    in.seekg(pos * tamano);
    in.read((char*)dato, tamano);
    return true;
}

// Reemplaza el registro que esta en la posicion 'pos'
static bool escribirRegistro(const char* archivo, int pos, const void* dato, int tamano) {
    if (pos < 0 || pos >= contarRegistros(archivo, tamano)) return false;
    fstream f(archivo, ios::in | ios::out | ios::binary);   // sin trunc: no borra el resto
    f.seekp(pos * tamano);
    f.write((const char*)dato, tamano);
    return true;
}

// ============================================================
//  PARTE 2: utilidades
// ============================================================

void copiarTexto(char* destino, int tam, const char* origen) {
    strncpy(destino, origen, tam - 1);
    destino[tam - 1] = '\0';        // siempre terminar el texto
}

Fecha fechaActual() {
    time_t t = time(NULL);
    tm* ahora = localtime(&t);
    Fecha f;
    f.dia = ahora->tm_mday;
    f.mes = ahora->tm_mon + 1;
    f.anio = ahora->tm_year + 1900;
    return f;
}

// ============================================================
//  PARTE 3: CRUD de cada struct
//  Todas son iguales: solo cambia el archivo y el tipo.
//  Si entiendes Item, entiendes todas.
// ============================================================

// ---------- Item ----------
int crearItem(Item& it) {
    it.id = contarRegistros(ARCH_ITEMS, sizeof(Item)) + 1;   // el siguiente id
    it.activo = true;
    agregarRegistro(ARCH_ITEMS, &it, sizeof(Item));
    return it.id;
}

bool leerItem(int id, Item& it) {
    if (!leerRegistro(ARCH_ITEMS, id - 1, &it, sizeof(Item))) return false;
    return it.activo;                                        // borrado = como si no existiera
}

bool actualizarItem(const Item& it) {
    return escribirRegistro(ARCH_ITEMS, it.id - 1, &it, sizeof(Item));
}

bool borrarItem(int id) {
    Item it;
    if (!leerItem(id, it)) return false;
    it.activo = false;
    return actualizarItem(it);
}

vector<Item> listarItems() {
    vector<Item> lista;
    int total = contarRegistros(ARCH_ITEMS, sizeof(Item));
    for (int i = 0; i < total; i++) {
        Item it;
        leerRegistro(ARCH_ITEMS, i, &it, sizeof(Item));
        if (it.activo) lista.push_back(it);
    }
    return lista;
}

// ---------- Habilidad ----------
int crearHabilidad(Habilidad& h) {
    h.id = contarRegistros(ARCH_HABILIDADES, sizeof(Habilidad)) + 1;
    h.activo = true;
    agregarRegistro(ARCH_HABILIDADES, &h, sizeof(Habilidad));
    return h.id;
}

bool leerHabilidad(int id, Habilidad& h) {
    if (!leerRegistro(ARCH_HABILIDADES, id - 1, &h, sizeof(Habilidad))) return false;
    return h.activo;
}

bool actualizarHabilidad(const Habilidad& h) {
    return escribirRegistro(ARCH_HABILIDADES, h.id - 1, &h, sizeof(Habilidad));
}

bool borrarHabilidad(int id) {
    Habilidad h;
    if (!leerHabilidad(id, h)) return false;
    h.activo = false;
    return actualizarHabilidad(h);
}

vector<Habilidad> listarHabilidades() {
    vector<Habilidad> lista;
    int total = contarRegistros(ARCH_HABILIDADES, sizeof(Habilidad));
    for (int i = 0; i < total; i++) {
        Habilidad h;
        leerRegistro(ARCH_HABILIDADES, i, &h, sizeof(Habilidad));
        if (h.activo) lista.push_back(h);
    }
    return lista;
}

// ---------- Enemigo ----------
int crearEnemigo(Enemigo& e) {
    e.id = contarRegistros(ARCH_ENEMIGOS, sizeof(Enemigo)) + 1;
    e.activo = true;
    agregarRegistro(ARCH_ENEMIGOS, &e, sizeof(Enemigo));
    return e.id;
}

bool leerEnemigo(int id, Enemigo& e) {
    if (!leerRegistro(ARCH_ENEMIGOS, id - 1, &e, sizeof(Enemigo))) return false;
    return e.activo;
}

bool actualizarEnemigo(const Enemigo& e) {
    return escribirRegistro(ARCH_ENEMIGOS, e.id - 1, &e, sizeof(Enemigo));
}

bool borrarEnemigo(int id) {
    Enemigo e;
    if (!leerEnemigo(id, e)) return false;
    e.activo = false;
    return actualizarEnemigo(e);
}

vector<Enemigo> listarEnemigos() {
    vector<Enemigo> lista;
    int total = contarRegistros(ARCH_ENEMIGOS, sizeof(Enemigo));
    for (int i = 0; i < total; i++) {
        Enemigo e;
        leerRegistro(ARCH_ENEMIGOS, i, &e, sizeof(Enemigo));
        if (e.activo) lista.push_back(e);
    }
    return lista;
}

// ---------- Lugar ----------
int crearLugar(Lugar& l) {
    l.id = contarRegistros(ARCH_LUGARES, sizeof(Lugar)) + 1;
    l.activo = true;
    agregarRegistro(ARCH_LUGARES, &l, sizeof(Lugar));
    return l.id;
}

bool leerLugar(int id, Lugar& l) {
    if (!leerRegistro(ARCH_LUGARES, id - 1, &l, sizeof(Lugar))) return false;
    return l.activo;
}

bool actualizarLugar(const Lugar& l) {
    return escribirRegistro(ARCH_LUGARES, l.id - 1, &l, sizeof(Lugar));
}

bool borrarLugar(int id) {
    Lugar l;
    if (!leerLugar(id, l)) return false;
    l.activo = false;
    return actualizarLugar(l);
}

vector<Lugar> listarLugares() {
    vector<Lugar> lista;
    int total = contarRegistros(ARCH_LUGARES, sizeof(Lugar));
    for (int i = 0; i < total; i++) {
        Lugar l;
        leerRegistro(ARCH_LUGARES, i, &l, sizeof(Lugar));
        if (l.activo) lista.push_back(l);
    }
    return lista;
}

// ---------- NPC ----------
int crearNPC(NPC& n) {
    n.id = contarRegistros(ARCH_NPCS, sizeof(NPC)) + 1;
    n.activo = true;
    agregarRegistro(ARCH_NPCS, &n, sizeof(NPC));
    return n.id;
}

bool leerNPC(int id, NPC& n) {
    if (!leerRegistro(ARCH_NPCS, id - 1, &n, sizeof(NPC))) return false;
    return n.activo;
}

bool actualizarNPC(const NPC& n) {
    return escribirRegistro(ARCH_NPCS, n.id - 1, &n, sizeof(NPC));
}

bool borrarNPC(int id) {
    NPC n;
    if (!leerNPC(id, n)) return false;
    n.activo = false;
    return actualizarNPC(n);
}

vector<NPC> listarNPCs() {
    vector<NPC> lista;
    int total = contarRegistros(ARCH_NPCS, sizeof(NPC));
    for (int i = 0; i < total; i++) {
        NPC n;
        leerRegistro(ARCH_NPCS, i, &n, sizeof(NPC));
        if (n.activo) lista.push_back(n);
    }
    return lista;
}

vector<NPC> listarNPCsDeLugar(int idLugar) {
    vector<NPC> todos = listarNPCs();
    vector<NPC> delLugar;
    for (size_t i = 0; i < todos.size(); i++) {
        if (todos[i].idLugar == idLugar) delLugar.push_back(todos[i]);
    }
    return delLugar;
}

// ---------- Personaje ----------
int crearPersonaje(Personaje& p) {
    p.id = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje)) + 1;
    p.activo = true;
    agregarRegistro(ARCH_PERSONAJES, &p, sizeof(Personaje));
    return p.id;
}

bool leerPersonaje(int id, Personaje& p) {
    if (!leerRegistro(ARCH_PERSONAJES, id - 1, &p, sizeof(Personaje))) return false;
    return p.activo;
}

bool actualizarPersonaje(const Personaje& p) {
    return escribirRegistro(ARCH_PERSONAJES, p.id - 1, &p, sizeof(Personaje));
}

bool borrarPersonaje(int id) {
    Personaje p;
    if (!leerPersonaje(id, p)) return false;
    p.activo = false;
    return actualizarPersonaje(p);
}

vector<Personaje> listarPersonajes() {
    vector<Personaje> lista;
    int total = contarRegistros(ARCH_PERSONAJES, sizeof(Personaje));
    for (int i = 0; i < total; i++) {
        Personaje p;
        leerRegistro(ARCH_PERSONAJES, i, &p, sizeof(Personaje));
        if (p.activo) lista.push_back(p);
    }
    return lista;
}

vector<Personaje> listarPersonajesDePartida(int idPartida) {
    vector<Personaje> todos = listarPersonajes();
    vector<Personaje> grupo;
    for (size_t i = 0; i < todos.size(); i++) {
        if (todos[i].idPartida == idPartida) grupo.push_back(todos[i]);
    }
    return grupo;
}

// ---------- Partida ----------
int crearPartida(Partida& p) {
    p.id = contarRegistros(ARCH_PARTIDAS, sizeof(Partida)) + 1;
    p.activo = true;
    agregarRegistro(ARCH_PARTIDAS, &p, sizeof(Partida));
    return p.id;
}

bool leerPartida(int id, Partida& p) {
    if (!leerRegistro(ARCH_PARTIDAS, id - 1, &p, sizeof(Partida))) return false;
    return p.activo;
}

bool actualizarPartida(const Partida& p) {
    return escribirRegistro(ARCH_PARTIDAS, p.id - 1, &p, sizeof(Partida));
}

bool borrarPartida(int id) {
    Partida p;
    if (!leerPartida(id, p)) return false;
    p.activo = false;
    actualizarPartida(p);

    // Sin partida no tiene sentido que queden su grupo ni su inventario
    vector<Personaje> grupo = listarPersonajesDePartida(id);
    for (size_t i = 0; i < grupo.size(); i++) {
        borrarPersonaje(grupo[i].id);
    }
    borrarInventarioDePartida(id);
    return true;
}

vector<Partida> listarPartidas() {
    vector<Partida> lista;
    int total = contarRegistros(ARCH_PARTIDAS, sizeof(Partida));
    for (int i = 0; i < total; i++) {
        Partida p;
        leerRegistro(ARCH_PARTIDAS, i, &p, sizeof(Partida));
        if (p.activo) lista.push_back(p);
    }
    return lista;
}

// ============================================================
//  PARTE 4: Inventario
//  No tiene id, asi que se busca recorriendo el archivo.
//  "Borrar" = dejar la cantidad en 0.
// ============================================================

// Devuelve en que posicion esta el registro (idPartida, idItem), o -1
static int buscarInventario(int idPartida, int idItem) {
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    for (int i = 0; i < total; i++) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, &inv, sizeof(Inventario));
        if (inv.idPartida == idPartida && inv.idItem == idItem) return i;
    }
    return -1;
}

bool leerInventario(int idPartida, int idItem, Inventario& inv) {
    int pos = buscarInventario(idPartida, idItem);
    if (pos == -1) return false;
    leerRegistro(ARCH_INVENTARIO, pos, &inv, sizeof(Inventario));
    return inv.cantidad > 0;
}

bool guardarInventario(const Inventario& inv) {
    int pos = buscarInventario(inv.idPartida, inv.idItem);
    if (pos == -1) {
        agregarRegistro(ARCH_INVENTARIO, &inv, sizeof(Inventario));   // no existia: crear
        return true;
    }
    return escribirRegistro(ARCH_INVENTARIO, pos, &inv, sizeof(Inventario));   // ya existia: actualizar
}

vector<Inventario> listarInventarioDePartida(int idPartida) {
    vector<Inventario> lista;
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    for (int i = 0; i < total; i++) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, &inv, sizeof(Inventario));
        if (inv.idPartida == idPartida && inv.cantidad > 0) lista.push_back(inv);
    }
    return lista;
}

void borrarInventarioDePartida(int idPartida) {
    int total = contarRegistros(ARCH_INVENTARIO, sizeof(Inventario));
    for (int i = 0; i < total; i++) {
        Inventario inv;
        leerRegistro(ARCH_INVENTARIO, i, &inv, sizeof(Inventario));
        if (inv.idPartida == idPartida) {
            inv.cantidad = 0;
            escribirRegistro(ARCH_INVENTARIO, i, &inv, sizeof(Inventario));
        }
    }
}

// ============================================================
//  PARTE 5: guardar y cargar una partida completa
// ============================================================

bool guardarProgreso(Partida& p, const vector<Personaje>& grupo) {
    p.ultimoGuardado = fechaActual();
    bool ok = actualizarPartida(p);
    for (size_t i = 0; i < grupo.size(); i++) {
        if (!actualizarPersonaje(grupo[i])) ok = false;
    }
    return ok;
}

bool cargarProgreso(int idPartida, Partida& p, vector<Personaje>& grupo) {
    if (!leerPartida(idPartida, p)) return false;
    grupo = listarPersonajesDePartida(idPartida);
    return !grupo.empty();
}
