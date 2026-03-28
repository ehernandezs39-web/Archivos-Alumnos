#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <string>

using namespace std;

//Estructura
struct Alumno {
    int id;
    char nombre[50];
    float nota;
};

//Clase
class GestionArchivos {
private:
    string archivoTexto;
    string archivoBinario;

public:
    GestionArchivos() {
        archivoTexto = "alumnos.txt";
        archivoBinario = "alumnos.dat";

        crearArchivoTexto();
    }

    // Crear archivo vacío
    void crearArchivoTexto() {
        ofstream archivo(archivoTexto.c_str());
        archivo.close();
    }

    // Agregar alumno
    void agregarAlumnoTexto(int id, string nombre, float nota) {
        ofstream archivo(archivoTexto.c_str(), ios::app);

        if (!archivo.is_open()) {
            cout << "Error al abrir archivo." << endl;
            return;
        }

        archivo << id << " " << nombre << " " << nota << endl;
        archivo.close();

        cout << "Alumno agregado correctamente." << endl;
    }

    // Listar archivo
    void listarArchivoTexto() {
        ifstream archivo(archivoTexto.c_str());

        int id;
        string nombre;
        float nota;

        cout << "\n--- ARCHIVO TEXTO ---" << endl;
        while (archivo >> id >> nombre >> nota) {
            cout << "ID: " << id << " | Nombre: " << nombre << " | Nota: " << nota << endl;
        }

        archivo.close();
    }

    // Buscar alumno
    void buscarAlumnoPorIdTexto(int idBuscado) {
        ifstream archivo(archivoTexto.c_str());

        int id;
        string nombre;
        float nota;
        bool encontrado = false;

        while (archivo >> id >> nombre >> nota) {
            if (id == idBuscado) {
                cout << "\nEncontrado: " << id << " " << nombre << " " << nota << endl;
                encontrado = true;
            }
        }

        if (!encontrado) {
            cout << "\nAlumno no encontrado." << endl;
        }

        archivo.close();
    }

    // Actualizar nota con archivo temporal
    void actualizarNotaTexto(int idBuscado, float nuevaNota) {
        ifstream original(archivoTexto.c_str());
        ofstream temp("temp.txt");

        int id;
        string nombre;
        float nota;
        bool encontrado = false;

        while (original >> id >> nombre >> nota) {
            if (id == idBuscado) {
                nota = nuevaNota;
                encontrado = true;
            }
            temp << id << " " << nombre << " " << nota << endl;
        }

        original.close();
        temp.close();

        remove(archivoTexto.c_str());
        rename("temp.txt", archivoTexto.c_str());

        if (encontrado)
            cout << "\nNota actualizada correctamente." << endl;
        else
            cout << "\nAlumno no encontrado." << endl;
    }

    // Crear archivo binario desde el texto
    void crearArchivoBinario() {
        ifstream archivoTextoIn(archivoTexto.c_str());
        ofstream archivoBin(archivoBinario.c_str(), ios::binary);

        Alumno a;
        string nombre;

        while (archivoTextoIn >> a.id >> nombre >> a.nota) {
            strcpy(a.nombre, nombre.c_str());
            archivoBin.write(reinterpret_cast<char*>(&a), sizeof(Alumno));
        }

        archivoTextoIn.close();
        archivoBin.close();

        cout << "\nArchivo binario creado desde el texto." << endl;
    }

    // Leer registro específico
    void leerRegistroBinario(int posicion) {
        ifstream archivo(archivoBinario.c_str(), ios::binary);
        Alumno a;

        archivo.seekg(posicion * sizeof(Alumno), ios::beg);

        if (archivo.read(reinterpret_cast<char*>(&a), sizeof(Alumno))) {
            cout << "\nRegistro: " << a.id << " " << a.nombre << " " << a.nota << endl;
        } else {
            cout << "\nNo existe ese registro." << endl;
        }

        archivo.close();
    }

    // Mostrar todos los registros binarios
    void recorrerArchivoBinario() {
        ifstream archivo(archivoBinario.c_str(), ios::binary);
        Alumno a;

        cout << "\n--- ARCHIVO BINARIO ---" << endl;
        while (archivo.read(reinterpret_cast<char*>(&a), sizeof(Alumno))) {
            cout << "ID: " << a.id << " | Nombre: " << a.nombre << " | Nota: " << a.nota << endl;
        }

        archivo.close();
    }
};

int main() {
    GestionArchivos sistema;

    int opcion, id, pos;
    float nota;
    string nombre;
// se ejecuta hasta que sea salir
    do {
        cout << "\n====== MENU ======" << endl;
        cout << "1. Agregar alumno" << endl;
        cout << "2. Listar alumnos" << endl;
        cout << "3. Buscar alumno por ID" << endl;
        cout << "4. Actualizar nota" << endl;
        cout << "5. Crear archivo binario" << endl;
        cout << "6. Leer registro binario" << endl;
        cout << "7. Mostrar archivo binario" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "ID: ";
                cin >> id;
                cout << "Nombre: ";
                cin >> nombre;
                cout << "Nota: ";
                cin >> nota;
                sistema.agregarAlumnoTexto(id, nombre, nota);
                break;

            case 2:
                sistema.listarArchivoTexto();
                break;

            case 3:
                cout << "ID a buscar: ";
                cin >> id;
                sistema.buscarAlumnoPorIdTexto(id);
                break;

            case 4:
                cout << "ID: ";
                cin >> id;
                cout << "Nueva nota: ";
                cin >> nota;
                sistema.actualizarNotaTexto(id, nota);
                break;

            case 5:
                sistema.crearArchivoBinario();
                break;

            case 6:
                cout << "Posicion (desde 0): ";
                cin >> pos;
                sistema.leerRegistroBinario(pos);
                break;

            case 7:
                sistema.recorrerArchivoBinario();
                break;

            case 0:
                cout << "Fin del programa." << endl;
                break;

            default:
                cout << "Opcion invalida." << endl;
        }

    } while (opcion != 0);
    
    // se cierra el do	

    return 0;
}
