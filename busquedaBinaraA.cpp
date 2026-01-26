#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

struct Casos
{
  long long *ciudades;
  long long *torres;
  int n, m;
};

Casos *crearCasos(int n, int m)
{
  Casos *tc = new Casos();
  tc->n = n;
  tc->m = m;
  tc->ciudades = new long long[n];
  tc->torres = new long long[m];
  return tc;
}

void leerCiudades(long long *ciudades, int n)
{
  // cout << "Ingrese  " << n << "coordenadas de ciudades: ";
  for (long long *ptr = ciudades; ptr < ciudades + n; ptr++)
  {
    cin >> *ptr;
  }
}
void leerTorres(long long *torres, int m)
{
  // cout << "Ingrese  " << m << "coordenadas de torres: ";
  for (long long *ptr = torres; ptr < torres + m; ptr++)
  {
    cin >> *ptr;
  }
}
void ordenarArray(long long *arr, int size)
{
  sort(arr, arr + size);
}

long long torreCercana(long long *torres, int m, long long ciudad)
{
  // busquesa binaria-ciudad
  long long *pos = lower_bound(torres, torres + m, ciudad);
  long long distancia = LLONG_MAX;

  // verificar torre a la derecha
  if (pos != torres + m)
  {
    long long distDerecha = *pos > ciudad ? *pos - ciudad : ciudad - *pos;
    distancia = distDerecha < distancia ? distDerecha : distancia;
  }
  // verificar torre a la ozquierda
  if (pos != torres)
  {
    pos--;
    long long distIzquierda = ciudad > *pos ? ciudad - *pos : *pos - ciudad;
    distancia = distIzquierda < distancia ? distIzquierda : distancia;
  }
  return distancia;
}
long long calcularRadio(Casos *tc)
{
  long long maxMinDistancia = 0;

  for (long long *ptr = tc->ciudades; ptr < tc->ciudades + tc->n; ptr++)
  {
    long long distancia = torreCercana(tc->torres, tc->m, *ptr);
    maxMinDistancia = distancia > maxMinDistancia ? distancia : maxMinDistancia;
  }
  return maxMinDistancia;
}
void liberarCasos(Casos *tc)
{
  if (tc != NULL)
  {
    if (tc->ciudades != NULL)
    {
      delete[] tc->ciudades;
    }
    if (tc->torres != NULL)
    {
      delete[] tc->torres;
    }
    delete tc;
  }
}
void procesarCasos(int numCasos)
{

  cout << "\n====CASO" << numCasos << "====" << endl;
  int n, m;
  // cout << "Ingrese ciudades y torres: \n";
  cin >> n >> m;

  Casos *tc = crearCasos(n, m);
  leerCiudades(tc->ciudades, n);
  leerTorres(tc->torres, m);
  ordenarArray(tc->ciudades, n);
  ordenarArray(tc->torres, m);

  cout << "\n Ciudades: ";
  for (long long *ptr = tc->ciudades; ptr < tc->ciudades + n; ptr++)
  {
    cout << *ptr << " ";
  }
  cout << "\n Torres: ";
  for (long long *ptr = tc->torres; ptr < tc->torres + m; ptr++)
  {
    cout << *ptr << " ";
  }
  cout << endl;

  long long resultado = calcularRadio(tc);
  cout << "\n >>>Radio minimo requerido: " << resultado << "<<<" << endl;
  liberarCasos(tc);
}
int main()
{
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  // cout << "Cuantos casos de prueba desea ingresar: ";
  cin >> t;
  Casos **casos = new Casos *[t];
  long long *resultados = new long long[t];
  for (int i = 0; i < t; i++)
  {
    procesarCasos(i + 1);
  }
  delete[] casos;
  delete[] resultados;

  cout << "\n Programa finalizado...." << endl;
  return 0;
}