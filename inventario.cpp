#include "inventario.h"
#include "archivos.h"
#include <iostream>
#include <cstring>
using namespace std;

void agregarItem(int idPartida, int idItem, int cantidad) {
    Inventario inv;
    if (!leerInventario(idPartida, idItem, inv)) {   // todavia no lo tiene
        inv.idPartida = idPartida;
        inv.idItem = idItem;
        inv.cantidad = 0;
    }
    inv.cantidad = inv.cantidad + cantidad;
    guardarInventario(inv);
}

int cargarInventario(int idPartida, LineaInventario lista[]) {
    Inventario inv[MAX_REGISTROS];
    int total = listarInventarioDePartida(idPartida, inv, MAX_REGISTROS);

    int n = 0;
    for (int i = 0; i < total; i++) {
        Item it;
        if (leerItem(inv[i].idItem, it)) {
            lista[n].item = it;
            lista[n].cantidad = inv[i].cantidad;
            n++;
        }
    }

    // Ordenacion por SELECCION: busca el menor y lo pone adelante
    for (int i = 0; i < n - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++) {
            if (strcmp(lista[j].item.nombre, lista[menor].item.nombre) < 0) {
                menor = j;
            }
        }
        LineaInventario aux = lista[i];
        lista[i] = lista[menor];
        lista[menor] = aux;
    }
    return n;
}

void mostrarInventario(int idPartida) {
    LineaInventario lista[MAX_REGISTROS];
    int n = cargarInventario(idPartida, lista);

    cout << "\n=== MOCHILA ===" << endl;
    if (n == 0) {
        cout << "Esta vacia." << endl;
    }
    int valorTotal = 0;
    for (int i = 0; i < n; i++) {
        cout << lista[i].item.nombre << " x" << lista[i].cantidad << endl;
        valorTotal = valorTotal + lista[i].item.precio * lista[i].cantidad;
    }
    cout << "Valor total: " << valorTotal << " Bs" << endl;
}
