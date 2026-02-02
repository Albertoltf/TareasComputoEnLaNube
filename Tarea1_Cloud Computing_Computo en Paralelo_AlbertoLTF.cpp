// Trea prueba 3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <random>
#include <iostream>
#include <unordered_set>

#ifdef _OPENMP
#include <omp.h>
#else
    // Provide minimal stubs so code compiles without OpenMP.
#define omp_get_thread_num() 0
#define omp_get_num_threads() 1
#define omp_set_num_threads(n) ((void)0)
#endif

using namespace std;

void imprimeArreglo(const int* d, int count);

int main()
{
    const int arrayN = 1000;
    int A[arrayN], B[arrayN], C[arrayN];

    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(1, 100000);
    std::unordered_set<int> usados;

    const int chunk = 100;
    const int mostrar = 10;


    for (int i = 0; i < arrayN; ++i) {
        int x;
        do {
            x = dist(gen);
        } while (usados.count(x));
        A[i] = x;
        usados.insert(x);
    }


    for (int i = 0; i < arrayN; ++i) {
        int x;
        do {
            x = dist(gen);
        } while (usados.count(x));
        B[i] = x;
        usados.insert(x);
    }

    cout << "Primeros " << mostrar << " de A:\n";
    for (int i = 0; i < mostrar; ++i) cout << A[i] << " ";
    cout << "\n\nPrimeros " << mostrar << " de B:\n";
    for (int i = 0; i < mostrar; ++i) cout << B[i] << " ";
    cout << endl;

    int sizeA = sizeof(A) / sizeof(A[0]);
    int sizeB = sizeof(B) / sizeof(B[0]);

    cout << "\nA tiene " << sizeA << " indices\n";
    cout << "B tiene " << sizeB << " indices\n";


    cout << "\nEstableciendo la cantidad de hilos\n";
    int nHilos;
    cout << "Cuantos hilos quieres trabajar: ";
    if (!(cin >> nHilos) || nHilos <= 0) {
        cout << "Entrada invalida, usando 1 hilo por defecto.\n";
        nHilos = 1;
    }
#ifdef _OPENMP
    omp_set_num_threads(nHilos);
#endif



    int pedazos = chunk;

#pragma omp parallel for shared(A, B, C) schedule(static, pedazos)
    for (int i = 0; i < arrayN; ++i) {
        C[i] = A[i] + B[i];
    }

    cout << "\nPrimeros " << mostrar << " valores del arreglo A:\n";
    imprimeArreglo(A, mostrar);
    cout << "Primeros " << mostrar << " valores del arreglo B:\n";
    imprimeArreglo(B, mostrar);
    cout << "Primeros " << mostrar << " valores del arreglo C:\n";
    imprimeArreglo(C, mostrar);

    return 0;
}

void imprimeArreglo(const int* d, int count)
{
    for (int x = 0; x < count; ++x) {
        cout << d[x] << "-";
    }
    cout << endl;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
