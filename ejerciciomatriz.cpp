#include <iostream>
#include <functional>

int main() {
    int n;
    std::cout << "Ingrese n (dimension de la matriz nxn): ";
    std::cin >> n;

    
    int** matriz = new int*[n];
    for (int i = 0; i < n; i++) {
        matriz[i] = new int[n];
    }

    
    std::cout << "Ingrese los " << (n * n) << " elementos de la matriz:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> matriz[i][j];
        }
    }
     //funcion lambda para matriz
      auto procesar = [&](auto&& self, int** matriz, int n, int i, int j) {
        if (i == n) return 0;
        if (j == n) return self(self, matriz, n, i + 1, 0);
        return matriz[i][j] + self(self, matriz, n, i, j + 1);
    };
 /*
         auto procesar = [&] (int** matriz, int n, int i, int j){
    if (i == n) {
        return 0;
    }
    if (j == n) {
        return procesar(matriz, n, i + 1, 0);
    }
 */

    int suma_total = procesar(procesar, matriz, n, 0, 0);

    std::cout << "Suma total de la matriz: " << suma_total << "\n";

    
    for (int i = 0; i < n; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;

    return 0;
}