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
	
	// 2. Escribir JSON
	ofstream sal("datos.json");
	sal << "{\n";
	sal << "  \"numero\": " << num << ",\n";
	sal << "  \"arreglo\": [" << arr[0] << ", " << arr[1] << ", " << arr[2] << "],\n";
	sal << "  \"persona\": {\"nombre\": \"" << p.nombre << "\", \"edad\": " << p.edad << "},\n";
	sal << "  \"grupo\": [\n";
	for (int i = 0; i < 2; i++) {
		sal << "    {\"nombre\": \"" << grupo[i].nombre << "\", \"edad\": " << grupo[i].edad << "}";
		if (i == 0) sal << ",";
		sal << "\n";
	}
	sal << "  ],\n";
	sal << "  \"pila\": [\n";
	while (pila.tope > 0) {
		Persona x = pila.pop();
		sal << "    {\"nombre\": \"" << x.nombre << "\", \"edad\": " << x.edad << "}";
		if (pila.tope > 0) sal << ",";
		sal << "\n";
	}
	sal << "  ]\n";
	sal << "}\n";
	sal.close();
	
	// 3. Leer JSON y mostrar sin simbolos
	ifstream ent("datos.json");
	string linea;
	cout << "\nDatos leidos:\n";
	while (getline(ent, linea)) {
		string limpia = "";
		for (char c : linea)
			if (string("{}[]\",").find(c) == string::npos) limpia += c;
		if (limpia.find_first_not_of(' ') != string::npos) cout << limpia << "\n";
	}
}
