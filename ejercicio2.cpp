#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

// Estructura para representar un intervalo con punteros
struct Intervalo
{
  long long inicio;
  long long fin;
};

/*
 * Función para verificar si es posible colocar N vacas
 * con una distancia mínima de D unidades entre ellas.
 * Usa un enfoque greedy: coloca cada vaca lo más temprano posible.
 */
bool puedeColocar(Intervalo *intervalos, int M, int N, long long D)
{
  int vacasColocadas = 0;
  long long ultimaPosicion = LLONG_MIN / 2; // Valor inicial muy pequeño

  // Recorrer cada intervalo
  for (int i = 0; i < M; i++)
  {
    // Primera posición válida en este intervalo:
    // - No menor que el inicio del intervalo
    // - A distancia >= D de la última vaca colocada
    long long posicion = max(intervalos[i].inicio,
                             ultimaPosicion + D);

    // Colocar vacas en este intervalo manteniendo distancia D
    while (posicion <= intervalos[i].fin && vacasColocadas < N)
    {
      vacasColocadas++;
      ultimaPosicion = posicion;
      posicion += D;
    }

    // Si ya colocamos N vacas, terminamos
    if (vacasColocadas == N)
    {
      return true;
    }
  }

  return false;
}

int main()
{
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int N, M;
  cin >> N >> M;

  // Asignar memoria dinámica con puntero para los intervalos
  Intervalo *intervalos = new Intervalo[M];

  // Leer los intervalos
  for (int i = 0; i < M; i++)
  {
    cin >> intervalos[i].inicio >> intervalos[i].fin;
  }

  // BÚSQUEDA BINARIA en la distancia D
  long long izq = 1;
  long long der = 2000000000; // Distancia máxima posible
  long long respuesta = 1;

  while (izq <= der)
  {
    long long medio = izq + (der - izq) / 2;

    // Si podemos colocar N vacas con distancia D = medio
    if (puedeColocar(intervalos, M, N, medio))
    {
      respuesta = medio; // Guardamos como posible respuesta
      izq = medio + 1;   // Intentamos distancia mayor
    }
    else
    {
      der = medio - 1; // Distancia muy grande, reduce
    }
  }

  cout << respuesta << endl;

  // Liberar memoria dinámica
  delete[] intervalos;

  return 0;
}