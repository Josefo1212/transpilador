#include "lexico.h"
#include "sintactico.h"
#include "semantico.h"
#include "generador.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

int main() {
    ifstream entrada("entrada.ts");
    if (!entrada.is_open()) {
        cerr << "No se pudo abrir el archivo de entrada (entrada.ts)." << endl;
        return 1;
    }

    ostringstream contenidoStream;
    contenidoStream << entrada.rdbuf();
    const string contenidoEntrada = contenidoStream.str();
    if (contenidoEntrada.empty()) {
        cerr << "El archivo de entrada (entrada.ts) esta vacio." << endl;
        return 1;
    }

    ostringstream salidaBuffer;

    try {
        istringstream streamAnalisis(contenidoEntrada);
        Lexico lexico(streamAnalisis);
        Sintactico sintactico(lexico);
        sintactico.analizar();

        Semantico semantico(sintactico.getArbol());
        semantico.analizar();

        istringstream streamGeneracion(contenidoEntrada);
        GeneradorJS generador;
        generador.generarDesdeTypeScript(streamGeneracion, salidaBuffer);
    } catch (const exception& e) {
        cerr << "Error durante la transpilacion: " << e.what() << endl;
        return 1;
    }

    ofstream salida("salida.js");
    if (!salida.is_open()) {
        cerr << "No se pudo crear el archivo de salida (salida.js)." << endl;
        return 1;
    }
    salida << salidaBuffer.str();
    if (!salida.good()) {
        cerr << "No se pudo escribir correctamente el archivo de salida (salida.js)." << endl;
        return 1;
    }

    cout << "Transpilacion completada: entrada.ts -> salida.js" << endl;

    return 0;
}
