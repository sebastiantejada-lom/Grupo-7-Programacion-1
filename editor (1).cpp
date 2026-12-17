#include "editor.h"
#include "archivos.h"
#include "mundo.h"
#include "menu.h"
#include "log.h"

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>

using namespace std;



void registrarEditor(const char accion[], int id) {
    escribirLogAccion("editor", accion, id);
}
// Si el registro ya existe lo actualiza, si es nuevo lo crea
bool guardarEnemigoEditor(Enemigo& e) {
    if (e.id >= 1 && e.id <= contarRegistros(ARCH_ENEMIGOS, sizeof(Enemigo))) return actualizarEnemigo(e);
    return crearEnemigo(e) != -1;
}

bool guardarItemEditor(Item& it) {
    if (it.id >= 1 && it.id <= contarRegistros(ARCH_ITEMS, sizeof(Item))) return actualizarItem(it);
    return crearItem(it) != -1;
}

bool guardarLugarEditor(Lugar& l) {
    if (l.id >= 1 && l.id <= contarRegistros(ARCH_LUGARES, sizeof(Lugar))) return actualizarLugar(l);
    return crearLugar(l) != -1;
}

bool guardarNPCEditor(NPC& n) {
    if (n.id >= 1 && n.id <= contarRegistros(ARCH_NPCS, sizeof(NPC))) return actualizarNPC(n);
    return crearNPC(n) != -1;
}

int pedirEnteroEditor(const char mensaje[], int actual, int minimo, int maximo) {
    char buf[100];
    int resultado = actual;
    bool listo = false;
    while (!listo) {
        cout << mensaje << " [" << actual << "]: ";
        buf[0] = '\0';
        cin.getline(buf, 100);
        if (cin.eof()) {
            listo = true;
        } else if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Valor invalido." << endl;
        } else if (buf[0] == '\0') {
            listo = true;
        } else {
            char* fin;
            long v = strtol(buf, &fin, 10);
            if (*fin != '\0' || v < minimo || v > maximo) {
                cout << "Valor invalido (entre " << minimo << " y " << maximo << ")." << endl;
            } else {
                resultado = (int)v;
                listo = true;
            }
        }
    }
    return resultado;
}


