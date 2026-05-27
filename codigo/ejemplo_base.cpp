// Practica Semana 9 - Codigo base del enunciado
// Aqui hago lo basico: una excepcion propia, un Logger que guarda en archivo
// y un try/catch para atrapar el error de division entre cero.

#include <iostream>   // para usar cout, cerr (mostrar cosas en pantalla)
#include <fstream>    // para escribir en archivos (ofstream)
#include <stdexcept>  // aqui esta runtime_error, de donde voy a heredar
#include <ctime>      // para sacar la fecha/hora con time() y ctime()

// Aqui creo mi propia excepcion. La hago hijo de runtime_error
// asi tambien puede ser atrapada como std::exception (porque runtime_error hereda de ahi).
class DivisionByZeroException : public std::runtime_error {
public:
    // El constructor llama al padre y le pasa el mensaje que se va a mostrar con .what()
    DivisionByZeroException()
        : std::runtime_error("Error: Division entre cero detectada.") {}
};

// Clase Logger: se encarga de guardar mensajes en un archivo de texto.
class Logger {
private:
    std::ofstream logfile; // el archivo donde voy a escribir los mensajes

public:
    // Constructor: recibe el nombre del archivo y lo abre.
    Logger(const std::string& filename) {
        // ios::app = "append", o sea agrega al final y no borra lo que ya habia.
        logfile.open(filename, std::ios::app);
    }

    // Destructor: cuando se destruye el Logger, cierro el archivo si quedo abierto.
    ~Logger() {
        if (logfile.is_open()) logfile.close();
    }

    // Metodo que escribe un mensaje en el archivo con la hora actual.
    void log(const std::string& message) {
        time_t now = time(0);              // saco el tiempo actual del sistema
        std::string ts = ctime(&now);      // ctime me lo convierte a texto legible
        ts.pop_back();                     // ctime agrega un '\n' al final, lo quito para que no salte de linea
        // Escribo en el archivo con formato: [fecha hora] mensaje
        logfile << "[" << ts << "] " << message << std::endl;
    }
};

// Funcion que hace la division. Si b es 0 lanza mi excepcion.
double dividir(double a, double b) {
    if (b == 0) throw DivisionByZeroException(); // aqui se lanza el error
    return a / b;                                 // si todo bien, devuelve el resultado
}

int main() {
    Logger logger("system.log"); // creo el logger que va a escribir en system.log

    try {
        // Pruebo a proposito 10 / 0 para que salte la excepcion
        std::cout << "Intentando dividir 10 / 0 ..." << std::endl;
        double resultado = dividir(10, 0);
        std::cout << "Resultado: " << resultado << std::endl; // esta linea NO se ejecuta porque salta la excepcion
    }
    catch (const DivisionByZeroException& ex) {
        // Atrapo primero la excepcion mas especifica (la mia).
        std::cerr << ex.what() << std::endl; // muestro el error en pantalla
        logger.log(ex.what());               // y tambien lo guardo en el archivo log
    }
    catch (const std::exception& ex) {
        // Este catch atrapa cualquier otra excepcion que sea de la familia std::exception.
        // Es como un "por si acaso" para errores que no esperaba.
        std::cerr << "Excepcion generica: " << ex.what() << std::endl;
        logger.log("Excepcion generica: " + std::string(ex.what()));
    }

    // Aviso que termino el programa, tanto en pantalla como en el log.
    logger.log("Ejecucion finalizada correctamente.");
    std::cout << "Verifica el archivo system.log para los registros." << std::endl;
    return 0; // si llego aqui sin problemas devuelvo 0
}
