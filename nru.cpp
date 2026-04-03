#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Pagina {
    int numero;
    bool R;
    bool M;
    
    Pagina() : numero(-1), R(false), M(false) {}
    Pagina(int num) : numero(num), R(false), M(false) {}
    
    int getClase() const {
        if (!R && !M) return 0;
        if (!R && M) return 1;
        if (R && !M) return 2;
        return 3;
    }
};

struct Referencia {
    int pagina;
    char tipo;
};

struct EstadoMarco {
    int pagina;
    bool R;
    bool M;
    bool esFallo;
};

class NRU {
private:
    vector<Pagina> marcos;
    int numMarcos;
    int fallosPagina;
    vector<Referencia> referencias;
    vector<vector<EstadoMarco>> historial; // Historial de estados
    
public:
    NRU(int n) : numMarcos(n), fallosPagina(0) {
        marcos.resize(n);
    }
    
    void agregarReferencia(int pagina, char tipo) {
        referencias.push_back({pagina, tipo});
    }
    
    int buscarPagina(int numPagina) {
        for (int i = 0; i < numMarcos; i++) {
            if (marcos[i].numero == numPagina) {
                return i;
            }
        }
        return -1;
    }
    
    int seleccionarVictima() {
        int mejorClase = 4;
        int victima = 0;
        
        for (int i = 0; i < numMarcos; i++) {
            if (marcos[i].numero == -1) {
                return i;
            }
            int clase = marcos[i].getClase();
            if (clase < mejorClase) {
                mejorClase = clase;
                victima = i;
            }
        }
        return victima;
    }
    
    void resetearBitsR() {
        for (int i = 0; i < numMarcos; i++) {
            if (marcos[i].numero != -1) {
                marcos[i].R = false;
            }
        }
    }
    
    void ejecutarSimulacion() {
        for (size_t i = 0; i < referencias.size(); i++) {
            int numPagina = referencias[i].pagina;
            char tipo = referencias[i].tipo;
            
            // Resetear bits R cada 5 referencias (opcional, puedes ajustarlo)
            if ((i + 1) % 5 == 0) {
                resetearBitsR();
            }
            
            int pos = buscarPagina(numPagina);
            bool esFallo = (pos == -1);
            
            if (pos != -1) {
                // Hit
                marcos[pos].R = true;
                if (tipo == 'W') {
                    marcos[pos].M = true;
                }
            } else {
                // Fallo
                fallosPagina++;
                int victima = seleccionarVictima();
                
                marcos[victima] = Pagina(numPagina);
                marcos[victima].R = true;
                if (tipo == 'W') {
                    marcos[victima].M = true;
                }
            }
            
            // Guardar estado actual
            vector<EstadoMarco> estadoActual;
            for (int j = 0; j < numMarcos; j++) {
                EstadoMarco em;
                em.pagina = marcos[j].numero;
                em.R = marcos[j].R;
                em.M = marcos[j].M;
                em.esFallo = (j == 0 && esFallo); // Solo marcamos el fallo una vez
                estadoActual.push_back(em);
            }
            historial.push_back(estadoActual);
        }
    }
    
    void mostrarTabla() {
        cout << "\n============================================ TABLA DE SIMULACION NRU ============================================\n\n";
        
        // Encabezado con referencias
        cout << setw(15) << left << "Referencias:"
             << referencias.size() << "\n";
        cout << setw(15) << left << "Marcos:"
             << numMarcos << "\n\n";
        
        cout << string(120, '=') << "\n";
        cout << setw(20) << left << "Memoria Virtual" << "|\n";
        cout << string(120, '-') << "\n";
        
        // Primera fila: Referencias/Flujo de Páginas
        cout << setw(20) << left << "Referencias/Flujo";
        for (size_t i = 0; i < referencias.size(); i++) {
            cout << "| " << setw(8) << (to_string(referencias[i].pagina) + "-" +
                 string(1, referencias[i].tipo) + (referencias[i].tipo == 'W' ? "/M" : "  ")) << " ";
        }
        cout << "|\n";
        
        // Fila adicional con número de página
        cout << setw(20) << left << "";
        for (size_t i = 0; i < referencias.size(); i++) {
            cout << "| " << setw(8) << to_string(referencias[i].pagina) << " ";
        }
        cout << "|\n";
        
        // Fila con bits R y M iniciales
        cout << setw(20) << left << "";
        for (size_t i = 0; i < referencias.size(); i++) {
            string bits = "R=1";
            cout << "| " << setw(8) << bits << " ";
        }
        cout << "|\n";
        
        cout << setw(20) << left << "Marco/Frame 1";
        for (size_t i = 0; i < referencias.size(); i++) {
            string bits = "M=" + to_string(referencias[i].tipo == 'W' ? 1 : 0);
            cout << "| " << setw(8) << bits << " ";
        }
        cout << "|\n";
        
        cout << string(120, '-') << "\n";
        
        // Mostrar cada marco
        for (int marco = 0; marco < numMarcos; marco++) {
            cout << setw(20) << left << ("Marco/Frame " + to_string(marco + 1));
            
            for (size_t ref = 0; ref < referencias.size(); ref++) {
                EstadoMarco em = historial[ref][marco];
                
                if (em.pagina == -1) {
                    cout << "| " << setw(8) << " " << " ";
                } else {
                    // Mostrar número de página
                    cout << "| " << setw(8) << to_string(em.pagina) << " ";
                }
            }
            cout << "|\n";
            
            // Segunda línea del marco: R = ?
            cout << setw(20) << left << "";
            for (size_t ref = 0; ref < referencias.size(); ref++) {
                EstadoMarco em = historial[ref][marco];
                if (em.pagina == -1) {
                    cout << "| " << setw(8) << " " << " ";
                } else {
                    cout << "| " << setw(8) << ("R=" + to_string(em.R ? 1 : 0)) << " ";
                }
            }
            cout << "|\n";
            
            // Tercera línea del marco: M = ?
            cout << setw(20) << left << "";
            for (size_t ref = 0; ref < referencias.size(); ref++) {
                EstadoMarco em = historial[ref][marco];
                if (em.pagina == -1) {
                    cout << "| " << setw(8) << " " << " ";
                } else {
                    cout << "| " << setw(8) << ("M=" + to_string(em.M ? 1 : 0)) << " ";
                }
            }
            cout << "|\n";
            
            cout << string(120, '-') << "\n";
        }
        
        // Fila de fallos
        cout << setw(20) << left << "Fallo";
        for (size_t i = 0; i < referencias.size(); i++) {
            // Verificar si hubo fallo en esta referencia
            bool hayFallo = false;
            if (i == 0) {
                hayFallo = true; // Primera referencia siempre es fallo
            } else {
                // Buscar si la página ya estaba en el estado anterior
                int pagBuscada = referencias[i].pagina;
                bool encontrada = false;
                if (i > 0) {
                    for (int m = 0; m < numMarcos; m++) {
                        if (historial[i-1][m].pagina == pagBuscada) {
                            encontrada = true;
                            break;
                        }
                    }
                }
                hayFallo = !encontrada;
            }
            
            cout << "| " << setw(8) << (hayFallo ? "F" : "") << " ";
        }
        cout << "|\n";
        
        cout << string(120, '=') << "\n";
    }
    
