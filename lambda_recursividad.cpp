#include <iostream>
#include <functional>
#include <vector>
#include <cstdlib>

// Función recursiva LINEAL: Suma todos los elementos de la matriz
int sumaLineal(int** matriz, int filas, int columnas, int i = 0, int j = 0) {
    if (i >= filas) return 0; // Caso base: fin de matriz
    if (j >= columnas) return sumaLineal(matriz, filas, columnas, i + 1, 0); // Fin de fila
    return matriz[i][j] + sumaLineal(matriz, filas, columnas, i, j + 1); // Caso recursivo
}

// Función recursiva DE COLA: Suma con acumulador
int sumaCola(int** matriz, int filas, int columnas, int i = 0, int j = 0, int acc = 0) {
    if (i >= filas) return acc; // Caso base: fin de matriz
    if (j >= columnas) return sumaCola(matriz, filas, columnas, i + 1, 0, acc); // Fin de fila
    return sumaCola(matriz, filas, columnas, i, j + 1, acc + matriz[i][j]); // Caso recursivo
}

// Función recursiva MÚLTIPLE: Cuenta elementos mayores a umbral
int contarMayores(int** matriz, int filas, int columnas, int umbral, int i = 0, int j = 0) {
    if (i >= filas) return 0; // Caso base: fin de matriz
    if (j >= columnas) return contarMayores(matriz, filas, columnas, umbral, i + 1, 0); // Fin de fila
    int count = (matriz[i][j] > umbral) ? 1 : 0;
    return count + contarMayores(matriz, filas, columnas, umbral, i, j + 1); // Dos ramas
}

// Función recursiva ANIDADA: Calcula un valor complejo por elemento
int calcularAnidado(int** matriz, int filas, int columnas, int i, int j, int nivel) {
    if (nivel == 0) return matriz[i][j]; // Caso base
    if (j >= columnas) return 0; // Fin de fila
    return matriz[i][j] * calcularAnidado(matriz, filas, columnas, i, j + 1, nivel - 1); // Anidado
}

// Funciones recursivas INDIRECTAS: Verifica si todos los elementos son pares
bool todosParesFila(int** matriz, int filas, int columnas, int i, int j);
bool todosParesAux(int** matriz, int filas, int columnas, int i, int j);

bool todosParesFila(int** matriz, int filas, int columnas, int i, int j) {
    if (i >= filas) return true;           // Agregado: fin de todas las filas
    if (j >= columnas) return todosParesAux(matriz, filas, columnas, i + 1, 0); // Mover a siguiente fila vía auxiliar
    if (matriz[i][j] % 2 != 0) return false;
    return todosParesAux(matriz, filas, columnas, i, j + 1); // Llama a auxiliar
}

bool todosParesAux(int** matriz, int filas, int columnas, int i, int j) {
    if (i >= filas) return true;           // Agregado: fin de todas las filas
    if (j >= columnas) return todosParesFila(matriz, filas, columnas, i + 1, 0); // Mover a siguiente fila vía principal
    if (matriz[i][j] % 2 != 0) return false;
    return todosParesFila(matriz, filas, columnas, i, j + 1); // Llama a principal
}

bool todosPares(int** matriz, int filas, int columnas) {
    return todosParesFila(matriz, filas, columnas, 0, 0);
}

// Función recursiva CON MEMOIZACIÓN: Suma con almacenamiento
int sumaMemo(int** matriz, int filas, int columnas, int i, int j, std::vector<std::vector<int>>& memo) {
    if (i >= filas) return 0; // Caso base: fin de matriz
    if (j >= columnas) return sumaMemo(matriz, filas, columnas, i + 1, 0, memo); // Fin de fila
    if (memo[i][j] != -1) return memo[i][j]; // Usar valor almacenado
    memo[i][j] = matriz[i][j] + sumaMemo(matriz, filas, columnas, i, j + 1, memo); // Calcular y almacenar
    return memo[i][j];
}

// Inicializar matriz con std::function y lambda
void inicializarMatriz(int** matriz, int filas, int columnas, std::function<void(int&, int, int)> init) {
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            init(matriz[i][j], i, j);
        }
    }
}

// Funciones de soporte
void leerMatriz(int** matriz, int filas, int columnas, const std::string& nombre) {
    std::cout << "Ingrese los elementos de la matriz " << nombre << " (" << filas << "x" << columnas << "):\n";
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            std::cout << nombre << "[" << i << "][" << j << "]: ";
            std::cin >> matriz[i][j];
        }
    }
}

void imprimirMatriz(int** matriz, int filas, int columnas, const std::string& nombre) {
    std::cout << "Matriz " << nombre << ":\n";
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            std::cout << matriz[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

void liberarMatriz(int** matriz, int filas) {
    for (int i = 0; i < filas; ++i) {
        free(matriz[i]);
    }
    free(matriz);
    // nota: asignar matriz = nullptr aquí solo cambia la copia local
}

int main() {
    // Pedir dimensiones
    int filas, columnas;
    std::cout << "Dimensiones de la matriz (filas columnas): ";
    if (!(std::cin >> filas >> columnas)) {
        std::cerr << "Entrada inválida.\n";
        return 1;
    }
    if (filas <= 0 || columnas <= 0) {
        std::cerr << "Dimensiones deben ser positivas.\n";
        return 1;
    }

    // Crear matriz con malloc
    int** matriz = (int**)malloc(filas * sizeof(int*));
    if (matriz == NULL) {
        std::cerr << "Error: Fallo en malloc para matriz." << std::endl;
        return 1;
    }
    for (int i = 0; i < filas; ++i) {
        matriz[i] = (int*)malloc(columnas * sizeof(int));
        if (matriz[i] == NULL) {
            for (int j = 0; j < i; ++j) free(matriz[j]);
            free(matriz);
            return 1;
        }
    }

    // Inicializar matriz con lambda en std::function
    std::function<void(int&, int, int)> inicializar = [](int& elem, int i, int j) {
        elem = (i + 1) * (j + 1); // Valores positivos para pruebas
    };
    inicializarMatriz(matriz, filas, columnas, inicializar);

    // Leer matriz manualmente
    leerMatriz(matriz, filas, columnas, "M");

    // Imprimir matriz
    imprimirMatriz(matriz, filas, columnas, "M");

    // 1. Recursividad LINEAL: Suma de elementos
    std::cout << "Suma (lineal): " << sumaLineal(matriz, filas, columnas) << std::endl;

    // 2. Recursividad DE COLA: Suma con acumulador
    std::cout << "Suma (cola): " << sumaCola(matriz, filas, columnas) << std::endl;

    // 3. Recursividad MÚLTIPLE: Contar mayores a 5
    int umbral = 5;
    std::cout << "Elementos mayores a " << umbral << ": " << contarMayores(matriz, filas, columnas, umbral) << std::endl;

    // 4. Recursividad ANIDADA: Valor complejo en [0][0]
    std::cout << "Valor anidado en [0][0] (nivel 2): " << calcularAnidado(matriz, filas, columnas, 0, 0, 2) << std::endl;

    // 5. Recursividad INDIRECTA: Todos pares
    std::cout << "Todos los elementos son pares? " << (todosPares(matriz, filas, columnas) ? "Sí" : "No") << std::endl;

    // 6. Recursividad CON MEMOIZACIÓN: Suma con almacenamiento
    std::vector<std::vector<int>> memo(filas, std::vector<int>(columnas, -1));
    std::cout << "Suma (memoización): " << sumaMemo(matriz, filas, columnas, 0, 0, memo) << std::endl;

    // Liberar memoria
    liberarMatriz(matriz, filas);

    return 0;
}