#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Proceso {
    int id;
    int tiempoLlegada;
    int tiempoRafaga;
    int tiempoRafagaRestante;
    int tiempoFinalizacion = -1;
    int tiempoRespuesta = -1;
    bool respondido = false;

    Proceso(int i, int ta, int tr) : id(i), tiempoLlegada(ta), tiempoRafaga(tr), tiempoRafagaRestante(tr) {}
};

void roundRobin(vector<Proceso>& procesos, int quantum) {
    queue<int> cola;
    int tiempoActual = 0;
    int n = procesos.size();
    int procesosTerminados = 0;
    vector<int> tiemposInicio(n, -1);

    // Ordenar los procesos por tiempo de llegada
    sort(procesos.begin(), procesos.end(), [](const Proceso& a, const Proceso& b) {
        return a.tiempoLlegada < b.tiempoLlegada;
    });

    int idx = 0; // índice para procesos ordenados

    cout << "\nTracing execution...\n";
    cout << "Time\t| Executing Process\n";
    cout << "------|------------------\n";

    while (procesosTerminados < n) {
        // Añadir procesos que han llegado hasta ahora
        while (idx < n && procesos[idx].tiempoLlegada <= tiempoActual) {
            cola.push(idx);
            idx++;
        }

        if (cola.empty()) {
            cout << setw(6) << tiempoActual << "\t| IDLE\n";
            tiempoActual++;
            continue;
        }

        int i = cola.front();
        cola.pop();

        if (tiemposInicio[i] == -1) {
            tiemposInicio[i] = tiempoActual;
            procesos[i].tiempoRespuesta = tiempoActual - procesos[i].tiempoLlegada;
        }

        int ejecutar = min(quantum, procesos[i].tiempoRafagaRestante);
        for (int t = 0; t < ejecutar; t++) {
            cout << setw(6) << tiempoActual << "\t| P" << (procesos[i].id + 1) << "\n";
            tiempoActual++;
            procesos[i].tiempoRafagaRestante--;
            if (procesos[i].tiempoRafagaRestante == 0) {
                procesos[i].tiempoFinalizacion = tiempoActual;
                procesosTerminados++;
                break;
            }
        }

        // Volver a añadir a la cola si no ha terminado
        while (idx < n && procesos[idx].tiempoLlegada <= tiempoActual) {
            cola.push(idx);
            idx++;
        }
        if (procesos[i].tiempoRafagaRestante > 0) {
            cola.push(i);
        }
    }
}

int main() {
    int n, quantum;
    cout << "Numero de procesos: ";
    cin >> n;
    cout << "Quantum: ";
    cin >> quantum;

    vector<Proceso> procesos;
    cout << endl;
    for (int i = 0; i < n; i++) {
        int ta, tr;
        cout << "Proceso " << i + 1 << " - Tiempo de llegada: ";
        cin >> ta;
        cout << "Proceso " << i + 1 << " - Tiempo de rafaga: ";
        cin >> tr;
        cout << endl;
        
        procesos.emplace_back(i, ta, tr);
    }

    roundRobin(procesos, quantum);
    
    // volver a ordenar por ID
    sort(procesos.begin(), procesos.end(), [](const Proceso& a, const Proceso& b) {
            return a.id < b.id;
        });

    cout << "\nResumen de resultados:\n";
    cout << "ID\tAT\tBT\tFT\tCT\tWT\tRT\n";
    cout << "----------------------------------------\n";
    for (auto& p : procesos) {
        int tt = p.tiempoFinalizacion - p.tiempoLlegada;
        int wt = tt - p.tiempoRafaga;
        cout << p.id + 1 << "\t" << p.tiempoLlegada << "\t" << p.tiempoRafaga << "\t"
             << p.tiempoFinalizacion << "\t" << tt << "\t" << wt << "\t" << p.tiempoRespuesta << endl;
    }

    return 0;
}