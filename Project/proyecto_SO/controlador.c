#include <linux/controlador.h>

#define N 5
#define K 3
#define MAX_TIME 7

int num_procesos_administracion = 0;
int num_procesos_anulaciones = 0;
int	num_procesos_pagos = 0;
int num_procesos_prereservas = 0;
int num_procesos_consultas = 0;

int	nuevo_proceso(struct task_struct *t){
	int error = 0;

	//ADMINISTRACION
	if(strcmp(t->comm,"administracion") == 0){
		t->tipo = PRIO_ADMINISTRACION;
		if(comprobar(t) == 1){
			num_procesos_administracion++;
			struct sched_param proceso;
			proceso.sched_priority = 90;
			error = sched_setscheduler(t,SCHED_RR,&proceso);
			if (error == -1){
				printk("Un error se ha producido en el setcheduler");
			}else {
				printk("Se ha creado el proceso con pid %d del tipo %s \n",t->pid,t->comm);
			}

		}else{
			printk("No se ha podido crear el proceso de tipo administracion\n");
			t->tipo = PRIO_DEFECTO;
			matar_proceso(t);
		}

	//ANULACIONES
	}else if(strcmp(t->comm,"anulaciones") == 0){
		t->tipo = PRIO_ANULACIONES;
		if(comprobar(t) == 1){
			num_procesos_anulaciones++;
			struct sched_param proceso;
			proceso.sched_priority = 70;
			error = sched_setscheduler(t,SCHED_RR,&proceso);
			if (error == -1){
				printk("Un error se ha producido en el setcheduler");
			}else {
				printk("Se ha creado el proceso con pid %d del tipo %s \n",t->pid,t->comm);
			}

		}else{
			printk("No se ha podido crear el proceso de tipo anulaciones\n");
			t->tipo = PRIO_DEFECTO;
			matar_proceso(t);
		}

	//PAGOS
	}else if(strcmp(t->comm,"pagos") == 0){
		t->tipo = PRIO_PAGOS;
		if(comprobar(t) == 1){
			num_procesos_pagos++;
			struct sched_param proceso;
			proceso.sched_priority = 50;
			error = sched_setscheduler(t,SCHED_FIFO,&proceso);
			if (error == -1){
				printk("Un error se ha producido en el setcheduler");
			}else {
				printk("Se ha creado el proceso con pid %d del tipo %s \n",t->pid,t->comm);
			}

		}else{
			printk("No se ha podido crear el proceso de tipo pagos\n");
			t->tipo = PRIO_DEFECTO;
			matar_proceso(t);
		}

	//PRERESERVAS
	}else if(strcmp(t->comm,"prereservas") == 0){
		t->tipo = PRIO_PRERESERVAS;
		if(comprobar(t) == 1){
			num_procesos_prereservas++;
			struct sched_param proceso;
			proceso.sched_priority = 30;
			error = sched_setscheduler(t,SCHED_FIFO,&proceso);
			if (error == -1){
				printk("Un error se ha producido en el setcheduler");
			}else {
				printk("Se ha creado el proceso con pid %d del tipo %s \n",t->pid,t->comm);
			}

		}else{
			printk("No se ha podido crear el proceso de tipo prereservas\n");
			t->tipo = PRIO_DEFECTO;
			matar_proceso(t);
		}

	//CONSULTAS		
	}else if(strcmp(t->comm,"consultas") == 0){
		t->tipo = PRIO_CONSULTAS;
		if(comprobar(t) == 1){
			num_procesos_consultas++;
			struct sched_param proceso;
			proceso.sched_priority = 10;
			error = sched_setscheduler(t,SCHED_RR,&proceso);
			if (error == -1){
				printk("Un error se ha producido en el setcheduler");
			}else {
				printk("Se ha creado el proceso con pid %d del tipo %s \n",t->pid,t->comm);
			}

		}else{
			printk("No se ha podido crear el proceso de tipo consultas\n");
			t->tipo = PRIO_DEFECTO;
			matar_proceso(t);
		}
	} else {
		t->tipo = PRIO_DEFECTO;
		struct sched_param proceso;
		proceso.sched_priority = 0;
		sched_setscheduler(t,SCHED_RR,&proceso); //aqui no se si usar RR o OTHER
	}

	return 1;
}


