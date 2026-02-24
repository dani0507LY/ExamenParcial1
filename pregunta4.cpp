


#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <fstream>
#include <string> 
using namespace std; 

mutex mtx; 
//para que los threads no escriban al mismo tiempo un mutex global 

void imprimirEnArchivo(int a, string filename) {
	//lock_guard para que el mutex se bloquee cuando imprime y que se libere cuando termina
	lock_guard<mutex> bloquear(mtx); 
	ofstream archivo;
	archivo.open(filename, ios::app);
	//abrimos el archivo en modo append para que cada hilo se escriba en una nueva línea 
	if (archivo.is_open()) {
		archivo << "Thread --> " << a << " <-- trabajando" << endl;
		cout << "El thread --> " << a << " <-- termino de trabajar" << endl; 
		archivo.close(); 
	}// del if
}// de la función 

int main() {
	string filename = "pregunta4.txt"; 
	const int numThreads = 5; 
	vector<jthread> threadsitos;  

	for (int i = 0; i < numThreads; i++) {
		threadsitos.emplace_back(imprimirEnArchivo, i, filename);  
	}// del for 

}
