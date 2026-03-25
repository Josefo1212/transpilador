#include "generador.h"
#include "lexico.h"

#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

struct ParenContext {
    bool esParametrosFuncion;
};

static bool esModificadorTS(const string& lex) {
    return lex == "public" || lex == "private" || lex == "protected" ||
           lex == "readonly" || lex == "abstract";
}

static bool esOperador(const string& lex) {
    return lex == "=" || lex == "+" || lex == "-" || lex == "*" || lex == "/" || lex == "%" ||
           lex == "==" || lex == "===" || lex == "!=" || lex == "!==" || lex == "<" || lex == ">" ||
           lex == "<=" || lex == ">=" || lex == "&&" || lex == "||" || lex == "??" || lex == "=>" ||
           lex == "+=" || lex == "-=" || lex == "*=" || lex == "/=" || lex == "%=";
}

static bool necesitaEspacio(const string& previo, const string& actual) {
    if (previo.empty()) return false;

    if (actual == "[") {
        return previo == "=";
    }
    if (actual == ")" || actual == "]" || actual == "}" || actual == "," || actual == ";" || actual == ".") {
        return false;
    }
    if (previo == "(" || previo == "[" || previo == "{" || previo == ".") {
        return false;
    }
    if (esOperador(previo) || esOperador(actual)) {
        return true;
    }

    return true;
}

static bool esDelimitadorTipo(const string& lex, const vector<string>& delimitadores) {
    for (const auto& d : delimitadores) {
        if (lex == d) return true;
    }
    return false;
}

static size_t saltarAnotacionTipo(const vector<token>& tokens, size_t idxDosPuntos, const vector<string>& delimitadores) {
    size_t i = idxDosPuntos + 1;
    int profundidadAngulo = 0;
    int profundidadParentesis = 0;
    int profundidadCorchetes = 0;

    while (i < tokens.size()) {
        const string& lex = tokens[i].getLexema();

        if (lex == "<") ++profundidadAngulo;
        else if (lex == ">" && profundidadAngulo > 0) --profundidadAngulo;
        else if (lex == "(") ++profundidadParentesis;
        else if (lex == ")" && profundidadParentesis > 0) --profundidadParentesis;
        else if (lex == "[") ++profundidadCorchetes;
        else if (lex == "]" && profundidadCorchetes > 0) --profundidadCorchetes;

        if (profundidadAngulo == 0 && profundidadParentesis == 0 && profundidadCorchetes == 0 && esDelimitadorTipo(lex, delimitadores)) {
            return i;
        }

        ++i;
    }

    return tokens.size();
}

}  // namespace

