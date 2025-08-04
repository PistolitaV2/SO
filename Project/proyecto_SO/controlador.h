#define PRIO_ADMINISTRACION 1
#define PRIO_ANULACIONES 2
#define PRIO_PAGOS 3
#define PRIO_PRERESERVAS 4
#define PRIO_CONSULTAS 5
#define PRIO_DEFECTO -1

#include <linux/sched.h>
#include <linux/errno.h>
#include <asm/cputime.h>
#include <linux/time.h>
#include <linux/string.h>
#include <linux/signal.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/kernel.h>

int nuevo_proceso(struct task_struct*);
int comprobar(struct task_struct*);
int encontrar_bloqueado(void);
int matar_proceso(struct task_struct*);
int actualizar_procesos(struct task_struct*);
void estado(void);
