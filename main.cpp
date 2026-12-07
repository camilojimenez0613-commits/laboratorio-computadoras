#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;
class Computadora {
private:
    int codigo;
    string marca;
    int memoriaRAM;   
    bool disponible;  
    bool danada;      

public:
    Computadora(int codigo, string marca, int ram)
        : codigo(codigo), marca(marca), memoriaRAM(1),
          disponible(true), danada(false) {
        setMemoriaRAM(ram);
    }

    int getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(int nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(const string& nuevaMarca) { marca = nuevaMarca; }

    bool setMemoriaRAM(int ram) {
        if (ram <= 0) {
            return false;
        }
        memoriaRAM = ram;
        return true;
    }

    void setDisponible(bool valor) { disponible = valor; }
    void setDanada(bool valor) { danada = valor; }

    bool asignar() {
        if (danada) {
            cout << "  [!] No se puede asignar: el equipo " << codigo
                 << " esta danado." << endl;
            return false;
        }
        if (!disponible) {
            cout << "  [!] No se puede asignar: el equipo " << codigo
                 << " ya esta ocupado." << endl;
            return false;
        }
        disponible = false;
        cout << "  [OK] Equipo " << codigo << " asignado correctamente." << endl;
        return true;
    }

    bool liberar() {
        if (disponible) {
            cout << "  [!] No se puede liberar: el equipo " << codigo
                 << " no esta ocupado." << endl;
            return false;
        }
        disponible = true;
        cout << "  [OK] Equipo " << codigo << " liberado correctamente." << endl;
        return true;
    }

    bool reportarDano() {
        if (danada) {
            cout << "  [!] El equipo " << codigo
                 << " ya estaba reportado como danado." << endl;
            return false;
        }
        danada = true;
        if (!disponible) {
            disponible = true;
            cout << "  (El equipo estaba ocupado y fue liberado.)" << endl;
        }
        cout << "  [OK] Dano reportado en el equipo " << codigo << "." << endl;
        return true;
    }

    bool reparar() {
        if (!danada) {
            cout << "  [!] No se puede reparar: el equipo " << codigo
                 << " no esta danado." << endl;
            return false;
        }
        danada = false;
        cout << "  [OK] Equipo " << codigo << " reparado correctamente." << endl;
        return true;
    }

    void mostrarInformacion() const {
        string estado;
        if (danada) {
            estado = "DANADO";
        } else if (disponible) {
            estado = "Disponible";
        } else {
            estado = "Ocupado";
        }
        cout << "  Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: " << estado << endl;
    }
};

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Entrada invalida. Escriba un numero entero." << endl;
    }
}

string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        getline(cin, texto);
        if (!texto.empty()) {
            return texto;
        }
        cout << "  El texto no puede estar vacio." << endl;
    }
}

int buscarIndice(const vector<Computadora>& equipos, int codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void registrarEquipo(vector<Computadora>& equipos) {
    int codigo;
    while (true) {
        codigo = leerEntero("  Codigo del equipo: ");
        if (codigo <= 0) {
            cout << "  El codigo debe ser mayor que cero." << endl;
        } else if (buscarIndice(equipos, codigo) != -1) {
            cout << "  Ya existe un equipo con ese codigo." << endl;
        } else {
            break;
        }
    }

    string marca = leerTexto("  Marca: ");

    int ram;
    while (true) {
        ram = leerEntero("  Memoria RAM (GB): ");
        if (ram > 0) {
            break;
        }
        cout << "  La RAM debe ser mayor que cero." << endl;
    }

    equipos.push_back(Computadora(codigo, marca, ram));
    cout << "  [OK] Equipo registrado." << endl;
}

void mostrarTodos(const vector<Computadora>& equipos) {
    cout << "\n--- LISTA DE EQUIPOS (" << equipos.size() << ") ---" << endl;
    if (equipos.empty()) {
        cout << "  No hay equipos registrados." << endl;
        return;
    }
    for (size_t i = 0; i < equipos.size(); i++) {
        equipos[i].mostrarInformacion();
    }
}

void operarEquipo(Computadora& equipo) {
    int opcion;
    do {
        cout << "\n--- EQUIPO " << equipo.getCodigo() << " ---" << endl;
        cout << "  1. Asignar" << endl;
        cout << "  2. Liberar" << endl;
        cout << "  3. Reportar dano" << endl;
        cout << "  4. Reparar" << endl;
        cout << "  5. Mostrar informacion" << endl;
        cout << "  6. Cambiar memoria RAM" << endl;
        cout << "  0. Volver al menu principal" << endl;
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
        case 1:
            equipo.asignar();
            break;
        case 2:
            equipo.liberar();
            break;
        case 3:
            equipo.reportarDano();
            break;
        case 4:
            equipo.reparar();
            break;
        case 5:
            equipo.mostrarInformacion();
            break;
        case 6: {
            int nuevaRam = leerEntero("  Nueva RAM (GB): ");
            if (equipo.setMemoriaRAM(nuevaRam)) {
                cout << "  [OK] RAM actualizada a " << nuevaRam << " GB." << endl;
            } else {
                cout << "  [!] La RAM debe ser mayor que cero. No se modifico." << endl;
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "  Opcion no valida." << endl;
        }
    } while (opcion != 0);
}

int main() {
    vector<Computadora> equipos;

    cout << "=== LABORATORIO DE INFORMATICA - CENTRO EDUCATIVO LOS SABIOS ===" << endl;
    cout << "\nRegistre al menos 3 equipos." << endl;

    for (int i = 1; i <= 3; i++) {
        cout << "\nEquipo " << i << " de 3:" << endl;
        registrarEquipo(equipos);
    }

    int opcion;
    do {
        cout << "\n===== MENU PRINCIPAL =====" << endl;
        cout << "  1. Elegir un equipo y ejecutar operaciones" << endl;
        cout << "  2. Mostrar todos los equipos" << endl;
        cout << "  3. Registrar otro equipo" << endl;
        cout << "  0. Salir" << endl;
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
        case 1: {
            mostrarTodos(equipos);
            int codigo = leerEntero("\nCodigo del equipo a utilizar: ");
            int indice = buscarIndice(equipos, codigo);
            if (indice == -1) {
                cout << "  [!] No existe un equipo con el codigo " << codigo << "." << endl;
            } else {
                operarEquipo(equipos[indice]);
            }
            break;
        }
        case 2:
            mostrarTodos(equipos);
            break;
        case 3:
            registrarEquipo(equipos);
            break;
        case 0:
            cout << "\nSaliendo del programa. Hasta luego." << endl;
            break;
        default:
            cout << "  Opcion no valida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);

    return 0;
}
