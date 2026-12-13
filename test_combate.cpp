// ============================================================
//  test_combate.cpp  -  pruebas del combate (Persona C)
//
//  Compilar:
//  g++ -Wall -o test_combate test_combate.cpp combate.cpp log.cpp archivos.cpp datos_iniciales.cpp
//  ATENCION: cada prueba VACIA los .dat y el log.txt de la carpeta actual.
//            Correrlo en una carpeta de pruebas.
// ============================================================
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

#include "archivos.h"
#include "datos_iniciales.h"
#include "combate.h"
#include "log.h"

using namespace std;

int bien = 0;
int mal = 0;

// ---------- Funciones de apoyo ----------

void comprobar(bool condicion, const char texto[]) {
    if (condicion) {
        bien++;
        cout << "  [OK]    " << texto << endl;
    } else {
        mal++;
        cout << "  [FALLO] " << texto << endl;
    }
}

// Deja un archivo vacio
void vaciarArchivo(const char nombre[]) {
    ofstream archivo(nombre, ios::binary);
}

void borrarTodo() {
    vaciarArchivo(ARCH_HABILIDADES);
    vaciarArchivo(ARCH_ITEMS);
    vaciarArchivo(ARCH_PERSONAJES);
    vaciarArchivo(ARCH_ENEMIGOS);
    vaciarArchivo(ARCH_LUGARES);
    vaciarArchivo(ARCH_NPCS);
    vaciarArchivo(ARCH_PARTIDAS);
    vaciarArchivo(ARCH_INVENTARIO);
    vaciarArchivo(ARCH_LOG);
}

void iniciarPrueba(const char titulo[]) {
    cout << "\n== " << titulo << " ==" << endl;
    bien = 0;
    mal = 0;
    borrarTodo();
}

void terminarPrueba() {
    borrarTodo();
    cout << "Resultado: " << bien << " bien, " << mal << " fallaron." << endl;
}

char pedirOpcion() {
    char opcion = '0';
    cout << "Opcion: ";
    cin >> opcion;
    return opcion;
}

// Crea el mundo y una partida nueva. Devuelve cuantos heroes cargo.
int prepararPartida(Partida& p, Personaje grupo[]) {
    cargarDatosIniciales();
    int id = crearNuevaPartida("Tester");
    return cargarProgreso(id, p, grupo, 3);
}

// Cambia las stats de todo el grupo
void reforzarGrupo(Personaje grupo[], int n, int hp, int ataque) {
    for (int i = 0; i < n; i++) {
        grupo[i].hp = hp;
        grupo[i].hpMax = hp;
        grupo[i].ataque = ataque;
        grupo[i].pp = 99;
        grupo[i].ppMax = 99;
    }
}

// Cuenta las lineas de log.txt
int contarLineasLog() {
    ifstream in(ARCH_LOG);
    if (!in) return 0;
    char linea[300];
    int n = 0;
    while (in.getline(linea, 300)) n++;
    return n;
}

// ---------- Las pruebas ----------

void probarPremios() {
    iniciarPrueba("Premios, nivel y log");
    cout << "Escribe 1 (Atacar) cuando te pida opcion. Mata al perro de un golpe." << endl;

    Partida p;
    Personaje grupo[3];
    int n = prepararPartida(p, grupo);

    reforzarGrupo(grupo, n, 100, 500);
    grupo[0].exp = 25;          // con los 10 de exp del perro sube de nivel
    grupo[2].exp = 25;
    grupo[1].hp = 0;            // la Cholita empieza caida

    int r = combatir(p, grupo, n, ENEMIGO_PERRO);

    comprobar(r == COMBATE_GANO, "el resultado es GANO");
    comprobar(p.monedas == 23, "gano 3 monedas (20 + 3)");
    comprobar(p.combatesGanados == 1, "combatesGanados es 1");
    comprobar(grupo[0].nivel == 2 && grupo[0].exp == 5, "el Estudiante subio a nivel 2");
    comprobar(grupo[1].hp == 1, "la Cholita caida se levanto con 1 de vida");
    comprobar(grupo[1].exp == 0, "la Cholita caida no gano exp");
    comprobar(contarLineasLog() >= 3, "el log.txt tiene lineas");

    terminarPrueba();
}

