#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

class Transaccion
{
private:
    string id;
    string cuentaOrigen;
    string cliente;
    string tipo;
    double monto;
    string fecha;
    string hora;
    string estado;

public:
    Transaccion()
    {
        id = "";
    }

    Transaccion(string ID, string CO, string CL, string T, double M, string F, string H, string E)
    {
        id = ID;
        cuentaOrigen = CO;
        cliente = CL;
        tipo = T;
        monto = M;
        fecha = F;
        hora = H;
        estado = E;
    }

    string getId() { return id; }
    string getCuentaOrigen() { return cuentaOrigen; }
    string getCliente() { return cliente; }
    string getTipo() { return tipo; }
    double getMonto() { return monto; }
    string getFecha() { return fecha; }
    string getHora() { return hora; }
    string getEstado() { return estado; }

    void setEstado(string nuevoEstado) { estado = nuevoEstado; }

    void imprimir()
    {
        cout << "idTransaccion: " << id << endl;
        cout << "cuentaOrigen: " << cuentaOrigen << endl;
        cout << "cliente: " << cliente << endl;
        cout << "tipo: " << tipo << endl;
        cout << "monto: " << monto << endl;
        cout << "fecha: " << fecha << endl;
        cout << "hora: " << hora << endl;
        cout << "estado: " << estado << endl;
    }
};


struct Tupla {
    string llave;
    Transaccion valor;
    bool ocupado = false;
    bool eliminado = false;
};

class HashTable
{
private:
    int tam;
    Tupla *Table;

    int calcularIndiceHash(string llave) {
        unsigned long hash = 5381;
        for (char c : llave) {
            hash = ((hash << 5) + hash) + c; // hash * 33 + c
        }
        return hash % tam;
    }

public:
    HashTable(int t)
    {
        tam = t;
        Table = new Tupla[tam];
    }

    ~HashTable()
    {
        delete[] Table;
    }

    void insertar(Transaccion T) {
        string ID = T.getId();
        if (buscar(ID)) {
            cout << "Error. No se pudo insertar la transaccion por ID duplicado" << endl;
            return;
        }

        int pos = calcularIndiceHash(ID);
        int intentos = 0;

        while (Table[pos].ocupado && intentos < tam) {
            pos = (pos + 1) % tam;
            intentos++;
        }

        if (intentos < tam) {
            Table[pos].llave = ID;
            Table[pos].valor = T;
            Table[pos].ocupado = true;
            Table[pos].eliminado = false;
        } else {
            cout << "Tabla llena" << endl;
        }
    }

    bool buscar(string ID) {
        int pos = calcularIndiceHash(ID);
        int intentos = 0;

        // Se detiene si encuentra una celda vacía absoluta (!ocupado && !eliminado)
        while ((Table[pos].ocupado || Table[pos].eliminado) && intentos < tam) {
            if (Table[pos].ocupado && Table[pos].llave == ID) {
                return true;
            }
            pos = (pos + 1) % tam;
            intentos++;
        }
        return false;
    }

    void actualizarEstado(string ID, string NuevoEstado) {
        int pos = calcularIndiceHash(ID);
        int intentos = 0;

        while ((Table[pos].ocupado || Table[pos].eliminado) && intentos < tam) {
            if (Table[pos].ocupado && Table[pos].llave == ID) {
                Table[pos].valor.setEstado(NuevoEstado);
                cout << "Estado actualizado correctamente" << endl;
                Table[pos].valor.imprimir();
                return;
            }
            pos = (pos + 1) % tam;
            intentos++;
        }
        cout << "Error. ID no encontrado" << endl;
    }

    void eliminar(string ID) {
        int pos = calcularIndiceHash(ID);
        int intentos = 0;

        while ((Table[pos].ocupado || Table[pos].eliminado) && intentos < tam) {
            if (Table[pos].ocupado && Table[pos].llave == ID) {
                Table[pos].ocupado = false;
                Table[pos].eliminado = true; // Marcado lógico de eliminación
                cout << "Transaccion eliminada de la Tabla Hash" << endl;
                return;
            }
            pos = (pos + 1) % tam;
            intentos++;
        }
        cout << "Error. ID no encontrado" << endl;
    }

