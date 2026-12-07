#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>
#include <functional>
using namespace std;

struct Conexion {
	string vecino;
	int peso;
};

class GrafoNoDirigido {
private:
	map<string, vector<Conexion>> vecinos;  // cada llave es un nodo
	
public:
	void conectar(const string& a, const string& b, int peso) {
		if (peso < 0) {
			cout << "No se permiten distancias negativas.\n";
			return;
		}
		// La conexion se guarda en los dos sentidos
		vecinos[a].push_back({b, peso});
		vecinos[b].push_back({a, peso});
	}
	
	void imprimir() const {
		if (vecinos.empty()) {
			cout << "\nEl grafo esta vacio.\n";
			return;
		}

		for (const auto& par : vecinos) {
			cout << par.first << ":";
			for (const Conexion& c : par.second) {
				cout << "  --(" << c.peso << ")-- " << c.vecino;
			}
			cout << '\n';
		}
	}
	
	void caminoMasCorto(const string& origen, const string& meta) {
		if (!vecinos.count(origen) || !vecinos.count(meta)) {
			cout << "Alguno de los nodos no existe.\n";
			return;
		}
		
		map<string, int> costo;
		map<string, string> anterior;
		for (const auto& par : vecinos) costo[par.first] = INT_MAX;
		costo[origen] = 0;
		
		typedef pair<int, string> Par;
		priority_queue<Par, vector<Par>, greater<Par>> cola;
		cola.push({0, origen});
		
		while (!cola.empty()) {
			Par actual = cola.top();
			cola.pop();
			const string nodo = actual.second;
			
			if (nodo == meta) break;
			if (actual.first > costo[nodo]) continue;
			
			for (const Conexion& c : vecinos[nodo]) {
				int nuevo = costo[nodo] + c.peso;
				if (nuevo < costo[c.vecino]) {
					costo[c.vecino] = nuevo;
					anterior[c.vecino] = nodo;
					cola.push({nuevo, c.vecino});
				}
			}
		}
		
		if (costo[meta] == INT_MAX) {
			cout << "No hay camino entre " << origen << " y " << meta << ".\n";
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
	GrafoNoDirigido grafo;
	int opcion = 0;
	
	while (opcion != 4) {
		cout	
			<< "1. Ver grafo\n"
			<< "2. Insertar arista\n"
			<< "3. Calcular camino mas corto\n"
			<< "4. Salir\n"
			<< "Elige una opcion: ";
		
		if (!(cin >> opcion)) break;
		
		string a, b;
		int peso;
		
		switch (opcion) {
		case 1:
			grafo.imprimir();
			break;
		case 2:
			cout << "Nodo, nodo y distancia (ej. A F 2): ";
			if (cin >> a >> b >> peso) grafo.conectar(a, b, peso);
			break;
		case 3:
			cout << "Origen y destino (ej. A F): ";
			if (cin >> a >> b) grafo.caminoMasCorto(a, b);
			break;
		case 4:
			cout << "Programa terminado.\n";
			break;
		default:
			cout << "Opcion no valida.\n";
		}
	}
	
	return 0;
}
