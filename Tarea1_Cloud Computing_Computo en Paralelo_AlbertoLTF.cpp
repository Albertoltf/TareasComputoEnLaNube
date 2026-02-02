// Cloud Computing Tarea1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <random>
#include <iostream>
#include <unordered_set>

#ifdef _OPENMP
    #include <omp.h>
#else
    #define omp_get_thread_num() 0
#endif

    using namespace std;




int main()
{
    const int arrayN = 1000;
    int A[arrayN], B[arrayN],C[arrayN];
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(1, 100000);
    std::unordered_set<int> usados;

    for (int i = 0; i < arrayN; i++) {
        int x;
        do {
            x = dist(gen);
        } while (usados.count(x));

        A[i] = x;
        usados.insert(x);
    }

    for (int i = 0; i < arrayN; i++) {
        int x;
        do {
            x = dist(gen);
        } while (usados.count(x));

        B[i] = x;
        usados.insert(x);
    }

    std::cout << "Primeros 10 de A:\n";
    for (int i = 0; i < 10; i++) {
        std::cout << A[i] << " ";
    }

    std::cout << "\n\nPrimeros 10 de B:\n";
    for (int i = 0; i < 10; i++) {
        std::cout << B[i] << " ";
    }
    std::cout << std::endl;

    int sizeA = sizeof(A) / sizeof(A[0]);
    int sizeB = sizeof(B) / sizeof(B[0]);

    std::cout << "\nA tiene " << sizeA << " indices\n";
    std::cout << "B tiene " << sizeB << " indices\n";


    std::cout << "\nVerificando la ejecucion!\n";
    

    std::cout <<"Regiones paralelas!";
    int hilos,tid;

    #pragma omp parallel private(tid)
    {
            tid= omp_get_thread_num();
            std::cout <<"Trabajando en el thread: " <<tid<<std::endl;
            if (tid == 0)
            {
                hilos=omp_get_num_threads();
                std::cout <<"Numero de thread es: " <<hilos << std:: endl;
            }

    }


    cout << "Estableciendo la cantidad de hilos";
    int nHilos;
    cout << "Cuantos hilos quieres trabajar: ";
    cin >> nHilos;
    #ifdef _OPENMP
    omp_set_num_threads(nHilos);
    #endif

    #pragma omp parallel private(tid)
    {


               tid=omp_get_thread_num();
                cout<<"El thread "<< tid << "esta en marcha " << endl;
                cout<<"El thread "<< tid << "esta termino " << endl;
    }

    #pragma omp parallel 
    {
        #pragma omp single
        {
            cout << "\n\nThreads usados para la suma: "
                << omp_get_num_threads() << endl;
        }

        #pragma omp for
        for (int i = 0; i < arrayN; i++) {
        C[i] = A[i] + B[i];
        }
    }

    std::cout << "Primeros 10 de C (A + B):\n";
    for (int i = 0; i < 10; i++) {
        std::cout << C[i] << "\n";
    }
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