    void imprimirTransaccion(string ID) {
        int pos = calcularIndiceHash(ID);
        int intentos = 0;

        while ((Table[pos].ocupado || Table[pos].eliminado) && intentos < tam) {
            if (Table[pos].ocupado && Table[pos].llave == ID) {
                Table[pos].valor.imprimir();
                return;
            }
            pos = (pos + 1) % tam;
            intentos++;
        }
        cout << "Error. ID no encontrado" << endl;
    }

    void Estadisticas()
    {
        int cant = 0;
        double MontoTotal = 0;
        double MontoPromedio = 0;

        int Transferencia = 0;
        int Retiro = 0;
        int PagoServicio = 0;

        int Aprobada = 0;
        int Rechazada = 0;
        int Pendiente = 0;
        int Observada = 0;
        int Anulada = 0;

        Transaccion Tmayor;
        Transaccion Tmenor;

        int PosIni = -1;
        for (int i = 0; i < tam; i++) {
            if (Table[i].ocupado) {
                PosIni = i;
                break;
            }
        }

        if (PosIni == -1) {
            cout << "Tabla Vacia" << endl;
            return;
        }

        double mayor = Table[PosIni].valor.getMonto();
        double menor = Table[PosIni].valor.getMonto();
        Tmayor = Table[PosIni].valor;
        Tmenor = Table[PosIni].valor;

        for (int i = PosIni; i < tam; i++) {
            if (Table[i].ocupado) {
                cant++;
                MontoTotal += Table[i].valor.getMonto();

                if (Table[i].valor.getTipo() == "Transferencia") Transferencia++;
                else if (Table[i].valor.getTipo() == "Retiro") Retiro++;
                else if (Table[i].valor.getTipo() == "PagoServicio" || Table[i].valor.getTipo() == "Pago de Servicio") PagoServicio++;

                if (Table[i].valor.getEstado() == "Aprobada") Aprobada++;
                else if (Table[i].valor.getEstado() == "Rechazada") Rechazada++;
                else if (Table[i].valor.getEstado() == "Pendiente") Pendiente++;
                else if (Table[i].valor.getEstado() == "Observada") Observada++;
                else if (Table[i].valor.getEstado() == "Anulada") Anulada++;

                if (Table[i].valor.getMonto() > mayor) {
                    mayor = Table[i].valor.getMonto();
                    Tmayor = Table[i].valor;
                }
                if (Table[i].valor.getMonto() < menor) {
                    menor = Table[i].valor.getMonto();
                    Tmenor = Table[i].valor;
                }
            }
        }

        if (cant > 0) MontoPromedio = MontoTotal / cant;

        cout << "Cantidad de transacciones: " << cant << endl;
        cout << "Monto total : " << MontoTotal << endl;
        cout << "Monto Promedio : " << MontoPromedio << endl;
        cout << "\nCantidad segun Tipo: " << endl;
        cout << "Transferencia: " << Transferencia << endl;
        cout << "Retiro: " << Retiro << endl;
        cout << "PagoServicio: " << PagoServicio << endl;
        cout << "\nCantidad segun Estado: " << endl;
        cout << "Aprobada: " << Aprobada << endl;
        cout << "Rechazada: " << Rechazada << endl;
        cout << "Pendiente: " << Pendiente << endl;
        cout << "Observada: " << Observada << endl;
        cout << "Anulada: " << Anulada << endl;
        cout << "\nTransaccion Mayor: " << endl;
        Tmayor.imprimir();
        cout << "\nTransaccion Menor: " << endl;
        Tmenor.imprimir();
    }
};

enum Color { ROJO, NEGRO };

class Node
{
public:
    Transaccion data;
    string clave; // Formato: YYYY-MM-DDHH:MM:SS
    Color color;
    Node *izquierda, *derecha, *padre;

    Node(Transaccion T)
    {
        data = T;
        clave = T.getFecha() + T.getHora();
        color = ROJO;
        izquierda = derecha = padre = nullptr;
    }
};

class RedBlackTree
{
private:
    Node *raiz;

