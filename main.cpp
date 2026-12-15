#include "menu.h"
#include "datos_iniciales.h"

#include <cstdlib>
#include <ctime>

int main() {
    srand((unsigned)time(0));
    cargarDatosIniciales();     // tiene que ir ANTES de la tienda
    menuPrincipal();
    return 0;
}