void probarDerrota() {
    iniciarPrueba("Derrota");
    cout << "Escribe 1 (Atacar) cada vez. El Kharisiri te va a ganar." << endl;

    Partida p;
    Personaje grupo[3];
    int n = prepararPartida(p, grupo);

    reforzarGrupo(grupo, n, 1, 1);      // 1 de vida y 1 de ataque
    for (int i = 0; i < n; i++) grupo[i].defensa = 0;

    int r = combatir(p, grupo, n, ENEMIGO_KHARISIRI);

    comprobar(r == COMBATE_PERDIO, "el resultado es PERDIO");
    comprobar(grupo[0].hp == 0 && grupo[1].hp == 0 && grupo[2].hp == 0, "todo el grupo tiene 0 de vida");
    comprobar(p.combatesGanados == 0, "no sumo combates ganados");

    terminarPrueba();
}

void probarHuir() {
    iniciarPrueba("Huir");
    cout << "Escribe 5 (Huir) hasta que escapen. Puede fallar, es 50%." << endl;

    Partida p;
    Personaje grupo[3];
    int n = prepararPartida(p, grupo);

    reforzarGrupo(grupo, n, 999, 10);   // aguantan los golpes

    int r = combatir(p, grupo, n, ENEMIGO_PERRO);

    comprobar(r == COMBATE_HUYO, "el resultado es HUYO");
    comprobar(p.combatesGanados == 0, "huir no cuenta como victoria");
    comprobar(p.monedas == 20, "huir no da monedas");

    terminarPrueba();
}

void probarJefeFinal() {
    iniciarPrueba("Jefe final (3 fases)");
    cout << "1) Intenta Huir (5): no debe dejarte." << endl;
    cout << "2) Ataca (1) hasta que salgan la fase 2 y la fase 3." << endl;

    Partida p;
    Personaje grupo[3];
    int n = prepararPartida(p, grupo);

    reforzarGrupo(grupo, n, 999, 40);

    int r = combatir(p, grupo, n, ENEMIGO_EXAMEN_FINAL);

    comprobar(r == COMBATE_GANO, "el resultado es GANO");
    comprobar(p.combatesGanados == 1, "combatesGanados es 1");

    terminarPrueba();
}

void probarCombateLibre() {
    iniciarPrueba("Combate libre contra el Kharisiri");
    cout << "Prueba de todo: habilidades, items, defender. Tienes 5 salteñas y 2 mates." << endl;

    Partida p;
    Personaje grupo[3];
    int n = prepararPartida(p, grupo);

    Inventario inv;
    inv.idPartida = p.id;
    inv.idItem = ITEM_SALTENA;
    inv.cantidad = 5;
    guardarInventario(inv);
    inv.idItem = ITEM_MATE_DE_COCA;
    inv.cantidad = 2;
    guardarInventario(inv);

    int r = combatir(p, grupo, n, ENEMIGO_KHARISIRI);

    if (r == COMBATE_GANO) cout << "Resultado: GANO" << endl;
    if (r == COMBATE_PERDIO) cout << "Resultado: PERDIO" << endl;
    if (r == COMBATE_HUYO) cout << "Resultado: HUYO" << endl;

    Inventario salteñas;
    if (leerInventario(p.id, ITEM_SALTENA, salteñas)) {
        cout << "Te quedaron " << salteñas.cantidad << " salteñas." << endl;
    } else {
        cout << "Te quedaste sin salteñas." << endl;
    }
    cout << "Lineas en el log: " << contarLineasLog() << endl;

    terminarPrueba();
}

// ---------- main: solo el menu ----------

int main() {
    srand(time(0));     // una sola vez, para los numeros aleatorios
    char opcion;

    do {
        cout << "\n===== PRUEBAS DEL COMBATE =====" << endl;
        cout << "(Cada prueba VACIA los .dat y el log de esta carpeta)" << endl;
        cout << "1. Premios, nivel y log" << endl;
        cout << "2. Derrota" << endl;
        cout << "3. Huir" << endl;
        cout << "4. Jefe final" << endl;
        cout << "5. Combate libre" << endl;
        cout << "0. Salir" << endl;
        opcion = pedirOpcion();

        switch (opcion) {
            case '1': probarPremios();      break;
            case '2': probarDerrota();      break;
            case '3': probarHuir();         break;
            case '4': probarJefeFinal();    break;
            case '5': probarCombateLibre(); break;
            case '0': cout << "Chau!" << endl; break;
            default:  cout << "Opcion invalida" << endl;
        }
    } while (opcion != '0');

    return 0;
}