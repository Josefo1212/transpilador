#ifndef GENERADOR_H
#define GENERADOR_H

#include <istream>
#include <ostream>


class GeneradorJS {
public:
    void generarDesdeTypeScript(std::istream& in, std::ostream& out);
};

#endif 
