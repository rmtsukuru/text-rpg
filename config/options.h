#ifndef OPTIONS_CONFIG_H
#define OPTIONS_CONFIG_H

#define DEBUG
// #define NEW_GAME_PLUS

#define MAX_NAME_LENGTH 50
#define MAX_PARTY_SIZE 4

byte parseCliArgs(int argc, char** argv, Config* config);

#endif

