#include "combate.h"
#include "archivos.h"
#include "datos_iniciales.h"
#include "log.h"

#include <iostream>
#include <cstdlib>
#include <cstring>

using namespace std;

const int MAX_GRUPO = 3;
const int VEL_ENEMIGO = 7;

// Datos que solo viven durante la pelea
struct EstadoCombate {
    int hpEnemigo;
    int fase;                       // solo para el jefe final
    int turnosSoroche;              // turnos que el enemigo esta debil
    bool defiende[MAX_GRUPO];
    bool pierdeTurno[MAX_GRUPO];    // salteña chorreada
    int bonusAtaque[MAX_GRUPO];     // mate de coca
};

// ---------- Ayudantes (static: solo se usan aqui) ----------

int numeroAleatorioCombate(int minimo, int maximo) {
    return minimo + rand() % (maximo - minimo + 1);
}

// Pide un numero entre minimo y maximo sin caerse si escriben letras
int leerOpcionCombate(int minimo, int maximo) {
    int n = minimo;
    bool valido = false;

    while (!valido && !cin.eof()) {
        cout << "> ";
        cin >> n;
        bool ok = !cin.fail();
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (ok && n >= minimo && n <= maximo) {
            valido = true;
        } else if (!cin.eof()) {
            cout << "Opcion invalida." << endl;
        }
    }

    if (!valido) {
        n = minimo;
    }
    return n;
}

int calcularDanioCombate(int ataque, int defensa) {
    int d = ataque - defensa / 2 + numeroAleatorioCombate(0, 3);
    if (d < 1) d = 1;
    return d;
}

bool hayHeroeVivoCombate(Personaje grupo[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        if (grupo[i].hp > 0) return true;
    }
    return false;
}

void registrarCombate(const char quien[], const char accion[], int numero) {
    escribirLogAccion(quien, accion, numero);
}

void mostrarEstadoCombate(Personaje grupo[], int cantidad, const Enemigo& e, const EstadoCombate& est) {
    cout << "\n" << e.nombre << "  HP " << est.hpEnemigo << "/" << e.hp << endl;
    for (int i = 0; i < cantidad; i++) {
        cout << "  " << grupo[i].nombre << "  HP " << grupo[i].hp << "/" << grupo[i].hpMax
             << "  PP " << grupo[i].pp << "/" << grupo[i].ppMax << endl;
    }
}

// Elige un heroe que siga en pie
static int elegirHeroe(Personaje grupo[], int cantidad) {
    int t;
    do {
        cout << "A quien?" << endl;
        for (int i = 0; i < cantidad; i++) {
            cout << i + 1 << ". " << grupo[i].nombre << " (HP " << grupo[i].hp << ")" << endl;
        }
        t = leerOpcionCombate(1, cantidad) - 1;
        if (grupo[t].hp <= 0) cout << "Esta fuera de combate." << endl;
    } while (grupo[t].hp <= 0);
    return t;
}

// Ordena los turnos por velocidad (burbuja). El enemigo es el indice 'cantidad'.
void ordenarTurnosCombate(int cola[], Personaje grupo[], int cantidad) {
    int vel[MAX_GRUPO + 1];
    for (int i = 0; i < cantidad; i++) {
        cola[i] = i;
        vel[i] = grupo[i].velocidad;
    }
    cola[cantidad] = cantidad;
    vel[cantidad] = VEL_ENEMIGO;

    for (int a = 0; a < cantidad; a++) {
        for (int b = 0; b < cantidad - a; b++) {
            if (vel[cola[b]] < vel[cola[b + 1]]) {
                int aux = cola[b];
                cola[b] = cola[b + 1];
                cola[b + 1] = aux;
            }
        }
    }
}

// Sube de nivel si le alcanza la exp
void revisarNivelCombate(Personaje& h) {
    while (h.exp >= h.nivel * 30) {
        h.exp -= h.nivel * 30;
        h.nivel++;
        h.hpMax += 5;
        h.ppMax += 3;
        h.ataque += 2;
        h.defensa += 1;
        cout << h.nombre << " sube al nivel " << h.nivel << "!" << endl;
    }
}

// ---------- Acciones del heroe ----------

