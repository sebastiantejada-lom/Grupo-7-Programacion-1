// ============================================================
//  test_datos.cpp  -  pruebas del modulo de datos (Persona A)
//
//  El main solo tiene el menu. Cada prueba es una funcion aparte.
//
//  Compilar:  g++ -Wall -o test_datos test_datos.cpp archivos.cpp datos_iniciales.cpp
//  ATENCION:  cada prueba VACIA los .dat de la carpeta actual.
//             Correrlo en una carpeta de pruebas, no donde estan tus partidas.
// ============================================================
#include <iostream>
#include <fstream>

#include "archivos.h"
#include "datos_iniciales.h"


using namespace std;

int bien = 0;
int mal = 0;

// ---------- Funciones de apoyo ----------

// Muestra [OK] o [FALLO] segun la condicion
void comprobar(bool condicion, const char texto[]) {
    if (condicion) {
        bien++;
        cout << "  [OK]    " << texto << endl;
    } else {
        mal++;
        cout << "  [FALLO] " << texto << endl;
    }
}

// Deja un archivo sin registros: abrir un ofstream (sin ios::app) lo vacia
void vaciarArchivo(const char nombre[]) {
    ofstream archivo(nombre, ios::binary);
}

void borrarTodosLosDat() {
    vaciarArchivo(ARCH_HABILIDADES);
    vaciarArchivo(ARCH_ITEMS);
    vaciarArchivo(ARCH_PERSONAJES);
    vaciarArchivo(ARCH_ENEMIGOS);
    vaciarArchivo(ARCH_LUGARES);
    vaciarArchivo(ARCH_NPCS);
    vaciarArchivo(ARCH_PARTIDAS);
    vaciarArchivo(ARCH_INVENTARIO);
}

// Dice si dos textos (char[]) son iguales, letra por letra
bool mismoTexto(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0' && a[i] == b[i]) {
        i++;
    }
    return a[i] == b[i];     // iguales solo si los dos terminan en el mismo lugar
}

// Todas las pruebas empiezan igual: titulo, contadores en 0 y archivos vacios
void iniciarPrueba(const char titulo[]) {
    cout << "\n== " << titulo << " ==" << endl;
    bien = 0;
    mal = 0;
    borrarTodosLosDat();
}

// Todas terminan igual: resumen y archivos vacios
void terminarPrueba() {
    borrarTodosLosDat();
    cout << "Resultado: " << bien << " bien, " << mal << " fallaron." << endl;
}

// Lee una opcion del menu (un solo caracter). Si escriben una letra, no se cae.
char pedirOpcion() {
    char opcion = '0';              // si se acaba la entrada, sale del menu
    cout << "Opcion: ";
    cin >> opcion;
    return opcion;
}

// ---------- Las pruebas ----------

void probarArchivosVacios() {
    iniciarPrueba("Archivos vacios");

    Partida p;
    Partida lista[MAX_REGISTROS];
    comprobar(contarRegistros(ARCH_PARTIDAS, sizeof(Partida)) == 0, "contarRegistros da 0");
    comprobar(listarPartidas(lista, MAX_REGISTROS) == 0, "listarPartidas devuelve 0");
    comprobar(!leerPartida(1, p), "leerPartida da false");
    comprobar(!leerPartida(0, p), "leerPartida(0) da false");
    comprobar(!borrarPartida(1), "borrarPartida da false");

    terminarPrueba();
}

