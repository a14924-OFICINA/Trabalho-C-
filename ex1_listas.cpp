/*
1 - Peça ao utilizador 2 números
2 - Crie uma função que receba esses números
3 - Nessa função crie uma Lista onde irá guardar nessa lista todos os números entre o número 1 e
o número 2 dados pelo utilizador, por ex: se o utilizador der 3 e 6, irá colocar 
na lista: 3, 4, 5, 6
4 - Depois de colocar na lista, percorra a lista e apanhe os números intermitentes , 
ora sim, ora não, ou seja, continuando o exemplo em cima, irá olhar para o 3 e 5 
,não olhando para o 4 e 6, de relembrar que coloquei 3 e 6 inicialmente. 
Com esses números vais somar e ter uma soma de todos os números intermitentes.
5 - Ainda na função, irá devolver/retornar a soma efetuada, e na main, mostra a Soma realizada.
*/


#include <iostream>
#include <list>

using namespace std;


int lista(int n1, int n2) {

    list<int> num;
    int soma = 0;
    for(int i = n1; i <= n2; i++) {
        num.push_back(i);
        }
    
    
        /*
    for(int n : num) {
        cout << n << endl;
    } */
    


    return 0;
}

int main() {
    int num1, num2;

    cout << "Diz-me um número: ";
    cin >> num1;
    cout << "Diz-me outro número: ";
    cin >> num2;

    lista(num1, num2);


    return 0;
    }
