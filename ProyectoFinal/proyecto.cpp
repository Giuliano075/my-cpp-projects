#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <limits>
#include <ctime>
#include <cstring>
#include <string>

using namespace std;

/**
 * @brief Registra un nuevo cliente en el sistema bancario con sus datos personales y tipo de cuenta
 *
 * @param numCliente Número secuencial asignado al cliente
 * @return void
 */
void altaCliente(int numCliente);

/**
 * @brief Busca un cliente en el sistema y lo marca como dado de baja
 *
 * @return void
 */
void bajaCliente();

/**
 * @brief Actualiza el saldo de un cliente por depósito o extracción, registrando la transacción con fecha y hora
 *
 * @param dniCliente DNI del cliente
 * @param monto Monto a depositar (positivo) o extraer (negativo)
 * @param moneda Tipo de moneda: 'P' para Pesos o 'D' para Dólares
 * @return void
 */
void actualizarSaldo(long dniCliente, double monto, char moneda);

/**
 * @brief Busca y muestra los detalles completos de un cliente específico por su número
 *
 * @return void
 */
void detallePorNumCliente();

/**
 * @brief Lee el archivo de clientes y muestra un listado con todos los datos de cada cliente activo e inactivo
 *
 * @param nombreArchivo Nombre del archivo binario que contiene los datos de los clientes
 * @return void
 */
void listarClientes(string nombreArchivo);

/**
 * @brief Busca y lista todas las transacciones realizadas por un cliente específico
 *
 * @param nombreArchivo Nombre del archivo de transacciones
 * @param dni DNI del cliente para filtrar sus transacciones
 * @return void
 */
void listadoTransaccPorCliente(string nombreArchivo, string dni);

/**
 * @brief Genera un informe de todas las extracciones y depósitos realizados, permitiendo filtrar por mes, año o mostrar todas
 *
 * @param nombreArchivo Nombre del archivo de transacciones a procesar
 * @return void
 */
void informeExtrDepos(string nombreArchivo);

struct cliente
{
    int numCliente;
    long DNI;
    char nombre[40];
    char tipo[12];
    int añoIngreso;
    double saldoPesos;
    double saldoDolares;
    bool estadoCliente;
};