void pedirTextoEditor(const char mensaje[], char destino[], int tam) {
    char buf[256];
    bool listo = false;
    while (!listo) {
        cout << mensaje;
        if (destino[0] != '\0') cout << " [" << destino << "]";
        cout << ": ";
        buf[0] = '\0';
        cin.getline(buf, 256);
        if (cin.fail() && !cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (buf[0] != '\0') {
            strncpy(destino, buf, tam - 1);
            destino[tam - 1] = '\0';
        }
        if (destino[0] != '\0') {
            listo = true;
        } else if (cin.eof()) {
            strncpy(destino, "Sin nombre", tam - 1);
            destino[tam - 1] = '\0';
            listo = true;
        } else {
            cout << "No puede quedar vacio." << endl;
        }
    }
}

bool confirmarEditor(const char pregunta[]) {
    cout << pregunta << "  1. Si  0. No" << endl;
    return pedirOpcion(0, 1, 0) == 1;
}


int pedirIdItemEditor(const char mensaje[], int actual) {
    int id;
    bool listo = false;
    while (!listo) {
        id = pedirEnteroEditor(mensaje, actual, SIN_ID, 99999);
        Item it;
        if (id == SIN_ID || leerItem(id, it)) {
            listo = true;
        } else {
            cout << "No existe un item con ese id." << endl;
            if (cin.eof()) {
                id = SIN_ID;
                listo = true;
            }
        }
    }
    return id;
}

int pedirIdEnemigoEditor(const char mensaje[], int actual) {
    int id;
    bool listo = false;
    while (!listo) {
        id = pedirEnteroEditor(mensaje, actual, SIN_ID, 99999);
        Enemigo e;
        if (id == SIN_ID || leerEnemigo(id, e)) {
            listo = true;
        } else {
            cout << "No existe un enemigo con ese id." << endl;
            if (cin.eof()) {
                id = SIN_ID;
                listo = true;
            }
        }
    }
    return id;
}

int pedirIdLugarEditor(const char mensaje[], int actual) {
    int id;
    bool listo = false;
    while (!listo) {
        id = pedirEnteroEditor(mensaje, actual, 0, MAX_LUGARES - 1);
        Lugar l;
        if (leerLugar(id, l)) {
            listo = true;
        } else {
            cout << "No existe un lugar con ese id." << endl;
            if (cin.eof()) {
                id = actual;
                listo = true;
            }
        }
    }
    return id;
}



void formularioEnemigoEditor(Enemigo& e) {
    pedirTextoEditor("Nombre", e.nombre, 25);
    e.hp = pedirEnteroEditor("HP", e.hp, 1, 9999);
    e.ataque = pedirEnteroEditor("Ataque", e.ataque, 0, 999);
    e.defensa = pedirEnteroEditor("Defensa", e.defensa, 0, 999);
    e.expDa = pedirEnteroEditor("Exp que da", e.expDa, 0, 9999);
    e.monedasDa = pedirEnteroEditor("Monedas que da", e.monedasDa, 0, 9999);
    e.idItemDrop = pedirIdItemEditor("Id del item que suelta (-1 = ninguno)", e.idItemDrop);
}

int listarEnemigosPantallaEditor() {
    Enemigo lista[MAX_REGISTROS];
    int n = listarEnemigos(lista, MAX_REGISTROS);
    cout << "\n" << left << setw(5) << "ID" << setw(26) << "Nombre" << setw(7) << "HP"
         << setw(6) << "ATQ" << setw(6) << "DEF" << setw(6) << "EXP" << setw(6) << "MON"
         << "DROP" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(5) << lista[i].id << setw(26) << lista[i].nombre << setw(7) << lista[i].hp
             << setw(6) << lista[i].ataque << setw(6) << lista[i].defensa << setw(6) << lista[i].expDa
             << setw(6) << lista[i].monedasDa << lista[i].idItemDrop << endl;
    }
    if (n == 0) cout << "(no hay enemigos)" << endl;
    cout << right;
    return n;
}

void crearEnemigoEditor() {
    Enemigo lista[MAX_REGISTROS];
    int n = listarEnemigos(lista, MAX_REGISTROS);
    int id = 1;
    for (int i = 0; i < n; i++) {
        if (lista[i].id >= id) id = lista[i].id + 1;
    }

    Enemigo e;
    memset(&e, 0, sizeof(Enemigo));
    e.id = id;
    e.hp = 10;  e.ataque = 5;  e.defensa = 2;
    e.expDa = 5;  e.monedasDa = 5;
    e.idItemDrop = SIN_ID;
    e.activo = true;

    cout << "\nNuevo enemigo (id " << id << ")" << endl;
    formularioEnemigoEditor(e);
    if (guardarEnemigoEditor(e)) {
        cout << "Enemigo creado." << endl;
        registrarEditor("crea enemigo", e.id);
    } else {
        cout << "No se pudo guardar." << endl;
    }
}

void editarEnemigoEditor() {
    if (listarEnemigosPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a editar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            Enemigo e;
            if (!leerEnemigo(id, e)) {
                cout << "No existe ese enemigo." << endl;
            } else {
                cout << "(Enter deja el valor actual)" << endl;
                formularioEnemigoEditor(e);
                if (guardarEnemigoEditor(e)) {
                    cout << "Enemigo actualizado." << endl;
                    registrarEditor("edita enemigo", e.id);
                } else {
                    cout << "No se pudo guardar." << endl;
                }
            }
        }
    }
}

void borrarEnemigoEditor() {
    if (listarEnemigosPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a borrar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            Enemigo e;
            if (!leerEnemigo(id, e)) {
                cout << "No existe ese enemigo." << endl;
            } else if (confirmarEditor("Seguro que quieres borrarlo?")) {
                if (borrarEnemigo(id)) {
                    cout << "Enemigo borrado." << endl;
                    registrarEditor("borra enemigo", id);
                } else {
                    cout << "No se pudo borrar." << endl;
                }
            }
        }
    }
}

