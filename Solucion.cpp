#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <limits>

using namespace std;

/* Tipos */
typedef struct { char nombre[40]; int edad; double promedio; } Estudiante;
typedef struct { char prod[32]; int unidades; double precio; } Venta;
typedef struct Nodo { int x; struct Nodo *sig; } Nodo;

/* Prototipos (firmas sugeridas) */
void leer_arreglo(int *a, size_t n);
void min_max_prom(const int *a, size_t n, int *minv, int *maxv, double *prom);

void reverse_segment(int *a, size_t i, size_t j);
void rotar_derecha(int *a, size_t n, size_t k);

size_t normalizar_espacios(const char *in, char *out, size_t outcap);

int **mat_crear(size_t m, size_t n);
void mat_destruir(int **A, size_t m);
void mat_sumas(int **A, size_t m, size_t n, int *sumF, int *sumC);

int cmp_prom_desc(const void *a, const void *b);
int buscar_nombre(Estudiante *v, size_t n, const char *clave);

Nodo* push_front(Nodo *head, int x);
Nodo* push_back(Nodo *head, int x);
Nodo* pop_front(Nodo *head);
size_t lista_size(Nodo *head);
void clear_lista(Nodo *head);

int doble(int x);
int cuadrado(int x);
void aplicar(int *a, size_t n, int (*op)(int));

double total_vendido(Venta *v, size_t n);
bool parse_csv_line(const string &line, Venta &out);

/* Helpers robustos de lectura */
size_t leer_tamano(const string &prompt)
{
    size_t x;
    while (true)
    {
        cout << prompt << " " << flush;
        if (cin >> x)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; exit(0); }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Intente de nuevo.\n";
    }
}

/* Implementaciones */

