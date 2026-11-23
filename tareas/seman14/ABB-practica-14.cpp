// Practica N 14 - Arbol Binario de Busqueda
// Estructura de Datos - Universidad Continental
// Compatible con Dev C++

#include <iostream>
using namespace std;

struct Nodo
{
    int dato;
    Nodo *izquierda;
    Nodo *derecha;
};

// Crea un nodo nuevo
Nodo *crearNodo(int valor)
{
    Nodo *nuevo = new Nodo;
    nuevo->dato = valor;
    nuevo->izquierda = NULL;
    nuevo->derecha = NULL;
    return nuevo;
}

// 2. Insertar de forma recursiva
Nodo *insertar(Nodo *raiz, int valor)
{
    if (raiz == NULL)
        return crearNodo(valor);
    if (valor < raiz->dato)
        raiz->izquierda = insertar(raiz->izquierda, valor);
    else if (valor > raiz->dato)
        raiz->derecha = insertar(raiz->derecha, valor);
    return raiz;
}

// Verifica si un valor ya existe (para no aceptar repetidos)
bool existe(Nodo *raiz, int valor)
{
    if (raiz == NULL)
        return false;
    if (valor == raiz->dato)
        return true;
    if (valor < raiz->dato)
        return existe(raiz->izquierda, valor);
    return existe(raiz->derecha, valor);
}

// 3. Recorridos
void inorden(Nodo *raiz)
{
    if (raiz == NULL)
        return;
    inorden(raiz->izquierda);
    cout << raiz->dato << " ";
    inorden(raiz->derecha);
}

void preorden(Nodo *raiz)
{
    if (raiz == NULL)
        return;
    cout << raiz->dato << " ";
    preorden(raiz->izquierda);
    preorden(raiz->derecha);
}

void postorden(Nodo *raiz)
{
    if (raiz == NULL)
        return;
    postorden(raiz->izquierda);
    postorden(raiz->derecha);
    cout << raiz->dato << " ";
}

// 4. Buscar mostrando la ruta tomada
bool buscar(Nodo *raiz, int valor)
{
    if (raiz == NULL)
    {
        cout << "NULL";
        return false;
    }
    cout << raiz->dato;
    if (valor == raiz->dato)
        return true;
    cout << " -> ";
    if (valor < raiz->dato)
        return buscar(raiz->izquierda, valor);
    return buscar(raiz->derecha, valor);
}

// 5. Minimo y maximo
int obtenerMinimo(Nodo *raiz)
{
    if (raiz->izquierda == NULL)
        return raiz->dato;
    return obtenerMinimo(raiz->izquierda);
}

int obtenerMaximo(Nodo *raiz)
{
    if (raiz->derecha == NULL)
        return raiz->dato;
    return obtenerMaximo(raiz->derecha);
}

// 6. Altura (cantidad de niveles)
int altura(Nodo *raiz)
{
    if (raiz == NULL)
        return 0;
    int hi = altura(raiz->izquierda);
    int hd = altura(raiz->derecha);
    if (hi > hd)
        return hi + 1;
    return hd + 1;
}

// 7. Contar nodos
int contarNodos(Nodo *raiz)
{
    if (raiz == NULL)
        return 0;
    return 1 + contarNodos(raiz->izquierda) + contarNodos(raiz->derecha);
}

// 8. Contar hojas
int contarHojas(Nodo *raiz)
{
    if (raiz == NULL)
        return 0;
    if (raiz->izquierda == NULL && raiz->derecha == NULL)
        return 1;
    return contarHojas(raiz->izquierda) + contarHojas(raiz->derecha);
}

int main()
{
    Nodo *raiz = NULL;
    int valor;

    cout << "Ingrese 7 numeros enteros distintos\n";
    int i = 1;
    while (i <= 7)
    {
        cout << "Numero " << i << ": ";
        cin >> valor;
        if (existe(raiz, valor))
        {
            cout << "Ese numero ya fue ingresado, escriba otro\n";
        }
        else
        {
            raiz = insertar(raiz, valor);
            i++;
        }
    }

    cout << "\n--- RECORRIDOS ---\n";
    cout << "Inorden:   ";
    inorden(raiz);
    cout << "\nPreorden:  ";
    preorden(raiz);
    cout << "\nPostorden: ";
    postorden(raiz);
    cout << endl;

    cout << "\n--- BUSQUEDA ---\n";
    cout << "Ingrese el elemento a buscar: ";
    cin >> valor;
    cout << "Ruta: ";
    bool encontrado = buscar(raiz, valor);
    cout << endl;
    if (encontrado)
        cout << "El elemento " << valor << " existe en el arbol\n";
    else
        cout << "El elemento " << valor << " no existe en el arbol\n";

    cout << "\n--- MENOR Y MAYOR ---\n";
    cout << "Menor: " << obtenerMinimo(raiz) << endl;
    cout << "Mayor: " << obtenerMaximo(raiz) << endl;

    cout << "\n--- DATOS DEL ARBOL ---\n";
    cout << "Altura (niveles): " << altura(raiz) << endl;
    cout << "Cantidad de nodos: " << contarNodos(raiz) << endl;
    cout << "Cantidad de hojas: " << contarHojas(raiz) << endl;

    return 0;
}
