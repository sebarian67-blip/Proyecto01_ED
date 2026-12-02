// Proyecto Programado - Indizacion de texto con Tries
// main.cpp (Zack): menu, validacion de entradas y consultas.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <exception>
#include <string>
#include <stdexcept>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif

#include "Trie.h"
#include "Salida.h"

// Mientras C no entregue Analizador.h y Texto.h, dejar esta linea.
// Cuando lleguen los reales, borrarla.
#define USAR_PROVISIONAL
#ifdef USAR_PROVISIONAL
#include "Provisional.h"
#else
#include "Analizador.h"
#include "Texto.h"
#endif

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::getline;
using std::exception;
using std::runtime_error;

// Texto que va al inicio de todos los mensajes de error.
const string ERROR_MSG = "ERROR!! SE HA USTED EQUIVOCADO CUAL CHAVISTA, ";

// Ancho interno de las cajas del menu.
const int ANCHO_CAJA = 87;

// Las dos preguntas que se hacen antes de mostrar los resultados de una consulta.
struct OpcionesSalida {
	bool lineas;  // incluir el texto completo de las lineas
	bool archivo; // true = guardar en archivo, false = pantalla
};

// Limpia la consola (solo en Windows).
void limpiarPantalla() {
#ifdef _WIN32
	system("cls");
#endif
}

// Dibuja el borde de una caja: +-----+
void bordeCaja() {
	cout << "+" << string(ANCHO_CAJA, '-') << "+" << endl;
}

// Dibuja una linea de texto dentro de la caja, rellenando con espacios hasta el borde.
void lineaCaja(const string& texto) {
	string t = texto;
	if (static_cast<int>(t.size()) < ANCHO_CAJA)
		t += string(ANCHO_CAJA - t.size(), ' ');
	cout << "|" << t << "|" << endl;
}

// Lee una linea. Si se acaba la entrada (Ctrl+Z / Ctrl+D) termina el programa.
string leerLinea(const string& mensaje = "") {
	cout << mensaje;
	string s;
	if (!getline(cin, s)) {
		cout << endl;
		exit(0);
	}
	return s;
}

// Quita espacios y tabs de los bordes.
string recortar(const string& s) {
	size_t i = 0, j = s.size();
	while (i < j && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) i++;
	while (j > i && (s[j - 1] == ' ' || s[j - 1] == '\t' || s[j - 1] == '\r' || s[j - 1] == '\n')) j--;
	return s.substr(i, j - i);
}

// Espera un ENTER.
void pausa(const string& mensaje = "Presione ENTER para continuar...") {
	leerLinea(mensaje);
}

// Lee lo que escribe el usuario para buscar: sin espacios en los bordes y en minuscula.
string leerBusqueda(const string& mensaje) {
	return Texto::aMinuscula(recortar(leerLinea(mensaje)));
}

// Pregunta s/n hasta que respondan algo valido.
bool preguntarSiNo(const string& pregunta) {
	while (true) {
		string r = Texto::aMinuscula(recortar(leerLinea(pregunta + " (s/n): ")));
		if (r == "s" || r == "si" || r == "s\xED") return true;
		if (r == "n" || r == "no") return false;
		cout << ERROR_MSG << "responda s o n.\n";
	}
}

// Pregunta si se incluyen las lineas completas y si la salida va a pantalla o a archivo.
OpcionesSalida preguntarOpciones() {
	OpcionesSalida o;
	o.lineas = preguntarSiNo("Incluir el texto completo de las lineas donde aparece cada palabra?");
	o.archivo = preguntarSiNo("Guardar la salida en un archivo de texto (si no, se muestra en pantalla)?");
	return o;
}

