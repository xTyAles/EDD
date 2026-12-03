#include<iostream>
#include<string>
using namespace std;

// Datos que se guardaran en el arreglo
struct Curso {
    int codigo;
    string nombre;
};

// Clase Nodo
class Nodo {
private:
    int codigo;
    string nombre;
    Nodo *izquierdo;
    Nodo *derecho;

public:
    Nodo(int cod, string nom) {
        codigo = cod;
        nombre = nom;
        izquierdo = NULL;
        derecho = NULL;
    }

    int getCodigo() {
        return codigo;
    }

    string getNombre() {
        return nombre;
    }

    Nodo* getIzquierdo() {
        return izquierdo;
    }

    Nodo* getDerecho() {
        return derecho;
    }

    void setCodigo(int cod) {
        codigo = cod;
    }

    void setNombre(string nom) {
        nombre = nom;
    }

    void setIzquierdo(Nodo *izq) {
        izquierdo = izq;
    }

    void setDerecho(Nodo *der) {
        derecho = der;
    }
};

// Clase Arbol Binario de Busqueda
class ArbolBinario {
private:
    Nodo *raiz;

    // Insertar nodo recursivamente
    Nodo* insertarRecursivo(Nodo *actual, int codigo,
                            string nombre, bool &insertado) {

        if (actual == NULL) {
            insertado = true;
            return new Nodo(codigo, nombre);
        }
        else if (codigo < actual->getCodigo()) {
            actual->setIzquierdo(
                insertarRecursivo(actual->getIzquierdo(),
                                  codigo, nombre, insertado)
            );
        }
        else if (codigo > actual->getCodigo()) {
            actual->setDerecho(
                insertarRecursivo(actual->getDerecho(),
                                  codigo, nombre, insertado)
            );
        }
        else {
            insertado = false;
        }

        return actual;
    }

    // Recorrido Inorden
    void inordenRecursivo(Nodo *actual) {
        if (actual != NULL) {
            inordenRecursivo(actual->getIzquierdo());

            cout << actual->getCodigo() << " - "
                 << actual->getNombre() << endl;

            inordenRecursivo(actual->getDerecho());
        }
    }

    // Recorrido Preorden
    void preordenRecursivo(Nodo *actual) {
        if (actual != NULL) {
            cout << actual->getCodigo() << " - "
                 << actual->getNombre() << endl;

            preordenRecursivo(actual->getIzquierdo());
            preordenRecursivo(actual->getDerecho());
        }
    }

    // Recorrido Postorden
    void postordenRecursivo(Nodo *actual) {
        if (actual != NULL) {
            postordenRecursivo(actual->getIzquierdo());
            postordenRecursivo(actual->getDerecho());

            cout << actual->getCodigo() << " - "
                 << actual->getNombre() << endl;
        }
    }

    // Buscar siguiendo el recorrido Preorden
    Nodo* buscarPreordenRecursivo(Nodo *actual, int codigo,
                                  bool &primero) {

        if (actual == NULL) {
            return NULL;
        }

        if (!primero) {
            cout << " -> ";
        }

        cout << actual->getCodigo();
        primero = false;

        if (actual->getCodigo() == codigo) {
            return actual;
        }

        Nodo *encontrado;

        encontrado = buscarPreordenRecursivo(
            actual->getIzquierdo(), codigo, primero
        );

        if (encontrado != NULL) {
            return encontrado;
        }

        return buscarPreordenRecursivo(
            actual->getDerecho(), codigo, primero
        );
    }

    // Encontrar el menor nodo
    Nodo* buscarMenor(Nodo *actual) {
        while (actual->getIzquierdo() != NULL) {
            actual = actual->getIzquierdo();
        }

        return actual;
    }