    void rotarIzquierda(Node *&r, Node *&x)
    {
        Node *y = x->derecha;
        x->derecha = y->izquierda;
        if (y->izquierda != nullptr) y->izquierda->padre = x;
        y->padre = x->padre;
        if (x->padre == nullptr) r = y;
        else if (x == x->padre->izquierda) x->padre->izquierda = y;
        else x->padre->derecha = y;
        y->izquierda = x;
        x->padre = y;
    }

    void rotarDerecha(Node *&r, Node *&y)
    {
        Node *x = y->izquierda;
        y->izquierda = x->derecha;
        if (x->derecha != nullptr) x->derecha->padre = y;
        x->padre = y->padre;
        if (y->padre == nullptr) r = x;
        else if (y == y->padre->izquierda) y->padre->izquierda = x;
        else y->padre->derecha = x;
        x->derecha = y;
        y->padre = x;
    }

    void fixInsercion(Node *&r, Node *&nodo)
    {
        Node *padre = nullptr;
        Node *abuelo = nullptr;

        while (nodo != r && nodo->color == ROJO && nodo->padre->color == ROJO)
        {
            padre = nodo->padre;
            abuelo = padre->padre;

            if (padre == abuelo->izquierda)
            {
                Node *tio = abuelo->derecha;
                if (tio != nullptr && tio->color == ROJO)
                {
                    abuelo->color = ROJO;
                    padre->color = NEGRO;
                    tio->color = NEGRO;
                    nodo = abuelo;
                }
                else
                {
                    if (nodo == padre->derecha)
                    {
                        rotarIzquierda(r, padre);
                        nodo = padre;
                        padre = nodo->padre;
                    }
                    rotarDerecha(r, abuelo);
                    swap(padre->color, abuelo->color);
                    nodo = padre;
                }
            }
            else
            {
                Node *tio = abuelo->izquierda;
                if (tio != nullptr && tio->color == ROJO)
                {
                    abuelo->color = ROJO;
                    padre->color = NEGRO;
                    tio->color = NEGRO;
                    nodo = abuelo;
                }
                else
                {
                    if (nodo == padre->izquierda)
                    {
                        rotarDerecha(r, padre);
                        nodo = padre;
                        padre = nodo->padre;
                    }
                    rotarIzquierda(r, abuelo);
                    swap(padre->color, abuelo->color);
                    nodo = padre;
                }
            }
        }
        r->color = NEGRO;
    }

    void fixEliminacion(Node *x, Node *padre)
    {
        Node *hermano;
        while (x != raiz && (x == nullptr || x->color == NEGRO))
        {
            if (x == padre->izquierda)
            {
                hermano = padre->derecha;
                if (hermano != nullptr && hermano->color == ROJO)
                {
                    hermano->color = NEGRO;
                    padre->color = ROJO;
                    rotarIzquierda(raiz, padre);
                    hermano = padre->derecha;
                }
                if (hermano == nullptr) { x = padre; padre = x->padre; continue; }

                bool izqNegro = (hermano->izquierda == nullptr || hermano->izquierda->color == NEGRO);
                bool derNegro = (hermano->derecha == nullptr || hermano->derecha->color == NEGRO);

                if (izqNegro && derNegro)
                {
                    hermano->color = ROJO;
                    x = padre;
                    padre = x->padre;
                }
                else
                {
                    if (derNegro)
                    {
                        if (hermano->izquierda) hermano->izquierda->color = NEGRO;
                        hermano->color = ROJO;
                        rotarDerecha(raiz, hermano);
                        hermano = padre->derecha;
                    }
                    hermano->color = padre->color;
                    padre->color = NEGRO;
                    if (hermano->derecha) hermano->derecha->color = NEGRO;
                    rotarIzquierda(raiz, padre);
                    x = raiz;
                }
            }
            else
            {
                hermano = padre->izquierda;
                if (hermano != nullptr && hermano->color == ROJO)
                {
                    hermano->color = NEGRO;
                    padre->color = ROJO;
                    rotarDerecha(raiz, padre);
                    hermano = padre->izquierda;
                }
                if (hermano == nullptr) { x = padre; padre = x->padre; continue; }

                bool izqNegro = (hermano->izquierda == nullptr || hermano->izquierda->color == NEGRO);
                bool derNegro = (hermano->derecha == nullptr || hermano->derecha->color == NEGRO);

                if (izqNegro && derNegro)
                {
                    hermano->color = ROJO;
                    x = padre;
                    padre = x->padre;
                }
                else
                {
                    if (izqNegro)
                    {
                        if (hermano->derecha) hermano->derecha->color = NEGRO;
                        hermano->color = ROJO;
                        rotarIzquierda(raiz, hermano);
                        hermano = padre->izquierda;
                    }
                    hermano->color = padre->color;
                    padre->color = NEGRO;
                    if (hermano->izquierda) hermano->izquierda->color = NEGRO;
                    rotarDerecha(raiz, padre);
                    x = raiz;
                }
            }
        }
        if (x != nullptr) x->color = NEGRO;
    }

