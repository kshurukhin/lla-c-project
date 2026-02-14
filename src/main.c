#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "file.h"
#include "parse.h"

void print_usage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f <database file> - (required) path to the database file\n");
}

int main(int argc, char *argv[]) {
    int cmd_arg;
    bool new_file = false;
    char *file_path = NULL;
    int dbfd = -1;

    if (argc < 2) {
        print_usage(argv);
        return EXIT_SUCCESS;
    }

    while ((cmd_arg = getopt(argc, argv, "nf:")) != -1) {
        switch (cmd_arg) {
        case 'n':
            new_file = true;
            break;
        case 'f':
            file_path = optarg;
            break;
        case '?':
            print_usage(argv);
            break;
            ;
        default:
            return EXIT_FATAL;
        }
    }

    if (file_path == NULL) {
        printf("Filepath is a required argument\n");
        print_usage(argv);
        return EXIT_SUCCESS;
    }

    if (new_file) {
        dbfd = create_db_file(file_path);
    } else {
        dbfd = open_db_file(file_path);
    }

    if (dbfd == EXIT_FATAL) {
        printf("Unable to %s database file\n", new_file ? "create" : "open");
    }

    printf("Newfile: %d\n", new_file);
    printf("Filepath: %s\n", file_path);

    return EXIT_SUCCESS;
}
