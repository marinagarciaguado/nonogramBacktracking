#ifndef _CASILLA_H_
#define _CASILLA_H_
#include <iostream>

using namespace std;

class Casilla {
private:
    int columna;
    int fila;
    int valor; 

public:
Casilla(int f = -1, int c = -1, int v = -1){
    setFila(f);
    setColumna(c);
    setValorCasilla(v);
} 

Casilla(Casilla const & ca){
    *this = ca;
}

int getFila() const { return fila; }
int getColumna() const { return columna; }
int getValorCasilla() const { return valor; }

void setFila(int f) { fila = f; }
void setColumna(int c) { columna = c; }
void setValorCasilla(int v) { valor = v; }

Casilla & operator=(Casilla const & ca);

void mostrar() const;

};

#endif