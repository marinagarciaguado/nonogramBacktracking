#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <iomanip> //Se utiliza para el formato de salida, concretamente con setw() (set width) para alinear las pistas de filas y columnas.
#include <algorithm> //Contiene algoritmos útiles, aunque su uso directo aquí es mínimo, suele ser estándar en proyectos C++.
#include <sstream> //CRÍTICO para la función pedirPista. Permite tratar una cadena de texto (toda la línea de entrada) como si fuera un stream de entrada, facilitando la lectura de múltiples números separados por espacios.
#include <limits> //Necesario para limpiar el buffer de entrada (cin.ignore(numeric_limits<streamsize>::max(), '\n');).
#include "problema.h" 

using namespace std;

typedef list<int> Pista;

const char* ANSI_RESET = "\033[0m"; //secuencia escape reestablecer valores terminal

const char* ANSI_BG_RELLENA = "\033[45m";     //magenta
const char* ANSI_BG_VACIA = "\033[48;2;255;165;0m"; //naranja
const char* ANSI_BG_INDETERMINADO = "\033[47m"; //blanca

//Funcion aux
Pista pedirPista(int numLinea, bool esFila) {
    Pista pista;
    cout << (esFila ? "Fila " : "Columna ") << numLinea << " (numeros separados por espacio): ";
    
    string linea;
    if (!getline(cin, linea)) {
        return pista;
    }
    
    stringstream ss(linea); //canal invisible que toma la cadena linea ("3 1 1") y la convierte en un flujo de datos que podemos leer como si viniera directamente del teclado.
    int valor;
    
    while (ss >> valor) { //intenta leer números enteros (int valor) sucesivamente del flujo ss.
        if (valor < 0) continue;
        pista.push_back(valor);
    }
    return pista;
}

void mostrarSolucionFinalSimple(const Solucion& sol, const vector<Pista>& pistasFilas, const vector<Pista>& pistasColumnas) {

    int N = sol.getNfilas();
    int M = sol.getNcolumnas();

    int max_len_f = 0;
    for (const auto& pista : pistasFilas) {
        if (pista.size() > (size_t)max_len_f) max_len_f = pista.size();
    }
    int ancho_pista_col = max_len_f * 2 + 1;
    
    int max_len_c = 0;
    for (const auto& pista : pistasColumnas) {
        if (pista.size() > (size_t)max_len_c) max_len_c = pista.size();
    }

    cout << "\n--- RESULTADO FINAL DEL TABLERO ---" << endl;

    for (int k = 0; k < max_len_c; ++k) {

        cout << string(ancho_pista_col + 1, ' '); 
        
        for (int j = 0; j < M; ++j) {

            const auto& pista = pistasColumnas[j];
            int current_index = pista.size() - max_len_c + k;

            if (current_index >= 0 && current_index < (int)pista.size()) {
                auto it = pista.begin();
                std::advance(it, current_index);
                cout << setw(2) << *it;
            } else {
                cout << "  ";
            }
        }
        cout << endl;
    }

    cout << string(ancho_pista_col, '-');
    cout << "+";
    for (int j = 0; j < M; ++j) {
        cout << "--";
    }
    cout << endl;

    for (int i = 0; i < N; ++i) {

        const auto& pista = pistasFilas[i];
        int padding_spaces = max_len_f - pista.size();

        for(int s=0; s<padding_spaces; ++s) cout << "  ";
        
        for (int val : pista) {
            cout << setw(2) << val;
        }
        cout << " |"; 

        for (int j = 0; j < M; ++j) {
            int valor = sol.getValor(i, j);
            
            if (valor == 1) { 
                cout << ANSI_BG_RELLENA << "  " << ANSI_RESET; 
            } else if (valor == 0) { 
                cout << ANSI_BG_VACIA << "  " << ANSI_RESET;
            } else { 
                cout << ANSI_BG_INDETERMINADO << "  " << ANSI_RESET; 
            }
        }
        cout << endl;
    }
}

int main() {
    int N, M;
    cout << "--- SOLVEDOR DE NONOGRAMAS USANDO ALGORITMO BACKTRACKING ---" << endl;
    cout << "Introduzca el numero de filas: ";
    if (!(cin >> N)) return 1;
    cout << "Introduzca el numero de columnas: ";
    if (!(cin >> M)) return 1;
    
    if (N <= 0 || M <= 0) {
        cout << "N y M deben ser positivos." << endl;
        return 1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Pista> pF(N);
    vector<Pista> pC(M);
    
    cout << "\n--- Pistas de Filas ---" << endl;
    for (int i = 0; i < N; ++i) {
        pF[i] = pedirPista(i + 1, true); 
    }
    
    cout << "\n--- Pistas de Columnas ---" << endl;
    for (int j = 0; j < M; ++j) {
        pC[j] = pedirPista(j + 1, false); 
    }

    cout << "\n--- ESTADO INICIAL ---" << endl;
    Solucion e_inicial(N, M);
    mostrarSolucionFinalSimple(e_inicial, pF, pC);

    cout << "\nEjecutando Backtracking..." << endl;
    
    Problema p(N, M, pF, pC);
    list<Solucion> soluciones = p.ejecutaBacktracking();

    cout << "\n========================================================" << endl;
    cout << "EL ALGORITMO DE BACKTRACKING HA FINALIZADO" << endl;
    
    if (p.getNumSoluciones() > 0) {
        cout << "Se han encontrado " << p.getNumSoluciones() << " soluciones:" << endl;
        int i = 1;
        for (const auto& sol : soluciones) {
            cout << "\nSolucion " << i++ << " FINAL:" << endl;
            mostrarSolucionFinalSimple(sol, pF, pC);
        }
    } else {
        cout << "No se ha encontrado ninguna solucion para las pistas introducidas." << endl;
    }
    
    return 0;
}