    void insertarNodo(Node *&r, Node *&nodo)
    {
        if (r == nullptr) r = nodo;
        else if (nodo->clave < r->clave) {
            insertarNodo(r->izquierda, nodo);
            r->izquierda->padre = r;
        } else {
            insertarNodo(r->derecha, nodo);
            r->derecha->padre = r;
        }
    }

    void inorden(Node *nodo, int &cant, int limite)
    {
        if (nodo == nullptr || cant >= limite) return;
        inorden(nodo->izquierda, cant, limite);
        if (cant < limite) {
            nodo->data.imprimir();
            cout << "-----------------------" << endl;
            cant++;
        }
        inorden(nodo->derecha, cant, limite);
    }

    void eliminarNodo(Node *z)
    {
        if (z->izquierda != nullptr && z->derecha != nullptr)
        {
            Node *sucesor = z->derecha;
            while (sucesor->izquierda != nullptr) sucesor = sucesor->izquierda;
            z->data = sucesor->data;
            z->clave = sucesor->clave;
            z = sucesor;
        }

        Node *hijo = (z->izquierda != nullptr) ? z->izquierda : z->derecha;
        Node *padre = z->padre;
        Color colorBorrado = z->color;

        if (padre == nullptr) raiz = hijo;
        else if (z == padre->izquierda) padre->izquierda = hijo;
        else padre->derecha = hijo;

        if (hijo != nullptr) hijo->padre = padre;

        delete z;
        if (colorBorrado == NEGRO) fixEliminacion(hijo, padre);
    }

    void rangoFechas(Node *nodo, string inicio, string fin, int &cant)
    {
        if (nodo == nullptr) return;

        string fechaNodo = nodo->data.getFecha();

        if (fechaNodo >= inicio) {
            rangoFechas(nodo->izquierda, inicio, fin, cant);
        }

        if (fechaNodo >= inicio && fechaNodo <= fin) {
            nodo->data.imprimir();
            cout << "-----------------------" << endl;
            cant++;
        }
        if (fechaNodo <= fin) {
            rangoFechas(nodo->derecha, inicio, fin, cant);
        }
    }

public:
    RedBlackTree() { raiz = nullptr; }

    void insertar(Transaccion T)
    {
        Node *nuevo = new Node(T);
        insertarNodo(raiz, nuevo);
        fixInsercion(raiz, nuevo);
    }

    void mostrarInorden(int limite)
    {
        int cant = 0;
        inorden(raiz, cant, limite);
        cout << endl;
    }

    Node *buscarPorID(Node *nodo, string ID)
    {
        if (nodo == nullptr) return nullptr;
        if (nodo->data.getId() == ID) return nodo;
        Node *res = buscarPorID(nodo->izquierda, ID);
        if (res != nullptr) return res;
        return buscarPorID(nodo->derecha, ID);
    }

    void consultaRango(string inicio, string fin)
    {
        int cant = 0;
        rangoFechas(raiz, inicio, fin, cant);
        cout << "Total transacciones encontradas en el rango: " << cant << endl;
    }

    void eliminar(string ID)
    {
        Node *nodo = buscarPorID(raiz, ID);
        if (nodo == nullptr) return;
        eliminarNodo(nodo);
        cout<< "Transacción eliminada del árbol"<<endl;
    }

    void ActualizarEstadoPorID(string ID, string actu) {
        Node* nodo = buscarPorID(raiz, ID);
        if(nodo==nullptr){
            cout<<"No se encontro en el arbol" << endl;
            return;
        }
        nodo->data.setEstado(actu);
    }
};

