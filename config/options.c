#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>

#include "../types.h"
#include "../functions.h"
#include "options.h"

byte parseCliArgs(int argc, char** argv, Config* config) {
    config->demo = 0;
    char ch = 0;
    struct option long_opts[] = {
        {"debug", no_argument, NULL, 'd'},
        {"unicode", no_argument, NULL, 'u'},
        {"demo", no_argument, NULL, 0},
    };
    int option_index = 0;
    while (ch != -1) {
        ch = getopt_long(argc, argv, "du0", long_opts, &option_index);

        if (ch == 0) {
            if (strcmp(long_opts[option_index].name, "demo") == 0) {
                config->demo = 1;
            }
        }
        else if (ch == 'd') {
            printf("\n");
            #ifdef DEBUG
            printExpThresholds();
            return 1;
            #endif
        } else if (ch == 'u') {
            printf("𓀁\n");
            printf("─━\n");
            printf("𐓏𐓘𐓻𐓘𐓻𐓟\n");
            return 1;
        }
    }

    return 0;
}

