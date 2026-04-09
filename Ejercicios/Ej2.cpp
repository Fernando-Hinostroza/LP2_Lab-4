#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Cliente;
class Producto;
class Venta;

class Producto {
private:
    string codigo;
    string descripcion;
    double precio;
    string proveedor;
public:
    Producto(string c, string d, double p, string prov) 
        : codigo(c), descripcion(d), precio(p), proveedor(prov) {}
    
    string getDescripcion() { return descripcion; }
    double getPrecio() { return precio; }
};

class Venta {
private:
    int numeroFactura;
    string fecha;
    Cliente* cliente;
    vector<Producto*> productosVendidos;
public:
    Venta(int nf, string f, Cliente* c) 
        : numeroFactura(nf), fecha(f), cliente(c) {}
        
    void agregarProducto(Producto* p) { 
        productosVendidos.push_back(p); 
    }
    
    int getNumeroFactura() { return numeroFactura; }
    string getFecha() { return fecha; }
    vector<Producto*> getProductos() { return productosVendidos; }
};

class Pago {
private:
    string fecha;
    double monto;
public:
    Pago(string f, double m) : fecha(f), monto(m) {}
    string getFecha() { return fecha; }
    double getMonto() { return monto; }
};

class Cliente {
private:
    string nombre;
    string direccion;
    string telefono;
    vector<Venta*> comprasRealizadas;
    vector<Pago*> pagosRealizados;
public:
    Cliente(string n, string d, string t) 
        : nombre(n), direccion(d), telefono(t) {}
        
    void registrarCompra(Venta* v) {
        comprasRealizadas.push_back(v);
    }
    
    void registrarPago(string fecha, double monto) {
        Pago* p = new Pago(fecha, monto);
        pagosRealizados.push_back(p);
    }
    
    void mostrarActividad() {
        cout << "Cliente: " << nombre << endl;
        cout << "--- Historial de Compras ---" << endl;
        for (auto v : comprasRealizadas) {
            cout << "Factura #" << v->getNumeroFactura() << " (" << v->getFecha() << "):" << endl;
            for (auto p : v->getProductos()) {
                cout << "  - " << p->getDescripcion() << " ($" << p->getPrecio() << ")" << endl;
            }
        }
        cout << "--- Historial de Pagos ---" << endl;
        for (auto p : pagosRealizados) {
            cout << "  - Fecha: " << p->getFecha() << " | Monto: $" << p->getMonto() << endl;
        }
    }
};

int main() {
    // 1. Crear productos
    Producto* prod1 = new Producto("R001", "Camisa de Algodon", 25.50, "Textiles SA");
    Producto* prod2 = new Producto("R002", "Pantalon Vaquero", 40.00, "DenimCorp");

    // 2. Crear cliente
    Cliente* c1 = new Cliente("Maria Lopez", "Av. Siempre Viva 123", "555-1234");

    // 3. Crear venta y agregar productos
    Venta* v1 = new Venta(1001, "05/04/2026", c1);
    v1->agregarProducto(prod1);
    v1->agregarProducto(prod2);

    // 4. Registrar la compra y un pago en el cliente
    c1->registrarCompra(v1);
    c1->registrarPago("06/04/2026", 65.50);

    // 5. Mostrar datos
    c1->mostrarActividad();

    // Limpieza de memoria (básica)
    delete prod1; delete prod2; delete v1; delete c1;
    return 0;
}