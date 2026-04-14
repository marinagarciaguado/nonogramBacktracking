#ifndef _ESTADO_H_
#define _ESTADO_H_

#include <iostream>
#include <list>
#include "solucion.h" 

using namespace std;

class Estado
{
private:
    Solucion sol;
    int nFilas;
    int nColumnas;
    
    int nCasillasVisitadas; 
    int nCasillasTotales;

public:
    Estado(int nF, int nC) : nFilas(nF), nColumnas(nC) {
        sol = Solucion(nF, nC); 
        nCasillasVisitadas = 0;
        nCasillasTotales = nF * nC; 
    }

    Solucion getSolucion() const { return sol; }
    int getNumFilas() const { return nFilas; }
    int getNumColumnas() const { return nColumnas; }
    int getNCasillasVisitadas() const { return nCasillasVisitadas; } 

    void setSolucion(Solucion const & s) { sol = s; }
    void setNCasillasVisitadas(int n) { nCasillasVisitadas = n; }

    void avanza(const Casilla& c);
    void retrocede(const Casilla& c);
    list<Casilla> getAlternativas();
    bool esFinal() const;


};

#endif