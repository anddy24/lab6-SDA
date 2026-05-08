#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

long long comp_count = 0;
long long swap_count = 0;

// --- FUNCTII GENERATOARE DE TABLOURI ---
void genereaza_aleator(int* arr, int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
}

void genereaza_crescator(int* arr, int n) {
    for (int i = 0; i < n; i++) arr[i] = i + 1;
}

void genereaza_descrescator(int* arr, int n) {
    for (int i = 0; i < n; i++) arr[i] = n - i;
}

void afisare_tablou(int* arr, int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
}

// SORTARE PRIN SELECTIE (DESCRESCATOR)
void selection_sort_desc(int* arr, int n) {
    comp_count = 0;
    swap_count = 0;
    
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            comp_count++; // Contorizam comparatia
            if (arr[j] > arr[max_idx]) {
                max_idx = j;
            }
        }
        if (max_idx != i) {
            swap_count++; // Contorizam interschimbarea
            int temp = arr[i];
            arr[i] = arr[max_idx];
            arr[max_idx] = temp;
        }
    }
}

//FUNCTIE COMPARATOARE PENTRU QSORT()
int compare_desc(const void* a, const void* b) {
    comp_count++; // Contorizam compararile din qsort
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;
    if (arg1 < arg2) return 1;  // Inversam logica pentru descrescator
    if (arg1 > arg2) return -1;
    return 0;
}

//ANALIZA EMPIRICA
void ruleaza_analiza(int* arr, int n, int algoritm) {
    clock_t start, end;
    double timp_executie;

    if (algoritm == 1) { // Selectie liniara
        start = clock();
        selection_sort_desc(arr, n);
        end = clock();
        timp_executie = double(end - start) / CLOCKS_PER_SEC;
        
        cout << setw(15) << n << " | " << setw(10) << timp_executie << " s | "
             << setw(15) << comp_count << " | " << setw(15) << swap_count << "\n";
    } 
    else if (algoritm == 2) { // qsort standard
        comp_count = 0;
        start = clock();
        qsort(arr, n, sizeof(int), compare_desc);
        end = clock();
        timp_executie = double(end - start) / CLOCKS_PER_SEC;
        
        cout << setw(15) << n << " | " << setw(10) << timp_executie << " s | "
             << setw(15) << comp_count << " | " << setw(15) << "Intern (N/A)\n";
    }
}

// Functie utilitara pentru a selecta volumul de date
int alege_n() {
    int opt;
    cout << "\nAlegeti volumul de date (n):\n";
    cout << "1. 10.000\n2. 100.000\n3. 1.000.000 (100 de ani loading time)\nN: ";
    cin >> opt;
    if (opt == 1) return 10000;
    if (opt == 2) return 100000;
    if (opt == 3) return 1000000;
    return 10000;
}

void afiseaza_meniu() {
    cout << "\n=== Analiza Empirica: Selectie Liniara (Descrescator) ===\n";
    cout << "1. Tabloul demonstrativ (5 <= n <= 20)\n";
    cout << "2. Analiza pe tablou cu valori aleatorii\n";
    cout << "3. Analiza pe tablou sortat crescator (Caz Defavorabil)\n";
    cout << "4. Analiza pe tablou sortat descrescator (Caz Favorabil)\n";
    cout << "5. Analiza functiei standard qsort()\n";
    cout << "0. Iesire\n";
    cout << "Optiunea dvs: ";
}

int main() {
    srand(time(NULL)); // random number generator initiation 
    int optiune;

    do {
        afiseaza_meniu();
        cin >> optiune;

        if (optiune == 1) {
            int n;
            cout << "Introduceti n (intre 5 si 20): "; cin >> n;
            if (n < 5 || n > 20) { cout << "Dimensiune invalida!\n"; continue; }
            
            int* arr = new int[n];
            genereaza_aleator(arr, n);
            cout << "Tablou initial: "; afisare_tablou(arr, n);
            
            selection_sort_desc(arr, n);
            cout << "Tablou sortat:  "; afisare_tablou(arr, n);
            cout << "Comparatii: " << comp_count << ", Schimbari: " << swap_count << "\n";
            delete[] arr;
        }
        else if (optiune >= 2 && optiune <= 5) {
            int n = alege_n();
            int* arr = new int[n];

            cout << "\n----------------------------------------------------------------------\n";
            cout << setw(15) << "N (Elemente)" << " | " << setw(10) << "Timp (sec)" << " | "
                 << setw(15) << "Comparatii" << " | " << setw(15) << "Schimbari\n";
            cout << "----------------------------------------------------------------------\n";

            if (optiune == 2) {
                genereaza_aleator(arr, n);
                ruleaza_analiza(arr, n, 1);
            } 
            else if (optiune == 3) {
                genereaza_crescator(arr, n);
                ruleaza_analiza(arr, n, 1);
            } 
            else if (optiune == 4) {
                genereaza_descrescator(arr, n); // Deja sortat corect
                ruleaza_analiza(arr, n, 1);
            } 
            else if (optiune == 5) {
                // Rulam qsort pe un tablou aleator ca referinta
                genereaza_aleator(arr, n);
                ruleaza_analiza(arr, n, 2);
            }
            cout << "----------------------------------------------------------------------\n";
            delete[] arr;
        }
    } while (optiune != 0);

    return 0;
}