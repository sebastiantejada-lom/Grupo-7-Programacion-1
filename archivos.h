#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "estructuras.h"

// ============================================================
//  archivos.h  -  CRUD en archivos binarios (Persona A)
//
//  IDEA CLAVE: el id de cada registro empieza en 1 y sube de uno en uno.
//  Como NUNCA se borra nada del archivo (solo se pone activo = false),
//  el registro con id N siempre esta en la posicion N-1 del archivo.
//
//  Para cada struct hay 5 funciones:
//    crearX(x)            asigna x.id solo, lo guarda y devuelve el id (-1 si falla)
//    leerX(id, x)         true si existe y esta activo
//    actualizarX(x)       guarda los cambios de x (usa x.id para saber cual)
//    borrarX(id)          borrado logico: activo = false
//    listarX(lista, max)  llena el arreglo con los registros activos y
//                         devuelve CUANTOS puso (nunca mas de 'max')
//
//  Para listar se declara un arreglo y se pasa con su tamano:
//      Item lista[MAX_REGISTROS];
//      int cantidad = listarItems(lista, MAX_REGISTROS);
//      for (int i = 0; i < cantidad; i++) { ... lista[i] ... }
// ============================================================

const int MAX_REGISTROS = 200;      // tamano para los arreglos de los listar

// ---------- Nombres de los archivos ----------
const char ARCH_HABILIDADES[] = "habilidades.dat";
const char ARCH_ITEMS[]       = "items.dat";
const char ARCH_PERSONAJES[]  = "personajes.dat";
const char ARCH_ENEMIGOS[]    = "enemigos.dat";
const char ARCH_LUGARES[]     = "lugares.dat";
const char ARCH_NPCS[]        = "npcs.dat";
const char ARCH_PARTIDAS[]    = "partidas.dat";
const char ARCH_INVENTARIO[]  = "inventario.dat";

// ---------- Utilidades ----------
// Cuantos registros tiene un archivo (0 si no existe).
// Uso: contarRegistros(ARCH_ITEMS, sizeof(Item))
int contarRegistros(const char archivo[], int tamano);

// Copia texto a un char[] sin pasarse del tamano. Usar esto para llenar los textos de las structs:
//     copiarTexto(e.nombre, sizeof(e.nombre), "Perro callejero");
void copiarTexto(char destino[], int tam, const char origen[]);

// Fecha de hoy (para Partida.ultimoGuardado)
Fecha fechaActual();

// ---------- Funciones de apoyo (las usa archivos.cpp; los demas no las necesitan) ----------
void agregarRegistro(const char archivo[], char dato[], int tamano);
bool leerRegistro(const char archivo[], int pos, char dato[], int tamano);
bool escribirRegistro(const char archivo[], int pos, char dato[], int tamano);

// ---------- Partida ----------
int  crearPartida(Partida& p);
bool leerPartida(int id, Partida& p);
bool actualizarPartida(const Partida& p);
bool borrarPartida(int id);              // tambien borra sus personajes y su inventario
int  listarPartidas(Partida lista[], int maximo);

// ---------- Personaje ----------
int  crearPersonaje(Personaje& p);
bool leerPersonaje(int id, Personaje& p);
bool actualizarPersonaje(const Personaje& p);
bool borrarPersonaje(int id);
int  listarPersonajes(Personaje lista[], int maximo);
int  listarPersonajesDePartida(int idPartida, Personaje grupo[], int maximo);   // el grupo de un slot

// ---------- Habilidad ----------
int  crearHabilidad(Habilidad& h);
bool leerHabilidad(int id, Habilidad& h);
bool actualizarHabilidad(const Habilidad& h);
bool borrarHabilidad(int id);
int  listarHabilidades(Habilidad lista[], int maximo);

// ---------- Item ----------
int  crearItem(Item& it);
bool leerItem(int id, Item& it);
bool actualizarItem(const Item& it);
bool borrarItem(int id);
int  listarItems(Item lista[], int maximo);

// ---------- Enemigo ----------
int  crearEnemigo(Enemigo& e);
bool leerEnemigo(int id, Enemigo& e);
bool actualizarEnemigo(const Enemigo& e);
bool borrarEnemigo(int id);
int  listarEnemigos(Enemigo lista[], int maximo);

// ---------- Lugar ----------
int  crearLugar(Lugar& l);
bool leerLugar(int id, Lugar& l);
bool actualizarLugar(const Lugar& l);
bool borrarLugar(int id);
int  listarLugares(Lugar lista[], int maximo);

// ---------- NPC ----------
int  crearNPC(NPC& n);
bool leerNPC(int id, NPC& n);
bool actualizarNPC(const NPC& n);
bool borrarNPC(int id);
int  listarNPCs(NPC lista[], int maximo);
int  listarNPCsDeLugar(int idLugar, NPC lista[], int maximo);                   // los NPC de un lugar

// ---------- Inventario ----------
// No tiene id: se identifica por idPartida + idItem.
// Para quitar un item se guarda con cantidad 0 (queda en el archivo pero ya no cuenta).
bool leerInventario(int idPartida, int idItem, Inventario& inv);   // false si no lo tiene
bool guardarInventario(const Inventario& inv);                     // lo crea o lo actualiza
int  listarInventarioDePartida(int idPartida, Inventario lista[], int maximo);   // solo cantidad > 0
void borrarInventarioDePartida(int idPartida);

// ---------- Guardar y cargar una partida completa ----------
// guardarProgreso: pone la fecha de hoy en p y guarda p y los 'cantidad' personajes del arreglo.
// cargarProgreso:  lee la partida y llena 'grupo' con sus personajes. Devuelve cuantos
//                  personajes cargo (0 si la partida no existe o no tiene grupo).
bool guardarProgreso(Partida& p, Personaje grupo[], int cantidad);
int  cargarProgreso(int idPartida, Partida& p, Personaje grupo[], int maximo);

#endif
