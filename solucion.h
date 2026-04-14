#ifndef _Solucion_H_
#define _Solucion_H_

#include <iostream> 
#include <vector>
#include "casilla.h"

using namespace std;

class Solucion {

private:
    vector<vector<Casilla>> tablero; 
    int f;
    int c; 

public:

    Solucion(int nF = 0, int nC = 0){
        f = nF;
        c = nC;
        tablero = vector<vector<Casilla>>(f, vector<Casilla>(c));

        for(int fila = 0; fila < f; fila++) {
            for(int columna = 0; columna < c; columna++) {

                tablero[fila][columna].setFila(fila);
                tablero[fila][columna].setColumna(columna);
                tablero[fila][columna].setValorCasilla(-1);
            } 
        }
    };

    Solucion (Solucion const & sol)
    {
        *this = sol;
    }

    ~Solucion(){
        tablero.clear();
    }

    int getNfilas() const {return f;}
    int getNcolumnas() const {return c;}

    int getValor(int fila, int columna) const {return tablero[fila][columna].getValorCasilla();}
    Casilla getCasilla(int fila, int columna) const {return tablero[fila][columna];}

    void setNfilas(int nF) { f = nF;}
    void setNcolumnas(int nC) { c = nC;}
    void setValor(int fila, int columna, int valor) { tablero[fila][columna].setValorCasilla(valor); }
    void setTablero(const vector<vector<Casilla>> & t) { tablero = t; }

    Solucion & operator=(Solucion const & sol);

    void mostrarParcial() const;
    void mostrar() const;
    
    void addCasilla(const Casilla& ca); 
    void deleteCasilla(const Casilla& ca);
};

#endif