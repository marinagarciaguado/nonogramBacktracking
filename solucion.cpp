#include <iostream>
#include "solucion.h"
#include "casilla.h"
#include <vector>


Solucion & Solucion::operator=(Solucion const & sol){
    setNfilas(sol.getNfilas());
    setNcolumnas(sol.getNcolumnas());
    setTablero(sol.tablero);  
    return *this;
}

void Solucion::mostrarParcial() const {
    for (int filas = 0; filas <  f; filas ++){
        for (int columnas = 0 ; columnas < c; columnas ++ ){
             cout << "(" << filas << "," << columnas << ") -> "
                 << tablero[filas][columnas].getValorCasilla() << "   "; 
        }
        cout << endl;
    }
}


void Solucion::mostrar() const{
    for (int filas = 0; filas <  f; filas ++){
            for (int columnas = 0 ; columnas < c; columnas ++ ){
                    int v = tablero[filas][columnas].getValorCasilla();
                    if ( v == 1){
                        cout << "#";
                    } else if( v == 0){
                        cout << ".";
                    } else{
                        cout << "?";
                    }
            }
            cout << endl;
        }
}

void Solucion::addCasilla(const Casilla& ca){
    tablero[ca.getFila()][ca.getColumna()].setValorCasilla(ca.getValorCasilla());
}

void Solucion::deleteCasilla(const Casilla& ca){
    tablero[ca.getFila()][ca.getColumna()].setValorCasilla(-1); 
}