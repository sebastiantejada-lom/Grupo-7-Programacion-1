#include "log.h"
#include <fstream>
#include <ctime>
#include <cstring>

using namespace std;

void escribirLog(const char texto[]) {
    ofstream out(ARCH_LOG, ios::app);   // app = agrega al final
    time_t t = time(0);
    tm* ahora = localtime(&t);
    char hora[30];
    strftime(hora, sizeof(hora), "%d/%m/%Y %H:%M:%S", ahora);
    out << "[" << hora << "] " << texto << endl;
}
void escribirLogAccion(const char quien[], const char accion[], int numero) {
    ofstream out(ARCH_LOG, ios::app);
    time_t t = time(0);
    tm* ahora = localtime(&t);
    char hora[30];
    strftime(hora, sizeof(hora), "%d/%m/%Y %H:%M:%S", ahora);
    out << "[" << hora << "] " << quien << " -> " << accion << " (" << numero << ")" << endl;
}
bool leerLineaLog(int indice, char destino[], int tam) {
    if (indice < 0 || tam <= 0) return false;
    ifstream in(ARCH_LOG);
    if (!in) return false;

    char buf[512];
    int actual = 0;
    while (in.getline(buf, sizeof(buf))) {
        if (actual == indice) {
            strncpy(destino, buf, tam - 1);
            destino[tam - 1] = '\0';
            return true;
        }
        actual++;
    }
    return false;
}
