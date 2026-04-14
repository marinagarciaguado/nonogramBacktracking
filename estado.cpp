#include <iostream>
#include <list>
#include "estado.h"
#include "solucion.h" 
#include "casilla.h"

using namespace std;

void Estado::avanza(const Casilla& c) {
    sol.addCasilla(c); 
    nCasillasVisitadas++;
}

void Estado::retrocede(const Casilla& c) {
    nCasillasVisitadas--;
    sol.deleteCasilla(c); 
}

list<Casilla> Estado::getAlternativas() {
    list<Casilla> alts;
    if (nCasillasVisitadas < nCasillasTotales) {
        int f = nCasillasVisitadas / nColumnas;
        int c = nCasillasVisitadas % nColumnas;
        
        Casilla alt_rellena(f, c, 1);
        alts.push_back(alt_rellena);
        
        Casilla alt_vacia(f, c, 0);
        alts.push_back(alt_vacia);
    }
    return alts;
}

bool Estado::esFinal() const {
    return nCasillasVisitadas == nCasillasTotales;
}