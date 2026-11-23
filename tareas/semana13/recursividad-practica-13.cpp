// Practica N 13 - Recursividad
// Estructura de Datos - Universidad Continental
// Compatible con Dev C++

#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

// 1. Suma de los digitos pares de un numero entero positivo
int sumaDigitosPares(int n)
{
    if (n == 0)
        return 0;
    int d = n % 10;
    if (d % 2 == 0)
        return d + sumaDigitosPares(n / 10);
    return sumaDigitosPares(n / 10);
}

// 2. Mostrar los numeros del 1 al N
void mostrarHastaN(int i, int n)
{
    if (i > n)
        return;
    cout << i << " ";
    mostrarHastaN(i + 1, n);
}

// 3. Numero primo con divisor creciente
bool esPrimoRec(int n, int divisor)
{
    if (n < 2)
        return false;
    if (divisor * divisor > n)
        return true;
    if (n % divisor == 0)
        return false;
    return esPrimoRec(n, divisor + 1);
}

// 4. Imprimir los impares entre 1 y N
void imprimirImpares(int i, int n)
{
    if (i > n)
        return;
    cout << i << " ";
    imprimirImpares(i + 2, n);
}

// 5. Contar digitos
int contarDigitos(int n)
{
    if (n < 10)
        return 1;
    return 1 + contarDigitos(n / 10);
}

// 6. Invertir un numero entero
// Se pasa la cantidad de digitos para poder armar el numero invertido
int invertir(int n, int potencia)
{
    if (n == 0)
        return 0;
    return (n % 10) * potencia + invertir(n / 10, potencia / 10);
}

// 7. Suma de digitos
int sumaDigitos(int n)
{
    if (n == 0)
        return 0;
    return (n % 10) + sumaDigitos(n / 10);
}

// 8. Palindromo recursivo
bool esPalindromo(char cad[], int ini, int fin)
{
    if (ini >= fin)
        return true;
    if (tolower(cad[ini]) != tolower(cad[fin]))
        return false;
    return esPalindromo(cad, ini + 1, fin - 1);
}

// 9. Contar vocales en un char[]
bool esVocal(char c)
{
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

int contarVocales(char cad[], int i)
{
    if (cad[i] == '\0')
        return 0;
    if (esVocal(cad[i]))
        return 1 + contarVocales(cad, i + 1);
    return contarVocales(cad, i + 1);
}

// 10. Mostrar arreglo desde el inicio y desde el final
void mostrarInicioFin(int a[], int i, int n)
{
    if (i == n)
        return;
    cout << a[i] << " ";
    mostrarInicioFin(a, i + 1, n);
}

void mostrarFinInicio(int a[], int i)
{
    if (i < 0)
        return;
    cout << a[i] << " ";
    mostrarFinInicio(a, i - 1);
}

int main()
{
    int op;
    do
    {
        cout << "\n===== PRACTICA 13 - RECURSIVIDAD =====\n";
        cout << "1. Suma de digitos pares\n";
        cout << "2. Mostrar del 1 al N\n";
        cout << "3. Numero primo\n";
        cout << "4. Impares entre 1 y N\n";
        cout << "5. Contar digitos\n";
        cout << "6. Invertir numero\n";
        cout << "7. Suma de digitos\n";
        cout << "8. Palindromo\n";
        cout << "9. Contar vocales\n";
        cout << "10. Mostrar arreglo (inicio y final)\n";
        cout << "0. Salir\n";
        cout << "Elija una opcion: ";
        cin >> op;

        int n;
        switch (op)
        {
        case 1:
            cout << "Ingrese un numero positivo: ";
            cin >> n;
            cout << "Suma de digitos pares: " << sumaDigitosPares(n) << endl;
            break;

        case 2:
            cout << "Ingrese N: ";
            cin >> n;
            mostrarHastaN(1, n);
            cout << endl;
            break;

        case 3:
            cout << "Ingrese un numero: ";
            cin >> n;
            if (esPrimoRec(n, 2))
                cout << n << " es primo\n";
            else
                cout << n << " no es primo\n";
            break;

        case 4:
            cout << "Ingrese N: ";
            cin >> n;
            imprimirImpares(1, n);
            cout << endl;
            break;

        case 5:
            cout << "Ingrese un numero entero: ";
            cin >> n;
            if (n < 0)
                n = -n;
            cout << "Cantidad de digitos: " << contarDigitos(n) << endl;
            break;

        case 6:
        {
            cout << "Ingrese un numero entero positivo: ";
            cin >> n;
            int potencia = 1;
            int temp = n;
            while (temp >= 10)
            {
                potencia *= 10;
                temp /= 10;
            }
            cout << "Numero invertido: " << invertir(n, potencia) << endl;
            break;
        }

        case 7:
            cout << "Ingrese un numero entero positivo: ";
            cin >> n;
            cout << "Suma de digitos: " << sumaDigitos(n) << endl;
            break;

        case 8:
        {
            char cad[100];
            cout << "Ingrese una palabra: ";
            cin >> cad;
            if (esPalindromo(cad, 0, strlen(cad) - 1))
                cout << cad << " es palindromo\n";
            else
                cout << cad << " no es palindromo\n";
            break;
        }

        case 9:
        {
            char cad[200];
            cout << "Ingrese un texto: ";
            cin.ignore();
            cin.getline(cad, 200);
            cout << "Cantidad de vocales: " << contarVocales(cad, 0) << endl;
            break;
        }

        case 10:
        {
            int a[100];
            cout << "Cuantos elementos tendra el arreglo: ";
            cin >> n;
            for (int i = 0; i < n; i++)
            {
                cout << "Elemento " << i + 1 << ": ";
                cin >> a[i];
            }
            cout << "Desde el primero al ultimo: ";
            mostrarInicioFin(a, 0, n);
            cout << "\nDesde el ultimo al primero: ";
            mostrarFinInicio(a, n - 1);
            cout << endl;
            break;
        }

        case 0:
            cout << "Fin del programa\n";
            break;

        default:
            cout << "Opcion no valida\n";
        }
    } while (op != 0);

    return 0;
}
