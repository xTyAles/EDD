// Sistema de gestion de clanes de la civilizacion Azerthar
// Arbol Binario de Busqueda con balanceo AVL (ID = cantidad de guerreros)
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

// ------------------------------------------------------------
// Nodo: representa un clan
// ------------------------------------------------------------
struct Nodo {
    int id;                       // cantidad de guerreros (clave unica)
    string nombre;
    string fundador;
    string territorio;
    string descripcion;
    Nodo *izquierdo;              // clan con menos guerreros
    Nodo *derecho;                // clan con mas guerreros
    int altura;                   // auxiliar del AVL (una hoja vale 1)

    Nodo(int i, string n, string f, string t, string d) {
        id = i; nombre = n; fundador = f; territorio = t; descripcion = d;
        izquierdo = NULL;
        derecho = NULL;
        altura = 1;
    }
};

string aTexto(int n) {
    ostringstream s;
    s << n;
    return s.str();
}

// ------------------------------------------------------------
// ArbolAVL: guarda la raiz y ofrece las operaciones del sistema
// ------------------------------------------------------------
class ArbolAVL {
private:
    Nodo *raiz;

    // ---------- utilidades del AVL ----------
    int altura(Nodo *n) { return (n == NULL) ? 0 : n->altura; }
    int maximo(int a, int b) { return (a > b) ? a : b; }

    void actualizarAltura(Nodo *n) {
        n->altura = 1 + maximo(altura(n->izquierdo), altura(n->derecho));
    }

    int factorEquilibrio(Nodo *n) {
        return (n == NULL) ? 0 : altura(n->izquierdo) - altura(n->derecho);
    }

