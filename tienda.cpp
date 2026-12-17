#include "tienda.h"
#include "archivos.h"
#include "inventario.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_CARRITO = 20;

// ---------- Productos ----------

void agregarProducto(const char nombre[], const char efecto[], int valor, int precio) {
    Item it;
    copiarTexto(it.nombre, sizeof(it.nombre), nombre);
    copiarTexto(it.efecto, sizeof(it.efecto), efecto);
    it.valor = valor;
    it.precio = precio;
    crearItem(it);
}

void cargarItemsTienda() {
    Item items[MAX_REGISTROS];
    int n = listarItems(items, MAX_REGISTROS);

    bool yaEstan = false;
    for (int i = 0; i < n; i++) {
        if (strcmp(items[i].nombre, "Tucumana") == 0) yaEstan = true;
    }

    if (!yaEstan) {
        //               nombre               efecto     valor precio
        agregarProducto("Tucumana",          "CURA_HP",   20,   7);
        agregarProducto("Chairo paceño",     "CURA_HP",   45,  15);
        agregarProducto("Silpancho",         "CURA_HP",   80,  28);
        agregarProducto("Mocochinchi",       "CURA_PP",   10,   4);
        agregarProducto("Charque",           "BUFF",       5,   8);
        agregarProducto("Chicote",           "ARMA",       3,  30);
        agregarProducto("Honda andina",      "ARMA",       5,  50);
        agregarProducto("Poncho rojo",       "ARMADURA",   2,  25);
        agregarProducto("Guardatojo minero", "ARMADURA",   4,  45);
    }
}

// true si el item se equipa en vez de ir a la mochila
bool esEquipo(Item it) {
    return strcmp(it.efecto, "ARMA") == 0 || strcmp(it.efecto, "ARMADURA") == 0;
}

void mostrarProducto(Item it) {
    cout << it.nombre << " - " << it.precio << " Bs  (";
    if (strcmp(it.efecto, "CURA_HP") == 0) cout << "cura " << it.valor << " HP";
    else if (strcmp(it.efecto, "CURA_PP") == 0) cout << "recupera " << it.valor << " PP";
    else if (strcmp(it.efecto, "BUFF") == 0) cout << "+" << it.valor << " ataque en un combate";
    else if (strcmp(it.efecto, "ARMA") == 0) cout << "arma: +" << it.valor << " ataque";
    else cout << "proteccion: +" << it.valor << " defensa";
    cout << ")" << endl;
}

// ---------- Carrito ----------
// Es un arreglo en memoria. Cada casilla es un producto y su cantidad.

int totalCarrito(LineaInventario carrito[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total = total + carrito[i].item.precio * carrito[i].cantidad;
    }
    return total;
}

void mostrarCarrito(LineaInventario carrito[], int n) {
    cout << "\n--- Carrito ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << carrito[i].cantidad << " x " << carrito[i].item.nombre << endl;
    }
    cout << "TOTAL: " << totalCarrito(carrito, n) << " Bs" << endl;
}

void agregarAlCarrito(LineaInventario carrito[], int& n) {
    if (n == MAX_CARRITO) {
        cout << "El carrito esta lleno." << endl;
    } else {
        Item items[MAX_REGISTROS];
        int total = listarItems(items, MAX_REGISTROS);

        cout << "\nQue vas a llevar, caserito?" << endl;
        for (int i = 0; i < total; i++) {
            cout << i + 1 << ". ";
            mostrarProducto(items[i]);
        }
        cout << "0. Volver" << endl;

        int op = leerEntero(0, total);
        if (op != 0) {
            cout << "Cuantos? (0 a 9)" << endl;
            int cantidad = leerEntero(0, 9);
            if (cantidad != 0) {
                carrito[n].item = items[op - 1];
                carrito[n].cantidad = cantidad;
                n++;
            }
        }
    }
}

// ---------- Compra ----------

// Pregunta quien se pone el arma o la proteccion y le sube el stat
void equipar(Item it, Personaje grupo[], int cantidadGrupo) {
    cout << "\nQuien usa " << it.nombre << "?" << endl;
    for (int i = 0; i < cantidadGrupo; i++) {
        cout << i + 1 << ". " << grupo[i].nombre << " (ATQ " << grupo[i].ataque
             << ", DEF " << grupo[i].defensa << ")" << endl;
    }
    int quien = leerEntero(1, cantidadGrupo) - 1;

    if (strcmp(it.efecto, "ARMA") == 0) {
        grupo[quien].ataque = grupo[quien].ataque + it.valor;
    } else {
        grupo[quien].defensa = grupo[quien].defensa + it.valor;
    }
    actualizarPersonaje(grupo[quien]);
}

// Agrega la compra al final de recibos.txt
void escribirRecibo(Partida p, LineaInventario carrito[], int n) {
    Fecha f = fechaActual();
    ofstream out("recibos.txt", ios::app);
    out << "===== TIENDA DONA REMEDIOS =====" << endl;
    out << "Fecha: " << f.dia << "/" << f.mes << "/" << f.anio << endl;
    out << "Cliente: " << p.nombreJugador << endl;
    for (int i = 0; i < n; i++) {
        out << carrito[i].cantidad << " x " << carrito[i].item.nombre << " = "
            << carrito[i].item.precio * carrito[i].cantidad << " Bs" << endl;
    }
    out << "TOTAL: " << totalCarrito(carrito, n) << " Bs" << endl;
    out << "Saldo: " << p.monedas << " Bs" << endl;
    out << endl;
}

// Devuelve true si se hizo la compra
bool pagar(Partida& p, Personaje grupo[], int cantidadGrupo, LineaInventario carrito[], int n) {
    bool comprado = false;

    if (n == 0) {
        cout << "El carrito esta vacio." << endl;
    } else {
        mostrarCarrito(carrito, n);
        int total = totalCarrito(carrito, n);

        if (total > p.monedas) {
            cout << "No te alcanza, tienes " << p.monedas << " Bs." << endl;
        } else {
            cout << "1. Confirmar  0. Cancelar" << endl;
            if (leerEntero(0, 1) == 1) {
                p.monedas = p.monedas - total;
                actualizarPartida(p);

                for (int i = 0; i < n; i++) {
                    if (esEquipo(carrito[i].item)) {
                        for (int j = 0; j < carrito[i].cantidad; j++) {
                            equipar(carrito[i].item, grupo, cantidadGrupo);
                        }
                    } else {
                        agregarItem(p.id, carrito[i].item.id, carrito[i].cantidad);
                    }
                }

                escribirRecibo(p, carrito, n);
                cout << "Gracias caserito! Tu recibo esta en recibos.txt" << endl;
                comprado = true;
            }
        }
    }
    return comprado;
}

void abrirTienda(Partida& p, Personaje grupo[], int cantidadGrupo) {
    cargarItemsTienda();

    LineaInventario carrito[MAX_CARRITO];
    int n = 0;
    int op;

    do {
        cout << "\n=== TIENDA DONA REMEDIOS ===  Tienes " << p.monedas << " Bs" << endl;
        cout << "1. Agregar al carrito" << endl;
        cout << "2. Ver carrito" << endl;
        cout << "3. Vaciar carrito" << endl;
        cout << "4. Pagar" << endl;
        cout << "0. Salir" << endl;
        op = leerEntero(0, 4);

        if (op == 1) {
            agregarAlCarrito(carrito, n);
        } else if (op == 2) {
            mostrarCarrito(carrito, n);
        } else if (op == 3) {
            n = 0;
        } else if (op == 4) {
            if (pagar(p, grupo, cantidadGrupo, carrito, n)) n = 0;
        }
    } while (op != 0);
}
