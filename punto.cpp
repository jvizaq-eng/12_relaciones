#include <iostream>
#include <cmath> 
using namespace std;

// CLASE 1: PUNTO
class Punto {
private:
    double x;
    double y;
public:
    Punto(double _x = 0.0, double _y = 0.0);
    double getX() const;
    double getY() const;
    void setX(double _x);
    void setY(double _y);
    double distancia(const Punto& otro) const;
    void mostrarPunto() const;
};

Punto::Punto(double _x, double _y) {
    x = _x;
    y = _y;
}

double Punto::getX() const {
    return x;
}

double Punto::getY() const {
    return y;
}

void Punto::setX(double _x) {
    x = _x;
}

void Punto::setY(double _y) {
    y = _y;
}

double Punto::distancia(const Punto& otro) const {
    double dx = otro.x - x;
    double dy = otro.y - y;
    return sqrt(pow(dx, 2) + pow(dy, 2));
}

void Punto::mostrarPunto() const {
    cout << "(" << x << ", " << y << ")";
}

// CLASE 2: POLIGONO 
class Poligono {
private:
    Punto* vertices;
    int cantidadVertices;
public:
    Poligono(Punto arr[], int n);
    ~Poligono();
    void trasladar(double dx, double dy);
    void escalar(double factorX, double factorY);
    int numVertices() const;
    double perimetro() const;
    void mostrarPoligono() const;
};

Poligono::Poligono(Punto arr[], int n) {
    if (n < 3) {
        cout << "ADVERTENCIA: Un poligono debe tener al menos 3 vertices. Se creara un poligono vacio." << endl;
        vertices = nullptr;
        cantidadVertices = 0;
    } else {
        cantidadVertices = n;
        vertices = new Punto[cantidadVertices]; 
        for (int i = 0; i < cantidadVertices; i++) {
            vertices[i] = arr[i];
        }
    }
}

Poligono::~Poligono() {
    if (vertices != nullptr) {
        delete[] vertices; 
    }
}

void Poligono::trasladar(double dx, double dy) {
    for (int i = 0; i < cantidadVertices; i++) {
        vertices[i].setX(vertices[i].getX() + dx);
        vertices[i].setY(vertices[i].getY() + dy);
    }
}

void Poligono::escalar(double factorX, double factorY) {
    for (int i = 0; i < cantidadVertices; i++) {
        vertices[i].setX(vertices[i].getX() * factorX);
        vertices[i].setY(vertices[i].getY() * factorY);
    }
}

int Poligono::numVertices() const {
    return cantidadVertices;
}

double Poligono::perimetro() const {
    if (cantidadVertices < 3) return 0.0;

    double sumaPerimetro = 0.0;

    for (int i = 0; i < cantidadVertices - 1; i++) {
        sumaPerimetro += vertices[i].distancia(vertices[i + 1]);
    }

    sumaPerimetro += vertices[cantidadVertices - 1].distancia(vertices[0]);

    return sumaPerimetro;
}

void Poligono::mostrarPoligono() const {
    if (cantidadVertices == 0) {
        cout << "Poligono sin vertices validos." << endl;
        return;
    }
    cout << "Vertices (" << cantidadVertices << "): ";
    for (int i = 0; i < cantidadVertices; i++) {
        vertices[i].mostrarPunto();
        if (i < cantidadVertices - 1) cout << " -> ";
    }
    cout << endl;
}

// PROGRAMA PRINCIPAL
int main() {
    cout << "--- PRUEBA 1: Validacion de vertices (< 3) ---" << endl;
    Punto linea[2] = { Punto(0, 0), Punto(5, 5) };
    Poligono polInvalido(linea, 2);

    cout << "\n--- PRUEBA 2: Creacion de un Rectangulo (4 vertices) ---" << endl;
    Punto puntosRectangulo[4] = {
        Punto(0, 0),
        Punto(4, 0),
        Punto(4, 3),
        Punto(0, 3)
    };

    Poligono rectangulo(puntosRectangulo, 4);
    rectangulo.mostrarPoligono();
    cout << "Numero de vertices: " << rectangulo.numVertices() << endl;
    cout << "Perimetro inicial: " << rectangulo.perimetro() << endl; 

    cout << "\n--- PRUEBA 3: Trasladar (+2 en X, +3 en Y) ---" << endl;
    rectangulo.trasladar(2.0, 3.0);
    rectangulo.mostrarPoligono();
    cout << "Perimetro tras trasladar: " << rectangulo.perimetro() << endl; 

    cout << "\n--- PRUEBA 4: Escalar (factor 2 en X, factor 2 en Y) ---" << endl;
    rectangulo.escalar(2.0, 2.0);
    rectangulo.mostrarPoligono();
    cout << "Perimetro tras escalar: " << rectangulo.perimetro() << endl; 

    return 0;
}
