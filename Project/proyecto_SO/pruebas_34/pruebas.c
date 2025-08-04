#include <stdlib.h>
#include <stdio.h>
#include <sched.h>
#include <errno.h>
#include <unistd.h>

void prueba1(void);
void prueba2(void);
void prueba3(void);
void prueba4(void);
void prueba5(void);
void prueba6(void);
void prueba7(void);
void prueba8(void);
void prueba9(void);
void prueba10(void);

int main (int argc, char *argv[]){

	int prueba;

	prueba = atoi(argv[1]);

	struct sched_param proceso;
		proceso.sched_priority = 99;
		if(sched_setscheduler(0,SCHED_FIFO,&proceso) != 0){
			printf("Error en el setcheduler de las pruebas\n");
		}

	switch(prueba){
		case 1:	prueba1();
				break;

		case 2:	prueba2();
				break;

		case 3:	prueba3();
				break;

		case 4:	prueba4();
				break;

		case 5:	prueba5();
				break;

		case 6:	prueba6();
				break;

		case 7:	prueba7();
				break;

		case 8:	prueba8();
				break;

		case 9:	prueba9();
				break;

		case 10: prueba10();
				break;

		default:	printf("No ha seleccionado ninguna prueba\n");

	}
	return 0;
}

//Entran dos procesos de administracion y dos de anulaciones para comprobar RR
void prueba1(){
	int i;
	int error;

	for(i=0; i<2; i++){
		error=fork();
		if(error == 0){
			if(execl("anulaciones",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

		for(i=0; i<2; i++){
		error=fork();
		if(error == 0){
			if(execl("administracion",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<4;i++){
		wait(4);
	}
	return;
}

//Entran dos procesos de pagos y prereservas para comprobar FIFO
void prueba2(){
	int i;
	int error;

	for(i=0; i<2; i++){
		error=fork();
		if(error == 0){
			if(execl("prereservas",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

		for(i=0; i<2; i++){
		error=fork();
		if(error == 0){
			if(execl("pagos",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<4;i++){
		wait(4);
	}
	return;
}

//Un proceso de consultas supera en X veces el cuanto y supera el tmax, sera eliminado
void prueba3(){
	int i;
	int error;

	
	error=fork();
	if(error == 0){
		if(execl("consultas",NULL) == -1){
			printf("Error al ejecutar el execl\n");
			exit(1);
		}
	}
	if(error == -1){
		printf("Error al ejecutar el fork\n");
		exit(1);
	}
	wait(1);

	return;
}

//Un proceso de pagos supera el tmax, sera eliminado
void prueba4(){
	int i;
	int error;

	
	error=fork();
	if(error == 0){
		if(execl("pagos",NULL) == -1){
			printf("Error al ejecutar el execl\n");
			exit(1);
		}
	}
	if(error == -1){
		printf("Error al ejecutar el fork\n");
		exit(1);
	}
	wait(1);

	return;
}

//Un proceso de pagos supera el umbral k, pero se ejecuta igualmente
void prueba5(){
	int i;
	int error;

	for(i=0; i<4; i++){
		error=fork();
		if(error == 0){
			if(execl("pagos",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<4;i++){
		wait(4);
	}
	return;
}

//Un proceso de consultas supera el umbral k, se aplican restricciones y no se ejecuta
void prueba6(){
	int i;
	int error;

	for(i=0; i<4; i++){
		error=fork();
		if(error == 0){
			if(execl("consultas",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<4;i++){
		wait(4);
	}
	return;
}

//Un proceso de prereservas supera el umbral k, se aplican restricciones y no se ejecuta
void prueba7(){
	int i;
	int error;

	for(i=0; i<4; i++){
		error=fork();
		if(error == 0){
			if(execl("prereservas",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<4;i++){
		wait(4);
	}
	return;
}

//Un proceso de administracion supera el humbral n, por lo que no se ejecuta
void prueba8(){
	int i;
	int error;

	for(i=0; i<6; i++){
		error=fork();
		if(error == 0){
			if(execl("administracion",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<6;i++){
		wait(6);
	}
	return;
}

//Tenemos tres procesos de administracion que estan bloqueados, entra uno de consultas.
//Se eliminan los bloqueados y entra el proceso de consultas.

void prueba9(){
	int i;
	int error;

	for(i=0; i<3; i++){
		error=fork();
		if(error == 0){
			if(execl("administracion",NULL) == -1){
				printf("Error al ejecutar el execl\n");
				exit(1);
			}
		}
		if(error == -1){
			printf("Error al ejecutar el fork\n");
			exit(1);
		}
	}

	for(i=0;i<3;i++){
		wait(3);
	}

	error=fork();
	if(error == 0){
		if(execl("consultas",NULL) == -1){
			printf("Error al ejecutar el execl\n");
			exit(1);
		}
	}
	if(error == -1){
		printf("Error al ejecutar el fork\n");
		exit(1);
	}
	wait(1);

	return;
}

//Un proceso de consulta y otro de administracion, comprobamos la diferencia de prioridad entre ambos
void prueba10(){
	int i;
	int error;

	error=fork();
	if(error == 0){
		if(execl("consultas",NULL) == -1){
			printf("Error al ejecutar el execl\n");
			exit(1);
		}
	}
	if(error == -1){
		printf("Error al ejecutar el fork\n");
		exit(1);
	}

	

	
	error=fork();
	if(error == 0){
		if(execl("administracion",NULL) == -1){
			printf("Error al ejecutar el execl\n");
			exit(1);
		}
	}
	if(error == -1){
		printf("Error al ejecutar el fork\n");
		exit(1);
	}
	
	for(i=0;i<2;i++){
             wait(2);
        }

        
        return;
}