// Pide el nombre del archivo y lo carga en el trie. Devuelve false si no se pudo abrir.
bool cargarArchivo(Trie& trie, Analizador& analizador) {
	string nombre = leerLinea("Nombre del archivo de texto (con extension): "); // sin modificar
	auto ini = std::chrono::steady_clock::now();
	if (!analizador.cargar(nombre, &trie)) {
		cout << ERROR_MSG << "no se pudo abrir el archivo '" << nombre << "'.\n";
		return false;
	}
	auto fin = std::chrono::steady_clock::now();
	long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(fin - ini).count();
	cout << "Archivo cargado: " << analizador.getCantidadLineas() << " lineas, "
		<< trie.prefixCount("") << " palabras distintas (" << ms << " ms).\n";
	return true;
}

// El menu principal solo acepta del 1 al 6.
bool esOpcionMenu(const string& o) {
	return o == "1" || o == "2" || o == "3" || o == "4" || o == "5" || o == "6";
}

int main() {
#ifdef _WIN32
	SetConsoleCP(1252);
	SetConsoleOutputCP(1252);
	system("chcp 1252 > nul");
#endif

	try {
		Trie trie;
		Analizador analizador;
		Salida salida;

		bordeCaja();
		lineaCaja("          INDIZACION DE TEXTO CON TRIES - AXEL, MIKEL, ZACK y WIN ZHI");
		bordeCaja();
		lineaCaja("  Carga un archivo de texto y permite consultar sus palabras: por prefijo,");
		lineaCaja("  por cantidad de letras, las lineas donde aparecen y las mas utilizadas.");
		bordeCaja();


		bool archivoCargado = false;
		string opcion;
		do {
			// Al inicio (y despues de "Cargar otro archivo") se pide el archivo.
			// Si no se puede abrir, el programa termina.
			if (!archivoCargado) {
				if (!cargarArchivo(trie, analizador))
					return 1;
				archivoCargado = true;
			}

			cout << endl;
			bordeCaja();
			lineaCaja("                                   MENU PRINCIPAL");
			bordeCaja();
			lineaCaja("  ELIGA UNA CONSULTA:");
			lineaCaja("     1. CONSULTA POR PREFIJO");
			lineaCaja("     2. BUSCAR PALABRA");
			lineaCaja("     3. BUSCAR POR CANTIDAD DE LETRAS");
			lineaCaja("     4. PALABRAS MAS UTILIZADAS");
			bordeCaja();
			lineaCaja("  OPCION:");
			lineaCaja("     5. Cargar otro archivo");
			lineaCaja("     6. Salir");
			bordeCaja();

			// Pide la opcion hasta que escriban un numero del 1 al 6.
			do {
				opcion = recortar(leerLinea("OPCION: "));
				if (!esOpcionMenu(opcion)) {
					cout << ERROR_MSG << "opcion de menu principal no valida. Ingrese un numero del 1 al 6.\n";
				}
			} while (!esOpcionMenu(opcion));

			if (opcion == "6") {
				limpiarPantalla();
				bordeCaja();
				lineaCaja("                                 HASTA LUEGO");
				bordeCaja();
				return 0;
			}
			else if (opcion == "1") {
				limpiarPantalla();
				try {
					string prefijo = leerBusqueda("Prefijo: ");
					if (prefijo.empty())
						throw runtime_error("El prefijo no puede estar vacio.");

					OpcionesSalida o = preguntarOpciones();
					List<string>* resultados = trie.getMatches(prefijo);
					salida.escribirListaPalabras("PALABRAS CON PREFIJO '" + prefijo + "'", resultados, &trie,
						o.lineas, analizador.getLineas(), o.archivo);
					delete resultados;
				}
				catch (const exception& ex) {
					cout << "\n" << ERROR_MSG << ex.what() << "\n";
				}
				pausa("\nPresione ENTER para volver al menu...");
				limpiarPantalla();
			}
			else if (opcion == "2") {
				limpiarPantalla();
				try {
					string palabra = leerBusqueda("Palabra: ");
					if (palabra.empty())
						throw runtime_error("La palabra no puede estar vacia.");

					OpcionesSalida o = preguntarOpciones();
					salida.escribirPalabra(palabra, &trie, o.lineas, analizador.getLineas(), o.archivo);
				}
				catch (const exception& ex) {
					cout << "\n" << ERROR_MSG << ex.what() << "\n";
				}
				pausa("\nPresione ENTER para volver al menu...");
				limpiarPantalla();
			}
			else if (opcion == "3" || opcion == "4" || opcion == "5") {
				cout << "\nEsta opcion todavia esta en construccion.\n";
				pausa("\nPresione ENTER para volver al menu...");
				limpiarPantalla();
			}
		} while (opcion != "6");
	}
	catch (exception& e) {
		cout << ERROR_MSG << "error fatal en el sistema: " << e.what() << "\n";
	}
	return 0;
}