// Devuelve false si se arrepiente (no gasta el turno)
bool usarHabilidadCombate(int i, Personaje grupo[], int cantidad, Enemigo& e, EstadoCombate& est) {
    Habilidad lista[4];
    int n = 0;

    cout << "Habilidades:" << endl;
    for (int k = 0; k < 4; k++) {
        Habilidad h;
        if (grupo[i].idHabilidades[k] != SIN_ID && leerHabilidad(grupo[i].idHabilidades[k], h)) {
            lista[n] = h;
            n++;
            cout << n << ". " << h.nombre << " (" << h.costoPP << " PP, " << h.tipo << ")" << endl;
        }
    }
    if (n == 0) {
        cout << "No tiene habilidades." << endl;
        return false;
    }
    cout << "0. Volver" << endl;

    int op = leerOpcionCombate(0, n);
    if (op == 0) return false;

    Habilidad h = lista[op - 1];
    if (grupo[i].pp < h.costoPP) {
        cout << "No alcanza el PP." << endl;
        return false;
    }

    if (strcmp(h.tipo, "CURA") == 0) {
        int t = elegirHeroe(grupo, cantidad);
        grupo[i].pp -= h.costoPP;
        grupo[t].hp += h.poder;
        if (grupo[t].hp > grupo[t].hpMax) grupo[t].hp = grupo[t].hpMax;
        cout << grupo[i].nombre << " usa " << h.nombre << " y cura a " << grupo[t].nombre << "." << endl;
        registrarCombate(grupo[i].nombre, h.nombre, h.poder);
    } else if (strcmp(h.tipo, "ESTADO") == 0) {
        grupo[i].pp -= h.costoPP;
        est.turnosSoroche = h.poder;
        cout << grupo[i].nombre << " usa " << h.nombre << ": " << e.nombre << " se marea!" << endl;
        registrarCombate(grupo[i].nombre, h.nombre, h.poder);
    } else {    // DANIO
        grupo[i].pp -= h.costoPP;
        int d = calcularDanioCombate((grupo[i].ataque + est.bonusAtaque[i]) / 2 + h.poder, e.defensa);
        est.hpEnemigo -= d;
        if (est.hpEnemigo < 0) est.hpEnemigo = 0;
        cout << grupo[i].nombre << " usa " << h.nombre << ": " << d << " de danio!" << endl;
        registrarCombate(grupo[i].nombre, h.nombre, d);
    }
    return true;
}

// Devuelve false si se arrepiente (no gasta el turno)
bool usarItemCombate(int i, Partida& p, Personaje grupo[], int cantidad, EstadoCombate& est) {
    Inventario inv[MAX_REGISTROS];
    int n = listarInventarioDePartida(p.id, inv, MAX_REGISTROS);
    if (n == 0) {
        cout << "No tienes items." << endl;
        return false;
    }

    cout << "Items:" << endl;
    for (int k = 0; k < n; k++) {
        Item it;
        if (leerItem(inv[k].idItem, it)) {
            cout << k + 1 << ". " << it.nombre << " x" << inv[k].cantidad << endl;
        } else {
            cout << k + 1 << ". ??? x" << inv[k].cantidad << endl;
        }
    }
    cout << "0. Volver" << endl;

    int op = leerOpcionCombate(0, n);
    if (op == 0) return false;

    Item it;
    if (!leerItem(inv[op - 1].idItem, it)) {
        cout << "Item invalido." << endl;
        return false;
    }

    int t = elegirHeroe(grupo, cantidad);

    if (strcmp(it.efecto, "CURA_HP") == 0) {
        grupo[t].hp += it.valor;
        if (grupo[t].hp > grupo[t].hpMax) grupo[t].hp = grupo[t].hpMax;
        cout << grupo[t].nombre << " recupera vida con " << it.nombre << "." << endl;
    } else if (strcmp(it.efecto, "CURA_PP") == 0) {
        grupo[t].pp += it.valor;
        if (grupo[t].pp > grupo[t].ppMax) grupo[t].pp = grupo[t].ppMax;
        cout << grupo[t].nombre << " recupera PP con " << it.nombre << "." << endl;
    } else if (strcmp(it.efecto, "BUFF") == 0) {
        est.bonusAtaque[t] += it.valor;
        cout << grupo[t].nombre << " sube su ataque con " << it.nombre << "." << endl;
    }

    // Salteña con prisa: se chorrea el jugo y pierde el siguiente turno
    if (it.id == ITEM_SALTENA && numeroAleatorioCombate(1, 4) == 1) {
        est.pierdeTurno[i] = true;
        cout << "Se chorreo el jugo! " << grupo[i].nombre << " pierde su proximo turno." << endl;
    }

    inv[op - 1].cantidad--;
    guardarInventario(inv[op - 1]);
    registrarCombate(grupo[i].nombre, it.nombre, it.valor);
    return true;
}

