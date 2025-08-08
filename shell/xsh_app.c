/**
 * @file     xsh_clear.c
 *
 */
/* Embedded Xinu, Copyright (C) 2009.  All rights reserved. */

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <shell.h>
#include <app.h>
#include <ext_app.h>

/**
 * Defines what an entry in the shell command table looks like.
 */
struct aentry
{
    char *name;                 /**< name of command                    */
    void (*app_main) (void);    /**< procedure                */
};


const struct aentry apptab[] = {
    {"ex1", ex1_main},
    {"ex2", ex2_main},
};

ulong napps = sizeof(apptab) / sizeof(struct aentry);

void print_supported_apps(void)
{
    int i;
    for (i = 0; i < napps; i++)
    {
        printf("%s\n", apptab[i].name);
    }
}

/**
 * @ingroup shell
 *
 * Shell command (clear) clears the terminal using vt100 terminal control.
 * @param nargs number of arguments
 * @param args  array of arguments
 * @return non-zero value on error
 */
shellcmd xsh_app(int nargs, char *args[])
{
    char *app_name = NULL;

    /* Output help, if '--help' argument was supplied */
    if ((nargs == 2 && strcmp(args[1], "--help") == 0) || nargs != 2)
    {
        printf("Usage: %s\n\n", args[0]);
        printf("Description:\n");
        printf("\tRuns app code for the specified app\n");
        printf("Options:\n");
        printf("\t--help\t display this help and exit\n");
        printf("Supported commands:\n");
        print_supported_apps();
        return 1;
    }

    /* Get app name */
    app_name = args[1];
    
    /* Lookup first token in the command table */
    int i;
    for (i = 0; i < napps; i++)
    {
        if (0 == strcmp(apptab[i].name, app_name))
        {
            break;
        }
    }

    /* Handle command not found */
    if (i >= napps)
    {
        fprintf(stderr, "%s: command not found\n", app_name);
        return 1;
    }

    printf("Running app code: %s\n", app_name);

    apptab[i].app_main();
    return 0;
}
