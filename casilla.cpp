#include <iostream>
#include "casilla.h"

using namespace std;

Casilla & Casilla::operator=(Casilla const & ca) {
    setFila(ca.getFila());
    setColumna(ca.getColumna());
    setValorCasilla(ca.getValorCasilla());
    return *this;
}

void Casilla::mostrar() const {
    cout << "(" << getFila() << ", " << getColumna() << "): ";
    if (getValorCasilla() == 1) { 
        cout << "RELLENA";
    } else if (getValorCasilla() == 0) { 
        cout << "VACIA";
    } else {
        cout << "INDEFINIDA";
    }
    cout << endl;
}