void menuEnemigosEditor() {
    int op;
    do {
        cout << "\n--- ENEMIGOS ---" << endl;
        cout << "1. Crear  2. Listar  3. Editar  4. Borrar  0. Volver" << endl;
        op = pedirOpcion(0, 4, 0);
        if (op == 1) crearEnemigoEditor();
        else if (op == 2) listarEnemigosPantallaEditor();
        else if (op == 3) editarEnemigoEditor();
        else if (op == 4) borrarEnemigoEditor();
    } while (op != 0);
}



void formularioItemEditor(Item& it) {
    pedirTextoEditor("Nombre", it.nombre, 25);

    int actual = 1;
    if (strcmp(it.efecto, "CURA_PP") == 0) actual = 2;
    if (strcmp(it.efecto, "BUFF") == 0) actual = 3;
    cout << "Efecto: 1. CURA_HP  2. CURA_PP  3. BUFF" << endl;
    int e = pedirEnteroEditor("Efecto", actual, 1, 3);
    if (e == 1) strcpy(it.efecto, "CURA_HP");
    else if (e == 2) strcpy(it.efecto, "CURA_PP");
    else strcpy(it.efecto, "BUFF");

    it.valor = pedirEnteroEditor("Valor del efecto", it.valor, 0, 999);
    it.precio = pedirEnteroEditor("Precio en monedas", it.precio, 0, 9999);
}

int listarItemsPantallaEditor() {
    Item lista[MAX_REGISTROS];
    int n = listarItems(lista, MAX_REGISTROS);
    cout << "\n" << left << setw(5) << "ID" << setw(26) << "Nombre" << setw(10) << "Efecto"
         << setw(7) << "Valor" << "Precio" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(5) << lista[i].id << setw(26) << lista[i].nombre << setw(10) << lista[i].efecto
             << setw(7) << lista[i].valor << lista[i].precio << endl;
    }
    if (n == 0) cout << "(no hay items)" << endl;
    cout << right;
    return n;
}

void crearItemEditor() {
    Item lista[MAX_REGISTROS];
    int n = listarItems(lista, MAX_REGISTROS);
    int id = 1;
    for (int i = 0; i < n; i++) {
        if (lista[i].id >= id) id = lista[i].id + 1;
    }

    Item it;
    memset(&it, 0, sizeof(Item));
    it.id = id;
    strcpy(it.efecto, "CURA_HP");
    it.valor = 10;
    it.precio = 5;
    it.activo = true;

    cout << "\nNuevo item (id " << id << ")" << endl;
    formularioItemEditor(it);
    if (guardarItemEditor(it)) {
        cout << "Item creado." << endl;
        registrarEditor("crea item", it.id);
    } else {
        cout << "No se pudo guardar." << endl;
    }
}

void editarItemEditor() {
    if (listarItemsPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a editar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            Item it;
            if (!leerItem(id, it)) {
                cout << "No existe ese item." << endl;
            } else {
                cout << "(Enter deja el valor actual)" << endl;
                formularioItemEditor(it);
                if (guardarItemEditor(it)) {
                    cout << "Item actualizado." << endl;
                    registrarEditor("edita item", it.id);
                } else {
                    cout << "No se pudo guardar." << endl;
                }
            }
        }
    }
}

void borrarItemEditor() {
    if (listarItemsPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a borrar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            Item it;
            if (!leerItem(id, it)) {
                cout << "No existe ese item." << endl;
            } else if (confirmarEditor("Seguro que quieres borrarlo?")) {
                if (borrarItem(id)) {
                    cout << "Item borrado." << endl;
                    registrarEditor("borra item", id);
                } else {
                    cout << "No se pudo borrar." << endl;
                }
            }
        }
    }
}