    void mostrarEstadisticas() {
        cout << "\n============================================ ESTADISTICAS ============================================\n\n";
        
        int totalReferencias = referencias.size();
        double tasaFallos = (double)fallosPagina / totalReferencias;
        double rendimiento = 1.0 - tasaFallos;
        double porcentajeFallos = tasaFallos * 100.0;
        double porcentajeRendimiento = rendimiento * 100.0;
        
        cout << setw(30) << left << "Fallos:" << fallosPagina << "\n\n";
        
        cout << setw(30) << left << "%Fallos (F):" << fixed << setprecision(10) << tasaFallos << "\n";
        cout << setw(30) << left << "Formula:" << "F = Numero de Fallos / Numero de Referencias\n";
        cout << setw(30) << left << "" << "F = " << fallosPagina << " / " << totalReferencias << "\n\n";
        
        cout << setw(30) << left << "Rendimiento (R):" << fixed << setprecision(10) << rendimiento << "\n";
        cout << setw(30) << left << "Formula:" << "R = 1 - F\n";
        cout << setw(30) << left << "" << "R = 1 - " << tasaFallos << "\n\n";
        
        cout << setw(30) << left << "Porcentaje de Fallos:" << fixed << setprecision(2) << porcentajeFallos << "%\n\n";
        cout << setw(30) << left << "Porcentaje de Rendimiento:" << fixed << setprecision(2) << porcentajeRendimiento << "%\n";
        
        cout << string(100, '=') << "\n";
    }
};

char parsearTipo(const string& entrada) {
    size_t pos = entrada.find('-');
    if (pos != string::npos && pos + 1 < entrada.length()) {
        char tipo = toupper(entrada[pos + 1]);
        if (tipo == 'R') return 'R';
        if (tipo == 'W' || tipo == 'M') return 'W';
    }
    return 'R';
}

int parsearPagina(const string& entrada) {
    size_t pos = entrada.find('-');
    if (pos != string::npos) {
        return stoi(entrada.substr(0, pos));
    }
    return stoi(entrada);
}

int main() {
    int numMarcos, numReferencias;
    
    cout << "\n=== SIMULADOR DEL ALGORITMO NRU ===\n\n";
    cout << "Ingrese el numero de marcos: ";
    cin >> numMarcos;
    
    cout << "Ingrese el numero de referencias: ";
    cin >> numReferencias;
    
    NRU nru(numMarcos);
    
    cin.ignore();
    
    cout << "\nIngrese las referencias (formato: PAGINA-TIPO)" << endl;
    cout << "Ejemplos: 1-R (lectura), 2-W (escritura), 3-M (modificacion), 4-W/M\n" << endl;
    
    for (int i = 0; i < numReferencias; i++) {
        string entrada;
        cout << "Referencia " << (i + 1) << ": ";
        getline(cin, entrada);
        
        entrada.erase(remove(entrada.begin(), entrada.end(), ' '), entrada.end());
        
        int numPagina = parsearPagina(entrada);
        char tipo = parsearTipo(entrada);
        
        nru.agregarReferencia(numPagina, tipo);
    }
    
    cout << "\n\nEjecutando simulacion...\n";
    nru.ejecutarSimulacion();
    nru.mostrarTabla();
    nru.mostrarEstadisticas();
    
    return 0;
}