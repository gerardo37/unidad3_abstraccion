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
	
	// 2. Escribir XML
	ofstream sal("datos.xml");
	sal << "<datos>\n";
	sal << "  <numero>" << num << "</numero>\n";
	for (int i = 0; i < 3; i++) sal << "  <arreglo>" << arr[i] << "</arreglo>\n";
	sal << "  <persona><nombre>" << p.nombre << "</nombre><edad>" << p.edad << "</edad></persona>\n";
	for (int i = 0; i < 2; i++)
		sal << "  <grupo><nombre>" << grupo[i].nombre << "</nombre><edad>" << grupo[i].edad << "</edad></grupo>\n";
	while (pila.tope > 0) {
		Persona x = pila.pop();
		sal << "  <pila><nombre>" << x.nombre << "</nombre><edad>" << x.edad << "</edad></pila>\n";
	}
	sal << "</datos>\n";
	sal.close();
	
	// 3. Leer XML y mostrar sin etiquetas
	ifstream ent("datos.xml");
	string valor, etiqueta;
	cout << "\nDatos leidos:\n";
	while (getline(ent, valor, '<') && getline(ent, etiqueta, '>')) {
		if (etiqueta == "persona" || etiqueta == "grupo" || etiqueta == "pila")
			cout << "-- " << etiqueta << " --\n";
		else if (etiqueta[0] == '/' && valor.find_first_not_of(" \r\n") != string::npos)
			cout << etiqueta.substr(1) << ": " << valor << "\n";
	}
}
