// ============================================================
//  test_datos.cpp  -  main de prueba del modulo de datos (Persona A)
//
//  Compilar:  g++ -Wall -o test_datos test_datos.cpp archivos.cpp datos_iniciales.cpp
//  ATENCION:  borra los .dat de la carpeta actual. Correrlo en una carpeta de pruebas.
// ============================================================
#include <iostream>
#include <cstdio>
#include <cstring>

#include "archivos.h"
#include "datos_iniciales.h"

using namespace std;

int bien = 0;
int mal = 0;

void comprobar(bool condicion, const char* texto) {
    if (condicion) {
        bien++;
        cout << "  [OK]    " << texto << endl;
    } else {
        mal++;
        cout << "  [FALLO] " << texto << endl;
    }
}

void borrarTodosLosDat() {
    remove(ARCH_HABILIDADES);
    remove(ARCH_ITEMS);
    remove(ARCH_PERSONAJES);
    remove(ARCH_ENEMIGOS);
    remove(ARCH_LUGARES);
    remove(ARCH_NPCS);
    remove(ARCH_PARTIDAS);
    remove(ARCH_INVENTARIO);
}

void probarArchivosVacios() {
    cout << "\n== Archivos que no existen ==" << endl;
    borrarTodosLosDat();
    Partida p;
    comprobar(contarRegistros(ARCH_PARTIDAS, sizeof(Partida)) == 0, "contarRegistros da 0");
    comprobar(listarPartidas().empty(), "listarPartidas da lista vacia");
    comprobar(!leerPartida(1, p), "leerPartida da false");
    comprobar(!borrarPartida(1), "borrarPartida da false");
    comprobar(!leerPartida(0, p), "leerPartida(0) da false");
}

void probarCrud() {
    cout << "\n== CRUD de Partida ==" << endl;
    borrarTodosLosDat();

    Partida a, b, leida;
    copiarTexto(a.nombreJugador, sizeof(a.nombreJugador), "Ana");
    a.monedas = 10;
    copiarTexto(b.nombreJugador, sizeof(b.nombreJugador), "Beto");
    b.monedas = 20;

    comprobar(crearPartida(a) == 1, "primera partida tiene id 1");
    comprobar(crearPartida(b) == 2, "segunda partida tiene id 2");
    comprobar(leerPartida(2, leida) && strcmp(leida.nombreJugador, "Beto") == 0, "leerPartida(2) es Beto");

    leida.monedas = 99;
    comprobar(actualizarPartida(leida), "actualizarPartida da true");
    comprobar(leerPartida(2, leida) && leida.monedas == 99, "el cambio quedo guardado");
    comprobar(leerPartida(1, leida) && leida.monedas == 10, "la partida 1 no cambio");

    comprobar(listarPartidas().size() == 2, "listarPartidas tiene 2");
    comprobar(borrarPartida(1), "borrarPartida(1) da true");
    comprobar(!leerPartida(1, leida), "la partida 1 ya no se puede leer");
    comprobar(listarPartidas().size() == 1, "listarPartidas ahora tiene 1");
    comprobar(!borrarPartida(1), "borrar dos veces da false");

    Partida c;
    copiarTexto(c.nombreJugador, sizeof(c.nombreJugador), "Carla");
    comprobar(crearPartida(c) == 3, "la nueva partida tiene id 3 (el 1 no se reutiliza)");
}

void probarInventarioYCascada() {
    cout << "\n== Inventario y borrado en cascada ==" << endl;
    borrarTodosLosDat();

    Partida p;
    copiarTexto(p.nombreJugador, sizeof(p.nombreJugador), "Dani");
    int idP = crearPartida(p);
    int idQ = crearPartida(p);

    Personaje h;
    copiarTexto(h.nombre, sizeof(h.nombre), "Ekeko");
    h.idPartida = idP;
    crearPersonaje(h);
    crearPersonaje(h);
    h.idPartida = idQ;
    crearPersonaje(h);
    comprobar(listarPersonajesDePartida(idP).size() == 2, "partida 1 tiene 2 personajes");
    comprobar(listarPersonajesDePartida(idQ).size() == 1, "partida 2 tiene 1 personaje");

    Inventario inv, leido;
    inv.idPartida = idP;
    inv.idItem = 1;
    inv.cantidad = 3;
    guardarInventario(inv);
    inv.idItem = 2;
    inv.cantidad = 1;
    guardarInventario(inv);
    inv.idPartida = idQ;
    inv.idItem = 1;
    inv.cantidad = 7;
    guardarInventario(inv);

    comprobar(leerInventario(idP, 1, leido) && leido.cantidad == 3, "leerInventario trae cantidad 3");
    inv.idPartida = idP;
    inv.idItem = 1;
    inv.cantidad = 5;
    guardarInventario(inv);
    comprobar(leerInventario(idP, 1, leido) && leido.cantidad == 5, "guardar otra vez actualiza (no duplica)");
    comprobar(listarInventarioDePartida(idP).size() == 2, "partida 1 tiene 2 items");

    inv.cantidad = 0;
    guardarInventario(inv);
    comprobar(!leerInventario(idP, 1, leido), "cantidad 0 = ya no lo tiene");
    comprobar(listarInventarioDePartida(idP).size() == 1, "queda 1 item");

    borrarPartida(idP);
    comprobar(listarPersonajesDePartida(idP).empty(), "cascada: se borraron sus personajes");
    comprobar(listarInventarioDePartida(idP).empty(), "cascada: se borro su inventario");
    comprobar(listarPersonajesDePartida(idQ).size() == 1, "la partida 2 conserva su personaje");
    comprobar(listarInventarioDePartida(idQ).size() == 1, "la partida 2 conserva su inventario");
}

