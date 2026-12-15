#include "reportes.h"
#include "archivos.h"
#include "inventario.h"
#include "utils.h"
#include "log.h"
#include <iostream>
#include <cstring>
using namespace std;

// 1. Partidas ordenadas por combates ganados (BURBUJA)
void reporteRanking() {
    Partida lista[MAX_REGISTROS];
    int n = listarPartidas(lista, MAX_REGISTROS);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (lista[j].combatesGanados < lista[j + 1].combatesGanados) {
                Partida aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }

    cout << "\n=== RANKING ===" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << lista[i].nombreJugador
             << " - combates ganados: " << lista[i].combatesGanados << endl;
    }
}

// 2. La mochila ordenada por nombre (SELECCION, esta en inventario.cpp)
void reporteInventario(int idPartida) {
    if (idPartida == SIN_ID) {
        cout << "Primero carga una partida." << endl;
        return;
    }
    mostrarInventario(idPartida);
}

void mostrarEnemigo(Enemigo e) {
    cout << e.nombre << " - HP " << e.hp << ", ATQ " << e.ataque
         << ", DEF " << e.defensa << endl;
}

static int contarDerrotasEnemigo(const char nombreEnemigo[]) {
    int derrotas = 0;
    char linea[512];
    char patron[80];
    snprintf(patron, sizeof(patron), "] GANO -> %s (", nombreEnemigo);

    for (int idx = 0; leerLineaLog(idx, linea, sizeof(linea)); idx++) {
        if (strstr(linea, patron) != NULL) {
            derrotas++;
        }
    }
    return derrotas;
}
// 3. Enemigos ordenados por MAS DERROTADOS (BURBUJA)
void reporteBestiario() {
    Enemigo lista[MAX_REGISTROS];
    int derrotas[MAX_REGISTROS];
    int n = listarEnemigos(lista, MAX_REGISTROS);

    for (int i = 0; i < n; i++) {
        derrotas[i] = contarDerrotasEnemigo(lista[i].nombre);
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (derrotas[j] < derrotas[j + 1]) {
                Enemigo auxE = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = auxE;

                int auxD = derrotas[j];
                derrotas[j] = derrotas[j + 1];
                derrotas[j + 1] = auxD;
            }
        }
    }

    cout << "\n=== BESTIARIO (POR MAS DERROTADOS) ===" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << lista[i].nombre << " - Derrotados: " << derrotas[i]
             << " (HP " << lista[i].hp << ", ATQ " << lista[i].ataque
             << ", DEF " << lista[i].defensa << ")" << endl;
    }
}

// 4. BUSQUEDA SECUENCIAL: revisa uno por uno
void reporteBuscarItem() {
    Item lista[MAX_REGISTROS];
    int n = listarItems(lista, MAX_REGISTROS);

    char buscado[25];
    cout << "\nNombre del item (o una parte):" << endl;
    leerTexto(buscado, sizeof(buscado));
    aMinusculas(buscado);

    bool encontrado = false;
    for (int i = 0; i < n; i++) {
        char nombre[25];
        strcpy(nombre, lista[i].nombre);
        aMinusculas(nombre);
        if (strstr(nombre, buscado) != NULL) {      // 'buscado' esta dentro de 'nombre'
            cout << lista[i].nombre << " - " << lista[i].precio << " Bs" << endl;
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No se encontro." << endl;
}

// 5. BUSQUEDA BINARIA: parte la lista a la mitad. Solo sirve si esta ordenada.
void reporteBuscarEnemigo() {
    Enemigo lista[MAX_REGISTROS];
    int n = listarEnemigos(lista, MAX_REGISTROS);

    // primero se ordena por nombre (seleccion)
    for (int i = 0; i < n - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++) {
            if (strcmp(lista[j].nombre, lista[menor].nombre) < 0) menor = j;
        }
        Enemigo aux = lista[i];
        lista[i] = lista[menor];
        lista[menor] = aux;
    }

    cout << "\nEnemigos:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  " << lista[i].nombre << endl;
    }
    char buscado[25];
    cout << "Escribe el nombre tal como aparece:" << endl;
    leerTexto(buscado, sizeof(buscado));

    int inicio = 0;
    int fin = n - 1;
    while (inicio <= fin) {
        int medio = (inicio + fin) / 2;
        int comparacion = strcmp(buscado, lista[medio].nombre);
        if (comparacion == 0) {
            mostrarEnemigo(lista[medio]);
            return;
        }
        if (comparacion < 0) fin = medio - 1;       // esta en la mitad de arriba
        else inicio = medio + 1;                    // esta en la mitad de abajo
    }
    cout << "No se encontro." << endl;
}
// 6. Estadisticas de combate: promedio de turnos, danio y victorias vs derrotas
void reporteEstadisticasCombate() {
    int combatesCerrados = 0;
    int sumaTurnos = 0;
    int victorias = 0;
    int derrotas = 0;
    int huidas = 0;
    int danioTotal = 0;
    int golpesConDanio = 0;

    char linea[512];
    for (int idx = 0; leerLineaLog(idx, linea, sizeof(linea)); idx++) {
        char* arrow = strstr(linea, "] ");
        if (!arrow) continue;
        arrow += 2; // apunta a "quien -> accion (numero)"

        char* sep = strstr(arrow, " -> ");
        if (!sep) continue;

        char quien[128];
        int lenQuien = (int)(sep - arrow);
        if (lenQuien >= (int)sizeof(quien)) lenQuien = (int)sizeof(quien) - 1;
        strncpy(quien, arrow, lenQuien);
        quien[lenQuien] = '\0';

        char* abrePar = strrchr(sep + 4, '(');
        char* cierraPar = abrePar ? strrchr(abrePar, ')') : NULL;
        if (!abrePar || !cierraPar || cierraPar <= abrePar + 1) continue;

        int num = atoi(abrePar + 1);

        if (strcmp(quien, "GANO") == 0) {
            victorias++;
            combatesCerrados++;
            sumaTurnos += num;
        } else if (strcmp(quien, "PERDIO") == 0) {
            derrotas++;
            combatesCerrados++;
            sumaTurnos += num;
        } else if (strcmp(quien, "HUYO") == 0) {
            huidas++;
            combatesCerrados++;
            sumaTurnos += num;
        } else if (strstr(sep + 4, "ataca") != NULL ||
                   strstr(sep + 4, "Grito") != NULL ||
                   strstr(sep + 4, "Bocinazo") != NULL) {
            danioTotal += num;
            golpesConDanio++;
        }
    }

    double promTurnos = (combatesCerrados > 0) ? (double)sumaTurnos / combatesCerrados : 0.0;
    double promDanio = (golpesConDanio > 0) ? (double)danioTotal / golpesConDanio : 0.0;

    cout << "\n=== ESTADISTICAS DE COMBATE ===" << endl;
    cout << "Victorias vs Derrotas: " << victorias << " V / " << derrotas << " D"
         << " (Huidas: " << huidas << ")" << endl;
    cout << "Promedio de turnos por combate: " << promTurnos << endl;
    cout << "Danio total registrado: " << danioTotal
         << " (Promedio por ataque/habilidad de danio: " << promDanio << ")" << endl;
}