void probarCrud() {
    iniciarPrueba("CRUD de Partida");

    Partida lista[MAX_REGISTROS];
    Partida a, b, c, leida;
    copiarTexto(a.nombreJugador, sizeof(a.nombreJugador), "Ana");
    a.monedas = 10;
    copiarTexto(b.nombreJugador, sizeof(b.nombreJugador), "Beto");
    b.monedas = 20;
    copiarTexto(c.nombreJugador, sizeof(c.nombreJugador), "Carla");

    comprobar(crearPartida(a) == 1, "la primera partida tiene id 1");
    comprobar(crearPartida(b) == 2, "la segunda partida tiene id 2");
    comprobar(leerPartida(2, leida) && mismoTexto(leida.nombreJugador, "Beto"), "leerPartida(2) es Beto");
    comprobar(!mismoTexto(leida.nombreJugador, "Ana") && !mismoTexto(leida.nombreJugador, "Be"), "mismoTexto distingue textos distintos");

    leida.monedas = 99;
    comprobar(actualizarPartida(leida), "actualizarPartida da true");
    comprobar(leerPartida(2, leida) && leida.monedas == 99, "el cambio quedo guardado");
    comprobar(leerPartida(1, leida) && leida.monedas == 10, "la partida 1 no cambio");

    comprobar(listarPartidas(lista, MAX_REGISTROS) == 2, "listarPartidas devuelve 2");
    comprobar(borrarPartida(1), "borrarPartida(1) da true");
    comprobar(!leerPartida(1, leida), "la partida 1 ya no se puede leer");
    comprobar(listarPartidas(lista, MAX_REGISTROS) == 1, "listarPartidas ahora devuelve 1");
    comprobar(!borrarPartida(1), "borrar dos veces da false");
    comprobar(crearPartida(c) == 3, "la nueva partida tiene id 3 (el 1 no se reutiliza)");
    comprobar(listarPartidas(lista, 1) == 1, "listarPartidas con maximo 1 no se pasa");

    terminarPrueba();
}

void probarInventarioYCascada() {
    iniciarPrueba("Inventario y borrado en cascada");

    Personaje grupo[MAX_REGISTROS];
    Inventario items[MAX_REGISTROS];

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
    comprobar(listarPersonajesDePartida(idP, grupo, MAX_REGISTROS) == 2, "la partida 1 tiene 2 personajes");
    comprobar(listarPersonajesDePartida(idQ, grupo, MAX_REGISTROS) == 1, "la partida 2 tiene 1 personaje");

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
    comprobar(listarInventarioDePartida(idP, items, MAX_REGISTROS) == 2, "la partida 1 tiene 2 items");

    inv.cantidad = 0;
    guardarInventario(inv);
    comprobar(!leerInventario(idP, 1, leido), "cantidad 0 = ya no lo tiene");
    comprobar(listarInventarioDePartida(idP, items, MAX_REGISTROS) == 1, "queda 1 item");

    borrarPartida(idP);
    comprobar(listarPersonajesDePartida(idP, grupo, MAX_REGISTROS) == 0, "cascada: se borraron sus personajes");
    comprobar(listarInventarioDePartida(idP, items, MAX_REGISTROS) == 0, "cascada: se borro su inventario");
    comprobar(listarPersonajesDePartida(idQ, grupo, MAX_REGISTROS) == 1, "la partida 2 conserva su personaje");
    comprobar(listarInventarioDePartida(idQ, items, MAX_REGISTROS) == 1, "la partida 2 conserva su inventario");

    terminarPrueba();
}

void probarMundo() {
    iniciarPrueba("Mundo por defecto");

    Habilidad habilidades[MAX_REGISTROS];
    Item items[MAX_REGISTROS];
    Enemigo enemigos[MAX_REGISTROS];
    Lugar lugares[MAX_REGISTROS];
    NPC npcs[MAX_REGISTROS];

    cargarDatosIniciales();
    comprobar(listarHabilidades(habilidades, MAX_REGISTROS) == 4, "4 habilidades");
    comprobar(listarItems(items, MAX_REGISTROS) == 4, "4 items");
    comprobar(listarEnemigos(enemigos, MAX_REGISTROS) == 6, "6 enemigos");
    comprobar(listarLugares(lugares, MAX_REGISTROS) == 6, "6 lugares");
    comprobar(listarNPCs(npcs, MAX_REGISTROS) == 4, "4 NPCs");

    cargarDatosIniciales();
    comprobar(listarEnemigos(enemigos, MAX_REGISTROS) == 6 && listarLugares(lugares, MAX_REGISTROS) == 6,
              "cargar dos veces NO duplica");

    Item it;
    Enemigo e;
    Lugar l;
    comprobar(leerItem(ITEM_SALTENA, it) && mismoTexto(it.nombre, "Salteña"), "ITEM_SALTENA es la Salteña");
    comprobar(leerEnemigo(ENEMIGO_KHARISIRI, e) && e.idItemDrop == ITEM_SANDWICH_DE_CHOLA, "el Kharisiri suelta el sandwich");
    comprobar(leerEnemigo(ENEMIGO_EXAMEN_FINAL, e) && mismoTexto(e.nombre, "El Examen Final"), "ENEMIGO_EXAMEN_FINAL es el jefe");
    comprobar(leerLugar(LUGAR_UCB, l) && l.idEnemigos[0] == ENEMIGO_EXAMEN_FINAL && l.idEnemigos[1] == SIN_ID,
              "la UCB tiene al Examen Final");
    comprobar(listarNPCsDeLugar(LUGAR_MERCADO_LANZA, npcs, MAX_REGISTROS) == 1, "1 NPC en el Mercado Lanza");

    borrarEnemigo(ENEMIGO_PERRO);
    cargarDatosIniciales();
    comprobar(listarEnemigos(enemigos, MAX_REGISTROS) == 5, "un enemigo borrado sigue borrado tras recargar");

    terminarPrueba();
}