void menuItemsEditor() {
    int op;
    do {
        cout << "\n--- ITEMS ---" << endl;
        cout << "1. Crear  2. Listar  3. Editar  4. Borrar  0. Volver" << endl;
        op = pedirOpcion(0, 4, 0);
        if (op == 1) crearItemEditor();
        else if (op == 2) listarItemsPantallaEditor();
        else if (op == 3) editarItemEditor();
        else if (op == 4) borrarItemEditor();
    } while (op != 0);
}



void formularioLugarEditor(Lugar& l) {
    pedirTextoEditor("Nombre", l.nombre, 30);
    l.nivelPeligro = pedirEnteroEditor("Nivel de peligro (1-5)", l.nivelPeligro, 1, 5);
    l.tieneTienda = pedirEnteroEditor("Tiene tienda? (1 = si, 0 = no)", l.tieneTienda ? 1 : 0, 0, 1) == 1;
    for (int k = 0; k < 3; k++) {
        char msg[60];
        strcpy(msg, "Id del enemigo X (-1 = ninguno)");
        msg[15] = (char)('1' + k);         
        l.idEnemigos[k] = pedirIdEnemigoEditor(msg, l.idEnemigos[k]);
    }
}

int listarLugaresPantallaEditor() {
    Lugar lista[MAX_REGISTROS];
    int n = listarLugares(lista, MAX_REGISTROS);
    cout << "\n" << left << setw(5) << "ID" << setw(32) << "Nombre" << setw(9) << "Peligro"
         << setw(8) << "Tienda" << "Enemigos" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(5) << lista[i].id << setw(32) << lista[i].nombre << setw(9) << lista[i].nivelPeligro
             << setw(8) << (lista[i].tieneTienda ? "si" : "no")
             << lista[i].idEnemigos[0] << " " << lista[i].idEnemigos[1] << " " << lista[i].idEnemigos[2] << endl;
    }
    if (n == 0) cout << "(no hay lugares)" << endl;
    cout << right;
    return n;
}

void crearLugarEditor() {
    Lugar lista[MAX_REGISTROS];
    int n = listarLugares(lista, MAX_REGISTROS);
    int id = 1;
    for (int i = 0; i < n; i++) {
        if (lista[i].id >= id) id = lista[i].id + 1;
    }

    if (id >= MAX_LUGARES) {
        cout << "El mapa esta lleno (maximo " << MAX_LUGARES - 1 << " lugares)." << endl;
    } else {
        Lugar l;
        memset(&l, 0, sizeof(Lugar));
        l.id = id;
        l.nivelPeligro = 1;
        for (int k = 0; k < 3; k++) l.idEnemigos[k] = SIN_ID;
        l.activo = true;

        cout << "\nNuevo lugar (id " << id << ")" << endl;
        formularioLugarEditor(l);
        if (guardarLugarEditor(l)) {
            cout << "Lugar creado. Conectalo a otros en \"Conexiones del mapa\"." << endl;
            registrarEditor("crea lugar", l.id);
        } else {
            cout << "No se pudo guardar." << endl;
        }
    }
}

void editarLugarEditor() {
    if (listarLugaresPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a editar (-1 cancela)", -1, -1, MAX_LUGARES - 1);
        if (id != -1) {
            Lugar l;
            if (!leerLugar(id, l)) {
                cout << "No existe ese lugar." << endl;
            } else {
                cout << "(Enter deja el valor actual)" << endl;
                formularioLugarEditor(l);
                if (guardarLugarEditor(l)) {
                    cout << "Lugar actualizado." << endl;
                    registrarEditor("edita lugar", l.id);
                } else {
                    cout << "No se pudo guardar." << endl;
                }
            }
        }
    }
}