// 7. Buscar partida por ID o por nombre
void reporteBuscarPartida() {
    Partida lista[MAX_REGISTROS];
    int n = listarPartidas(lista, MAX_REGISTROS);
    if (n == 0) {
        cout << "\nNo hay partidas guardadas." << endl;
        return;
    }

    cout << "\nBuscar partida por:\n1. ID\n2. Nombre" << endl;
    int modo = leerEntero(1, 2);

    if (modo == 1) {
        cout << "Ingresa el ID de la partida:" << endl;
        int idBuscado = leerEntero(1, 999999);
        bool hallada = false;

        for (int i = 0; i < n; i++) {
            if (lista[i].id == idBuscado) {
                Lugar l;
                cout << "\nEncontrada -> ID " << lista[i].id
                     << " | Jugador: " << lista[i].nombreJugador
                     << " | Lugar: " << (leerLugar(lista[i].idLugarActual, l) ? l.nombre : "???")
                     << " | Victorias: " << lista[i].combatesGanados
                     << " | Monedas: " << lista[i].monedas
                     << " | Pasos: " << lista[i].pasos << endl;
                hallada = true;
                break;
            }
        }
        if (!hallada) cout << "No existe una partida activa con ID " << idBuscado << "." << endl;
    } else {
        char buscado[25];
        char buscadoMin[25];
        cout << "Ingresa el nombre (o parte del nombre):" << endl;
        leerTexto(buscado, sizeof(buscado));
        strcpy(buscadoMin, buscado);
        aMinusculas(buscadoMin);

        bool hallada = false;
        for (int i = 0; i < n; i++) {
            char nombreMin[25];
            strcpy(nombreMin, lista[i].nombreJugador);
            aMinusculas(nombreMin);
            if (strstr(nombreMin, buscadoMin) != NULL) {
                Lugar l;
                cout << "ID " << lista[i].id
                     << " | Jugador: " << lista[i].nombreJugador
                     << " | Lugar: " << (leerLugar(lista[i].idLugarActual, l) ? l.nombre : "???")
                     << " | Victorias: " << lista[i].combatesGanados
                     << " | Monedas: " << lista[i].monedas << endl;
                hallada = true;
            }
        }
        if (!hallada) cout << "No se encontraron partidas con ese nombre." << endl;
    }
}

void menuReportes(int idPartida) {
    int op;
    do {
        cout << "\n=== REPORTES ===" << endl;
        cout << "1. Ranking" << endl;
        cout << "2. Mochila" << endl;
        cout << "3. Bestiario (mas derrotados)" << endl;
        cout << "4. Buscar item" << endl;
        cout << "5. Buscar enemigo" << endl;
        cout << "6. Estadisticas de combate" << endl;
        cout << "7. Buscar partida (ID o nombre)" << endl;
        cout << "0. Volver" << endl;
        op = leerEntero(0, 7);

        if (op == 1) reporteRanking();
        else if (op == 2) reporteInventario(idPartida);
        else if (op == 3) reporteBestiario();
        else if (op == 4) reporteBuscarItem();
        else if (op == 5) reporteBuscarEnemigo();
        else if (op == 6) reporteEstadisticasCombate();
        else if (op == 7) reporteBuscarPartida();
    } while (op != 0);
}
