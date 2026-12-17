#include "utils.h"
#include <iostream>
using namespace std;

int leerEntero(int minimo, int maximo) {
    int n;
    bool valido = false;
    do {
        cout << "> ";
        cin >> n;
        if (cin.eof()) {                    // se cerro la entrada
            n = minimo;
            valido = true;
        } else {
            bool fallo = cin.fail();        // true si escribieron letras
            cin.clear();                    // quita el error
            cin.ignore(1000, '\n');         // bota lo que sobro de la linea
            if (!fallo && n >= minimo && n <= maximo) {
                valido = true;
            } else {
                cout << "Opcion invalida." << endl;
            }
        }
    } while (!valido);
    return n;
}

void leerTexto(char texto[], int tam) {
    cout << "> ";
    cin.getline(texto, tam);
    if (cin.fail() && !cin.eof()) {         // escribieron mas de lo que entra
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void aMinusculas(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] - 'A' + 'a';
        }
    }
}
