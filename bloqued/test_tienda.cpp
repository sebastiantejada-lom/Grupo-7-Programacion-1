// test_tienda.cpp - main de prueba de la Persona D (crea .dat y recibos.txt)
// Compilar:
// g++ -Wall -o test_tienda test_tienda.cpp tienda.cpp inventario.cpp reportes.cpp utils.cpp archivos.cpp datos_iniciales.cpp log.cpp
#include <iostream>
#include "archivos.h"
#include "datos_iniciales.h"
#include "tienda.h"
#include "reportes.h"
#include "utils.h"
using namespace std;

int main() {
    cargarDatosIniciales();
    cargarItemsTienda();

    Partida p;
    Personaje grupo[3];
    if (!leerPartida(1, p)) {
        crearNuevaPartida("Prueba");
        leerPartida(1, p);
    }
    int cantidad = listarPersonajesDePartida(p.id, grupo, 3);

    int op;
    do {
        cout << "\n1. Tienda  2. Reportes  3. +100 Bs  0. Salir" << endl;
        op = leerEntero(0, 3);
        if (op == 1) abrirTienda(p, grupo, cantidad);
        else if (op == 2) menuReportes(p.id);
        else if (op == 3) {
            p.monedas = p.monedas + 100;
            actualizarPartida(p);
        }
    } while (op != 0);
    return 0;
}
