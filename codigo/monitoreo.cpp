// Practica Semana 9 - Monitoreo en tiempo real
// Este es el punto 4 de la practica. Hago un ciclo que recorre varias divisiones
// y va registrando lo que pasa (si salio bien o que tipo de error hubo).
// Al final imprimo unas "metricas" como si fuera un mini sistema de monitoreo.
//
// Lo que estoy practicando:
//   - Varias excepciones propias (una clase padre y tres hijas)
//   - Un Logger que escribe con niveles INFO, WARNING y ERROR
//   - try/catch con varios catch (especifico antes que generico)
//   - Contadores para llevar la cuenta de cuantos errores hubo de cada tipo

#include <iostream>   // cout / cerr
#include <fstream>    // ofstream para el archivo de log
#include <stdexcept>  // runtime_error (de aqui hereda mi excepcion base)
#include <string>     // std::string y to_string
#include <vector>     // para guardar la lista de operaciones
#include <ctime>      // time() y ctime() para la hora
#include <chrono>     // para medir tiempo / hacer la pausa
#include <thread>     // sleep_for, asi simulo que el monitoreo es "en tiempo real"

// ============================================================
//  Aqui armo mi jerarquia de excepciones
//  CalculoException es la "madre" y de ahi salen las otras tres.
//  Asi puedo atrapar todas con un solo catch(CalculoException&) si quisiera.
// ============================================================
class CalculoException : public std::runtime_error {
public:
    // Recibe el mensaje y se lo pasa a runtime_error (que es quien guarda el texto del .what())
    CalculoException(const std::string& msg) : std::runtime_error(msg) {}
};

// Excepcion para cuando se divide entre 0
class DivisionByZeroException : public CalculoException {
public:
    DivisionByZeroException()
        : CalculoException("Division entre cero detectada.") {}
};

// Excepcion para cuando llega un numero negativo y no deberia
class NegativeValueException : public CalculoException {
public:
    NegativeValueException()
        : CalculoException("Valor negativo no permitido en esta operacion.") {}
};

// Excepcion para entradas raras (no numericas o fuera de rango).
// En este programa no la uso directamente, pero la dejo lista por si se amplia.
class InvalidInputException : public CalculoException {
public:
    InvalidInputException()
        : CalculoException("Entrada no numerica o fuera de rango.") {}
};

// ============================================================
//  Logger con niveles: INFO, WARNING, ERROR
//  La idea es que en el archivo se vea facil que tipo de mensaje es.
// ============================================================
class Logger {
private:
    std::ofstream logfile; // archivo donde voy escribiendo

    // Funcion auxiliar privada: devuelve la fecha/hora actual como string.
    std::string timestamp() {
        time_t now = time(0);          // tiempo actual
        std::string ts = ctime(&now);  // lo paso a texto
        ts.pop_back();                 // le quito el '\n' del final
        return ts;
    }

public:
    // Abro el archivo en modo append (para no borrar lo que ya existia)
    Logger(const std::string& filename) {
        logfile.open(filename, std::ios::app);
    }

    // Cierro el archivo al destruir el objeto, para no dejar nada abierto.
    ~Logger() {
        if (logfile.is_open()) logfile.close();
    }

    // Tres metodos casi iguales que solo cambian la etiqueta de nivel.
    void info(const std::string& msg) {
        logfile << "[" << timestamp() << "] [INFO] " << msg << std::endl;
    }

    void warning(const std::string& msg) {
        logfile << "[" << timestamp() << "] [WARNING] " << msg << std::endl;
    }

    void error(const std::string& msg) {
        logfile << "[" << timestamp() << "] [ERROR] " << msg << std::endl;
    }
};

// ============================================================
//  Funcion que hace la division con validaciones.
//  Si algo esta mal lanza la excepcion correspondiente.
// ============================================================
double dividir_seguro(double a, double b) {
    if (b == 0) throw DivisionByZeroException();        // no se puede dividir entre cero
    if (a < 0 || b < 0) throw NegativeValueException(); // tampoco acepto negativos en este caso
    return a / b;                                        // si paso todas las validaciones, divido normal
}