void GeneradorJS::generarDesdeTypeScript(istream& in, ostream& out) {
    ostringstream ss;
    ss << in.rdbuf();
    const string source = ss.str();

    istringstream tokenStream(source);
    Lexico lexico(tokenStream);

    vector<token> tokens;
    for (;;) {
        token t = lexico.siguiente();
        if (t.getTipo() == token::FIN) break;
        if (t.getTipo() == token::DESCONOCIDO) {
            throw runtime_error(
                "Error lexico en linea " + to_string(t.getLinea()) +
                ", columna " + to_string(t.getColumna()) +
                ": token invalido '" + t.getLexema() + "'"
            );
        }
        tokens.push_back(t);
    }

    // Validacion basica de delimitadores para rechazar entradas sintacticamente inconsistentes.
    vector<token> pilaDelimitadores;
    for (const auto& t : tokens) {
        const string& lex = t.getLexema();
        if (lex == "(" || lex == "{" || lex == "[") {
            pilaDelimitadores.push_back(t);
            continue;
        }
        if (lex == ")" || lex == "}" || lex == "]") {
            if (pilaDelimitadores.empty()) {
                throw runtime_error(
                    "Error sintactico en linea " + to_string(t.getLinea()) +
                    ", columna " + to_string(t.getColumna()) +
                    ": delimitador de cierre sin apertura '" + lex + "'"
                );
            }

            const string& apertura = pilaDelimitadores.back().getLexema();
            const bool coincide =
                (apertura == "(" && lex == ")") ||
                (apertura == "{" && lex == "}") ||
                (apertura == "[" && lex == "]");

            if (!coincide) {
                throw runtime_error(
                    "Error sintactico en linea " + to_string(t.getLinea()) +
                    ", columna " + to_string(t.getColumna()) +
                    ": delimitador de cierre inesperado '" + lex + "'"
                );
            }

            pilaDelimitadores.pop_back();
        }
    }

    if (!pilaDelimitadores.empty()) {
        const token& abierto = pilaDelimitadores.back();
        throw runtime_error(
            "Error sintactico en linea " + to_string(abierto.getLinea()) +
            ", columna " + to_string(abierto.getColumna()) +
            ": delimitador sin cierre '" + abierto.getLexema() + "'"
        );
    }

    vector<string> salida;
    vector<ParenContext> pilaParentesis;

    bool esperandoParentesisFuncion = false;
    bool esperandoRetornoFuncion = false;
    bool enDeclaracionVariable = false;



    for (size_t i = 0; i < tokens.size(); ++i) {
        const string& lex = tokens[i].getLexema();

        if (lex == "declare") {
            while (i < tokens.size() && tokens[i].getLexema() != ";") {
                ++i;
            }
            continue;
        }

        if (lex == "enum") {
            while (i < tokens.size() && tokens[i].getLexema() != "{") ++i;
            if (i < tokens.size() && tokens[i].getLexema() == "{") {
                int llaves = 0;
                for (; i < tokens.size(); ++i) {
                    const string& lx = tokens[i].getLexema();
                    if (lx == "{") ++llaves;
                    else if (lx == "}") {
                        --llaves;
                        if (llaves <= 0) break;
                    }
                }
            }
            continue;
        }

        if (lex == "interface") {
            while (i < tokens.size() && tokens[i].getLexema() != "{") ++i;
            int llaves = 0;
            for (; i < tokens.size(); ++i) {
                const string& lx = tokens[i].getLexema();
                if (lx == "{") ++llaves;
                else if (lx == "}") {
                    --llaves;
                    if (llaves <= 0) break;
                }
            }
            continue;
        }

        if (lex == "type") {
            for (; i < tokens.size() && tokens[i].getLexema() != ";"; ++i) {}
            continue;
        }

        if (esModificadorTS(lex)) {
            continue;
        }

        if (lex == "function") {
            esperandoParentesisFuncion = true;
            salida.push_back(lex);
            continue;
        }

        if (lex == "let" || lex == "const" || lex == "var") {
            enDeclaracionVariable = true;
            salida.push_back(lex);
            continue;
        }

        if (lex == ";") {
            enDeclaracionVariable = false;
            salida.push_back(lex);
            continue;
        }

        if (lex == "(") {
            bool esParamsFn = esperandoParentesisFuncion;
            esperandoParentesisFuncion = false;
            pilaParentesis.push_back({esParamsFn});
            salida.push_back(lex);
            continue;
        }

        if (lex == ")") {
            bool eraParamsFn = false;
            if (!pilaParentesis.empty()) {
                eraParamsFn = pilaParentesis.back().esParametrosFuncion;
                pilaParentesis.pop_back();
            }
            if (eraParamsFn) {
                esperandoRetornoFuncion = true;
            }
            salida.push_back(lex);
            continue;
        }

        if (lex == ":") {
            bool enParamsFn = !pilaParentesis.empty() && pilaParentesis.back().esParametrosFuncion;
            bool debeQuitar = esperandoRetornoFuncion || enDeclaracionVariable || enParamsFn;

            if (debeQuitar) {
                vector<string> delimitadores;
                if (esperandoRetornoFuncion) {
                    delimitadores = {"{", "=>"};
                    esperandoRetornoFuncion = false;
                } else if (enParamsFn) {
                    delimitadores = {",", ")", "="};
                } else {
                    delimitadores = {"=", ",", ";", ")"};
                }

                size_t siguiente = saltarAnotacionTipo(tokens, i, delimitadores);
                if (siguiente >= tokens.size()) {
                    break;
                }
                i = siguiente - 1;
                continue;
            }
        }

        if (esperandoRetornoFuncion && lex == "=>") {
            esperandoRetornoFuncion = false;
        }
        if (esperandoRetornoFuncion && lex == "{") {
            esperandoRetornoFuncion = false;
        }

        salida.push_back(lex);
    }

    // Emision formateada de JavaScript.
    int indentLevel = 0;
    bool inicioLinea = true;
    string previo;

    auto escribirToken = [&](const string& tok) {
        if (inicioLinea) {
            for (int i = 0; i < indentLevel; ++i) {
                out << "    ";
            }
            inicioLinea = false;
        }
        if (!previo.empty() && necesitaEspacio(previo, tok)) {
            out << ' ';
        }
        out << tok;
        previo = tok;
    };

    for (size_t i = 0; i < salida.size(); ++i) {
        const string& tok = salida[i];
        const string siguiente = (i + 1 < salida.size()) ? salida[i + 1] : "";

        if (tok == "{") {
            escribirToken("{");
            out << '\n';
            inicioLinea = true;
            previo.clear();
            ++indentLevel;
            continue;
        }

        if (tok == "}") {
            if (!inicioLinea) {
                out << '\n';
                inicioLinea = true;
            }
            if (indentLevel > 0) {
                --indentLevel;
            }
            escribirToken("}");
            if (siguiente != ";" && siguiente != "else") {
                out << '\n';
                inicioLinea = true;
                previo.clear();
            }
            continue;
        }

        if (tok == ";") {
            escribirToken(";");
            out << '\n';
            inicioLinea = true;
            previo.clear();
            continue;
        }

        escribirToken(tok);
    }

    if (!inicioLinea) {
        out << '\n';
    }
    out << '\n';
}
