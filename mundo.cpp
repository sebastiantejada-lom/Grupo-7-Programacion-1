#include "mundo.h"
#include "archivos.h"
#include "combate.h"
#include "datos_iniciales.h"
#include "log.h"
#include "menu.h"
#include "inventario.h"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <ctime>

using namespace std;

const char ARCHIVO_MAPA[] = "mapa.dat";


int numeroAleatorioMundo(int minimo, int maximo) {
    return minimo + rand() % (maximo - minimo + 1);
}

void registrarMundo(const char quien[], const char accion[], int numero) {
    escribirLogAccion(quien, accion, numero);
}


void conectarLugares(Mapa& m, int a, int b, bool conectar) {
    if (a >= 0 && a < MAX_LUGARES && b >= 0 && b < MAX_LUGARES && a != b) {
        m.ady[a][b] = conectar;
        m.ady[b][a] = conectar;
    }
}

bool estanConectados(const Mapa& m, int a, int b) {
    if (a < 0 || a >= MAX_LUGARES || b < 0 || b >= MAX_LUGARES) return false;
    return m.ady[a][b];
}

int buscarLugarPorNombre(const char parte[]) {
    for (int id = 0; id < MAX_LUGARES; id++) {
        Lugar l;
        if (leerLugar(id, l) && strstr(l.nombre, parte) != 0) return id;
    }
    return SIN_ID;
}

int conectarPorNombre(Mapa& m, const char parteA[], const char parteB[]) {
    int a = buscarLugarPorNombre(parteA);
    int b = buscarLugarPorNombre(parteB);
    if (a == SIN_ID || b == SIN_ID) return 0;
    conectarLugares(m, a, b, true);
    return 1;
}

int mapaPorDefecto(Mapa& m) {
    memset(&m, 0, sizeof(Mapa));
    int n = 0;
    n += conectarPorNombre(m, "Plaza", "Mercado");
    n += conectarPorNombre(m, "Plaza", "Telef");
    n += conectarPorNombre(m, "Mercado", "Mina");
    n += conectarPorNombre(m, "Telef", "Valle");
    n += conectarPorNombre(m, "Valle", "Mina");
    n += conectarPorNombre(m, "Valle", "UCB");
    n += conectarPorNombre(m, "Mina", "UCB");
    return n;
}

void guardarMapa(const Mapa& m) {
    ofstream out(ARCHIVO_MAPA, ios::binary);
    if (out) {
        out.write(reinterpret_cast<const char*>(&m), sizeof(Mapa));
    }
}

void cargarMapa(Mapa& m) {
    memset(&m, 0, sizeof(Mapa));
    ifstream in(ARCHIVO_MAPA, ios::binary);
    bool cargado = false;
    if (in) {
        in.read(reinterpret_cast<char*>(&m), sizeof(Mapa));
        cargado = (in.gcount() == (streamsize)sizeof(Mapa));
    }

    if (!cargado) {
        if (mapaPorDefecto(m) > 0) guardarMapa(m);
    }
}

int listarVecinos(const Mapa& m, int idLugar, int vecinos[]) {
    if (idLugar < 0 || idLugar >= MAX_LUGARES) return 0;
    int n = 0;
    for (int j = 0; j < MAX_LUGARES; j++) {
        Lugar l;
        if (m.ady[idLugar][j] && leerLugar(j, l)) {
            vecinos[n] = j;
            n++;
        }
    }
    return n;
}

int elegirDestino(const Mapa& m, int idActual) {
    Lugar actual;
    if (!leerLugar(idActual, actual)) return -1;

    int vecinos[MAX_LUGARES];
    int n = listarVecinos(m, idActual, vecinos);

    cout << "\n=== MAPA ===" << endl;
    cout << "Estas en: " << actual.nombre << endl;
    if (n == 0) {
        cout << "No hay calles conectadas a este lugar." << endl;
        return -1;
    }

    cout << "Puedes ir a:" << endl;
    for (int i = 0; i < n; i++) {
        Lugar l;
        leerLugar(vecinos[i], l);
        cout << i + 1 << ". " << l.nombre << " (peligro " << l.nivelPeligro << ")" << endl;
    }
    cout << "0. Quedarme aqui" << endl;

    int op = pedirOpcion(0, n, 0);
    if (op == 0) return -1;
    return vecinos[op - 1];
}





bool guardarJuego(Partida& p, Personaje grupo[], int cantidad) {
    time_t ahora = time(0);
    tm* t = localtime(&ahora);
    p.ultimoGuardado.dia = t->tm_mday;
    p.ultimoGuardado.mes = t->tm_mon + 1;
    p.ultimoGuardado.anio = t->tm_year + 1900;
    return guardarProgreso(p, grupo, cantidad);
}


int elegirEnemigoDelLugar(const Lugar& l) {
    int validos[3];
    int n = 0;
    for (int k = 0; k < 3; k++) {
        Enemigo e;
        if (l.idEnemigos[k] != SIN_ID && leerEnemigo(l.idEnemigos[k], e)) {
            validos[n] = l.idEnemigos[k];
            n++;
        }
    }
    if (n == 0) return SIN_ID;
    return validos[numeroAleatorioMundo(0, n - 1)];
}

