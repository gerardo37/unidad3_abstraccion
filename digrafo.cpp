#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>
#include <functional>
using namespace std;

struct Arista {
	string etiqueta;
	string hacia;
	int peso;
};

class GrafoDirigido {
private:
	set<string> vertices;
	map<string, vector<Arista>> adyacencias;
	
	void crearEjemplo(const string& ruta) {
		ofstream salida(ruta);
		salida << "D F a 4\n"
			<< "A C b 6\n"
			<< "B C e 3\n"
			<< "B D f 9\n"
			<< "E C n 1\n"
			<< "C C loop 1\n"

	}
	
public:
		bool conectar(const string& desde, const string& hacia, const string& etiqueta, int peso) {
			if (peso < 0) {  // Dijkstra no admite pesos negativos
				cout << "No se permiten distancias negativas.\n";
				return false;
			}
			vertices.insert(desde);
			vertices.insert(hacia);
			adyacencias[desde].push_back({etiqueta, hacia, peso});
			return true;
		}
		
		// Formato de cada linea: Origen Destino NombreArista Distancia
		void leerArchivo(const string& ruta) {
			ifstream entrada(ruta);
			if (!entrada) {
				cout << "El archivo " << ruta << " no existe. Se creara uno de ejemplo.\n";
				crearEjemplo(ruta);
				entrada.clear();
				entrada.open(ruta);
			}
			
			// Se reinicia el grafo para no duplicar aristas al cargar dos veces
			vertices.clear();
			adyacencias.clear();
			
			string desde, hacia, etiqueta;
			int peso, total = 0;
			while (entrada >> desde >> hacia >> etiqueta >> peso) {
				if (conectar(desde, hacia, etiqueta, peso)) total++;
			}
			cout << "Se cargaron " << total << " aristas desde " << ruta << ".\n";
		}
		
		void imprimir() {
			if (vertices.empty()) {
				cout << "\nEl digrafo esta vacio.\n";
				return;
			}

			for (const string& vertice : vertices) {
				cout << vertice << ":";
				if (adyacencias[vertice].empty()) {
					cout << " (sin salidas)";
				}
				for (const Arista& a : adyacencias[vertice]) {
					cout << "  --" << a.etiqueta << "(" << a.peso << ")--> " << a.hacia;
				}
				cout << '\n';
			}
		}
		
		void caminoMasCorto(const string& origen, const string& meta) {
			if (!vertices.count(origen) || !vertices.count(meta)) {
				cout << "Alguno de los nodos no existe.\n";
				return;
			}
			
			map<string, int> costo;
			map<string, string> anterior;
			for (const string& v : vertices) costo[v] = INT_MAX;
			costo[origen] = 0;
			
			typedef pair<int, string> Par;
			priority_queue<Par, vector<Par>, greater<Par>> cola;
			cola.push({0, origen});
			
			while (!cola.empty()) {
				Par actual = cola.top();
				cola.pop();
				const string nodo = actual.second;
				
				if (nodo == meta) break;  // ya se conoce la distancia minima
				if (actual.first > costo[nodo]) continue;
				
				for (const Arista& a : adyacencias[nodo]) {
					int nuevo = costo[nodo] + a.peso;
					if (nuevo < costo[a.hacia]) {
						costo[a.hacia] = nuevo;
						anterior[a.hacia] = nodo;
						cola.push({nuevo, a.hacia});
					}
				}
			}
			
			if (costo[meta] == INT_MAX) {
				cout << "No existe un camino de " << origen << " a " << meta << ".\n";
				return;
			}
			
			vector<string> camino;
			string paso = meta;
			while (paso != origen) {
				camino.push_back(paso);
				paso = anterior[paso];
			}
			camino.push_back(origen);
			reverse(camino.begin(), camino.end());
			
			cout << "\nCamino mas corto: " << camino[0];
			for (size_t i = 1; i < camino.size(); i++) {
				cout << " => " << camino[i];
			}
			cout << "\nDistancia total: " << costo[meta] << '\n';
		}
};

int main() {
	GrafoDirigido grafo;
	const string ARCHIVO = "digrafo.txt";
	int opcion = 0;
	
	while (opcion != 5) {
			<< "1. Leer archivo (" << ARCHIVO << ")\n"
			<< "2. Ver digrafo\n"
			<< "3. Insertar arista\n"
			<< "4. Calcular camino mas corto\n"
			<< "5. Salir\n"
			<< "Elige una opcion: ";
		
		if (!(cin >> opcion)) break;
		
		string desde, hacia, etiqueta;
		int peso;
		
		switch (opcion) {
		case 1:
			grafo.leerArchivo(ARCHIVO);
			break;
		case 2:
			grafo.imprimir();
			break;
		case 3:
			cout << "Origen, destino, nombre y distancia (ej. A D g 6): ";
			if (cin >> desde >> hacia >> etiqueta >> peso) {
				grafo.conectar(desde, hacia, etiqueta, peso);
			}
			break;
		case 4:
			cout << "Origen y destino (ej. A E): ";
			if (cin >> desde >> hacia) {
				grafo.caminoMasCorto(desde, hacia);
			}
			break;
		case 5:
			cout << "Programa terminado.\n";
			break;
		default:
			cout << "Opcion no valida.\n";
		}
	}
	
	return 0;
}