int main()
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
    int contClientes = 0;
    {
        ifstream archivoTemp("clientes.bin", ios::binary);
        if (archivoTemp.is_open())
        {
            archivoTemp.seekg(0, ios::end);
            contClientes = (int)(archivoTemp.tellg() / sizeof(cliente));
            archivoTemp.close();
        }
    }

    int opcion = 0;
    bool salir = false;

    while (!salir)
    {
        cout << "\n========================================\n";
        cout << "       SISTEMA DE GESTION BANCARIA      \n";
        cout << "========================================\n";
        cout << "  1. Alta de cliente\n";
        cout << "  2. Baja de cliente\n";
        cout << "  3. Depósito / Extracción\n";
        cout << "  4. Detalle de cliente por número\n";
        cout << "  5. Listado de todos los clientes\n";
        cout << "  6. Listado de transacciones por cliente\n";
        cout << "  7. Informe de extracciones y depósitos\n";
        cout << "  0. Salir\n";
        cout << "========================================\n";
        cout << "Ingrese una opción: ";
        cin >> opcion;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: opción invalida.\n";
            continue;
        }

        switch (opcion)
        {
        case 1:
        {
            bool valido = false;
            while (!valido)
            {
                try
                {
                    contClientes++;
                    altaCliente(contClientes);
                    valido = true;
                }
                catch (runtime_error &e)
                {
                    contClientes--;
                    cout << e.what() << endl;
                }
                catch (out_of_range &e)
                {
                    contClientes--;
                    cout << e.what() << endl;
                }
            }
            break;
        }
        case 2:
        {
            try
            {
                bajaCliente();
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 3:
        {
            long dni;
            double monto;
            char moneda;

            cout << "Ingrese el DNI del cliente: ";
            cin >> dni;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: DNI inválido.\n";
                break;
            }

            cout << "Ingrese el monto (positivo=depósito, negativo=extracción): ";
            cin >> monto;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: monto inválido.\n";
                break;
            }

            cout << "Ingrese la moneda (P = Pesos / D = Dolares): ";
            cin >> moneda;
            moneda = toupper(moneda);
            if (moneda != 'P' && moneda != 'D')
            {
                cout << "Error: moneda inválida. Use 'P' o 'D'.\n";
                break;
            }

            try
            {
                actualizarSaldo(dni, monto, moneda);
                cout << "Transacción realizada correctamente.\n";
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            catch (invalid_argument &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 4:
        {
            try
            {
                detallePorNumCliente();
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            catch (out_of_range &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 5:
        {
            try
            {
                listarClientes("clientes.bin");
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 6:
        {
            try
            {
                string dni;

                cout << "Ingrese el DNI del cliente para listar sus transacciones: ";
                cin >> dni;
                listadoTransaccPorCliente("transacciones.txt", dni);
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 7:
        {
            try
            {
                informeExtrDepos("transacciones.txt");
            }
            catch (runtime_error &e)
            {
                cout << e.what() << endl;
            }
            break;
        }
        case 0:
            cout << "Saliendo del sistema...\n";
            salir = true;
            break;
        default:
            cout << "Opción no válida. Intente nuevamente.\n";
        }
    }

    return 0;
}

void altaCliente(int numCliente)
{
    int tipoOpcion;

    fstream archivoClientes("clientes.bin", ios::binary | ios::out | ios::app);

    if (!archivoClientes.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de clientes.");

    cliente cli;
    cli.numCliente = numCliente;
    cli.saldoPesos = 0.0;
    cli.saldoDolares = 0.0;
    cli.estadoCliente = true;

    cout << "Ingrese el DNI del cliente\n";
    cin >> cli.DNI;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: el dato ingresado debe ser un número.");
    }
    else if (cli.DNI <= 0)
    {
        throw out_of_range("Error: el DNI no puede ser menor o igual a 0\n");
    }

    {
        ifstream archVerif("clientes.bin", ios::binary);
        if (archVerif.is_open())
        {
            cliente cliVerif;
            while (archVerif.read((char *)&cliVerif, sizeof(cliente)))
            {
                if (cliVerif.DNI == cli.DNI)
                {
                    archVerif.close();
                    throw runtime_error("Error: ya existe un cliente con ese DNI.");
                }
            }
            archVerif.close();
        }
    }

    cout << "Ingrese el nombre del cliente\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(cli.nombre, 40);
    if (cin.fail())
    {
        cin.clear();
        throw runtime_error("Error: el dato ingresado debe ser un nombre.");
    }

    cout << "Seleccione el tipo de cliente:\n";
    cout << "  1. Plata  (sin tarjeta de crédito)\n";
    cout << "  2. Oro    (Credix, limite $250000)\n";
    cout << "  3. Platino (Premium, limite $500000)\n";
    cout << "Ingrese una opción: ";
    cin >> tipoOpcion;

    if (cin.fail() || tipoOpcion < 1 || tipoOpcion > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: opción de tipo de cliente inválida.");
    }

    if (tipoOpcion == 1)
        strcpy(cli.tipo, "Plata");
    else if (tipoOpcion == 2)
        strcpy(cli.tipo, "Oro");
    else
        strcpy(cli.tipo, "Platino");

    cout << "Ingrese el año en el que el cliente se asoció al banco\n";
    cin >> cli.añoIngreso;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: el dato ingresado debe ser un número.");
    }

    archivoClientes.write((const char *)&cli, sizeof(cliente));
    archivoClientes.close();

    cout << "\n========================================\n";
    cout << "  CLIENTE REGISTRADO EXITOSAMENTE\n";
    cout << "========================================\n";
    cout << "  Nro de cliente : " << cli.numCliente << "\n";
    cout << "  DNI           : " << cli.DNI << "\n";
    cout << "  Nombre        : " << cli.nombre << "\n";
    cout << "  Tipo          : " << cli.tipo << "\n";
    if (string(cli.tipo) == "Plata")
        cout << "  Tarjeta       : Sin tarjeta de credito\n";
    else if (string(cli.tipo) == "Oro")
        cout << "  Tarjeta       : Credix (limite $250000)\n";
    else if (string(cli.tipo) == "Platino")
        cout << "  Tarjeta       : Premium (limite $500000)\n";
    cout << "  Año de ingreso: " << cli.añoIngreso << "\n";
    cout << "  Saldo pesos   : $ " << cli.saldoPesos << "\n";
    cout << "  Saldo dolares : U$D " << cli.saldoDolares << "\n";
    cout << "  Estado        : ALTA\n";
    cout << "========================================\n\n";
}

void bajaCliente()
{

    fstream archivoClientes("clientes.bin", ios::in | ios::out | ios::binary);

    if (!archivoClientes.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de clientes.");

    cout << "¿Con qué dato desea buscar al cliente?\n";
    cout << "1. DNI\n";
    cout << "2. Número de cliente\n";
    cout << "3. Nombre\n";
    int opcion;
    cin >> opcion;
    if (cin.fail() || opcion < 1 || opcion > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: opción inválida.");
    }

    long dniBusqueda = 0;
    int numBusqueda = 0;
    char nombreBusqueda[40] = {};

    if (opcion == 1)
    {
        cout << "Ingrese el DNI del cliente\n";
        cin >> dniBusqueda;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw runtime_error("Error: el DNI debe ser un número.");
        }
    }
    else if (opcion == 2)
    {
        cout << "Ingrese el número de cliente\n";
        cin >> numBusqueda;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw runtime_error("Error: el número de cliente debe ser un entero.");
        }
    }
    else
    {
        cout << "Ingrese el nombre del cliente\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.getline(nombreBusqueda, 40);
        if (cin.fail())
        {
            cin.clear();
            throw runtime_error("Error: nombre inválido.");
        }
    }

    cliente cli;
    bool encontrado = false;

    while (archivoClientes.read((char *)&cli, sizeof(cliente)))
    {

        bool coincide = false;
        if (opcion == 1 && cli.DNI == dniBusqueda)
            coincide = true;
        if (opcion == 2 && cli.numCliente == numBusqueda)
            coincide = true;
        if (opcion == 3 && string(cli.nombre) == string(nombreBusqueda))
            coincide = true;

        if (coincide)
        {
            if (!cli.estadoCliente)
            {
                archivoClientes.close();
                throw runtime_error("Error: el cliente ya se encuentra dado de baja.");
            }
            encontrado = true;
            cli.estadoCliente = false; // BAJA
            archivoClientes.seekp(-(long)sizeof(cliente), ios::cur);
            archivoClientes.write((const char *)&cli, sizeof(cliente));
            archivoClientes.flush();
            cout << "Cliente '" << cli.nombre << "' (N° " << cli.numCliente << ") dado de baja correctamente.\n";
            break;
        }
    }

    archivoClientes.close();

    if (!encontrado)
        throw runtime_error("Error: no se encontró ningún cliente con ese dato.");
}

void detallePorNumCliente()
{
    int numBuscado;
    cout << "Ingrese el número de cliente\n";
    cin >> numBuscado;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: el número de cliente debe ser un entero positivo.");
    }
    if (numBuscado <= 0)
    {
        throw out_of_range("Error: el número de cliente no puede ser menor o igual a 0.");
    }

    ifstream archivoClientes("clientes.bin", ios::binary);
    if (!archivoClientes.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de clientes.");

    cliente cli;
    bool encontrado = false;

    while (archivoClientes.read((char *)&cli, sizeof(cliente)))
    {
        if (cli.numCliente == numBuscado)
        {
            encontrado = true;
            break;
        }
    }
    archivoClientes.close();

    if (!encontrado)
        throw runtime_error("Error: no se encontro ningun cliente con ese número.");

    cout << "\n========================================\n";
    cout << "  DETALLE DEL CLIENTE Nro " << cli.numCliente << "\n";
    cout << "========================================\n";
    cout << "  DNI           : " << cli.DNI << "\n";
    cout << "  Nombre        : " << cli.nombre << "\n";
    cout << "  Tipo          : " << cli.tipo << "\n";
    if (string(cli.tipo) == "Plata")
        cout << "  Tarjeta       : Sin tarjeta de credito\n";
    else if (string(cli.tipo) == "Oro")
        cout << "  Tarjeta       : Credix (limite $250000)\n";
    else if (string(cli.tipo) == "Platino")
        cout << "  Tarjeta       : Premium (limite $500000)\n";
    cout << "  Anio de ingreso: " << cli.añoIngreso << "\n";
    cout << "  Saldo pesos   : $ " << cli.saldoPesos << "\n";
    cout << "  Saldo dolares : U$D " << cli.saldoDolares << "\n";
    cout << "  Estado        : " << (cli.estadoCliente ? "ALTA" : "BAJA") << "\n";
    cout << "========================================\n\n";
}

void actualizarSaldo(long dniCliente, double monto, char moneda)
{
    // moneda: 'P' para pesos, 'D' para dólares
    // monto: positivo = depósito, negativo = extracción

    fstream archivoClientes("clientes.bin", ios::in | ios::out | ios::binary);

    if (!archivoClientes.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de clientes.");

    cliente cli;
    bool encontrado = false;

    while (archivoClientes.read((char *)&cli, sizeof(cliente)))
    {
        if (cli.DNI == dniCliente)
        {
            encontrado = true;

            if (!cli.estadoCliente)
            {
                archivoClientes.close();
                throw runtime_error("Error: el cliente se encuentra dado de baja y no puede operar.");
            }

            if (moneda == 'P')
            {
                if (cli.saldoPesos + monto < 0)
                    throw runtime_error("Error: saldo en pesos insuficiente.");
                cli.saldoPesos += monto;
            }
            else if (moneda == 'D')
            {
                if (cli.saldoDolares + monto < 0)
                    throw runtime_error("Error: saldo en dólares insuficiente.");
                cli.saldoDolares += monto;
            }
            else
            {
                throw invalid_argument("Error: moneda inválida. Usá 'P' o 'D'.");
            }
            archivoClientes.seekp(-(long)sizeof(cliente), ios::cur);
            archivoClientes.write((const char *)&cli, sizeof(cliente));
            archivoClientes.flush();
            break;
        }
    }

    time_t ahora = time(nullptr);
    tm *tiempoLocal = localtime(&ahora);
    char fechaHora[25];
    strftime(fechaHora, sizeof(fechaHora), "%d/%m/%Y %H:%M:%S", tiempoLocal);

    if (!encontrado)
        throw runtime_error("Error: no se encontró un cliente con ese DNI.");

    // Registrar transacción en archivo de texto

    ofstream archivoTransacciones("transacciones.txt", ios::app);
    if (!archivoTransacciones.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de transacciones.");

    string tipoTransaccion = (monto > 0) ? "DEPÓSITO" : "EXTRACCIÓN";
    string monedaStr = (moneda == 'P') ? "Pesos" : "Dolares";

    archivoTransacciones << "Fecha y hora: " << fechaHora
                         << " | DNI: " << dniCliente
                         << " | Nombre: " << cli.nombre
                         << " | Tipo: " << tipoTransaccion
                         << " | Moneda: " << monedaStr
                         << " | Monto: " << abs(monto)
                         << " | Saldo actual: " << (moneda == 'P' ? cli.saldoPesos : cli.saldoDolares)
                         << endl;

    archivoTransacciones.close();
    archivoClientes.close();
}

void listarClientes(string nombreArchivo)
{
    cliente cli;
    ifstream arch(nombreArchivo, ios::binary);

    if (!arch.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de clientes.");

    cout << "\n========================================\n";
    cout << "  LISTADO DE CLIENTES\n";
    cout << "========================================\n";

    while (arch.read((char *)&cli, sizeof(cliente)))
    {
        cout << "  Nro de cliente : " << cli.numCliente << "\n";
        cout << "  DNI           : " << cli.DNI << "\n";
        cout << "  Nombre        : " << cli.nombre << "\n";
        cout << "  Tipo          : " << cli.tipo << "\n";
        if (string(cli.tipo) == "Plata")
            cout << "  Tarjeta       : Sin tarjeta de credito\n";
        else if (string(cli.tipo) == "Oro")
            cout << "  Tarjeta       : Credix (limite $250000)\n";
        else if (string(cli.tipo) == "Platino")
            cout << "  Tarjeta       : Premium (limite $500000)\n";
        cout << "  Anio de ingreso: " << cli.añoIngreso << "\n";
        cout << "  Saldo pesos   : $ " << cli.saldoPesos << "\n";
        cout << "  Saldo dolares : U$D " << cli.saldoDolares << "\n";
        cout << "  Estado        : " << (cli.estadoCliente ? "ALTA" : "BAJA") << "\n";
        cout << "========================================\n\n";
    }

    arch.close();
}

void listadoTransaccPorCliente(string nombreArchivo, string dni)
{
    string lineaBusqueda = "| DNI: " + dni + " |";
    string linea;

    ifstream arch(nombreArchivo);
    if (!arch.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de transacciones.");

    cout << "\n========================================\n";
    cout << "  LISTADO DE TRANSACCIONES POR CLIENTE\n";
    cout << "========================================\n";

    bool hayTransacciones = false;

    while (getline(arch, linea))
    {
        if (linea.find(lineaBusqueda) != string::npos)
        {
            hayTransacciones = true;
            cout << linea << "\n";
        }
    }

    if (!hayTransacciones)
        cout << "  No hay transacciones registradas para ese cliente.\n";

    cout << "========================================\n\n";

    arch.close();
}

void informeExtrDepos(string nombreArchivo)
{
    int opcion;
    string mes, anio, linea;

    cout << "\n========================================\n";
    cout << "  INFORME DE EXTRACCIONES Y DEPOSITOS\n";
    cout << "========================================\n";
    cout << "  1. Por mes\n";
    cout << "  2. Por anio\n";
    cout << "  3. Todas las operaciones\n";
    cout << "========================================\n";
    cout << "Ingrese una opcion: ";
    cin >> opcion;

    if (cin.fail() || opcion < 1 || opcion > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Error: opcion invalida.");
    }

    if (opcion == 1)
    {
        cout << "Ingrese el mes (formato: MM): ";
        cin >> mes;
        cout << "Ingrese el anio (formato: YYYY): ";
        cin >> anio;
    }
    else if (opcion == 2)
    {
        cout << "Ingrese el anio (formato: YYYY): ";
        cin >> anio;
    }

    ifstream arch(nombreArchivo);
    if (!arch.is_open())
        throw runtime_error("Error: no se pudo abrir el archivo de transacciones.");

    bool hayRegistros = false;

    while (getline(arch, linea))
    {
        bool mostrar = false;

        if (opcion == 1)
        {
            string mesMes = linea.substr(17, 2);
            string anioLinea = linea.substr(20, 4);
            mostrar = (mesMes == mes && anioLinea == anio);
        }
        else if (opcion == 2)
        {
            string anioLinea = linea.substr(20, 4);
            mostrar = (anioLinea == anio);
        }
        else
        {
            mostrar = true;
        }

        if (mostrar)
        {
            hayRegistros = true;
            cout << "========================================\n";
            cout << linea << "\n";
        }
    }

    if (!hayRegistros)
        cout << "  No hay registros para la opcion seleccionada.\n";

    cout << "========================================\n\n";

    arch.close();
}