// Devuelve true si el grupo huyo
bool ejecutarTurnoHeroe(int i, Partida& p, Personaje grupo[], int cantidad, Enemigo& e, EstadoCombate& est) {
    est.defiende[i] = false;

    if (est.pierdeTurno[i]) {
        cout << grupo[i].nombre << " se limpia el jugo y pierde el turno." << endl;
        est.pierdeTurno[i] = false;
        return false;
    }

    bool turnoUsado = false;
    while (!turnoUsado) {
        cout << "\nTurno de " << grupo[i].nombre << endl;
        cout << "1. Atacar  2. Habilidad  3. Items  4. Defender  5. Huir" << endl;
        int op = leerOpcionCombate(1, 5);

        if (op == 1) {
            int d = calcularDanioCombate(grupo[i].ataque + est.bonusAtaque[i], e.defensa);
            est.hpEnemigo -= d;
            if (est.hpEnemigo < 0) est.hpEnemigo = 0;
            cout << grupo[i].nombre << " ataca: " << d << " de danio." << endl;
            registrarCombate(grupo[i].nombre, "ataca", d);
            turnoUsado = true;
        } else if (op == 2) {
            turnoUsado = usarHabilidadCombate(i, grupo, cantidad, e, est);
        } else if (op == 3) {
            turnoUsado = usarItemCombate(i, p, grupo, cantidad, est);
        } else if (op == 4) {
            est.defiende[i] = true;
            cout << grupo[i].nombre << " se defiende." << endl;
            registrarCombate(grupo[i].nombre, "defiende", 0);
            turnoUsado = true;
        } else {
            if (e.id == ENEMIGO_EXAMEN_FINAL) {
                cout << "No puedes huir del examen final!" << endl;
            } else if (numeroAleatorioCombate(1, 2) == 1) {
                cout << "El grupo logra escapar." << endl;
                return true;
            } else {
                cout << "No lograron escapar." << endl;
                turnoUsado = true;
            }
        }
    }
    return false;
}

// ---------- Turno del enemigo ----------

// El Examen Final cambia de fase segun su vida
void revisarFaseCombate(const Enemigo& e, EstadoCombate& est) {
    if (e.id == ENEMIGO_EXAMEN_FINAL) {
        int fase = 1;
        if (est.hpEnemigo * 3 <= e.hp * 2) {
            fase = 2;
        }
        if (est.hpEnemigo * 3 <= e.hp) {
            fase = 3;
        }

        if (fase > est.fase) {
            est.fase = fase;
            if (fase == 2) {
                cout << "\nFASE 2: aparecen las integrales dobles!" << endl;
            }
            if (fase == 3) {
                cout << "\nFASE 3: examen oral con el docente!" << endl;
            }
            registrarCombate(e.nombre, "cambia de fase", fase);
        }
    }
}

void ejecutarTurnoEnemigo(int cantidad, Personaje grupo[], const Enemigo& e, EstadoCombate& est) {
    revisarFaseCombate(e, est);

    int ataque = e.ataque + (est.fase - 1) * 5;
    if (est.turnosSoroche > 0) {
        ataque = ataque / 2;
        est.turnosSoroche--;
        cout << e.nombre << " tiene soroche y pega mas flojo." << endl;
    }

    int blanco;
    do {
        blanco = numeroAleatorioCombate(0, cantidad - 1);
    } while (grupo[blanco].hp <= 0);

    int defensa = grupo[blanco].defensa;
    if (est.defiende[blanco]) defensa = defensa * 2;

    int d = calcularDanioCombate(ataque, defensa);
    grupo[blanco].hp -= d;
    if (grupo[blanco].hp < 0) grupo[blanco].hp = 0;

    cout << e.nombre << " golpea a " << grupo[blanco].nombre << ": " << d << " de danio." << endl;
    registrarCombate(e.nombre, "ataca", d);
    if (grupo[blanco].hp == 0) cout << grupo[blanco].nombre << " cae!" << endl;
}