    // Eliminar nodo recursivamente
    Nodo* eliminarRecursivo(Nodo *actual, int codigo,
                            bool &eliminado) {

        if (actual == NULL) {
            return NULL;
        }

        if (codigo < actual->getCodigo()) {
            actual->setIzquierdo(
                eliminarRecursivo(actual->getIzquierdo(),
                                  codigo, eliminado)
            );
        }
        else if (codigo > actual->getCodigo()) {
            actual->setDerecho(
                eliminarRecursivo(actual->getDerecho(),
                                  codigo, eliminado)
            );
        }
        else {
            eliminado = true;

            // Caso 1: Nodo hoja
            if (actual->getIzquierdo() == NULL &&
                actual->getDerecho() == NULL) {

                delete actual;
                return NULL;
            }

            // Caso 2: Nodo con un hijo derecho
            else if (actual->getIzquierdo() == NULL) {
                Nodo *aux = actual->getDerecho();
                delete actual;
                return aux;
            }

            // Caso 2: Nodo con un hijo izquierdo
            else if (actual->getDerecho() == NULL) {
                Nodo *aux = actual->getIzquierdo();
                delete actual;
                return aux;
            }

            // Caso 3: Nodo con dos hijos
            else {
                Nodo *aux = buscarMenor(actual->getDerecho());

                actual->setCodigo(aux->getCodigo());
                actual->setNombre(aux->getNombre());

                bool eliminadoAux = false;

                actual->setDerecho(
                    eliminarRecursivo(actual->getDerecho(),
                                      aux->getCodigo(), eliminadoAux)
                );
            }
        }

        return actual;
    }

    // Guardar recorrido Preorden en arreglo
    void guardarPreordenRecursivo(Nodo *actual,
                                  Curso arreglo[],
                                  int &cantidad) {

        if (actual != NULL) {

            if (cantidad < 100) {
                arreglo[cantidad].codigo = actual->getCodigo();
                arreglo[cantidad].nombre = actual->getNombre();
                cantidad++;
            }

            guardarPreordenRecursivo(
                actual->getIzquierdo(), arreglo, cantidad
            );

            guardarPreordenRecursivo(
                actual->getDerecho(), arreglo, cantidad
            );
        }
    }

    // Liberar memoria del arbol
    void liberarArbol(Nodo *actual) {
        if (actual != NULL) {
            liberarArbol(actual->getIzquierdo());
            liberarArbol(actual->getDerecho());
            delete actual;
        }
    }

public:

    ArbolBinario() {
        raiz = NULL;
    }

    ~ArbolBinario() {
        liberarArbol(raiz);
    }

    // Insertar curso
    bool insertarCurso(int codigo, string nombre) {
        bool insertado = false;

        raiz = insertarRecursivo(
            raiz, codigo, nombre, insertado
        );

        return insertado;
    }

    // Mostrar Inorden
    void mostrarInorden() {
        if (raiz == NULL) {
            cout << "El arbol esta vacio." << endl;
        }
        else {
            inordenRecursivo(raiz);
        }
    }

    // Mostrar Preorden
    void mostrarPreorden() {
        if (raiz == NULL) {
            cout << "El arbol esta vacio." << endl;
        }
        else {
            preordenRecursivo(raiz);
        }
    }

    // Mostrar Postorden
    void mostrarPostorden() {
        if (raiz == NULL) {
            cout << "El arbol esta vacio." << endl;
        }
        else {
            postordenRecursivo(raiz);
        }
    }

    // Buscar curso por codigo
    void buscarCurso(int codigo) {
        bool primero = true;

        cout << "Recorrido realizado: ";

        Nodo *encontrado = buscarPreordenRecursivo(
            raiz, codigo, primero
        );

        if (primero) {
            cout << "Arbol vacio";
        }

        cout << endl;

        if (encontrado != NULL) {
            cout << "Curso encontrado: "
                 << encontrado->getNombre() << endl;
        }
        else {
            cout << "El curso no fue encontrado." << endl;
        }
    }