int eventoEnemigo(Partida& p, Personaje grupo[], int cantidad, const Lugar& l) {
    int idEnemigo = elegirEnemigoDelLugar(l);
    if (idEnemigo == SIN_ID) {
        cout << "La calle esta tranquila. Nadie te molesta." << endl;
        return JUEGO_SIGUE;
    }

    int r = combatir(p, grupo, cantidad, idEnemigo);
    if (r == COMBATE_PERDIO) return JUEGO_PERDIO;

    guardarJuego(p, grupo, cantidad);   
    return JUEGO_SIGUE;
}

void eventoTesoro(Partida& p, const Lugar& l) {
    int peligro = l.nivelPeligro;
    if (peligro < 1) peligro = 1;

    
    int n = 0;
    Item items[MAX_REGISTROS];
    if (numeroAleatorioMundo(1, 2) == 1) n = listarItems(items, MAX_REGISTROS);

    if (n > 0) {
        Item it = items[numeroAleatorioMundo(0, n - 1)];
        agregarItem(p.id, it.id, 1);
        cout << "Encuentras algo tirado en la vereda: " << it.nombre << "!" << endl;
        registrarMundo(p.nombreJugador, "encuentra item", it.id);
    } else {
        int monedas = numeroAleatorioMundo(5, 15) + 5 * peligro;
        p.monedas += monedas;
        cout << "Encuentras un monedero olvidado: +" << monedas << " monedas." << endl;
        registrarMundo(p.nombreJugador, "encuentra monedas", monedas);
    }
}

void eventoNPC(Partida& p, const Lugar& l) {
    NPC todos[MAX_REGISTROS];
    int total = listarNPCs(todos, MAX_REGISTROS);

    int aqui[MAX_REGISTROS];    
    int n = 0;
    for (int i = 0; i < total; i++) {
        if (todos[i].activo && todos[i].idLugar == l.id) {
            aqui[n] = i;
            n++;
        }
    }

    if (n == 0) {
        cout << "No ves a nadie conocido por aqui." << endl;
    } else {
        NPC npc = todos[aqui[numeroAleatorioMundo(0, n - 1)]];
        cout << "\n" << npc.nombre << " te dice:" << endl;
        cout << "  \"" << npc.dialogo << "\"" << endl;
        registrarMundo(p.nombreJugador, "habla con", npc.id);

        if (npc.idItemRegalo != SIN_ID && numeroAleatorioMundo(1, 3) == 1) {
            Item it;
            if (leerItem(npc.idItemRegalo, it)) {
                agregarItem(p.id, it.id, 1);
                cout << npc.nombre << " te regala: " << it.nombre << "!" << endl;
            }
        }
    }
}

int explorar(Partida& p, Personaje grupo[], int cantidad) {
    Lugar l;
    if (!leerLugar(p.idLugarActual, l)) {
        cout << "No reconoces este lugar..." << endl;
        return JUEGO_SIGUE;
    }

    p.pasos++;
    cout << "\nExploras " << l.nombre << "..." << endl;


    int limEnemigo = 20 + 10 * l.nivelPeligro;
    if (limEnemigo < 20) limEnemigo = 20;
    if (limEnemigo > 70) limEnemigo = 70;
    int limTesoro = limEnemigo + 15;
    int limNPC = limTesoro + 15;

    int tirada = numeroAleatorioMundo(1, 100);
    int estado = JUEGO_SIGUE;

    if (tirada <= limEnemigo) {
        estado = eventoEnemigo(p, grupo, cantidad, l);
    } else if (tirada <= limTesoro) {
        eventoTesoro(p, l);
    } else if (tirada <= limNPC) {
        eventoNPC(p, l);
    } else {
        cout << "No pasa nada. Solo ves pasar los minibuses." << endl;
    }

    if (estado == JUEGO_SIGUE) pausar();
    return estado;
}


int viajar(const Mapa& m, Partida& p, Personaje grupo[], int cantidad) {
    int destino = elegirDestino(m, p.idLugarActual);
    if (destino == -1) return JUEGO_SIGUE;

    Lugar l;
    if (!leerLugar(destino, l)) {
        cout << "Ese lugar ya no existe." << endl;
        return JUEGO_SIGUE;
    }

    p.pasos++;
    cout << "\nCaminas hacia " << l.nombre << "..." << endl;
    registrarMundo(p.nombreJugador, "viaja a", destino);

    if (strstr(l.nombre, "UCB") != 0) {
        cout << "Llegas a la UCB... el Examen Final te espera!" << endl;
        int r = combatir(p, grupo, cantidad, ENEMIGO_EXAMEN_FINAL);
        if (r == COMBATE_PERDIO) return JUEGO_PERDIO;
        if (r == COMBATE_GANO) {
            p.idLugarActual = destino;
            return JUEGO_GANO;
        }
        cout << "Retrocedes antes de entrar al aula." << endl;   
        return JUEGO_SIGUE;
    }

    p.idLugarActual = destino;
    return JUEGO_SIGUE;
}
