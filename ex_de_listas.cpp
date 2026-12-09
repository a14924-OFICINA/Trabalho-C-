#include <iostream>
#include <list>

using namespace std;


int main() {

    int numero;
    int multiplicacao = 1;
    list<int> num;
    
        cout << "\nDigite um numero: ";
        cin >> numero;
        
        for(int i = numero; i > 0; i--) {
            num.push_back(i);
        }
        

         for(int numeros : num) {
            multiplicacao = multiplicacao * numeros;
        } 

        cout << "O resultado da multiplicação de todos os numeros entre o " << numero << " e o 0 é: " << multiplicacao << endl;


    return 0;
    }