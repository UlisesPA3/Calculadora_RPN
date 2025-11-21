#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

class cRPN{
private:
    stack <double> pila;

    bool esOperador(const string& token){
        return token == "+" || token == "-" || token == "*" ||
        token == "/" || token == "^" || token == "%";
    }

    double aplicarOperador(double a, double b, const string& op){
        if(op == "+") return a + b;
        if(op == "-") return a - b;
        if(op == "*") return a * b;
        if(op == "/"){
            if(b == 0){
                throw runtime_error("Error: division por cero");
            }
            return a / b;
        }
        if(op == "^") return pow(a, b);
        if(op == "%") return fmod(a,b);
        throw runtime_error("Operador desconocido");
    }

    void mostrarPila(){
        stack<double> temp = pila;
        stack<double> aux;

        while(!temp.empty()){
            aux.push(temp.top());
            temp.pop();
        }

        cout << "   Pila: [";
        bool primero = true;
        while(!aux.empty()){
            if(!primero) cout << ", ";
            cout << aux.top();
            aux.pop();
            primero = false;
        }
        cout << "]" << endl;
    }

public:
    double evaluar (const string& expresion, bool modoDebug = true){
        //Limpiar la pila
        while (!pila.empty()) pila.pop();

        istringstream iss(expresion);
        string token;

        if(modoDebug){
            cout << "\n===EVALUACION PASO A PASO===" << endl;
            cout << "Expresion: " << expresion << "\n" << endl;
        }

        int paso = 1;
        while (iss >> token){
            if(modoDebug){
                cout << "Paso " << paso++ << ": Token = '" << token << "'" << endl;
            }

            if(esOperador(token)){
                if(pila.size() < 2){
                    throw runtime_error("Error: Expresion invalida (faltan operandos)");
                }

                //Extraer dos operandos (el orden importa)
                double b = pila.top(); pila.pop();
                double a = pila.top(); pila.pop();

                if(modoDebug){
                    cout << "   Operacion: " << a << " " << token << " " << b << endl;
                }

                double resultado = aplicarOperador(a, b, token);
                pila.push(resultado);

                if(modoDebug){
                    cout << "   Resultado: " << resultado << endl;
                    mostrarPila();
                    cout << endl;
                }
            }else{
                try{
                    double num = stod(token);
                    pila.push(num);

                    if(modoDebug){
                        cout << "   Apilando numero: "  << num  << endl;
                        mostrarPila();
                        cout << endl;
                    }
                }catch(...){
                    throw runtime_error("Error: Expresion invalida(sobran operandos)");
                }
            }
        } 

        if(pila.size() != 1){
            throw runtime_error("Error: Expresion invalida (sobran operando)");
        }
        return pila.top();
    }

    void menu() {
        cout << "\n╔══════════════════════════════════════════╗" << endl;
        cout << "║   CALCULADORA RPN (Notacion Polaca)    ║" << endl;
        cout << "╚══════════════════════════════════════════╝" << endl;
        cout << "\nOperadores disponibles: + - * / ^ %" << endl;
        cout << "\nEjemplos de uso:" << endl;
        cout << "  Infija: (3 + 4) * 5  ->  RPN: 3 4 + 5 *" << endl;
        cout << "  Infija: 2 ^ 3 + 1    ->  RPN: 2 3 ^ 1 +" << endl;
        cout << "\nEscribe 'salir' para terminar\n" << endl;
    }
};

int main() {
    cRPN calc;
    calc.menu();
    
    string expresion;
    
    // Ejemplos predefinidos para demostración
    cout << "═══ EJEMPLOS AUTOMATICOS ═══\n" << endl;
    
    vector<string> ejemplos = {
        "3 4 +",           // 7
        "5 2 *",           // 10
        "3 4 + 5 *",       // 35
        "15 7 1 1 + - /",  // 3
        "2 3 ^"            // 8
    };
    
    for (const auto& ej : ejemplos) {
        try {
            double resultado = calc.evaluar(ej, true);
            cout << "RESULTADO FINAL: " << resultado << endl;
            cout << "\n" << string(45, '=') << "\n" << endl;
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << endl;
        }
    }
    
    // Modo interactivo
    cout << "\n═══ MODO INTERACTIVO ═══" << endl;
    cout << "Ingresa tu expresion RPN:\n" << endl;
    
    while (true) {
        cout << "RPN> ";
        getline(cin, expresion);
        
        if (expresion == "salir" || expresion == "exit") {
            cout << "¡Hasta luego!" << endl;
            break;
        }
        
        if (expresion.empty()) continue;
        
        try {
            double resultado = calc.evaluar(expresion, true);
            cout << "\n>>> RESULTADO FINAL: " << resultado << " <<<\n" << endl;
        } catch (const exception& e) {
            cout << "\nERROR: " << e.what() << "\n" << endl;
        }
    }
    
    return 0;
}