// ---------- Premios ----------

static void darPremios(Partida& p, Personaje grupo[], int cantidad, const Enemigo& e) {
    p.monedas += e.monedasDa;
    p.combatesGanados++;
    cout << "\nVictoria! +" << e.expDa << " exp, +" << e.monedasDa << " monedas." << endl;

    for (int i = 0; i < cantidad; i++) {
        if (grupo[i].hp > 0) {
            grupo[i].exp += e.expDa;
            revisarNivelCombate(grupo[i]);
        }
    }

    // 50% de soltar su item
    if (e.idItemDrop != SIN_ID && numeroAleatorioCombate(1, 2) == 1) {
        Item it;
        if (leerItem(e.idItemDrop, it)) {
            Inventario inv;
            if (!leerInventario(p.id, e.idItemDrop, inv)) {
                inv.idPartida = p.id;
                inv.idItem = e.idItemDrop;
                inv.cantidad = 0;
            }
            inv.cantidad++;
            guardarInventario(inv);
            cout << e.nombre << " solto: " << it.nombre << "!" << endl;
        }
    }
}

// ---------- La funcion principal ----------

int combatir(Partida& p, Personaje grupo[], int cantidad, int idEnemigo) {
    Enemigo e;
    if (!leerEnemigo(idEnemigo, e)) return COMBATE_HUYO;
    if (cantidad > MAX_GRUPO) cantidad = MAX_GRUPO;

    EstadoCombate est;
    est.hpEnemigo = e.hp;
    est.fase = 1;
    est.turnosSoroche = 0;
    for (int i = 0; i < MAX_GRUPO; i++) {
        est.defiende[i] = false;
        est.pierdeTurno[i] = false;
        est.bonusAtaque[i] = 0;
    }

    cout << "\n*** Aparece " << e.nombre << "! ***" << endl;
    registrarCombate(p.nombreJugador, "inicia combate contra", idEnemigo);

    int resultado = -1;
    int turnos = 0;

    while (resultado == -1) {
        turnos++;
        mostrarEstadoCombate(grupo, cantidad, e, est);

        int cola[MAX_GRUPO + 1];
        ordenarTurnosCombate(cola, grupo, cantidad);

        for (int k = 0; k <= cantidad && resultado == -1; k++) {
            int quien = cola[k];

            if (quien == cantidad) {
                ejecutarTurnoEnemigo(cantidad, grupo, e, est);
            } else if (grupo[quien].hp > 0) {
                if (ejecutarTurnoHeroe(quien, p, grupo, cantidad, e, est)) resultado = COMBATE_HUYO;
            }

            if (resultado == -1 && est.hpEnemigo <= 0) resultado = COMBATE_GANO;
            if (resultado == -1 && !hayHeroeVivoCombate(grupo, cantidad)) resultado = COMBATE_PERDIO;
        }
    }

    if (resultado == COMBATE_GANO) darPremios(p, grupo, cantidad, e);
    if (resultado == COMBATE_PERDIO) cout << "\nEl grupo cae... no llegaron al examen." << endl;

    // Los caidos se levantan con 1 de vida (si no perdieron)
    if (resultado != COMBATE_PERDIO) {
        for (int i = 0; i < cantidad; i++) {
            if (grupo[i].hp <= 0) grupo[i].hp = 1;
        }
    }

    const char* texto = "HUYO";
    if (resultado == COMBATE_GANO) texto = "GANO";
    if (resultado == COMBATE_PERDIO) texto = "PERDIO";
    registrarCombate(texto, e.nombre, turnos);   // fin de combate: resultado, enemigo, turnos

    return resultado;
}