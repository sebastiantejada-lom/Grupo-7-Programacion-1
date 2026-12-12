#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <vector>
#include "estructuras.h"

// ============================================================
//  archivos.h  -  CRUD en archivos binarios (Persona A)
//
//  IDEA CLAVE: el id de cada registro empieza en 1 y sube de uno en uno.
//  Como NUNCA se borra nada del archivo (solo se pone activo = false),
//  el registro con id N siempre esta en la posicion N-1 del archivo.
//
//  Para cada struct hay 5 funciones:
//    crearX(x)       asigna x.id solo, lo guarda y devuelve el id (-1 si falla)
//    leerX(id, x)    true si existe y esta activo
//    actualizarX(x)  guarda los cambios de x (usa x.id para saber cual)
//    borrarX(id)     borrado logico: activo = false
//    listarX()       vector con todos los registros activos
// ============================================================

// ---------- Nombres de los archivos ----------
const char* const ARCH_HABILIDADES = "habilidades.dat";
const char* const ARCH_ITEMS       = "items.dat";
const char* const ARCH_PERSONAJES  = "personajes.dat";
const char* const ARCH_ENEMIGOS    = "enemigos.dat";
const char* const ARCH_LUGARES     = "lugares.dat";
const char* const ARCH_NPCS        = "npcs.dat";
const char* const ARCH_PARTIDAS    = "partidas.dat";
const char* const ARCH_INVENTARIO  = "inventario.dat";

// ---------- Utilidades ----------
// Cuantos registros tiene un archivo (0 si no existe). Uso: contarRegistros(ARCH_ITEMS, sizeof(Item))
int contarRegistros(const char* archivo, int tamano);

// Copia texto a un char[] sin pasarse del tamano. Usar esto en vez de strcpy:
//     copiarTexto(e.nombre, sizeof(e.nombre), "Perro callejero");
void copiarTexto(char* destino, int tam, const char* origen);

// Fecha de hoy (para Partida.ultimoGuardado)
Fecha fechaActual();

// ---------- Partida ----------
int  crearPartida(Partida& p);
bool leerPartida(int id, Partida& p);
bool actualizarPartida(const Partida& p);
bool borrarPartida(int id);              // tambien borra sus personajes y su inventario
std::vector<Partida> listarPartidas();

// ---------- Personaje ----------
int  crearPersonaje(Personaje& p);
bool leerPersonaje(int id, Personaje& p);
bool actualizarPersonaje(const Personaje& p);
bool borrarPersonaje(int id);
std::vector<Personaje> listarPersonajes();
std::vector<Personaje> listarPersonajesDePartida(int idPartida);   // el grupo de un slot

// ---------- Habilidad ----------
int  crearHabilidad(Habilidad& h);
bool leerHabilidad(int id, Habilidad& h);
bool actualizarHabilidad(const Habilidad& h);
bool borrarHabilidad(int id);
std::vector<Habilidad> listarHabilidades();

// ---------- Item ----------
int  crearItem(Item& it);
bool leerItem(int id, Item& it);
bool actualizarItem(const Item& it);
bool borrarItem(int id);
std::vector<Item> listarItems();

// ---------- Enemigo ----------
int  crearEnemigo(Enemigo& e);
bool leerEnemigo(int id, Enemigo& e);
bool actualizarEnemigo(const Enemigo& e);
bool borrarEnemigo(int id);
std::vector<Enemigo> listarEnemigos();

// ---------- Lugar ----------
int  crearLugar(Lugar& l);
bool leerLugar(int id, Lugar& l);
bool actualizarLugar(const Lugar& l);
bool borrarLugar(int id);
std::vector<Lugar> listarLugares();

// ---------- NPC ----------
int  crearNPC(NPC& n);
bool leerNPC(int id, NPC& n);
bool actualizarNPC(const NPC& n);
bool borrarNPC(int id);
std::vector<NPC> listarNPCs();
std::vector<NPC> listarNPCsDeLugar(int idLugar);                   // los NPC de un lugar

// ---------- Inventario ----------
// No tiene id: se identifica por idPartida + idItem.
// Para quitar un item se guarda con cantidad 0 (queda en el archivo pero ya no cuenta).
bool leerInventario(int idPartida, int idItem, Inventario& inv);   // false si no lo tiene
bool guardarInventario(const Inventario& inv);                     // lo crea o lo actualiza
std::vector<Inventario> listarInventarioDePartida(int idPartida);  // solo los de cantidad > 0
void borrarInventarioDePartida(int idPartida);

// ---------- Guardar y cargar una partida completa ----------
bool guardarProgreso(Partida& p, const std::vector<Personaje>& grupo);
bool cargarProgreso(int idPartida, Partida& p, std::vector<Personaje>& grupo);

#endif
