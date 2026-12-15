#include "menu.h"
#include "mundo.h"
#include "editor.h"
#include "archivos.h"
#include "datos_iniciales.h"
#include "log.h"
#include "tienda.h"
#include "reportes.h"

#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

const int TAM_GRUPO = 3;


const int INI_HAB_GRITO    = 1;   
const int INI_HAB_CHALLA   = 2;   
const int INI_HAB_SOROCHE  = 3;   
const int INI_HAB_BOCINAZO = 4;   



int pedirOpcion(int minimo, int maximo, int alCerrar) {
    int n;
    while (true) {
        cout << "> ";
        cin >> n;
        bool ok = !cin.fail();
        if (!ok && cin.eof()) return alCerrar;
        cin.clear();
        cin.ignore(1000, '\n');
        if (ok && n >= minimo && n <= maximo) return n;
        cout << "Opcion invalida." << endl;
    }
}

void leerTexto(const char mensaje[], char destino[], int tam) {
    cout << mensaje;
    destino[0] = '\0';
    cin.getline(destino, tam);
    if (cin.fail() && !cin.eof()) {     
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void pausar() {
    char basura[100];
    cout << "(Enter para continuar)";
    cin.getline(basura, 100);
    if (cin.fail() && !cin.eof()) {
        cin.clear();
        cin.ignore(1000, '\n');
    }
}



static void registrar(const char quien[], const char accion[], int numero) {
    escribirLogAccion(quien, accion, numero);
}

static void mostrarFecha(const Fecha& f) {
    cout << setfill('0') << setw(2) << f.dia << "/" << setw(2) << f.mes << "/" << f.anio << setfill(' ');
}


static int lugarInicial() {
    int primero = SIN_ID;
    for (int id = 0; id < MAX_LUGARES; id++) {
        Lugar l;
        if (leerLugar(id, l)) {
            if (strstr(l.nombre, "Plaza") != 0) return id;
            if (primero == SIN_ID) primero = id;
        }
    }
    return primero;
}

static void armarHeroe(Personaje& h, int idPartida, const char nombre[], int hp, int pp,
                       int ataque, int defensa, int velocidad, int hab1, int hab2) {
    memset(&h, 0, sizeof(Personaje));
    h.id = SIN_ID;                       
    h.idPartida = idPartida;
    strcpy(h.nombre, nombre);
    h.nivel = 1;
    h.exp = 0;
    h.hp = hp;  h.hpMax = hp;
    h.pp = pp;  h.ppMax = pp;
    h.ataque = ataque;
    h.defensa = defensa;
    h.velocidad = velocidad;
    for (int k = 0; k < 4; k++) h.idHabilidades[k] = SIN_ID;
    h.idHabilidades[0] = hab1;
    h.idHabilidades[1] = hab2;
    h.activo = true;
}

static void crearGrupoInicial(int idPartida, Personaje grupo[]) {
   
    armarHeroe(grupo[0], idPartida, "Estudiante", 40, 15, 8, 5, 8, INI_HAB_BOCINAZO, INI_HAB_SOROCHE);
    armarHeroe(grupo[1], idPartida, "Cholita",    45, 10, 12, 4, 6, INI_HAB_GRITO, SIN_ID);
    armarHeroe(grupo[2], idPartida, "Ekeko",      35, 25, 5, 4, 7, INI_HAB_CHALLA, INI_HAB_SOROCHE);
}


static bool elegirPartida(const char titulo[], Partida& elegida) {
    Partida lista[MAX_REGISTROS];
    int n = listarPartidas(lista, MAX_REGISTROS);
    if (n == 0) {
        cout << "No hay partidas guardadas." << endl;
        return false;
    }

    cout << "\n" << titulo << endl;
    for (int i = 0; i < n; i++) {
        Lugar l;
        cout << i + 1 << ". " << lista[i].nombreJugador << " - ";
        if (leerLugar(lista[i].idLugarActual, l)) cout << l.nombre; else cout << "???";
        cout << " - " << lista[i].combatesGanados << " combates ganados - ";
        mostrarFecha(lista[i].ultimoGuardado);
        cout << endl;
    }
    cout << "0. Volver" << endl;

    int op = pedirOpcion(0, n, 0);
    if (op == 0) return false;
    elegida = lista[op - 1];
    return true;
}


static void usarItemFuera(Personaje grupo[], int cantidad, Inventario inv[], int pos[], int m) {
    if (m == 0) {
        cout << "No tienes items." << endl;
        return;
    }

    cout << "Que item? (0 para volver)" << endl;
    int op = pedirOpcion(0, m, 0);
    if (op == 0) return;

    Inventario& fila = inv[pos[op - 1]];
    Item it;
    if (!leerItem(fila.idItem, it)) {
        cout << "Item invalido." << endl;
        return;
    }
    if (strcmp(it.efecto, "BUFF") == 0) {
        cout << it.nombre << " solo sirve durante un combate." << endl;
        return;
    }

    cout << "A quien?" << endl;
    for (int i = 0; i < cantidad; i++) {
        cout << i + 1 << ". " << grupo[i].nombre << " (HP " << grupo[i].hp << "/" << grupo[i].hpMax
             << ", PP " << grupo[i].pp << "/" << grupo[i].ppMax << ")" << endl;
    }
    int t = pedirOpcion(1, cantidad, 1) - 1;

    if (strcmp(it.efecto, "CURA_HP") == 0) {
        grupo[t].hp += it.valor;
        if (grupo[t].hp > grupo[t].hpMax) grupo[t].hp = grupo[t].hpMax;
        cout << grupo[t].nombre << " recupera vida con " << it.nombre << "." << endl;
    } else if (strcmp(it.efecto, "CURA_PP") == 0) {
        grupo[t].pp += it.valor;
        if (grupo[t].pp > grupo[t].ppMax) grupo[t].pp = grupo[t].ppMax;
        cout << grupo[t].nombre << " recupera PP con " << it.nombre << "." << endl;
    }

    fila.cantidad--;
    guardarInventario(fila);
    registrar(grupo[t].nombre, it.nombre, it.valor);
}

void mostrarGrupo(Partida& p, Personaje grupo[], int cantidad) {
    int op = 1;
    while (op != 0) {
        cout << "\n=== GRUPO ===   Monedas: " << p.monedas << endl;
        for (int i = 0; i < cantidad; i++) {
            Personaje& h = grupo[i];
            cout << i + 1 << ". " << h.nombre << "  Nv " << h.nivel
                 << "  (exp " << h.exp << "/" << h.nivel * 30 << ")" << endl;
            cout << "   HP " << h.hp << "/" << h.hpMax << "  PP " << h.pp << "/" << h.ppMax
                 << "  ATQ " << h.ataque << "  DEF " << h.defensa << "  VEL " << h.velocidad << endl;
            cout << "   Habilidades: ";
            bool alguna = false;
            for (int k = 0; k < 4; k++) {
                Habilidad hab;
                if (h.idHabilidades[k] != SIN_ID && leerHabilidad(h.idHabilidades[k], hab)) {
                    if (alguna) cout << ", ";
                    cout << hab.nombre;
                    alguna = true;
                }
            }
            if (!alguna) cout << "ninguna";
            cout << endl;
        }

        Inventario inv[MAX_REGISTROS];
        int n = listarInventarioDePartida(p.id, inv, MAX_REGISTROS);
        int pos[MAX_REGISTROS];     
        int m = 0;
        cout << "\nInventario:" << endl;
        for (int k = 0; k < n; k++) {
            Item it;
            if (inv[k].cantidad > 0 && leerItem(inv[k].idItem, it)) {
                pos[m] = k;
                m++;
                cout << "  " << m << ". " << it.nombre << " x" << inv[k].cantidad
                     << "  (" << it.efecto << " " << it.valor << ")" << endl;
            }
        }
        if (m == 0) cout << "  (vacio)" << endl;

        cout << "\n1. Usar item  0. Volver" << endl;
        op = pedirOpcion(0, 1, 0);
        if (op == 1) usarItemFuera(grupo, cantidad, inv, pos, m);
    }
}

static void pantallaFin(bool gano, const Partida& p) {
    int puntaje = p.combatesGanados * 100 + p.monedas * 2 - p.pasos;
    if (gano) puntaje += 500;
    if (puntaje < 0) puntaje = 0;

    cout << "\n==============================" << endl;
    if (gano) {
        cout << "  VICTORIA! Llegaste a la UCB a tiempo." << endl;
    } else {
        cout << "  GAME OVER. No llegaste al examen." << endl;
    }
    cout << "  Jugador: " << p.nombreJugador << endl;
    cout << "  Combates ganados: " << p.combatesGanados << "   Pasos: " << p.pasos
         << "   Monedas: " << p.monedas << endl;
    cout << "  Puntaje final: " << puntaje << endl;
    cout << "==============================" << endl;
    registrar(p.nombreJugador, gano ? "fin: victoria, puntaje" : "fin: derrota, puntaje", puntaje);
    pausar();
}


static void jugar(Partida& p, Personaje grupo[], int cantidad) {
    Mapa mapa;
    cargarMapa(mapa);

    int estado = JUEGO_SIGUE;
    while (estado == JUEGO_SIGUE) {
        Lugar l;
        if (!leerLugar(p.idLugarActual, l)) {       
            int inicio = lugarInicial();
            if (inicio == SIN_ID) {
                cout << "No hay lugares en el mundo. Usa el editor para crear alguno." << endl;
                return;
            }
            p.idLugarActual = inicio;
            continue;
        }

        cout << "\n=== " << l.nombre << " ===  (peligro " << l.nivelPeligro << ")   Monedas: " << p.monedas << endl;
        if (l.tieneTienda) cout << "Aqui hay una salteneria." << endl;
        cout << "1. Explorar  2. Ir a otro lugar  3. Tienda  4. Grupo  5. Guardar y salir" << endl;

        int op = pedirOpcion(1, 5, 5);
        if (op == 1) {
            estado = explorar(p, grupo, cantidad);
        } else if (op == 2) {
            estado = viajar(mapa, p, grupo, cantidad);
        } else if (op == 3) {
            if (l.tieneTienda) abrirTienda(p);
            else cout << "Aqui no hay tienda." << endl;
        } else if (op == 4) {
            mostrarGrupo(p, grupo, cantidad);
        } else {
            if (guardarJuego(p, grupo, cantidad)) cout << "Partida guardada." << endl;
            else cout << "No se pudo guardar la partida." << endl;
            estado = JUEGO_SALIR;
        }
    }

    if (estado == JUEGO_GANO) {
        guardarJuego(p, grupo, cantidad);   
        pantallaFin(true, p);
    } else if (estado == JUEGO_PERDIO) {
        
        pantallaFin(false, p);
    }
}



static void nuevaPartida() {
    char nombre[25];
    leerTexto("\nNombre del jugador (vacio para cancelar): ", nombre, 25);
    if (nombre[0] == '\0') return;

    int inicio = lugarInicial();
    if (inicio == SIN_ID) {
        cout << "No hay lugares en el mundo. Usa el editor para crear alguno." << endl;
        return;
    }

    cout << "Empezar la aventura como " << nombre << "?  1. Si  0. No" << endl;
    if (pedirOpcion(0, 1, 0) == 0) return;

    Partida p;
    memset(&p, 0, sizeof(Partida));
    p.id = SIN_ID;                       
    strcpy(p.nombreJugador, nombre);
    p.idLugarActual = inicio;
    p.monedas = 20;
    p.activo = true;

    if (!crearPartida(p)) {
        cout << "No se pudo crear la partida." << endl;
        return;
    }

    Personaje grupo[TAM_GRUPO];
    crearGrupoInicial(p.id, grupo);
    for (int i = 0; i < TAM_GRUPO; i++) crearPersonaje(grupo[i]);   // asigna el id de cada uno

    agregarItem(p.id, ITEM_SALTENA, 2);     // regalo de bienvenida
    guardarJuego(p, grupo, TAM_GRUPO);
    registrar(p.nombreJugador, "nueva partida", p.id);

    cout << "\nEs el dia del examen final. Hay que llegar a la UCB!" << endl;
    jugar(p, grupo, TAM_GRUPO);
}

static void cargarPartida() {
    Partida p;
    if (!elegirPartida("--- CARGAR PARTIDA ---", p)) return;

    Personaje grupo[TAM_GRUPO];
    int cantidad = listarPersonajesDePartida(p.id, grupo, TAM_GRUPO);
    if (cantidad == 0) {
        cout << "Esa partida no tiene grupo (archivo danado)." << endl;
        return;
    }

    registrar(p.nombreJugador, "carga partida", p.id);
    jugar(p, grupo, cantidad);
}

static void borrarPartidaMenu() {
    Partida p;
    if (!elegirPartida("--- BORRAR PARTIDA ---", p)) return;

    cout << "Borrar la partida de " << p.nombreJugador << "? No se puede deshacer.  1. Si  0. No" << endl;
    if (pedirOpcion(0, 1, 0) == 0) return;

    if (borrarPartida(p.id)) {
        cout << "Partida borrada." << endl;
        registrar(p.nombreJugador, "borra partida", p.id);
    } else {
        cout << "No se pudo borrar." << endl;
    }
}

void menuPrincipal() {
    int op;
    do {
        cout << "\n==============================" << endl;
        cout << "      RUMBO A LA U" << endl;
        cout << "  RPG de texto en La Paz" << endl;
        cout << "==============================" << endl;
        cout << "1. Nueva partida" << endl;
        cout << "2. Cargar partida" << endl;
        cout << "3. Borrar partida" << endl;
        cout << "4. Ranking y reportes" << endl;
        cout << "5. Editor del mundo" << endl;
        cout << "0. Salir" << endl;

        op = pedirOpcion(0, 5, 0);
        if (op == 1) nuevaPartida();
        else if (op == 2) cargarPartida();
        else if (op == 3) borrarPartidaMenu();
        else if (op == 4) menuReportes();
        else if (op == 5) menuEditor();
    } while (op != 0);

    cout << "\nHasta luego!" << endl;
}