void borrarLugarEditor() {
    if (listarLugaresPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a borrar (-1 cancela)", -1, -1, MAX_LUGARES - 1);
        if (id != -1) {
            Lugar l;
            if (!leerLugar(id, l)) {
                cout << "No existe ese lugar." << endl;
            } else if (confirmarEditor("Seguro que quieres borrarlo?")) {
                if (borrarLugar(id)) {
                    Mapa m;
                    cargarMapa(m);
                    for (int j = 0; j < MAX_LUGARES; j++) conectarLugares(m, id, j, false);
                    guardarMapa(m);
                    cout << "Lugar borrado." << endl;
                    registrarEditor("borra lugar", id);
                } else {
                    cout << "No se pudo borrar." << endl;
                }
            }
        }
    }
}

void menuLugaresEditor() {
    int op;
    do {
        cout << "\n--- LUGARES ---" << endl;
        cout << "1. Crear  2. Listar  3. Editar  4. Borrar  0. Volver" << endl;
        op = pedirOpcion(0, 4, 0);
        if (op == 1) crearLugarEditor();
        else if (op == 2) listarLugaresPantallaEditor();
        else if (op == 3) editarLugarEditor();
        else if (op == 4) borrarLugarEditor();
    } while (op != 0);
}



void formularioNPCEditor(NPC& npc) {
    npc.idLugar = pedirIdLugarEditor("Id del lugar donde vive", npc.idLugar);
    pedirTextoEditor("Nombre", npc.nombre, 25);
    pedirTextoEditor("Dialogo", npc.dialogo, 120);
    npc.idItemRegalo = pedirIdItemEditor("Id del item que regala (-1 = ninguno)", npc.idItemRegalo);
}

int listarNPCsPantallaEditor() {
    NPC lista[MAX_REGISTROS];
    int n = listarNPCs(lista, MAX_REGISTROS);
    cout << "\n" << left << setw(5) << "ID" << setw(8) << "Lugar" << setw(26) << "Nombre"
         << "Dialogo" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(5) << lista[i].id << setw(8) << lista[i].idLugar << setw(26) << lista[i].nombre
             << lista[i].dialogo << endl;
    }
    if (n == 0) cout << "(no hay NPCs)" << endl;
    cout << right;
    return n;
}

void crearNPCEditor() {

    Lugar lugares[MAX_REGISTROS];
    int nl = listarLugares(lugares, MAX_REGISTROS);
    if (nl == 0) {
        cout << "Primero crea un lugar." << endl;
    } else {
        NPC lista[MAX_REGISTROS];
        int n = listarNPCs(lista, MAX_REGISTROS);
        int id = 1;
        for (int i = 0; i < n; i++) {
            if (lista[i].id >= id) id = lista[i].id + 1;
        }

        NPC npc;
        memset(&npc, 0, sizeof(NPC));
        npc.id = id;
        npc.idLugar = lugares[0].id;
        npc.idItemRegalo = SIN_ID;
        npc.activo = true;

        cout << "\nNuevo NPC (id " << id << ")" << endl;
        formularioNPCEditor(npc);
        if (guardarNPCEditor(npc)) {
            cout << "NPC creado." << endl;
            registrarEditor("crea npc", npc.id);
        } else {
            cout << "No se pudo guardar." << endl;
        }
    }
}

void editarNPCEditor() {
    if (listarNPCsPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a editar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            NPC npc;
            if (!leerNPC(id, npc)) {
                cout << "No existe ese NPC." << endl;
            } else {
                cout << "(Enter deja el valor actual)" << endl;
                formularioNPCEditor(npc);
                if (guardarNPCEditor(npc)) {
                    cout << "NPC actualizado." << endl;
                    registrarEditor("edita npc", npc.id);
                } else {
                    cout << "No se pudo guardar." << endl;
                }
            }
        }
    }
}

void borrarNPCEditor() {
    if (listarNPCsPantallaEditor() != 0) {
        int id = pedirEnteroEditor("Id a borrar (-1 cancela)", -1, -1, 99999);
        if (id != -1) {
            NPC npc;
            if (!leerNPC(id, npc)) {
                cout << "No existe ese NPC." << endl;
            } else if (confirmarEditor("Seguro que quieres borrarlo?")) {
                if (borrarNPC(id)) {
                    cout << "NPC borrado." << endl;
                    registrarEditor("borra npc", id);
                } else {
                    cout << "No se pudo borrar." << endl;
                }
            }
        }
    }
}