/* Ejercicio 1 */
void leer_arreglo(int *a, size_t n)
{
    for (size_t i = 0; i < n; ++i)
    {
        while (true)
        {
            cout << "> " << flush;
            if (cin >> *(a + i)) break;
            if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; exit(0); }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Intente de nuevo.\n";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void min_max_prom(const int *a, size_t n, int *minv, int *maxv, double *prom)
{
    if (n == 0) { *minv = 0; *maxv = 0; *prom = 0.0; return; }
    *minv = *a;
    *maxv = *a;
    long long suma = 0;
    for (size_t i = 0; i < n; ++i)
    {
        int val = *(a + i);
        if (val < *minv) *minv = val;
        if (val > *maxv) *maxv = val;
        suma += val;
    }
    *prom = static_cast<double>(suma) / static_cast<double>(n);
}

/* Ejercicio 2 */
void reverse_segment(int *a, size_t i, size_t j)
{
    while (i < j)
    {
        int tmp = *(a + i);
        *(a + i) = *(a + j);
        *(a + j) = tmp;
        ++i; --j;
    }
}

void rotar_derecha(int *a, size_t n, size_t k)
{
    if (n == 0) return;
    k = k % n;
    if (k == 0) return;
    reverse_segment(a, 0, n - 1);
    reverse_segment(a, 0, k - 1);
    reverse_segment(a, k, n - 1);
}

/* Ejercicio 3 */
size_t normalizar_espacios(const char *in, char *out, size_t outcap)
{
    size_t j = 0;
    bool espacio_anterior = true;
    for (size_t i = 0; in[i] != '\0' && j + 1 < outcap; ++i)
    {
        char c = in[i];
        if (!isspace(static_cast<unsigned char>(c)))
        {
            out[j++] = c;
            espacio_anterior = false;
        }
        else if (!espacio_anterior)
        {
            out[j++] = ' ';
            espacio_anterior = true;
        }
    }
    if (j > 0 && out[j - 1] == ' ') --j;
    if (j < outcap) out[j] = '\0';
    return j;
}

/* Ejercicio 4 */
int **mat_crear(size_t m, size_t n)
{
    if (m == 0 || n == 0) return nullptr;
    int **A = static_cast<int**>(malloc(sizeof(int*) * m));
    if (!A) return nullptr;
    for (size_t i = 0; i < m; ++i)
    {
        A[i] = static_cast<int*>(malloc(sizeof(int) * n));
        if (!A[i])
        {
            for (size_t t = 0; t < i; ++t) free(A[t]);
            free(A);
            return nullptr;
        }
    }
    return A;
}

void mat_destruir(int **A, size_t m)
{
    if (!A) return;
    for (size_t i = 0; i < m; ++i) free(A[i]);
    free(A);
}

void mat_sumas(int **A, size_t m, size_t n, int *sumF, int *sumC)
{
    for (size_t i = 0; i < m; ++i)
    {
        sumF[i] = 0;
        for (size_t j = 0; j < n; ++j) sumF[i] += A[i][j];
    }
    for (size_t j = 0; j < n; ++j)
    {
        sumC[j] = 0;
        for (size_t i = 0; i < m; ++i) sumC[j] += A[i][j];
    }
}

/* Ejercicio 5 */
int cmp_prom_desc(const void *a, const void *b)
{
    const Estudiante *A = static_cast<const Estudiante*>(a);
    const Estudiante *B = static_cast<const Estudiante*>(b);
    if (A->promedio < B->promedio) return 1;
    if (A->promedio > B->promedio) return -1;
    return 0;
}

int buscar_nombre(Estudiante *v, size_t n, const char *clave)
{
    for (size_t i = 0; i < n; ++i)
    {
        if (strcmp(v[i].nombre, clave) == 0) return static_cast<int>(i);
    }
    return -1;
}

/* Ejercicio 6: lista simple con malloc/free */
Nodo* push_front(Nodo *head, int x)
{
    Nodo *nuevo = static_cast<Nodo*>(malloc(sizeof(Nodo)));
    if (!nuevo) return head;
    nuevo->x = x;
    nuevo->sig = head;
    return nuevo;
}

Nodo* push_back(Nodo *head, int x)
{
    Nodo *nuevo = static_cast<Nodo*>(malloc(sizeof(Nodo)));
    if (!nuevo) return head;
    nuevo->x = x;
    nuevo->sig = nullptr;
    if (!head) return nuevo;
    Nodo *it = head;
    while (it->sig) it = it->sig;
    it->sig = nuevo;
    return head;
}

Nodo* pop_front(Nodo *head)
{
    if (!head) return nullptr;
    Nodo *nhead = head->sig;
    free(head);
    return nhead;
}

size_t lista_size(Nodo *head)
{
    size_t cnt = 0;
    for (Nodo *it = head; it; it = it->sig) ++cnt;
    return cnt;
}

void clear_lista(Nodo *head)
{
    Nodo *it = head;
    while (it)
    {
        Nodo *tmp = it;
        it = it->sig;
        free(tmp);
    }
}

/* Ejercicio 7 */
int doble(int x) { return x * 2; }
int cuadrado(int x) { return x * x; }

void aplicar(int *a, size_t n, int (*op)(int))
{
    for (size_t i = 0; i < n; ++i) a[i] = op(a[i]);
}

/* Ejercicio 8 */
bool parse_csv_line(const string &line, Venta &out)
{
    stringstream ss(line);
    string prod_s, unidades_s, precio_s;
    if (!getline(ss, prod_s, ',')) return false;
    if (!getline(ss, unidades_s, ',')) return false;
    if (!getline(ss, precio_s, ',')) return false;
    auto trim = [](string &s){
        size_t a = s.find_first_not_of(" \t\r\n");
        size_t b = s.find_last_not_of(" \t\r\n");
        if (a == string::npos) { s.clear(); return; }
        s = s.substr(a, b - a + 1);
    };
    trim(prod_s); trim(unidades_s); trim(precio_s);
    strncpy(out.prod, prod_s.c_str(), sizeof(out.prod) - 1);
    out.prod[sizeof(out.prod) - 1] = '\0';
    out.unidades = atoi(unidades_s.c_str());
    out.precio = atof(precio_s.c_str());
    return true;
}

double total_vendido(Venta *v, size_t n)
{
    double total = 0.0;
    for (size_t i = 0; i < n; ++i) total += static_cast<double>(v[i].unidades) * v[i].precio;
    return total;
}

/* Main: demostraciones y pruebas interactivas robustas */
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Ejercicio 1
    cout << "Ejercicio 1: Estadisticas basicas de un arreglo\n";
    size_t n = leer_tamano("Ingrese el numero de elementos n (1..100000):");
    int *arr1 = static_cast<int*>(malloc(sizeof(int) * (n > 0 ? n : 1)));
    cout << "Ingrese " << n << " enteros:\n";
    leer_arreglo(arr1, n);
    int minv, maxv; double prom;
    min_max_prom(arr1, n, &minv, &maxv, &prom);
    cout << "min=" << minv << " max=" << maxv << " prom=" << fixed << setprecision(2) << prom << "\n";
    free(arr1);

    // Ejercicio 2
    cout << "\nEjercicio 2: Rotacion circular in-place\n";
    size_t m;
    cout << "Ingrese m (numero de elementos): " << flush;
    while (!(cin >> m) || m == 0) { if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; return 0; } cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "m invalido. Reingrese: " << flush; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int *arr2 = static_cast<int*>(malloc(sizeof(int) * m));
    cout << "Ingrese " << m << " enteros:\n";
    for (size_t i = 0; i < m; ++i)
    {
        while (true)
        {
            cout << "> " << flush;
            if (cin >> arr2[i]) break;
            if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; return 0; }
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Entrada invalida. Intente de nuevo.\n";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    size_t k;
    cout << "Ingrese k (desplazamiento a la derecha): " << flush;
    while (!(cin >> k)) { if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; return 0; } cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "k invalido. Reingrese: " << flush; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    rotar_derecha(arr2, m, k);
    cout << "Resultado: ";
    for (size_t i = 0; i < m; ++i) cout << arr2[i] << (i + 1 < m ? ' ' : '\n');
    free(arr2);

    // Ejercicio 3
    cout << "\nEjercicio 3: Normalizar cadenas (<=1000 chars)\n";
    char entrada[1001];
    cout << "Ingrese una linea de texto:\n" << flush;
    if (!cin.getline(entrada, 1000))
    {
        if (cin.eof()) { cerr << "EOF detectado. Saliendo.\n"; return 0; }
        cin.clear();
        cin.getline(entrada, 1000);
    }
    if (entrada[0] == '\0') { cin.getline(entrada, 1000); }
    char salida[1001];
    size_t len = normalizar_espacios(entrada, salida, 1000);
    cout << "Salida: \"" << salida << "\" longitud=" << len << "\n";

    // Ejercicio 4
    cout << "\nEjercicio 4: Matriz - suma por filas y columnas\n";
    size_t filas = leer_tamano("Ingrese numero de filas:");
    size_t columnas = leer_tamano("Ingrese numero de columnas:");
    int **mat = mat_crear(filas, columnas);
    if (!mat) { cerr << "Error al reservar matriz\n"; return 1; }
    cout << "Ingrese elementos por fila:\n";
    for (size_t i = 0; i < filas; ++i)
    {
        for (size_t j = 0; j < columnas; ++j)
        {
            while (true)
            {
                cout << "mat[" << i << "][" << j << "] = " << flush;
                if (cin >> mat[i][j]) break;
                if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; return 0; }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. Reintente.\n";
            }
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int *sumF = static_cast<int*>(malloc(sizeof(int) * filas));
    int *sumC = static_cast<int*>(malloc(sizeof(int) * columnas));
    mat_sumas(mat, filas, columnas, sumF, sumC);
    cout << "sumF: ";
    for (size_t i = 0; i < filas; ++i) cout << sumF[i] << (i + 1 < filas ? ' ' : '\n');
    cout << "sumC: ";
    for (size_t j = 0; j < columnas; ++j) cout << sumC[j] << (j + 1 < columnas ? ' ' : '\n');
    free(sumF); free(sumC); mat_destruir(mat, filas);

    // Ejercicio 5
    cout << "\nEjercicio 5: Registro de estudiantes\n";
    size_t numE = leer_tamano("Ingrese numero de estudiantes:");
    Estudiante *estu = static_cast<Estudiante*>(malloc(sizeof(Estudiante) * (numE > 0 ? numE : 1)));
    for (size_t i = 0; i < numE; ++i)
    {
        cout << "Ingresa (nombre_sin_espacios edad promedio): " << flush;
        cin >> estu[i].nombre >> estu[i].edad >> estu[i].promedio;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    qsort(estu, numE, sizeof(Estudiante), cmp_prom_desc);
    cout << "Top 3:\n";
    for (size_t i = 0; i < numE && i < 3; ++i) cout << estu[i].nombre << " " << estu[i].edad << " " << estu[i].promedio << "\n";
    cout << "Buscar nombre exacto: " << flush;
    char clave[40];
    cin >> clave;
    int pos = buscar_nombre(estu, numE, clave);
    cout << "Resultado busqueda: " << pos << "\n";
    free(estu);

    // Ejercicio 6
    cout << "\nEjercicio 6: Lista dinamica simple (pf, pb, pop, size, fin)\n";
    Nodo *lista = nullptr;
    string cmd;
    cout << "Ingresa comandos (pf x | pb x | pop | size | fin):\n";
    while (true)
    {
        cout << "> " << flush;
        if (!(cin >> cmd)) { if (cin.eof()) { cout << "\nEOF. Saliendo modo lista.\n"; break; } cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        if (cmd == "pf")
        {
            int x;
            if (!(cin >> x)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "pf requiere un entero\n"; continue; }
            lista = push_front(lista, x);
        }
        else if (cmd == "pb")
        {
            int x;
            if (!(cin >> x)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "pb requiere un entero\n"; continue; }
            lista = push_back(lista, x);
        }
        else if (cmd == "pop") { lista = pop_front(lista); }
        else if (cmd == "size") { cout << "size=" << lista_size(lista) << "\n"; }
        else if (cmd == "fin") { break; }
        else { cout << "comando desconocido\n"; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Contenido lista: ";
    for (Nodo *it = lista; it; it = it->sig) cout << it->x << (it->sig ? ' ' : '\n');
    clear_lista(lista);

    // Ejercicio 7
    cout << "\nEjercicio 7: aplicar con punteros a funcion\n";
    size_t p = leer_tamano("Ingrese p:");
    int *arr7 = static_cast<int*>(malloc(sizeof(int) * (p > 0 ? p : 1)));
    cout << "Ingrese elementos:\n";
    for (size_t i = 0; i < p; ++i)
    {
        while (true)
        {
            cout << "> " << flush;
            if (cin >> arr7[i]) break;
            if (cin.eof()) { cerr << "\nEOF detectado. Saliendo.\n"; free(arr7); return 0; }
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "entero invalido. Reintente.\n";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Original: "; for (size_t i = 0; i < p; ++i) cout << arr7[i] << (i + 1 < p ? ' ' : '\n');
    if (p > 0) reverse_segment(arr7, 0, p - 1);
    cout << "Invertido: "; for (size_t i = 0; i < p; ++i) cout << arr7[i] << (i + 1 < p ? ' ' : '\n');
    aplicar(arr7, p, doble);
    cout << "Doblado: "; for (size_t i = 0; i < p; ++i) cout << arr7[i] << (i + 1 < p ? ' ' : '\n');
    free(arr7);

    // Ejercicio 8
    cout << "\nEjercicio 8: Estadisticas de ventas desde CSV ventas.txt\n";
    ifstream ifs("ventas.txt");
    if (!ifs) { cerr << "No se pudo abrir ventas.txt (archivo requerido para este ejercicio)\n"; }
    else
    {
        const size_t MAXV = 10000;
        Venta *ventas = static_cast<Venta*>(malloc(sizeof(Venta) * MAXV));
        size_t cnt = 0;
        string line;
        while (getline(ifs, line) && cnt < MAXV)
        {
            if (line.empty()) continue;
            Venta v;
            if (parse_csv_line(line, v)) ventas[cnt++] = v;
        }
        ifs.close();
        if (cnt == 0) cout << "No hay ventas cargadas\n";
        else
        {
            double total = total_vendido(ventas, cnt);
            size_t idx_max = 0;
            for (size_t i = 1; i < cnt; ++i) if (ventas[i].unidades > ventas[idx_max].unidades) idx_max = i;
            double ticket_prom = total / static_cast<double>(cnt);
            cout << "Total vendido: " << fixed << setprecision(2) << total << "\n";
            cout << "Producto mas vendido: " << ventas[idx_max].prod << " unidades=" << ventas[idx_max].unidades << "\n";
            cout << "Ticket promedio (por linea): " << fixed << setprecision(2) << ticket_prom << "\n";
        }
        free(ventas);
    }

    cout << "\nFin de ejecucion.\n";
    return 0;
}