    Nodo *rotarDerecha(Nodo *y) {
        Nodo *x = y->izquierdo;
        Nodo *t = x->derecho;
        x->derecho = y;
        y->izquierdo = t;
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    Nodo *rotarIzquierda(Nodo *x) {
        Nodo *y = x->derecho;
        Nodo *t = y->izquierdo;
        y->izquierdo = x;
        x->derecho = t;
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    Nodo *rebalancear(Nodo *n) {
        actualizarAltura(n);
        int fb = factorEquilibrio(n);

        if (fb > 1) {                                   // pesa a la izquierda
            if (factorEquilibrio(n->izquierdo) < 0) {   // izquierda-derecha
                cout << "  [AVL] Rotacion doble izquierda-derecha en el nodo " << n->id << endl;
                n->izquierdo = rotarIzquierda(n->izquierdo);
            } else {                                    // izquierda-izquierda
                cout << "  [AVL] Rotacion simple a la derecha en el nodo " << n->id << endl;
            }
            return rotarDerecha(n);
        }
        if (fb < -1) {                                  // pesa a la derecha
            if (factorEquilibrio(n->derecho) > 0) {     // derecha-izquierda
                cout << "  [AVL] Rotacion doble derecha-izquierda en el nodo " << n->id << endl;
                n->derecho = rotarDerecha(n->derecho);
            } else {                                    // derecha-derecha
                cout << "  [AVL] Rotacion simple a la izquierda en el nodo " << n->id << endl;
            }
            return rotarIzquierda(n);
        }
        return n;
    }

    Nodo *minimo(Nodo *n) {
        while (n->izquierdo != NULL) n = n->izquierdo;
        return n;
    }

    // ---------- insercion ----------
    Nodo *insertarRec(Nodo *n, Nodo *nuevo) {
        if (n == NULL) return nuevo;
        if (nuevo->id < n->id) n->izquierdo = insertarRec(n->izquierdo, nuevo);
        else                   n->derecho   = insertarRec(n->derecho, nuevo);
        return rebalancear(n);
    }

    // ---------- eliminacion ----------
    Nodo *eliminarRec(Nodo *n, int id, bool mostrar) {
        if (n == NULL) return NULL;
        if (id < n->id) {
            n->izquierdo = eliminarRec(n->izquierdo, id, mostrar);
        } else if (id > n->id) {
            n->derecho = eliminarRec(n->derecho, id, mostrar);
        } else {
            if (n->izquierdo == NULL || n->derecho == NULL) {      // casos 1 y 2
                Nodo *hijo = (n->izquierdo != NULL) ? n->izquierdo : n->derecho;
                if (mostrar) {
                    if (hijo == NULL)
                        cout << "  Caso 1 (sin hijos): se elimina el nodo " << n->id << " (" << n->nombre << ")" << endl;
                    else
                        cout << "  Caso 2 (un hijo): " << hijo->id << " ocupa el lugar de " << n->id << " (" << n->nombre << ")" << endl;
                }
                delete n;
                return hijo;
            }
            Nodo *suc = minimo(n->derecho);                        // caso 3
            if (mostrar)
                cout << "  Caso 3 (dos hijos): el sucesor inorden de " << n->id << " es " << suc->id << " (" << suc->nombre << ")" << endl;
            n->id = suc->id;
            n->nombre = suc->nombre;
            n->fundador = suc->fundador;
            n->territorio = suc->territorio;
            n->descripcion = suc->descripcion;
            n->derecho = eliminarRec(n->derecho, suc->id, false);
        }
        return rebalancear(n);
    }

    // ---------- recorridos ----------
    void preordenRec(Nodo *n, vector<int> &v) {
        if (n == NULL) return;
        v.push_back(n->id);
        preordenRec(n->izquierdo, v);
        preordenRec(n->derecho, v);
    }
    void inordenRec(Nodo *n, vector<int> &v) {
        if (n == NULL) return;
        inordenRec(n->izquierdo, v);
        v.push_back(n->id);
        inordenRec(n->derecho, v);
    }
    void posordenRec(Nodo *n, vector<int> &v) {
        if (n == NULL) return;
        posordenRec(n->izquierdo, v);
        posordenRec(n->derecho, v);
        v.push_back(n->id);
    }
    void imprimirLista(string titulo, vector<int> &v) {
        cout << titulo;
        for (size_t i = 0; i < v.size(); i++) {
            if (i > 0) cout << ", ";
            cout << v[i];
        }
        cout << endl;
    }

    // ---------- dibujo vertical en consola ----------
    void escribir(vector<string> &lienzo, int fila, int col, string texto) {
        while ((int)lienzo.size() <= fila) lienzo.push_back("");
        if ((int)lienzo[fila].size() < col + (int)texto.size())
            lienzo[fila].resize(col + texto.size(), ' ');
        for (size_t i = 0; i < texto.size(); i++) lienzo[fila][col + i] = texto[i];
    }

    // Devuelve la columna central del nodo. x sigue el orden inorden, y es el nivel.
    int dibujar(Nodo *n, int nivel, int &contador, vector<string> &lienzo) {
        const int ANCHO = 6;
        int colIzq = -1, colDer = -1;
        if (n->izquierdo != NULL) colIzq = dibujar(n->izquierdo, nivel + 1, contador, lienzo);
        int col = contador * ANCHO + 3;
        contador++;
        if (n->derecho != NULL) colDer = dibujar(n->derecho, nivel + 1, contador, lienzo);

        string etiqueta = aTexto(n->id);
        escribir(lienzo, nivel * 2, col - (int)etiqueta.size() / 2, etiqueta);

        if (colIzq >= 0 || colDer >= 0) {                  // fila de conexiones
            int ini = (colIzq >= 0) ? colIzq : col;
            int fin = (colDer >= 0) ? colDer : col;
            for (int c = ini; c <= fin; c++) escribir(lienzo, nivel * 2 + 1, c, "-");
            escribir(lienzo, nivel * 2 + 1, col, "+");
            if (colIzq >= 0) escribir(lienzo, nivel * 2 + 1, colIzq, "+");
            if (colDer >= 0) escribir(lienzo, nivel * 2 + 1, colDer, "+");
        }
        return col;
    }

    // ---------- exportar a Graphviz ----------
    void escribirDot(Nodo *n, ofstream &f, int &invisibles) {
        if (n == NULL) return;
        f << "  n" << n->id << " [label=\"" << n->id << "\\n" << n->nombre
          << "\\nFB=" << factorEquilibrio(n) << "\"";
        if (n == raiz) f << ", fillcolor=\"#F6D89B\"";
        f << "];\n";

        if (n->izquierdo != NULL) {
            f << "  n" << n->id << " -> n" << n->izquierdo->id << ";\n";
            escribirDot(n->izquierdo, f, invisibles);
        } else if (n->derecho != NULL) {
            invisibles++;
            f << "  v" << invisibles << " [style=invis, label=\"\", width=0.1];\n";
            f << "  n" << n->id << " -> v" << invisibles << " [style=invis];\n";
        }
        if (n->derecho != NULL) {
            f << "  n" << n->id << " -> n" << n->derecho->id << ";\n";
            escribirDot(n->derecho, f, invisibles);
        } else if (n->izquierdo != NULL) {
            invisibles++;
            f << "  v" << invisibles << " [style=invis, label=\"\", width=0.1];\n";
            f << "  n" << n->id << " -> v" << invisibles << " [style=invis];\n";
        }
    }

public:
    ArbolAVL() { raiz = NULL; }

    // Busca desde un nodo inicial. Devuelve el numero de nodos visitados y la ruta.
    Nodo *buscarDesde(Nodo *inicio, int id, int &comparaciones, string &ruta) {
        comparaciones = 0;
        ruta = "";
        Nodo *actual = inicio;
        while (actual != NULL) {
            comparaciones++;
            if (ruta != "") ruta += " -> ";
            ruta += aTexto(actual->id);
            if (id == actual->id) return actual;
            if (id < actual->id) actual = actual->izquierdo;
            else                 actual = actual->derecho;
        }
        return NULL;
    }

    Nodo *buscar(int id) {
        int c;
        string r;
        return buscarDesde(raiz, id, c, r);
    }

    Nodo *buscarConRuta(int id, int &comparaciones, string &ruta) {
        return buscarDesde(raiz, id, comparaciones, ruta);
    }

    bool insertar(int id, string nombre, string fundador, string territorio, string descripcion) {
        if (buscar(id) != NULL) return false;               // ID unico
        Nodo *nuevo = new Nodo(id, nombre, fundador, territorio, descripcion);
        raiz = insertarRec(raiz, nuevo);
        return true;
    }

    bool eliminar(int id) {
        if (buscar(id) == NULL) return false;
        raiz = eliminarRec(raiz, id, true);
        return true;
    }

    // 0 = no existe, 1 = datos modificados, 2 = reubicado por nuevo ID, 3 = nuevo ID repetido
    int actualizar(int id, int nuevoId, string nombre, string fundador, string territorio, string descripcion) {
        Nodo *n = buscar(id);
        if (n == NULL) return 0;
        if (nuevoId == id) {
            n->nombre = nombre;
            n->fundador = fundador;
            n->territorio = territorio;
            n->descripcion = descripcion;
            return 1;
        }
        if (buscar(nuevoId) != NULL) return 3;
        raiz = eliminarRec(raiz, id, false);
        insertar(nuevoId, nombre, fundador, territorio, descripcion);
        return 2;
    }

    // 0 = la rama no existe, 1 = pertenece, 2 = no pertenece
    int perteneceARama(int idRama, int id, int &comparaciones, string &ruta) {
        Nodo *r = buscar(idRama);
        if (r == NULL) return 0;
        Nodo *x = buscarDesde(r, id, comparaciones, ruta);
        return (x != NULL) ? 1 : 2;
    }

    void mostrarRecorridos() {
        vector<int> pre, ino, pos;
        preordenRec(raiz, pre);
        inordenRec(raiz, ino);
        posordenRec(raiz, pos);
        imprimirLista("Preorden : ", pre);
        imprimirLista("Inorden  : ", ino);
        imprimirLista("Posorden : ", pos);
    }

    void visualizar() {
        if (raiz == NULL) {
            cout << "El arbol esta vacio." << endl;
            return;
        }
        vector<string> lienzo;
        int contador = 0;
        dibujar(raiz, 0, contador, lienzo);
        for (size_t i = 0; i < lienzo.size(); i++) cout << lienzo[i] << endl;
        cout << endl << "Altura del arbol: " << altura(raiz) << " niveles" << endl;
        mostrarRecorridos();
    }

    bool exportarDot(string archivo) {
        ofstream f(archivo.c_str());
        if (!f) return false;
        f << "digraph AzertharAVL {\n";
        f << "  graph [ordering=out];\n";
        f << "  node [shape=box, style=\"rounded,filled\", fillcolor=\"#CFE2F3\", fontname=\"Arial\"];\n";
        f << "  edge [color=\"#3B4A5A\"];\n";
        int invisibles = 0;
        escribirDot(raiz, f, invisibles);
        f << "}\n";
        f.close();
        return true;
    }
};

// ------------------------------------------------------------
// Entrada de datos
// ------------------------------------------------------------
string leerLinea(string mensaje) {
    string s;
    cout << mensaje;
    if (!getline(cin, s)) {
        cout << endl;
        exit(0);
    }
    return s;
}

bool leerEntero(string mensaje, int &valor, int minimo = 1) {
    string s = leerLinea(mensaje);
    istringstream entrada(s);
    if (!(entrada >> valor) || valor < minimo) {
        cout << "Error: debe ingresar un numero entero valido." << endl;
        return false;
    }
    return true;
}

void mostrarClan(Nodo *n) {
    cout << "  ID (guerreros): " << n->id << endl;
    cout << "  Nombre        : " << n->nombre << endl;
    cout << "  Fundador      : " << n->fundador << endl;
    cout << "  Territorio    : " << n->territorio << endl;
    cout << "  Descripcion   : " << n->descripcion << endl;
}

void cargarPrueba(ArbolAVL &arbol) {
    struct Dato { int id; const char *nombre; const char *fundador; const char *territorio; };
    Dato datos[18] = {
        {800,  "Grommash",  "Grommash Garra Ferrea",   "Cumbres Ardientes"},
        {450,  "Thornak",   "Thornak el Viejo",        "Valle de las Brumas"},
        {1200, "Zul'Karan", "Zul'Karan Sombra Roja",   "Desierto de Ceniza"},
        {300,  "Draknar",   "Draknar Colmillo Negro",  "Bosque Sombrio"},
        {600,  "Velkrath",  "Velkrath Ojo de Halcon",  "Colinas del Trueno"},
        {1000, "Mogthar",   "Mogthar Puno de Piedra",  "Montanas Rotas"},
        {1500, "Karzuk",    "Karzuk Rompehuesos",      "Costa Carmesi"},
        {200,  "Ulgrim",    "Ulgrim Hacha Helada",     "Tundra del Norte"},
        {380,  "Brogal",    "Brogal Escudo de Roca",   "Paso del Lobo"},
        {520,  "Sylvaar",   "Sylvaar Cantoventos",     "Claros de Plata"},
        {700,  "Orgrath",   "Orgrath Mano Sangrienta", "Llanura Escarlata"},
        {900,  "Nazgur",    "Nazgur Alma Oscura",      "Ruinas de Hierro"},
        {1100, "Hakkar",    "Hakkar Garra Veloz",      "Pantano Verde"},
        {1350, "Durnok",    "Durnok Martillo Runico",  "Forja Eterna"},
        {1800, "Tyrande",   "Tyrande Luna Oscura",     "Isla de Cristal"},
        {150,  "Ragnor",    "Ragnor Lanza Larga",      "Acantilados Grises"},
        {250,  "Kelthar",   "Kelthar Viento Gelido",   "Canon Olvidado"},
        {1650, "Mazgul",    "Mazgul Escudo Negro",     "Fortaleza del Ocaso"}
    };
    for (int i = 0; i < 18; i++) {
        arbol.insertar(datos[i].id, datos[i].nombre, datos[i].fundador, datos[i].territorio,
                       "Clan de prueba de Azerthar.");
    }
    cout << "Se cargaron los 18 clanes de prueba." << endl;
}

// ------------------------------------------------------------
// Programa principal
// ------------------------------------------------------------
int main() {
    ArbolAVL arbol;
    int opcion = -1;

    while (opcion != 0) {
        cout << endl;
        cout << "===== SISTEMA DE CLANES DE AZERTHAR (ABB con AVL) =====" << endl;
        cout << "1. Insertar clan" << endl;
        cout << "2. Consultar clan por ID" << endl;
        cout << "3. Actualizar clan" << endl;
        cout << "4. Eliminar clan" << endl;
        cout << "5. Verificar si un clan pertenece a una rama" << endl;
        cout << "6. Visualizar arbol y recorridos" << endl;
        cout << "7. Exportar arbol a Graphviz (arbol.dot)" << endl;
        cout << "8. Cargar los 18 clanes de prueba" << endl;
        cout << "0. Salir" << endl;

        if (!leerEntero("Seleccione una opcion: ", opcion, 0)) {
            opcion = -1;
            continue;
        }

        if (opcion == 1) {
            int id;
            if (!leerEntero("ID (cantidad de guerreros): ", id)) continue;
            string nombre = leerLinea("Nombre del clan: ");
            string fundador = leerLinea("Fundador: ");
            string territorio = leerLinea("Territorio: ");
            string descripcion = leerLinea("Descripcion: ");
            if (arbol.insertar(id, nombre, fundador, territorio, descripcion))
                cout << "Clan " << nombre << " (" << id << ") insertado correctamente." << endl;
            else
                cout << "Error: ya existe un clan con " << id << " guerreros (ID duplicado)." << endl;

        } else if (opcion == 2) {
            int id, comparaciones;
            string ruta;
            if (!leerEntero("ID del clan a consultar: ", id)) continue;
            Nodo *n = arbol.buscarConRuta(id, comparaciones, ruta);
            if (n != NULL) {
                cout << "Clan encontrado en " << comparaciones << " comparaciones (" << ruta << ")" << endl;
                mostrarClan(n);
            } else {
                cout << "No existe un clan con " << id << " guerreros (recorrido: " << ruta << ")" << endl;
            }

        } else if (opcion == 3) {
            int id;
            if (!leerEntero("ID del clan a actualizar: ", id)) continue;
            Nodo *n = arbol.buscar(id);
            if (n == NULL) {
                cout << "Error: clan no encontrado." << endl;
                continue;
            }
            cout << "Datos actuales:" << endl;
            mostrarClan(n);
            cout << "(Pulse Enter para dejar un dato sin cambios)" << endl;
            string sId = leerLinea("Nuevo ID (guerreros): ");
            string nombre = leerLinea("Nuevo nombre: ");
            string fundador = leerLinea("Nuevo fundador: ");
            string territorio = leerLinea("Nuevo territorio: ");
            string descripcion = leerLinea("Nueva descripcion: ");
            int nuevoId = id;
            if (sId != "") {
                istringstream entrada(sId);
                if (!(entrada >> nuevoId) || nuevoId <= 0) {
                    cout << "Error: el nuevo ID debe ser un entero positivo." << endl;
                    continue;
                }
            }
            if (nombre == "") nombre = n->nombre;
            if (fundador == "") fundador = n->fundador;
            if (territorio == "") territorio = n->territorio;
            if (descripcion == "") descripcion = n->descripcion;
            int r = arbol.actualizar(id, nuevoId, nombre, fundador, territorio, descripcion);
            if (r == 1) cout << "Clan actualizado en su misma posicion." << endl;
            else if (r == 2) cout << "Clan actualizado: se retiro el ID " << id << " y se reinserto con " << nuevoId << "." << endl;
            else if (r == 3) cout << "Error: ya existe un clan con " << nuevoId << " guerreros (ID duplicado)." << endl;

        } else if (opcion == 4) {
            int id;
            if (!leerEntero("ID del clan a eliminar: ", id)) continue;
            if (arbol.eliminar(id)) cout << "Clan " << id << " eliminado correctamente." << endl;
            else cout << "Clan no encontrado." << endl;

        } else if (opcion == 5) {
            int idRama, id, comparaciones;
            string ruta;
            if (!leerEntero("ID del clan que inicia la rama (R): ", idRama)) continue;
            if (!leerEntero("ID del clan a verificar (X): ", id)) continue;
            int r = arbol.perteneceARama(idRama, id, comparaciones, ruta);
            if (r == 0) cout << "La rama no existe: no hay un clan con " << idRama << " guerreros." << endl;
            else if (r == 1) cout << "El clan " << id << " SI pertenece a la rama de " << idRama << " (recorrido: " << ruta << ")" << endl;
            else cout << "El clan " << id << " NO pertenece a la rama de " << idRama << " (recorrido: " << ruta << ")" << endl;

        } else if (opcion == 6) {
            arbol.visualizar();

        } else if (opcion == 7) {
            if (arbol.exportarDot("arbol.dot")) cout << "Archivo arbol.dot generado." << endl;
            else cout << "No se pudo crear el archivo." << endl;

        } else if (opcion == 8) {
            cargarPrueba(arbol);

        } else if (opcion != 0) {
            cout << "Opcion no valida." << endl;
        }
    }
    cout << "Fin del programa." << endl;
    return 0;
}