//	Give me, baby
//	Give me, give me, baby
//	Give me, baby
//	Give me, give me, baby
//	Ey
// 
//	¿Terapia pa' qué?
//	¿Pa' qué sacarte del pecho?
//	Si ni queriendo yo me olvido de ti
//	¿Arreglo de qué ?
//	Yo quiero estar pecho a pecho
//	Como la noche en la que te conocí(te conocí)
//	Hoy te vi
//	Las ganas siguen ahí(las ganas siguen ahí)
//	(Oh - woh, ah) baby
// 
//	Suena tu canción y tú no estás aquí a mi lao'
//	Yo sé que no debo, que te pienso demasiao'
//	Qué rico esos días cuando estábamo' tragao'
//	Tú y yo somo' fuego cuando estamo' emborrachao'
//	Suena tu canción y tú no estás aquí a mi lao'
//	Yo sé que no debo, que te pienso demasiao'
//	Quererte es tan fácil
//	Mirando al teléfono, pero no me has llamao'
// 
//	Baby, wow, me gustas demasiao'
//	Bebé
//	Baby, wow, te pienso demasiao'
// 
//	¿Y ahora dónde está ella ?
//	Bella como ninguna
//	Dime, dime, baby
//	Cómo hacer que tu boca
//	Se acerque a mí, oh - woh, ah
//	Hay algo en ti, no sé disimular
//	Oh - woh, ah
//	Maldición, yo no sé escapar
//	Suenan mil vacíos
//	A los que me has empujao'
//	Quererte es tan fácil
//	Y a la vez tan complicao'
//	Uh, baby, wow
//	Me gustas demasiao' (yeah, yeah, oh)
// 
//	De noche y de día
//	Te pasas rondando mi mente
//	La disco está llena
//	Se siente vacía
//	Porque no está el que yo quería
//	Qué rico tú, esos ojitos, bebé
//	Esa boquita
//	Es que tú ere' my dream come true
//	Si la pasamo' hijuepu
//	Es que la pasamo' bien
//	Si esto era pa' siempre
//	Pa' estar juntos en verano
//	Y también en diciembre
//	Yo sé que tú no lo dices
//	Pero estás pendiente
//	Vamo' a darnos otro chance
//	Puede que haya suerte
//	Dime si lo siente', es que yo
// 
//	Voy manejando por la ciudad
//	Por si nos vemo' de casualidad
//	Llama pa' ver si volvemo' a empezar
//	Baby
// 
//	Suena tu canción y tú no estás aquí a mi lao'
//	Yo sé que no debo, que te pienso demasiao'
//	Qué rico esos días cuando estábamo' tragao'
//	Tú y yo somo' fuego cuando estamo' emborrachao'
//	Suena tu canción y tú no estás aquí, a mi lao'
//	Yo sé que no debo, que te pienso demasiao'
//	Quererte es tan fácil
//	Mirando al teléfono, pero no me has llamao'
// 
//	Baby, wow, me gustas demasiao'
//	Wow(me gustas demasiao')
//	Bebé
//	Baby, wow, te pienso demasiao'
//	Oh - woh, ah
// 
//	Wow, baby, me gustas demasiao'
//	Baby, wow, yo te tengo chocao'
//	Baby, wow, me gustas demasiao'
//	Me gustas demasiao'-ao' - ao'