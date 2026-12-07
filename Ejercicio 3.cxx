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
	
	// 2. Escribir TXT
	ofstream sal("datos.txt");
	sal << "Numero: " << num << "\n";
	sal << "Arreglo: " << arr[0] << " " << arr[1] << " " << arr[2] << "\n";
	sal << "Persona: " << p.nombre << " " << p.edad << "\n";
	for (int i = 0; i < 2; i++) sal << "Grupo: " << grupo[i].nombre << " " << grupo[i].edad << "\n";
	while (pila.tope > 0) {
		Persona x = pila.pop();
		sal << "Pila: " << x.nombre << " " << x.edad << "\n";
	}
	sal.close();
	
	// 3. Leer TXT
	ifstream ent("datos.txt");
	string linea;
	cout << "\nDatos leidos:\n";
	while (getline(ent, linea)) cout << linea << "\n";
}
