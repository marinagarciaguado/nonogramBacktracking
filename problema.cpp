#include "problema.h"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

Pista Problema::obtenerPista(vector<int> const & linea) const {
    Pista pista_actual;
    int bloque_actual = 0;

    for (int valor : linea) {
        if (valor == 1) { 
            bloque_actual++;
        } else if (bloque_actual > 0) { 
            pista_actual.push_back(bloque_actual);
            bloque_actual = 0;
        }
    }

    if (bloque_actual > 0) {
        pista_actual.push_back(bloque_actual);
    }

    return pista_actual;
}

bool Problema::validaFila(int f, Solucion const & sol) const {
    vector<int> linea;
    for (int c = 0; c < getNColumnas(); ++c) {
        linea.push_back(sol.getValor(f, c));
    }

    Pista actual = obtenerPista(linea);
    return actual == pistasFilas[f];
}

bool Problema::validaColumna(int c, Solucion const & sol) const {
    vector<int> linea;
    for (int f = 0; f < getNFilas(); ++f) {
        linea.push_back(sol.getValor(f, c));
    }
 
    Pista actual = obtenerPista(linea);
    return actual == pistasColumnas[c];
}

bool Problema::esFactible(Estado const & e) {
    int nC = getNColumnas();
    int visitados = e.getNCasillasVisitadas();

    if (visitados > 0 && visitados % nC == 0) {
        int fila_chequear = (visitados / nC) - 1; 
        if (!validaFila(fila_chequear, e.getSolucion())) {
            return false;
        }
    }
   
    return true;
}

list<Solucion> Problema::ejecutaBacktracking() {
    soluciones.clear();
    setNumSoluciones(0);
    
    Estado e(nFilas, nColumnas); 
    bt(e);
    return soluciones;
}

void Problema::bt(Estado & estado) {
    if (estado.esFinal()) {
        actualizarMejorSolucion(estado);
    } else {
        list<Casilla> alts = estado.getAlternativas();
        list<Casilla>::iterator it = alts.begin(); 

        while (it != alts.end()) {
            estado.avanza(*it);
            int k = estado.getNCasillasVisitadas() - 1; 
            int nC = getNColumnas();
            int fila = k / nC;
            int col  = k % nC;

            if (esFactible(estado)) {
                bt(estado);
            }

            estado.retrocede(*it);
            ++it;
        }
    }
}

void Problema::actualizarMejorSolucion(Estado & e) {
    bool valido = true;
    for (int c = 0; c < getNColumnas(); ++c) {
        if (!validaColumna(c, e.getSolucion())) {
            valido = false;
            break;
        }
    }

    if (valido) {
        soluciones.push_back(e.getSolucion());
        setNumSoluciones(getNumSoluciones() + 1);
    }
}