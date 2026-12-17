#include "reportes.h"
#include "archivos.h"
#include "inventario.h"
#include "utils.h"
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
    } else {
        mostrarInventario(idPartida);
    }
}

void mostrarEnemigo(Enemigo e) {
    cout << e.nombre << " - HP " << e.hp << ", ATQ " << e.ataque
         << ", DEF " << e.defensa << endl;
}

// 3. Enemigos del mas fuerte al mas debil (BURBUJA)
void reporteBestiario() {
    Enemigo lista[MAX_REGISTROS];
    int n = listarEnemigos(lista, MAX_REGISTROS);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (lista[j].hp < lista[j + 1].hp) {
                Enemigo aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }

    cout << "\n=== BESTIARIO ===" << endl;
    for (int i = 0; i < n; i++) {
        mostrarEnemigo(lista[i]);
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
    bool encontrado = false;
    while (inicio <= fin && !encontrado) {
        int medio = (inicio + fin) / 2;
        int comparacion = strcmp(buscado, lista[medio].nombre);
        if (comparacion == 0) {
            mostrarEnemigo(lista[medio]);
            encontrado = true;
        } else if (comparacion < 0) {
            fin = medio - 1;                // esta en la mitad de arriba
        } else {
            inicio = medio + 1;             // esta en la mitad de abajo
        }
    }
    if (!encontrado) cout << "No se encontro." << endl;
}

void menuReportes(int idPartida) {
    int op;
    do {
        cout << "\n=== REPORTES ===" << endl;
        cout << "1. Ranking" << endl;
        cout << "2. Mochila" << endl;
        cout << "3. Bestiario" << endl;
        cout << "4. Buscar item" << endl;
        cout << "5. Buscar enemigo" << endl;
        cout << "0. Volver" << endl;
        op = leerEntero(0, 5);

        if (op == 1) reporteRanking();
        else if (op == 2) reporteInventario(idPartida);
        else if (op == 3) reporteBestiario();
        else if (op == 4) reporteBuscarItem();
        else if (op == 5) reporteBuscarEnemigo();
    } while (op != 0);
}
