
#include <cstdlib>   // Para rand(), srand(), exit()
#include <iostream>  // Para cin, cout, endl
#include <sys/shm.h> // Para shared memory (shmget, shmat, etc.)
#include <sys/ipc.h> // Para IPC
#include <cstring>   // Para memset


#include <sys/mman.h>
#include <sys/stat.h>       
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

#define NUM_TEAMS 4  // Constante para los 4 equipos
#define SMOBJ_NAME "/shm_equipo"  
#define SMOBJ_SIZE sizeof(TeamReport) * NUM_TEAMS
using namespace std;

struct TeamReport {
    int teamId;      // 0: Agua, 1: Alimentos, 2: Construcción, 3: Señales
    int Unidades_recolectadas;   // Unidades recolectadas
    char status[50]; // "Éxito total", "Éxito parcial", "Fracaso"
};

TeamReport* crearSharedMemory(){

  int fd;
  fd = shm_open (SMOBJ_NAME, O_CREAT | O_RDWR  , 00700);
  if(fd == -1){
    cout << "Error en shm_open" << endl;
    exit(1);
  }

  if(-1 == ftruncate(fd,SMOBJ_SIZE)){
    cout << "Error en ftruncate" << endl;
    exit(1);
  }
  //mapeo de memoria
  TeamReport* shm_ptr = (TeamReport*) mmap(NULL, SMOBJ_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (shm_ptr == MAP_FAILED) {
        cout << "Error en mmap" << endl;
        exit(1);
    }
  close(fd);  
  memset(shm_ptr, 0, SMOBJ_SIZE);  
  return shm_ptr;
}

void writeReport(TeamReport* shm_ptr, int teamId, int unidades, const char* status) {
  if (teamId < 0 || teamId >= NUM_TEAMS) {
  cout << "Error: ID de equipo inválido" << endl;
  return;
  }
  shm_ptr[teamId].teamId = teamId;
  shm_ptr[teamId].Unidades_recolectadas = unidades;
  strncpy(shm_ptr[teamId].status, status, sizeof(shm_ptr[teamId].status) - 1);
  shm_ptr[teamId].status[sizeof(shm_ptr[teamId].status) - 1] = '\0';  // Asegura terminación nula
}

void readReports(TeamReport* shm, int* water, int* food, int* construction, int* signals){

}


int main(){
  //inicio
  //El usuario indica cuántos días desea simular (mínimo 10, máximo 30).
  //La moral del grupo inicia en 100.

  int dias;
  cout << "Ingrese la cantidad de días a simular (mínimo 10, máximo 30): ";
  cin >> dias;
  if(dias < 10 || dias > 30){
    cout << "Error: La cantidad de días debe estar entre 10 y 30." << endl;
    return 1;
  }
  int moral = 100;
  cout << "Moral inicial del grupo: " << moral << endl;
  srand(time(NULL)); // Semilla para números aleatorios
  TeamReport* shm_ptr = crearSharedMemory();


  for (int dia = 1; dia <= dias && moral > 0; ++dia) {
    // Aquí va la lógica de cada día
    cout << "=== DIA " << dia << " DE SUPERVIVENCIA ===" << endl;
    cout << "Iniciando equipos de recolección..." << endl;

    pid_t pids[NUM_TEAMS];
    for (int i = 0; i < NUM_TEAMS; ++i) {
        pid_t pid = fork();
        if (pid == 0) {
            // Código del hijo: simular trabajo, escribir resultado en memoria compartida
            
            exit(0);
        } else if (pid > 0) {
            pids[i] = pid;
        } else {
            // Manejar error de fork
        }
    }

  }



  

  
  
  return 0;
}