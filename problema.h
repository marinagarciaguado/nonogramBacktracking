#ifndef _PROBLEMA_H_
#define _PROBLEMA_H_

#include <iostream>
#include <vector>
#include <list>
#include "estado.h"

using namespace std;

typedef list<int> Pista;

class Problema {
private:
    int nFilas;
    int nColumnas;
    vector<Pista> pistasFilas; 
    vector<Pista> pistasColumnas;
    list<Solucion> soluciones;
    int numSoluciones;

public:

    Problema(int nF, int nC, vector<Pista> const & pF, vector<Pista> const & pC) {
        setNFilas(nF);
        setNColumnas(nC);
        setPistasFilas(pF);
        setPistasColumnas(pC);
        setNumSoluciones(0);
    }

    int getNFilas() const { return nFilas; }
    int getNColumnas() const { return nColumnas; }
    list<Solucion> getSoluciones() const { return soluciones; }
    int getNumSoluciones() const { return numSoluciones; }

    void setNFilas(int nF) { nFilas = nF; }
    void setNColumnas(int nC) { nColumnas = nC; }
    void setPistasFilas(vector<Pista> const & pF) { pistasFilas = pF; }
    void setPistasColumnas(vector<Pista> const & pC) { pistasColumnas = pC; }
    void setNumSoluciones(int ns) { numSoluciones = ns; }

    list<Solucion> ejecutaBacktracking();
    void bt(Estado & e);
    void actualizarMejorSolucion(Estado & e);

    bool esFactible(Estado const & e);
    bool validaFila(int f, Solucion const & sol) const;
    bool validaColumna(int c, Solucion const & sol) const;
    Pista obtenerPista(vector<int> const & linea) const;
};

#endif