// ============================================================
//  Programa principal
//  Aqui simulo el "monitoreo": recorro varias operaciones,
//  cuento que tipos de error salen y al final muestro un resumen.
// ============================================================
int main() {
    Logger logger("monitoreo.log");                // todo lo importante va a este archivo
    logger.info("Sistema de monitoreo iniciado."); // primer mensaje de inicio

    // Aqui dejo a proposito una mezcla: algunas divisiones validas y otras que van a fallar,
    // asi puedo probar que cada tipo de excepcion se atrape bien.
    std::vector<std::pair<double, double>> operaciones = {
        {10, 2},     // OK -> 5
        {15, 0},     // va a lanzar DivisionByZero
        {-8, 4},     // va a lanzar NegativeValue
        {20, 5},     // OK -> 4
        {7, 0},      // DivisionByZero otra vez
        {100, -2},   // NegativeValue otra vez
        {9, 3}       // OK -> 3
    };

    // Contadores para las metricas finales. Empiezan en 0.
    int exitosas = 0;
    int errores_division = 0;
    int errores_negativos = 0;
    int errores_genericos = 0;

    std::cout << "=== MONITOREO EN TIEMPO REAL ===" << std::endl;

    // Recorro la lista de operaciones una por una.
    for (size_t i = 0; i < operaciones.size(); ++i) {
        double a = operaciones[i].first;   // dividendo
        double b = operaciones[i].second;  // divisor

        try {
            // Intento dividir. Si sale mal, salta una excepcion y va al catch que corresponda.
            double r = dividir_seguro(a, b);
            std::cout << "[OK]    " << a << " / " << b << " = " << r << std::endl;
            logger.info("Operacion " + std::to_string(i + 1) + " exitosa.");
            exitosas++; // sumo uno al contador de exitos
        }
        catch (const DivisionByZeroException& ex) {
            // Aqui caen los errores de dividir entre 0. Los registro como ERROR.
            std::cerr << "[ERR]   " << a << " / " << b << " -> " << ex.what() << std::endl;
            logger.error(std::string(ex.what()) + " (op " + std::to_string(i + 1) + ")");
            errores_division++;
        }
        catch (const NegativeValueException& ex) {
            // Los negativos los considero menos graves, asi que los meto como WARNING.
            std::cerr << "[WARN]  " << a << " / " << b << " -> " << ex.what() << std::endl;
            logger.warning(std::string(ex.what()) + " (op " + std::to_string(i + 1) + ")");
            errores_negativos++;
        }
        catch (const std::exception& ex) {
            // Catch general por si aparece algo que no preveia (por ejemplo bad_alloc).
            // Tiene que ir despues de los catch mas especificos.
            std::cerr << "[ERR]   Excepcion generica: " << ex.what() << std::endl;
            logger.error(std::string("Generica: ") + ex.what());
            errores_genericos++;
        }

        // Hago una pequena pausa para que se vea como un monitoreo "en vivo".
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    // ============================================================
    //  Al final muestro un resumen con todas las metricas.
    //  Asi se ve de un vistazo como le fue al sistema.
    // ============================================================
    std::cout << "\n=== METRICAS DEL SISTEMA ===" << std::endl;
    std::cout << "Operaciones totales:     " << operaciones.size() << std::endl;
    std::cout << "Operaciones exitosas:    " << exitosas << std::endl;
    std::cout << "Errores division/cero:   " << errores_division << std::endl;
    std::cout << "Errores valor negativo:  " << errores_negativos << std::endl;
    std::cout << "Errores genericos:       " << errores_genericos << std::endl;

    // Tambien guardo el resumen en el archivo de log, para tener historial.
    logger.info("Metricas: exitosas=" + std::to_string(exitosas) +
                ", div_cero=" + std::to_string(errores_division) +
                ", negativos=" + std::to_string(errores_negativos));
    logger.info("Sistema de monitoreo finalizado.");

    std::cout << "\nRevisa el archivo monitoreo.log para el historial completo." << std::endl;
    return 0; // termino bien el programa
}
