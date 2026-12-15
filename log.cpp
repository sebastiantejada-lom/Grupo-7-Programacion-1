#include "log.h"
#include <fstream>
#include <ctime>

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
