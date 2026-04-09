#include <iostream> 
#include <string> 
#include <vector> 

using namespace std; 

// Declaraciones adelantadas
class Autor; 
class Libro; 
class Usuario; 

class Prestamo { 
private: 
    Libro* libro; 
    Usuario* usuario; 
    string fechaPrestamo;   // Corregido: antes era fechasPrestamo
    string fechaDevolucion; 

public: 
    // Corregido: Los nombres en la lista de inicialización ahora coinciden con los atributos
    Prestamo(Libro* l, Usuario* u, string fp, string fd): libro(l), usuario(u), fechaPrestamo(fp), fechaDevolucion(fd) {} 

    Libro* getLibro() { return libro; } 
    string getInfo() { return "F. Prestamo: " + fechaPrestamo + " | F. Devolucion: " + fechaDevolucion; } 
}; 

class Libro { 
private: 
    string isbn; 
    string titulo; 
    int anio; 
    int ejemplares; 
    Autor* autor; 

public: 
    Libro(string i, string t, int a, int e) : isbn(i), titulo(t), anio(a), ejemplares(e), autor(nullptr) {} 
    
    void setAutor(Autor* a) { autor = a; } 
    string getTitulo() { return titulo; } 
    Autor* getAutor() { return autor; } 
}; 

class Autor { 
private: 
    string nombre; 
    string nacionalidad; 
    vector<Libro*> librosEscritos; 

public: 
    Autor(string n, string nac) : nombre(n), nacionalidad(nac) {} 

    void agregarLibro(Libro* l) { 
        librosEscritos.push_back(l); 
        l->setAutor(this); 
    } 

    string getNombre() { return nombre; } 
}; 

class Usuario { 
private: 
    string nombre; 
    string direccion; 
    string telefono; 
    vector<Prestamo*> prestamos; 

public: 
    Usuario(string n, string d, string t) : nombre(n), direccion(d), telefono(t) {} 

    void registrarPrestamo(Libro* l, string fp, string fd) { 
        Prestamo* p = new Prestamo(l, this, fp, fd); 
        prestamos.push_back(p); 
    } 

    void mostrarActividad() { 
        cout << "Usuario: " << nombre << endl; 
        for (auto p : prestamos) { 
            cout << " - Libro: " << p->getLibro()->getTitulo() << " [" << p->getInfo() << "]" << endl; 
        } 
    }

    // Nota: En un programa real, deberías liberar la memoria de los préstamos aquí
}; 

int main() { 
    // Creación de objetos
    Autor* a1 = new Autor("Akira Toriyama", "Japones"); 
    Libro* l1 = new Libro("978-0307474728", "Dragon Ball", 1984, 5);  

    // Relación Autor-Libro
    a1->agregarLibro(l1); 

    // Gestión de Usuario y Préstamo
    Usuario* u1 = new Usuario("Adriano Peralta", "Calle Federico Barreto 100", "969368827"); 
    u1->registrarPrestamo(l1, "01/04/2026", "15/04/2026"); 

    // Salida de datos
    u1->mostrarActividad(); 

    // Limpieza de memoria
    delete a1; 
    delete l1; 
    delete u1; 

    return 0; 
}