void probarNuevaPartida() {
    iniciarPrueba("Nueva partida, guardar y cargar");
    cargarDatosIniciales();

    int id = crearNuevaPartida("Handel");
    Partida p, p2;
    Personaje grupo[3];
    Personaje grupo2[3];
    Personaje otros[3];
    Inventario inv;

    comprobar(id == 1, "crearNuevaPartida devuelve el id 1");
    comprobar(cargarProgreso(id, p, grupo, 3) == 3, "cargarProgreso carga 3 heroes");
    comprobar(mismoTexto(p.nombreJugador, "Handel") && p.monedas == 20, "nombre y 20 monedas");
    comprobar(p.idLugarActual == LUGAR_PLAZA_MURILLO, "empieza en la Plaza Murillo");
    comprobar(leerInventario(id, ITEM_SALTENA, inv) && inv.cantidad == 2, "empieza con 2 salteñas");

    p.idLugarActual = LUGAR_MERCADO_LANZA;
    p.monedas = 55;
    p.combatesGanados = 3;
    grupo[1].hp = 10;
    comprobar(guardarProgreso(p, grupo, 3), "guardarProgreso da true");

    comprobar(cargarProgreso(id, p2, grupo2, 3) == 3, "volver a cargar");
    comprobar(p2.idLugarActual == LUGAR_MERCADO_LANZA && p2.monedas == 55 && p2.combatesGanados == 3,
              "la partida conserva sus datos");
    comprobar(grupo2[1].hp == 10, "el grupo conserva el hp");
    comprobar(p2.ultimoGuardado.anio >= 2026, "se guardo la fecha de hoy");

    int id2 = crearNuevaPartida("Otro");
    comprobar(id2 == 2 && listarPersonajesDePartida(id2, otros, 3) == 3, "el segundo slot es independiente");
    borrarPartida(id);
    comprobar(cargarProgreso(id, p, grupo, 3) == 0, "cargar un slot borrado devuelve 0");
    comprobar(cargarProgreso(id2, p, grupo, 3) == 3, "el otro slot sigue cargando");

    terminarPrueba();
}

void probarTodo() {
    probarArchivosVacios();
    probarCrud();
    probarInventarioYCascada();
    probarMundo();
    probarNuevaPartida();
}

// ---------- main: solo el menu ----------

int main() {
    char opcion;

    do {
        cout << "\n===== PRUEBAS DEL MODULO DE DATOS =====" << endl;
        cout << "(Cada prueba VACIA los .dat de esta carpeta)" << endl;
        cout << "1. Archivos vacios" << endl;
        cout << "2. CRUD de Partida" << endl;
        cout << "3. Inventario y borrado en cascada" << endl;
        cout << "4. Mundo por defecto" << endl;
        cout << "5. Nueva partida, guardar y cargar" << endl;
        cout << "6. Todas las pruebas" << endl;
        cout << "0. Salir" << endl;
        opcion = pedirOpcion();

        switch (opcion) {
            case '1': probarArchivosVacios();     break;
            case '2': probarCrud();               break;
            case '3': probarInventarioYCascada(); break;
            case '4': probarMundo();              break;
            case '5': probarNuevaPartida();       break;
            case '6': probarTodo();               break;
            case '0': cout << "Chau!" << endl;    break;
            default:  cout << "Opcion invalida" << endl;
        }
    } while (opcion != '0');

    return 0;
}
