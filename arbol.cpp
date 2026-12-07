#include <iostream>
using namespace std;

struct Nodo {
	int valor;
	Nodo* izquierdo;
	Nodo* derecho;
	
	Nodo(int v) : valor(v), izquierdo(nullptr), derecho(nullptr) {}
};

class Arbol {
private:
	Nodo* raiz;
	
	Nodo* agregarRec(Nodo* nodo, int v) {
		if (nodo == nullptr) {
			return new Nodo(v);
		}
		if (v < nodo->valor) {
			nodo->izquierdo = agregarRec(nodo->izquierdo, v);
		} else if (v > nodo->valor) {
			nodo->derecho = agregarRec(nodo->derecho, v);
		} else {
			cout << "El valor " << v << " ya existe, no se agrego.\n";
		}
		return nodo;
	}
	
	void preorden(Nodo* nodo) {
		if (nodo == nullptr) return;
		cout << "[" << nodo->valor << "] ";
		preorden(nodo->izquierdo);
		preorden(nodo->derecho);
	}
	
	void inorden(Nodo* nodo) {
		if (nodo == nullptr) return;
		inorden(nodo->izquierdo);
		cout << "[" << nodo->valor << "] ";
		inorden(nodo->derecho);
	}
	
	void postorden(Nodo* nodo) {
		if (nodo == nullptr) return;
		postorden(nodo->izquierdo);
		postorden(nodo->derecho);
		cout << "[" << nodo->valor << "] ";
	}
	
public:
		Arbol() : raiz(nullptr) {}
		
		void agregar(int v) {
			raiz = agregarRec(raiz, v);
		}
		
		void imprimirRecorridos() {
			if (raiz == nullptr) {
				cout << "\nEl arbol esta vacio.\n";
				return;
			}
			cout << "\nPreorden:  ";
			preorden(raiz);
			cout << "\nInorden:   ";
			inorden(raiz);
			cout << "\nPostorden: ";
			postorden(raiz);
			cout << endl;
		}
		
		bool existe(int v) {
			Nodo* actual = raiz;
			while (actual != nullptr) {
				if (v == actual->valor) return true;
				actual = (v < actual->valor) ? actual->izquierdo : actual->derecho;
			}
			return false;
		}
};

int main() {
	Arbol arbol;
	int opcion = 0, numero;
	
	while (opcion != 4) {
		cout << "1. Agregar un nodo\n";
		cout << "2. Buscar un nodo\n";
		cout << "3. Ver recorridos\n";
		cout << "4. Salir\n";
		cout << "Elige una opcion: ";
		
		if (!(cin >> opcion)) break;
		
		switch (opcion) {
		case 1:
			cout << "Nodo a agregar: ";
			if (cin >> numero) arbol.agregar(numero);
			break;
		case 2:
			cout << "Nodo a buscar: ";
			if (cin >> numero) {
				cout << "El nodo " << numero
					<< (arbol.existe(numero) ? " SI" : " NO")
					<< " esta en el arbol.\n";
			}
			break;
		case 3:
			arbol.imprimirRecorridos();
			break;
		case 4:
			cout << "Hasta luego.\n";
			break;
		default:
			cout << "Opcion no valida, intenta de nuevo.\n";
		}
	}
	
	return 0;
}