    // Eliminar curso
    bool eliminarCurso(int codigo) {
        bool eliminado = false;

        raiz = eliminarRecursivo(raiz, codigo, eliminado);

        return eliminado;
    }

    // Guardar Preorden en arreglo
    void guardarPreorden(Curso arreglo[], int &cantidad) {
        cantidad = 0;

        guardarPreordenRecursivo(raiz, arreglo, cantidad);
    }
};

// Programa principal
int main() {

    ArbolBinario arbol;

    Curso arreglo[100];
    int cantidadArreglo = 0;

    int opcion;
    int codigo;
    string nombre;

    // Insertar cursos iniciales
    arbol.insertarCurso(500, "Bienvenido al Sistema de Capacitacion");
    arbol.insertarCurso(300, "Area de Programacion");
    arbol.insertarCurso(700, "Area de Redes");
    arbol.insertarCurso(200, "Curso de Python");
    arbol.insertarCurso(400, "Curso de Java");
    arbol.insertarCurso(600, "Curso de Cisco CCNA");
    arbol.insertarCurso(800, "Curso de Ciberseguridad");

    do {
        cout << endl;
        cout << "==============================" << endl;
        cout << "       MENU PRINCIPAL         " << endl;
        cout << "==============================" << endl;
        cout << "1. Insertar nodo" << endl;
        cout << "2. Eliminar nodo" << endl;
        cout << "3. Mostrar recorrido Inorden" << endl;
        cout << "4. Mostrar recorrido Preorden" << endl;
        cout << "5. Mostrar recorrido Postorden" << endl;
        cout << "6. Buscar curso por codigo" << endl;
        cout << "7. Guardar cursos del Preorden en un arreglo" << endl;
        cout << "8. Mostrar contenido del arreglo" << endl;
        cout << "9. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {

            case 1:
                cout << "Ingrese el codigo del curso: ";
                cin >> codigo;

                cin.ignore();

                cout << "Ingrese el nombre del curso: ";
                getline(cin, nombre);

                if (arbol.insertarCurso(codigo, nombre)) {
                    cout << "Curso insertado correctamente." << endl;
                }
                else {
                    cout << "El codigo ya existe." << endl;
                }
                break;

            case 2:
                cout << "Ingrese el codigo que desea eliminar: ";
                cin >> codigo;

                if (arbol.eliminarCurso(codigo)) {
                    cout << "Nodo eliminado correctamente." << endl;

                    cout << endl;
                    cout << "Arbol despues de eliminar:" << endl;
                    arbol.mostrarInorden();
                }
                else {
                    cout << "No se encontro el codigo." << endl;
                }
                break;

            case 3:
                cout << endl << "RECORRIDO INORDEN" << endl;
                arbol.mostrarInorden();
                break;

            case 4:
                cout << endl << "RECORRIDO PREORDEN" << endl;
                arbol.mostrarPreorden();
                break;

            case 5:
                cout << endl << "RECORRIDO POSTORDEN" << endl;
                arbol.mostrarPostorden();
                break;

            case 6:
                cout << "Ingrese el codigo que desea buscar: ";
                cin >> codigo;

                arbol.buscarCurso(codigo);
                break;

            case 7:
                arbol.guardarPreorden(arreglo, cantidadArreglo);

                cout << "Recorrido Preorden guardado correctamente." << endl;
                cout << "Cantidad de cursos guardados: "
                     << cantidadArreglo << endl;
                break;

            case 8:
                if (cantidadArreglo == 0) {
                    cout << "Primero debe guardar el recorrido." << endl;
                }
                else {
                    cout << endl << "CONTENIDO DEL ARREGLO" << endl;

                    for (int i = 0; i < cantidadArreglo; i++) {
                        cout << arreglo[i].codigo << " - "
                             << arreglo[i].nombre << endl;
                    }
                }
                break;

            case 9:
                cout << "Saliendo del programa..." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
        }

    } while (opcion != 9);

    return 0;
}
