#ifndef MAIN_H
#define MAIN_H

void do_data_abort(void);
void do_prefetch_abort(void);
void do_supervisor_call(void);
void do_undefined_inst(void);

void main();
void worker_thread(void * args);
void idle_thread_main(void);

#endif