//Comprueba si se pueden añadir nuevos procesos
int comprobar(struct task_struct *t){
	//Primero: comprobamos si hay algun proceso que podamos sacar del sistemas por pasarse del tiempo maximo
	int procesos_totales = num_procesos_consultas + num_procesos_prereservas + num_procesos_pagos + num_procesos_anulaciones + num_procesos_administracion;
	int bloqueado = 0;
	bloqueado = encontrar_bloqueado();
	if(bloqueado == 1) printk("Se ha bloqueado algún proceso por exceder el tiempo máximo\n");

	//Segundo: comprobamos si se puede añadir un nuevo proceso
	if (procesos_totales >= N){
		printk("El sistema esta saturado, debe esperar a la liberación de procesos\n");
		return -1;
			}
	if (procesos_totales >= K){
		printk("Se ha superado el limite de procesos k=3, se aplicara la política de restricciones\n");
		if (t->tipo == PRIO_CONSULTAS) {
			printk("Política de restricciones activa, los procesos de tipo consultas no están permitidos\n");
			return -1;
			}
		if (t->tipo == PRIO_PRERESERVAS){
			printk("Política de restricciones activa, los procesos de tipo prereservas no están permitidos\n");
			return -1;
		} 
		}
	return 1;
	}


//Buscar los procesos que se encuentran bloqueados por superar el tiempo maximo
int encontrar_bloqueado(){
	struct task_struct *t;
	int bloqueo_realizado = 0;

	for_each_process(t){
		if(t->tipo == PRIO_ADMINISTRACION || t->tipo == PRIO_ANULACIONES || t->tipo == PRIO_PAGOS || t->tipo == PRIO_PRERESERVAS || t->tipo == PRIO_CONSULTAS){
			if(cputime_to_secs(t->utime) == MAX_TIME){ //tiempo de uso de cpu en modo usuario (437)
				printk("EL proceso con pid %d y tipo %s ha superado el tiempo máximo en sistema y por tanto sera eliminado\n",t->pid,t->comm);
				matar_proceso(t);
				bloqueo_realizado = 1;
			}
		}
	}
	return bloqueo_realizado;
}
	
//Matamos a un proceso que ha superado el tiempo maximo en sistema
int matar_proceso(struct task_struct *t){
	if(t->tipo == PRIO_ADMINISTRACION || t->tipo == PRIO_ANULACIONES || t->tipo == PRIO_PAGOS || t->tipo == PRIO_PRERESERVAS || t->tipo == PRIO_CONSULTAS || t->tipo == PRIO_DEFECTO){
		kill_pid(find_vpid(t->pid), SIGKILL, 1); //Mandamos la señal kill para matar el proceso	
	}
	return 0;
}


//Al finalizar un procesos actualizamos los contadores individuales de procesos
int actualizar_procesos(struct task_struct *t){
	unsigned long tiempo = 0;

	if(t->tipo == PRIO_ADMINISTRACION){
		num_procesos_administracion--;
		tiempo = cputime_to_secs(t->utime);
		printk("El proceso tipo %s con pid %d y tiempo en cpu %lu ha finalizado.\n",t->comm,t->pid,tiempo);
		t->tipo = PRIO_DEFECTO;
	}else if(t->tipo == PRIO_ANULACIONES){
		num_procesos_anulaciones--;
		tiempo = cputime_to_secs(t->utime);
		printk("El proceso tipo %s con pid %d y tiempo en cpu %lu ha finalizado.\n",t->comm,t->pid,tiempo);
		t->tipo = PRIO_DEFECTO;
	}else if(t->tipo == PRIO_PAGOS){
		num_procesos_pagos--;
		tiempo = cputime_to_secs(t->utime);
		printk("El proceso tipo %s con pid %d y tiempo en cpu %lu ha finalizado.\n",t->comm,t->pid,tiempo);
		t->tipo = PRIO_DEFECTO;
	}else if(t->tipo == PRIO_PRERESERVAS){
		num_procesos_prereservas--;
		tiempo = cputime_to_secs(t->utime);
		printk("El proceso tipo %s con pid %d y tiempo en cpu %lu ha finalizado.\n",t->comm,t->pid,tiempo);
		t->tipo = PRIO_DEFECTO;
	}else if(t->tipo == PRIO_CONSULTAS){
		num_procesos_consultas--;
		tiempo = cputime_to_secs(t->utime);
		printk("El proceso tipo %s con pid %d y tiempo en cpu %lu ha finalizado.\n",t->comm,t->pid,tiempo);
		t->tipo = PRIO_DEFECTO;
	}
	return 0;
}

//Visualizamos el estado de los procesos y buscamos bloqueados
void estado(){

	printk("\n%d administracion ; %d anulaciones ; %d pagos ; %d prereservas ; %d consultas\n",num_procesos_administracion,num_procesos_anulaciones,num_procesos_pagos,num_procesos_prereservas,num_procesos_consultas);
	encontrar_bloqueado();

}

