#ifndef LOG_H
#define LOG_H

const char ARCH_LOG[] = "log.txt";

// Agrega una linea al log con fecha y hora
void escribirLog(const char texto[]);
// Agrega una linea: "quien -> accion (numero)"
void escribirLogAccion(const char quien[], const char accion[], int numero);
// Lee la linea 'indice' (empezando en 0) de ARCH_LOG. Devuelve true si existe.
bool leerLineaLog(int indice, char destino[], int tam);

#endif