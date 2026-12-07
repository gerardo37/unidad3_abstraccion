#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Persona {          // tipo creado
public:
	string nombre;
	int edad;
};

class Pila {             // ADT
public:
	Persona datos[2];
	int tope = 0;
	void push(Persona p) { datos[tope++] = p; }
	Persona pop() { return datos[--tope]; }
};

int main() {
	int num;             // dato basico
	int arr[3];          // arreglo
	Persona p;           // tipo creado
	Persona grupo[2];    // arreglo del tipo creado
	Pila pila;           // ADT
	
	// 1. Meter datos
	cout << "Un numero: ";
	cin >> num;
	cout << "3 numeros: ";
	for (int i = 0; i < 3; i++) cin >> arr[i];
	cout << "Nombre y edad: ";
	cin >> p.nombre >> p.edad;
	cout << "2 personas para el arreglo (nombre edad):\n";
	for (int i = 0; i < 2; i++) cin >> grupo[i].nombre >> grupo[i].edad;
	cout << "2 personas para la pila (nombre edad):\n";
	for (int i = 0; i < 2; i++) {
		Persona x;
		cin >> x.nombre >> x.edad;
		pila.push(x);
	}
	
	// 2. Escribir CSV
	ofstream sal("datos.csv");
	sal << num << "\n";
	for (int i = 0; i < 3; i++) sal << arr[i] << "\n";
	sal << p.nombre << "," << p.edad << "\n";
	for (int i = 0; i < 2; i++) sal << grupo[i].nombre << "," << grupo[i].edad << "\n";
	while (pila.tope > 0) {
		Persona x = pila.pop();
		sal << x.nombre << "," << x.edad << "\n";
	}
	sal.close();
	
	// 3. Leer CSV
	ifstream ent("datos.csv");
	string linea;
	cout << "\nContenido del archivo:\n";
	while (getline(ent, linea)) cout << linea << "\n";
}