void menuNPCsEditor() {
    int op;
    do {
        cout << "\n--- NPCs ---" << endl;
        cout << "1. Crear  2. Listar  3. Editar  4. Borrar  0. Volver" << endl;
        op = pedirOpcion(0, 4, 0);
        if (op == 1) crearNPCEditor();
        else if (op == 2) listarNPCsPantallaEditor();
        else if (op == 3) editarNPCEditor();
        else if (op == 4) borrarNPCEditor();
    } while (op != 0);
}



void mostrarConexionesEditor(const Mapa& m) {
    Lugar lugares[MAX_REGISTROS];
    int n = listarLugares(lugares, MAX_REGISTROS);

    cout << "\nCalles del mapa:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  [" << lugares[i].id << "] " << lugares[i].nombre << " -> ";
        int vecinos[MAX_LUGARES];
        int k = listarVecinos(m, lugares[i].id, vecinos);
        if (k == 0) cout << "(sin conexiones)";
        for (int j = 0; j < k; j++) {
            Lugar v;
            leerLugar(vecinos[j], v);
            if (j > 0) cout << ", ";
            cout << v.nombre;
        }
        cout << endl;
    }
    if (n == 0) cout << "  (no hay lugares)" << endl;
}


void mostrarMatrizEditor(const Mapa& m) {
    Lugar lugares[MAX_REGISTROS];
    int total = listarLugares(lugares, MAX_REGISTROS);

    int ids[MAX_LUGARES];
    int n = 0;
    for (int i = 0; i < total; i++) {
        if (lugares[i].id >= 0 && lugares[i].id < MAX_LUGARES && n < MAX_LUGARES) {
            ids[n] = lugares[i].id;
            n++;
        }
    }

    cout << "\nMatriz de adyacencia (1 = hay calle):" << endl;
    cout << "    ";
    for (int j = 0; j < n; j++) cout << setw(3) << ids[j];
    cout << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(3) << ids[i] << " ";
        for (int j = 0; j < n; j++) cout << setw(3) << (m.ady[ids[i]][ids[j]] ? 1 : 0);
        cout << endl;
    }
}

void menuConexionesEditor() {
    Mapa m;
    cargarMapa(m);

    int op;
    do {
        mostrarConexionesEditor(m);
        cout << "\n1. Conectar dos lugares  2. Desconectar  3. Ver matriz  0. Volver" << endl;
        op = pedirOpcion(0, 3, 0);

        if (op == 1 || op == 2) {
            int a = pedirIdLugarEditor("Id del primer lugar", 0);
            int b = pedirIdLugarEditor("Id del segundo lugar", 0);
            if (a == b) {
                cout << "Elige dos lugares distintos." << endl;
            } else {
                conectarLugares(m, a, b, op == 1);
                guardarMapa(m);
                cout << (op == 1 ? "Calle creada." : "Calle cortada.") << endl;
                registrarEditor(op == 1 ? "conecta lugares" : "desconecta lugares", a);
            }
        } else if (op == 3) {
            mostrarMatrizEditor(m);
        }
    } while (op != 0);
}

// ================= MENU DEL EDITOR =================

void menuEditor() {
    int op;
    do {
        cout << "\n=== EDITOR DEL MUNDO ===" << endl;
        cout << "1. Enemigos" << endl;
        cout << "2. Items" << endl;
        cout << "3. Lugares" << endl;
        cout << "4. NPCs" << endl;
        cout << "5. Conexiones del mapa" << endl;
        cout << "0. Volver" << endl;
        op = pedirOpcion(0, 5, 0);

        if (op == 1) menuEnemigosEditor();
        else if (op == 2) menuItemsEditor();
        else if (op == 3) menuLugaresEditor();
        else if (op == 4) menuNPCsEditor();
        else if (op == 5) menuConexionesEditor();
    } while (op != 0);
}