void probarMundo() {
    cout << "\n== Mundo por defecto ==" << endl;
    borrarTodosLosDat();

    cargarDatosIniciales();
    comprobar(listarHabilidades().size() == 4, "4 habilidades");
    comprobar(listarItems().size() == 4, "4 items");
    comprobar(listarEnemigos().size() == 6, "6 enemigos");
    comprobar(listarLugares().size() == 6, "6 lugares");
    comprobar(listarNPCs().size() == 4, "4 NPCs");

    cargarDatosIniciales();
    comprobar(listarEnemigos().size() == 6 && listarLugares().size() == 6, "cargar dos veces NO duplica");

    Item it;
    Enemigo e;
    Lugar l;
    comprobar(leerItem(ITEM_SALTENA, it) && strcmp(it.nombre, "Salteña") == 0, "ITEM_SALTENA es la Salteña");
    comprobar(leerEnemigo(ENEMIGO_KHARISIRI, e) && e.idItemDrop == ITEM_SANDWICH_DE_CHOLA, "el Kharisiri suelta el sandwich");
    comprobar(leerEnemigo(ENEMIGO_EXAMEN_FINAL, e) && strcmp(e.nombre, "El Examen Final") == 0, "ENEMIGO_EXAMEN_FINAL es el jefe");
    comprobar(leerLugar(LUGAR_UCB, l) && l.idEnemigos[0] == ENEMIGO_EXAMEN_FINAL && l.idEnemigos[1] == SIN_ID, "la UCB tiene al Examen Final");
    comprobar(listarNPCsDeLugar(LUGAR_MERCADO_LANZA).size() == 1, "1 NPC en el Mercado Lanza");

    borrarEnemigo(ENEMIGO_PERRO);
    cargarDatosIniciales();
    comprobar(listarEnemigos().size() == 5, "un enemigo borrado sigue borrado tras recargar");
}

void probarNuevaPartida() {
    cout << "\n== Nueva partida, guardar y cargar ==" << endl;
    borrarTodosLosDat();
    cargarDatosIniciales();

    int id = crearNuevaPartida("Handel");
    Partida p;
    vector<Personaje> grupo;
    Inventario inv;

    comprobar(id == 1, "crearNuevaPartida devuelve el id 1");
    comprobar(cargarProgreso(id, p, grupo), "cargarProgreso funciona");
    comprobar(strcmp(p.nombreJugador, "Handel") == 0 && p.monedas == 20, "nombre y 20 monedas");
    comprobar(p.idLugarActual == LUGAR_PLAZA_MURILLO, "empieza en la Plaza Murillo");
    comprobar(grupo.size() == 3, "el grupo tiene 3 heroes");
    comprobar(leerInventario(id, ITEM_SALTENA, inv) && inv.cantidad == 2, "empieza con 2 salteñas");

    p.idLugarActual = LUGAR_MERCADO_LANZA;
    p.monedas = 55;
    p.combatesGanados = 3;
    grupo[1].hp = 10;
    comprobar(guardarProgreso(p, grupo), "guardarProgreso da true");

    Partida p2;
    vector<Personaje> grupo2;
    comprobar(cargarProgreso(id, p2, grupo2), "volver a cargar");
    comprobar(p2.idLugarActual == LUGAR_MERCADO_LANZA && p2.monedas == 55 && p2.combatesGanados == 3, "la partida conserva sus datos");
    comprobar(grupo2[1].hp == 10, "el grupo conserva el hp");
    comprobar(p2.ultimoGuardado.anio >= 2026, "se guardo la fecha de hoy");

    int id2 = crearNuevaPartida("Otro");
    comprobar(id2 == 2 && listarPersonajesDePartida(id2).size() == 3, "segundo slot independiente");
    borrarPartida(id);
    comprobar(!cargarProgreso(id, p, grupo), "cargar un slot borrado da false");
    comprobar(cargarProgreso(id2, p, grupo), "el otro slot sigue cargando");
}

int main() {
    cout << "Este test BORRA los .dat de la carpeta actual. Continuar? (s/n): ";
    char r;
    cin >> r;
    if (r != 's' && r != 'S') return 0;

    probarArchivosVacios();
    probarCrud();
    probarInventarioYCascada();
    probarMundo();
    probarNuevaPartida();

    borrarTodosLosDat();
    cout << "\nResultado: " << bien << " bien, " << mal << " fallaron." << endl;
    return mal;
}
