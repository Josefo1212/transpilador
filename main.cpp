#include "lexico.h"
#include "generador.h"
#include <fstream>
#include <iostream>

using namespace std;

int main() {
    ifstream entrada("entrada.ts");
    if (!entrada.is_open()) {
        cerr << "No se pudo abrir el archivo de entrada (entrada.ts)." << endl;
        return 1;
    }

    ofstream salida("salida.js");
    if (!salida.is_open()) {
        cerr << "No se pudo crear el archivo de salida (salida.js)." << endl;
        return 1;
    }

    try {
        GeneradorJS generador;
        generador.generarDesdeTypeScript(entrada, salida);
    } catch (const exception& e) {
        cerr << "Error durante la transpilacion: " << e.what() << endl;
        return 1;
    }

    cout << "Transpilacion completada: entrada.ts -> salida.js" << endl;

    return 0;
}
