#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Profesor;
class Asignatura;

class Profesor {
private:
    string nombre;
    string direccion;
    string telefono;
    vector<Asignatura*> asignaturasImpartidas;
public:
    Profesor(string n, string d, string t) 
        : nombre(n), direccion(d), telefono(t) {}
        
    void agregarAsignatura(Asignatura* a); // Se define luego para evitar errores
    string getNombre() { return nombre; }
};

class Asignatura {
private:
    string codigo;
    string nombre;
    string descripcion;
    Profesor* profesor;
public:
    Asignatura(string c, string n, string d) 
        : codigo(c), nombre(n), descripcion(d), profesor(nullptr) {}
        
    void setProfesor(Profesor* p) { profesor = p; }
    string getCodigo() { return codigo; }
    string getNombre() { return nombre; }
    Profesor* getProfesor() { return profesor; }
};

// Implementación del método del Profesor ahora que Asignatura ya existe
void Profesor::agregarAsignatura(Asignatura* a) {
    asignaturasImpartidas.push_back(a);
    a->setProfesor(this);
}

// Clase para enlazar la materia con el alumno (guarda nota y faltas)
class RegistroAsignatura {
private:
    Asignatura* asignatura;
    double nota;
    int faltas;
public:
    RegistroAsignatura(Asignatura* a) : asignatura(a), nota(0.0), faltas(0) {}
    
    void setNota(double n) { nota = n; }
    void agregarFalta() { faltas++; }
    
    Asignatura* getAsignatura() { return asignatura; }
    double getNota() { return nota; }
    int getFaltas() { return faltas; }
};

class Estudiante {
private:
    string nombre;
    string direccion;
    string matricula;
    vector<RegistroAsignatura*> expediente;
public:
    Estudiante(string n, string d, string m) 
        : nombre(n), direccion(d), matricula(m) {}
        
    void matricular(Asignatura* a) {
        RegistroAsignatura* r = new RegistroAsignatura(a);
        expediente.push_back(r);
    }
    
    void registrarNota(string codigoAsig, double nota) {
        for (auto r : expediente) {
            if (r->getAsignatura()->getCodigo() == codigoAsig) {
                r->setNota(nota);
                break;
            }
        }
    }
    
    void registrarFalta(string codigoAsig) {
        for (auto r : expediente) {
            if (r->getAsignatura()->getCodigo() == codigoAsig) {
                r->agregarFalta();
                break;
            }
        }
    }
    
    void mostrarActividad() {
        cout << "Estudiante: " << nombre << " [Matricula: " << matricula << "]" << endl;
        cout << "--- Expediente Academico ---" << endl;
        for (auto r : expediente) {
            cout << " - " << r->getAsignatura()->getNombre() << " (Prof. " << r->getAsignatura()->getProfesor()->getNombre() << ")" << endl;
            cout << "   Nota: " << r->getNota() << " | Faltas: " << r->getFaltas() << endl;
        }
    }
};

int main() {
    // 1. Crear profesor y asignatura
    Profesor* prof1 = new Profesor("Dr. Alan Turing", "Campus Norte", "555-8888");
    Asignatura* asig1 = new Asignatura("CS101", "Introduccion a C++", "Conceptos basicos de POO");
    
    // 2. Asociarlos
    prof1->agregarAsignatura(asig1);

    // 3. Crear estudiante y matricular
    Estudiante* est1 = new Estudiante("Carlos Ruiz", "Calle Falsa 123", "MAT-2026-001");
    est1->matricular(asig1);

    // 4. Registrar su progreso (Notas y faltas)
    est1->registrarNota("CS101", 18.5);
    est1->registrarFalta("CS101");
    est1->registrarFalta("CS101");

    // 5. Mostrar información
    est1->mostrarActividad();

    // Limpieza
    delete prof1; delete asig1; delete est1;
    return 0;
}