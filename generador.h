#ifndef GENERADOR_H
#define GENERADOR_H

#include <istream>
#include <ostream>

// Generador de JavaScript a partir de codigo TypeScript.
class GeneradorJS {
public:
    void generarDesdeTypeScript(std::istream& in, std::ostream& out);
};

#endif // GENERADOR_H
