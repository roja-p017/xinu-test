#include <xinu.h>

void sndA(void), sndB(void);

void ex2_main(void)
{
    ready(create(sndA, 1024, 20, "process 1", 0), RESCHED_YES);
    ready(create(sndB, 1024, 20, "process 2", 0), RESCHED_YES);
}

void sndA(void)
{
    while(1)
        putc(CONSOLE, 'A');
}

void sndB(void)
{
    while(1)
        putc(CONSOLE, 'B');
}