void cargarCSV(string archivo, HashTable &hash, RedBlackTree &arbol)
{
    ifstream file(archivo);
    if (!file.is_open()) {
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }
    string linea;
    getline(file, linea);
    int cant = 0;
    while (getline(file, linea))
    {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string id, cuenta, cliente, tipo, montoStr, fecha, hora, estado;

        getline(ss, id, ',');
        getline(ss, cuenta, ',');
        getline(ss, cliente, ',');
        getline(ss, tipo, ',');
        getline(ss, montoStr, ',');
        getline(ss, fecha, ',');
        getline(ss, hora, ',');
        getline(ss, estado);

        if (!estado.empty() && estado[0] == ' ') estado = estado.substr(1);
        if (!estado.empty() && estado[estado.length()-1] == '\r') estado = estado.substr(0, estado.length()-1);

        Transaccion t(id, cuenta, cliente, tipo, stod(montoStr), fecha, hora, estado);
        hash.insertar(t);
        arbol.insertar(t);
        cant++;
    }
    file.close();
    cout << "Transacciones cargadas exitosamente: " << cant << endl;
}

int main()
{
    HashTable hash(20011);
    RedBlackTree arbol;
    int opcion;

    do
    {
        cout << "\n=== SISTEMA DE TRANSACCIONES ===" << endl;
        cout << "1. Cargar desde CSV" << endl;
        cout << "2. Registrar nueva transaccion" << endl;
        cout << "3. Buscar por ID (Hash)" << endl;
        cout << "4. Mostrar ordenado por fecha/hora (Arbol Inorden)" << endl;
        cout << "5. Consulta por rango de fechas (Arbol Poda)" << endl;
        cout << "6. Actualizar estado (Hash y Arbol)" << endl;
        cout << "7. Eliminar transaccion (Hash y Arbol)" << endl;
        cout << "8. Estadisticas generales" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1)
        {
            string archivo;
            cout << "Nombre del archivo CSV: ";
            cin >> archivo;
            cargarCSV(archivo, hash, arbol);
        }
        else if (opcion == 2)
        {
            string id, cuenta, cliente, tipo, fecha, hora, estado;
            double monto;
            cout << "ID: "; cin >> id;
            cout << "Cuenta: "; cin >> cuenta;
            cin.ignore();
            cout << "Cliente: "; getline(cin, cliente);
            cout << "Tipo: "; cin >> tipo;
            cout << "Monto: "; cin >> monto;
            cout << "Fecha (YYYY-MM-DD): "; cin >> fecha;
            cout << "Hora (HH:MM:SS): "; cin >> hora;
            cout << "Estado: "; cin >> estado;

            Transaccion t(id, cuenta, cliente, tipo, monto, fecha, hora, estado);
            hash.insertar(t);
            arbol.insertar(t);
            cout << "Transaccion registrada en ambas estructuras." << endl;
        }
        else if (opcion == 3)
        {
            string id;
            cout << "ID a buscar: "; cin >> id;
            hash.imprimirTransaccion(id);
        }
        else if (opcion == 4)
        {
            int limite;
            cout << "Cuantas transacciones desea mostrar?: "; cin >> limite;
            arbol.mostrarInorden(limite);
        }
        else if (opcion == 5)
        {
            string ini, fin;
            cout << "Fecha inicio (YYYY-MM-DD): "; cin >> ini;
            cout << "Fecha fin   (YYYY-MM-DD): "; cin >> fin;
            arbol.consultaRango(ini, fin);
        }
        else if (opcion == 6)
        {
            string id, estado;
            cout << "ID de la transaccion: "; cin >> id;
            cout << "Nuevo estado: "; cin >> estado;
            hash.actualizarEstado(id, estado);
            arbol.ActualizarEstadoPorID(id,estado);
        }
        else if (opcion == 7)
        {
            string id;
            cout << "ID a eliminar: "; cin >> id;
            hash.eliminar(id);
            arbol.eliminar(id);
        }
        else if (opcion == 8)
        {
            hash.Estadisticas();
        }
    } while (opcion != 0);

    return 0;
}
